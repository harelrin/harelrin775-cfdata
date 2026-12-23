param([switch]$Once,[switch]$Migrate)
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
[Environment]::CurrentDirectory=$PSScriptRoot
. "$PSScriptRoot/submission-format.ps1"
$utf=New-Object Text.UTF8Encoding($false)
$git=(Get-ChildItem "$env:LOCALAPPDATA/GitHubDesktop/app-*/resources/app/git/cmd/git.exe" | Sort-Object LastWriteTime -Descending | Select-Object -First 1).FullName
if(!$git){$git='git.exe'}
function SaveText($file,[string]$text){
 if(!(Test-Path -LiteralPath $file) -or [IO.File]::ReadAllText($file) -cne $text){Write-CfArchiveText $file $text}
}
function Save($file,$data){
 $s=ConvertTo-Json -InputObject $data -Depth 20 -Compress
 SaveText $file ($s+"`n")
}
function Save-CfSubmission($row,$dir,[bool]$refresh){
 $base=Get-CfArchiveName $row
 if(!$dir -or $dir.Name -notmatch ('^'+[regex]::Escape($base)+'(?:-[0-9]+)?$')){
  $dest=Join-Path submissions $base
  for($n=2; Test-Path -LiteralPath $dest; $n++){$dest=Join-Path submissions "$base-$n"}
  if($dir){[IO.Directory]::Move($dir.FullName,[IO.Path]::GetFullPath($dest))}
  else{[void][IO.Directory]::CreateDirectory($dest)}
 }else{$dest=$dir.FullName}
 if(!$refresh){return}
 Save (Join-Path $dest 'metadata.json') $row
 foreach($src in (Get-ChildItem -LiteralPath $dest -Filter 'source.*' -File)){
  if($src.Extension -notin '.cpp','.py','.txt'){continue}
  $body=[Text.Encoding]::UTF8.GetString([IO.File]::ReadAllBytes($src.FullName))
  $text=Add-CfSourceHeader $body $src.Extension $row
  if($text -cne $body){Write-CfArchiveText $src.FullName $text}
 }
}
function Update-CfArchiveFolders($rows,$recent){
 Invoke-CfArchiveLocked {
  [void][IO.Directory]::CreateDirectory('submissions')
  $seen=@{}
  foreach($dir in (Get-ChildItem submissions -Directory | Sort-Object Name)){
   $saved=Read-CfArchiveRecord (Join-Path $dir.FullName 'metadata.json')
   $key=[string]$saved.id
   if(!$key -and $dir.Name -match '^\d+$'){$key=$dir.Name}
   if(!$key){continue}
   $remote=$rows[$key]
   if($remote){Save-CfSubmission $remote $dir $true}
   elseif($saved){Save-CfSubmission $saved $dir $false}
   else{continue}
   $seen[$key]=$true
  }
  foreach($row in $recent){
   if(!$seen[[string]$row.id]){Save-CfSubmission $row $null $true}
  }
 }
}
function Poll {
 # One compressed request covers the full public history; the new-source queue still gets only the latest 10.
 & curl.exe -fsS --compressed --max-time 15 'https://codeforces.com/api/user.status?handle=harelrin775' -o .git/latest.json
 if($LASTEXITCODE){throw 'API failed'}
 $doc=Get-Content .git/latest.json -Encoding utf8 -Raw|ConvertFrom-Json
 if($doc.status -ne 'OK' -or $doc.result -isnot [array]){throw 'Invalid API response'}
 $rows=@{}
 $accepted=foreach($row in $doc.result){
  if($row.id -notmatch '^\d+$' -or 'harelrin775' -notin $row.author.members.handle){throw 'Unexpected record'}
  $rows[[string]$row.id]=$row
  if($row.verdict -eq 'OK'){
   $problem=Get-CfProblemId $row
   if($problem -ne '?'){$problem}
  }
 }
 $recent=@($doc.result | Select-Object -First 10)
 Update-CfArchiveFolders $rows $recent
 Save 'recent.json' $recent
 $ids=@($accepted | Where-Object {$_} | Sort-Object {if($_ -match '^\d+'){[long]$Matches[0]}else{[long]::MaxValue}}, {$_} -Unique)
 SaveText 'AC_PROBLEM_IDS.txt' $(if($ids.Count){($ids -join "`n")+"`n"}else{''})
 [IO.File]::WriteAllText('.git/last-poll.txt',(Get-Date -Format o),$utf)
}
function Log($msg){
 $line="$(Get-Date -Format 'MM-dd HH:mm:ss')  $msg"
 if((Test-Path .git/collector.log) -and (Get-Item .git/collector.log).Length -gt 2MB){Move-Item .git/collector.log .git/collector.old -Force}
 Add-Content .git/collector.log $line -Encoding utf8
}
function GitRun {
 $old=$ErrorActionPreference
 try{$ErrorActionPreference='Continue';$out=& $git @args 2>&1; $rc=$LASTEXITCODE}finally{$ErrorActionPreference=$old}
 $text=(($out|ForEach-Object {"$_"}) -join " ").Trim() -replace 'https://[^/\s]+@','https://'
 if($rc){throw "git $($args[0]) [$rc] $text"}
 return $text
}
function SyncData {
 $env:GIT_TERMINAL_PROMPT='0'
 if((GitRun branch --show-current) -ne 'main'){throw '当前分支不是 main'}
  if($script:push){
  if(!$script:push.HasExited){return}
  $detail=((Get-Content .git/git.log -Encoding utf8 -Tail 5) -join ' ') -replace 'https://[^/\s]+@','https://'
  $exit=$script:push.ExitCode
  $script:push=$null
  if($exit){$script:retryAt=(Get-Date).AddSeconds(40);throw "git push [$exit] $detail"}
  Log "OK  $detail"
  $script:lastState=''
 }
 $manual=Test-Path .git/push-now
 if($manual){Move-Item .git/push-now .git/push-requested -Force}
 $paths=@('AC_PROBLEM_IDS.txt','recent.json','submissions') | Where-Object {Test-Path -LiteralPath $_}
 if($paths -and (GitRun status --porcelain -- @paths)){
  [void](GitRun add -- @paths)
  if(GitRun diff --cached --name-only -- @paths){
   $report=GitRun commit --only -m 'Update harelrin775 submissions' -m 'Co-authored-by: Chatbox <chatbox@chatboxai.com>' -- @paths
   Log "COMMIT  $report"
  }
 }
 $head=GitRun rev-parse --short HEAD
 $ahead=GitRun rev-list --count origin/main..HEAD
 $state="已同步  $head"
 if($manual -or ((Test-Path .git/enable-push) -and [int]$ahead -gt 0)){
  Log "PUSH  origin/main  $head  manual=$manual"
  Set-Content .git/sync.txt '正在推送…' -Encoding utf8
  if(!$manual -and $script:retryAt -gt (Get-Date)){Set-Content .git/sync.txt '推送失败，等待重试' -Encoding utf8;return}
  $opts='push origin main'
  $proxy=[Net.WebRequest]::GetSystemWebProxy().GetProxy([uri]'https://github.com/')
  if($proxy.IsLoopback -and $proxy.Scheme -eq 'http'){$opts="-c http.proxy=http://$($proxy.Authority) push origin main"}
  $script:push=Start-Process -FilePath $git -ArgumentList $opts -NoNewWindow -PassThru -RedirectStandardError .git/git.log
  return
 }elseif([int]$ahead){$state="本地领先 $ahead 个提交 · 自动推送已关闭"}
 if($state -ne $script:lastState){Log $state;$script:lastState=$state}
 Set-Content .git/sync.txt $state -Encoding utf8
}
Log 'START  harelrin775'
$guard=[IO.File]::Open('.git/poll.lock','OpenOrCreate','ReadWrite','None')
try {
 if($Migrate){Update-CfArchiveFolders @{} @();return}
 $next=Get-Date
 do {
 if(($Once -or !(Test-Path .git/paused)) -and (Get-Date) -ge $next){
 $next=(Get-Date).AddSeconds(10)
 try {Poll; if(!$script:healthy){Log "API  轮询正常";$script:healthy=$true}} catch {if($Once){throw};Log "API ERROR  $_";$script:healthy=$false;$next=(Get-Date).AddSeconds(30)}
 if(!$Once){$due=$true}
 }
 if(!$Once -and ($due -or ($script:push -and $script:push.HasExited) -or (Test-Path .git/push-now))){
 $due=$false
 try {SyncData} catch {Log "ERROR  $_"; $script:lastState="";Set-Content .git/sync.txt "同步失败，查看右侧日志" -Encoding utf8}
 }
 if(!$Once){Start-Sleep -Milliseconds 500}
 }while(!$Once -and !(Test-Path .git/stop))
} finally {$guard.Dispose()}




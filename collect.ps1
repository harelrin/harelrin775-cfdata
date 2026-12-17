param([switch]$Once)
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
[Environment]::CurrentDirectory=$PSScriptRoot
$utf=New-Object Text.UTF8Encoding($false)
$git=(Get-ChildItem "$env:LOCALAPPDATA/GitHubDesktop/app-*/resources/app/git/cmd/git.exe" | Sort-Object LastWriteTime -Descending | Select-Object -First 1).FullName
if(!$git){$git='git.exe'}
function Save($file,$data){
 $s=ConvertTo-Json -InputObject $data -Depth 20 -Compress
 if(!(Test-Path $file) -or [IO.File]::ReadAllText($file).TrimEnd() -cne $s){
 [IO.File]::WriteAllText("$file.tmp",$s+"`n",$utf)
 Move-Item "$file.tmp" $file -Force
 }
}
function Poll {
 & curl.exe -fsS --max-time 15 'https://codeforces.com/api/user.status?handle=harelrin775&from=1&count=10' -o .git/latest.json
 if($LASTEXITCODE){throw 'API failed'}
 $doc=Get-Content .git/latest.json -Encoding utf8 -Raw|ConvertFrom-Json
 if($doc.status -ne 'OK' -or !$doc.result){throw 'Empty API response'}
 foreach($row in $doc.result){
 if($row.id -notmatch '^\d+$' -or 'harelrin775' -notin $row.author.members.handle){throw 'Unexpected record'}
 $dir="submissions/$($row.id)"
 [void][IO.Directory]::CreateDirectory($dir)
 Save "$dir/metadata.json" $row
 }
 Save 'recent.json' $doc.result
 [IO.File]::WriteAllText('.git/last-poll.txt',(Get-Date -Format o),$utf)
}
function SyncData {
 $changes=& $git status --porcelain -- recent.json submissions
 if($changes){
 & $git add -- recent.json submissions
 if($LASTEXITCODE){throw 'git add failed'}
 & $git commit --only -m 'Update harelrin775 submissions' -m 'Co-authored-by: Chatbox <chatbox@chatboxai.com>' -- recent.json submissions
 if($LASTEXITCODE){throw 'git commit failed'}
 }
 $manual=Test-Path .git/push-now
 if($manual -or (Test-Path .git/enable-push)){
 if($manual){Move-Item .git/push-now .git/push-requested -Force}
 if((& $git branch --show-current) -ne 'main'){throw 'Only main is supported'}
 $env:GIT_TERMINAL_PROMPT='0'
 if($manual -or ((& $git rev-parse HEAD) -ne (& $git rev-parse origin/main))){
 Set-Content .git/sync.txt '正在推送…' -Encoding utf8
 $result=Start-Process -FilePath $git -ArgumentList 'push origin main' -NoNewWindow -Wait -PassThru -RedirectStandardError .git/git.log; $LASTEXITCODE=$result.ExitCode
 if($LASTEXITCODE){throw '推送失败，请在 GitHub Desktop 检查登录和远端分支'}
 Set-Content .git/sync.txt "推送成功 $(Get-Date -Format 'MM-dd HH:mm:ss') $(& $git rev-parse --short HEAD)" -Encoding utf8
 }
 }
}
$guard=[IO.File]::Open('.git/poll.lock','OpenOrCreate','ReadWrite','None')
try {
 $next=Get-Date
 do {
 if(($Once -or !(Test-Path .git/paused)) -and (Get-Date) -ge $next){
 $next=(Get-Date).AddSeconds(10)
 try {Poll} catch {if($Once){throw};Add-Content .git/poll.log "$(Get-Date) $_" -Encoding utf8;$next=(Get-Date).AddSeconds(30)}
 if(!$Once){$due=$true}
 }
 if(!$Once -and ($due -or (Test-Path .git/push-now))){
 $due=$false
 try {SyncData} catch {Set-Content .git/sync.txt "$(Get-Date -Format HH:mm:ss) $_" -Encoding utf8}
 }
 if(!$Once){Start-Sleep -Milliseconds 500}
 }while(!$Once -and !(Test-Path .git/stop))
} finally {$guard.Dispose()}


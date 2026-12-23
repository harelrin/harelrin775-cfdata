$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
[Environment]::CurrentDirectory=$PSScriptRoot
. "$PSScriptRoot/submission-format.ps1"
try {$lock=[IO.File]::Open('.git/view.lock','OpenOrCreate','ReadWrite','None')}catch{
 Add-Type -AssemblyName System.Windows.Forms
 [void][Windows.Forms.MessageBox]::Show('采集窗口正在运行或退出，请稍后再试。','CF Data');exit
}
if(Test-Path .git/stop){Move-Item .git/stop .git/stopped -Force}
Add-Type -AssemblyName System.Windows.Forms
$runtime="$PSScriptRoot\.git\wv"
if(!(Test-Path "$runtime/runtimes/win-x64/native/WebView2Loader.dll")){
 if(!(Test-Path .git/wv.zip)){curl.exe -fsSL 'https://api.nuget.org/v3-flatcontainer/microsoft.web.webview2/1.0.2903.40/microsoft.web.webview2.1.0.2903.40.nupkg' -o .git/wv.zip}
 [void][IO.Directory]::CreateDirectory($runtime)
 tar.exe -xf .git/wv.zip -C $runtime lib/net462 runtimes/win-x64/native
}
$env:PATH="$runtime\runtimes\win-x64\native;$env:PATH"
foreach($lib in 'Core','WinForms'){[void][Reflection.Assembly]::LoadFrom("$runtime\lib\net462\Microsoft.Web.WebView2.$lib.dll")}
$form=New-Object Windows.Forms.Form
$form.Width=1050
$form.Height=740
$form.Text='CF source collector'
$web=New-Object Microsoft.Web.WebView2.WinForms.WebView2
$web.Dock='Fill'
$props=New-Object Microsoft.Web.WebView2.WinForms.CoreWebView2CreationProperties
$props.UserDataFolder="$PSScriptRoot\.git\webprofile"
$web.CreationProperties=$props
$grid=New-Object Windows.Forms.TableLayoutPanel
$grid.Dock='Fill'
$grid.ColumnCount=1
$grid.RowCount=3
[void]$grid.RowStyles.Add((New-Object Windows.Forms.RowStyle('AutoSize')))
[void]$grid.RowStyles.Add((New-Object Windows.Forms.RowStyle('AutoSize')))
[void]$grid.RowStyles.Add((New-Object Windows.Forms.RowStyle('Percent',100)))
$desk=New-Object Windows.Forms.SplitContainer
$desk.Dock='Fill';$desk.Width=1400;$desk.SplitterDistance=615;$desk.SplitterWidth=6
$desk.Panel1MinSize=280;$desk.Panel2MinSize=450
$desk.BackColor=[Drawing.Color]::FromArgb(56,78,106)
$form.Controls.Add($desk)
$desk.Panel2.Controls.Add($grid)
$web.Margin=0
$split=New-Object Windows.Forms.SplitContainer
$split.Dock='Fill';$split.Orientation='Horizontal';$split.Height=700;$split.SplitterDistance=510;$split.SplitterWidth=6
$split.BackColor=$desk.BackColor
$split.Panel1.Controls.Add($web)
$grid.Controls.Add($split,0,2)
. "$PSScriptRoot\archive.ps1"
$profile=New-Object Microsoft.Web.WebView2.WinForms.WebView2
$profile.CreationProperties=$props
$profile.Dock='Fill'
$desk.Panel1.Controls.Add($profile)
$profileUrl='https://codeforces.com/profile/harelrin775'
function FitProfile {
 if($profile.Width -gt 100 -and $profile.Height -gt 100){$profile.ZoomFactor=[math]::Max(0.35,[math]::Min(1.0,[math]::Min($profile.Width/1050.0,$profile.Height/1450.0)))}
}
$profile.Add_SizeChanged({FitProfile})
$profile.Add_NavigationCompleted({
 if($profile.Source.AbsoluteUri -eq $profileUrl){
 [void]$profile.ExecuteScriptAsync("(()=>{if(!document.querySelector('.userbox'))return;const css=document.createElement('style');css.textContent='#header,.menu-box,#sidebar,#footer{display:none!important} #pageContent{margin:0!important;width:100%!important}';document.head.append(css);window.dispatchEvent(new Event('resize'));})();")
 }
})
$form.WindowState='Maximized'
$console=New-Object Windows.Forms.RichTextBox
$console.ReadOnly=$true
$console.BorderStyle='None'
$console.Dock='Fill'
$console.Font=New-Object Drawing.Font('Cascadia Code',12)
$console.BackColor=[Drawing.Color]::FromArgb(30,30,30)
$console.ForeColor=[Drawing.Color]::Gainsboro
$split.Panel2.Padding=10
$split.Panel2.BackColor=$console.BackColor
$split.Panel2.Controls.Add($console)
$split.FixedPanel='Panel2'
$form.Width=1410
$form.Height=850
$form.Font=New-Object Drawing.Font('Microsoft YaHei UI',9)
$form.BackColor=[Drawing.Color]::FromArgb(20,33,53)
$form.ForeColor=[Drawing.Color]::WhiteSmoke
$fmt=Get-ChildItem 'C:/Program Files/Microsoft Visual Studio/*/*/VC/Tools/Llvm/x64/bin/clang-format.exe','C:/Program Files/LLVM/bin/clang-format.exe' -ErrorAction SilentlyContinue|Select-Object -First 1 -ExpandProperty FullName
function Note($msg){Add-Content .git/source.log "$(Get-Date -Format 'MM-dd HH:mm:ss')  $msg" -Encoding utf8}
function ShowLog {
 if($split.Panel2Collapsed){return}
 $lines=@(foreach($f in '.git/collector.log','.git/source.log'){if(Test-Path $f){Get-Content $f -Encoding utf8 -Tail 120 -ErrorAction SilentlyContinue}})
 $body='运行日志    /    CF DATA' + "`n`n" + (( $lines|Where-Object {$_ -match '^\d\d-\d\d'}|Sort-Object|Select-Object -Last 150) -join "`n")
 if($body -ne $script:prevLog -and !$console.SelectionLength){$script:prevLog=$body;$console.Text=$body;$console.SelectionStart=$console.TextLength;$console.ScrollToCaret()}
}
Note 'UI  控制面板启动'
$bar=New-Object Windows.Forms.FlowLayoutPanel
$bar.Dock='Top'
$bar.AutoSize=$true
$bar.AutoSizeMode='GrowAndShrink'
$bar.Margin=0
$bar.Padding=6
$grid.Controls.Add($bar,0,0)

$form.StartPosition='CenterScreen'
$form.MinimumSize=New-Object Drawing.Size(920,540)
$form.Text='CF Data | harelrin775'
function Button($title,$action){
 $btn=New-Object Windows.Forms.Button
 $btn.Text=$title
 $btn.Size=New-Object Drawing.Size(105,36)
 $btn.ForeColor=[Drawing.Color]::FromArgb(24,49,78); $btn.FlatStyle='Flat'
 $btn.UseVisualStyleBackColor=$false
 $btn.BackColor=[Drawing.Color]::White
 $btn.FlatAppearance.BorderColor=[Drawing.Color]::SteelBlue
 $btn.FlatAppearance.MouseOverBackColor=[Drawing.Color]::FromArgb(203,232,255)
 $btn.FlatAppearance.MouseDownBackColor=[Drawing.Color]::FromArgb(25,79,145)
 $btn.Cursor=[Windows.Forms.Cursors]::Hand
 $btn.Add_MouseDown({$this.ForeColor=[Drawing.Color]::White})
 $btn.Add_MouseUp({$this.ForeColor=[Drawing.Color]::Black})
 $btn.Add_MouseCaptureChanged({$this.ForeColor=[Drawing.Color]::Black})
 $btn.Add_Click($action)
 $bar.Controls.Add($btn)
}
$script:paused=$false
$script:login=$false
$script:googleTried=$false
$script:retry=@{}
$cfEnter=[uri]'https://codeforces.com/enter'
$cfGoogle=[uri]'https://codeforces.com/enter/Gmail'
function StartLogin([bool]$useGoogle){
 $script:login=$true
 $script:googleTried=!$useGoogle
 $script:restart=$true
 $script:loginCheck=$null
 $script:msg='正在右侧打开 Codeforces 登录页'
 $web.Source=$cfEnter
 Note "LOGIN  打开登录页，尝试 Gmail=$useGoogle"
}
function FinishLogin {
 $script:login=$false
 $script:loginCheck=$null
 $script:waiting=$false
 $script:restart=$true
 $script:retry=@{}
 $script:msg='已登录，恢复抓取'
 if($profile.Source -eq [uri]$profileUrl){$profile.Reload()}else{$profile.Source=[uri]$profileUrl}
 Note 'LOGIN  Codeforces 已登录，重新排队抓取源码'
}
$authScript=@'
(() => {
  if (location.origin !== 'https://codeforces.com' || document.readyState === 'loading') return null;
  if (document.querySelector('a[href*="/logout"]')) return 'signed-in';
  if (!/^\/enter\/?$/.test(location.pathname)) return 'other';
  const remember = document.querySelector('input[type=checkbox][name=remember], input[type=checkbox]#remember');
  if (remember && !remember.checked) remember.click();
  return document.querySelector('a[href="/enter/Gmail"], a[href="https://codeforces.com/enter/Gmail"]') ? 'gmail' : 'enter';
})()
'@
$web.Add_NavigationStarting({$script:loginCheck=$null})
function UpdateLogin([uri]$page){
 if(!$script:loginCheck){$script:loginCheck=$web.ExecuteScriptAsync($authScript);return}
 if(!$script:loginCheck.IsCompleted){return}
 $result=if(!$script:loginCheck.IsFaulted -and !$script:loginCheck.IsCanceled){$script:loginCheck.Result}
 $script:loginCheck=$null
 switch($result){
  '"signed-in"' {FinishLogin;return}
  '"gmail"' {
   if(!$script:googleTried -and $page.AbsolutePath -match '^/enter/?$'){
    $script:googleTried=$true
    $script:msg='正在从 Codeforces 跳转到 Google 登录'
    Note 'LOGIN  选择 Codeforces 的 Gmail 登录入口'
    $web.Source=$cfGoogle
    return
   }
  }
 }
 if($page.AbsolutePath -match '^/enter/?$'){
  $script:msg=if($script:googleTried){'可在右侧手动登录 Codeforces，或点「Gmail 登录」重试'}else{'等待右侧登录页加载 Gmail 入口；也可点「手动登录」'}
 }else{$script:msg='等待第三方登录返回；如未登录，可点「手动登录」'}
}
Button '暂停采集' {
 $script:paused=!$script:paused; $script:restart=$true; $script:retry=@{}
 if($script:paused){Set-Content .git/paused 1 -Encoding ascii; $this.Text='恢复采集'}else{if(Test-Path .git/paused){Move-Item .git/paused .git/resumed -Force};$this.Text='暂停采集'}
}
Button '立即推送' {Set-Content .git/push-now 1 -Encoding ascii; $script:msg='等待推送'}
Button 'Gmail 登录' {StartLogin $true}
Button '手动登录' {StartLogin $false}
Button '继续抓取' {
 if($script:login){$web.Source=[uri]'about:blank';$script:googleTried=$true}
 $script:login=$false;$script:loginCheck=$null;$script:retry=@{};$script:restart=$true;$script:msg='继续抓取'
}
Button '用 Edge 查看' {if($web.Source -and $web.Source.Host -eq 'codeforces.com'){Start-Process msedge.exe -ArgumentList $web.Source.AbsoluteUri}}
Button '本地代码库' {OpenArchive}
Button '我的主页' {$profile.Source=[uri]$profileUrl;FitProfile}
Button '打开仓库' {Start-Process explorer.exe -ArgumentList ('"'+$PSScriptRoot+'"')}
$auto=New-Object Windows.Forms.CheckBox
$auto.Text='自动推送'
$auto.Height=34
$auto.Checked=Test-Path .git/enable-push
$auto.Add_CheckedChanged({if($auto.Checked){Set-Content .git/enable-push 1 -Encoding ascii}elseif(Test-Path .git/enable-push){Move-Item .git/enable-push .git/push-disabled -Force}})
Button '收起日志' {$split.Panel2Collapsed=!$split.Panel2Collapsed;$this.Text=if($split.Panel2Collapsed){'查看日志'}else{'收起日志'}}
$auto.ForeColor=[Drawing.Color]::Aquamarine
$bar.Controls.Add($auto)
$status=New-Object Windows.Forms.Label
$status.Dock='Fill';$status.AutoSize=$true;$status.Margin=New-Object Windows.Forms.Padding(8,1,8,5)
$grid.Controls.Add($status,0,1)
$timer=New-Object Windows.Forms.Timer
$timer.Interval=1200
$timer.Add_Tick({
 ShowLog
 $last=if(Test-Path .git/last-poll.txt){(Get-Item .git/last-poll.txt).LastWriteTime.ToString('MM-dd HH:mm:ss')}
 $n=@(Get-ChildItem submissions/*/source.* | Where-Object {$_.Extension -ne '.cpp' -or (Test-Path "$($_.DirectoryName)/original.txt")}).Count
 $all=@(Get-ChildItem submissions/*/metadata.json).Count
 $sync=if(Test-Path .git/sync.txt){Get-Content .git/sync.txt -Encoding utf8 -First 1}else{'尚未推送'}
 $state=if($worker.HasExited){'采集进程已退出'}elseif($script:paused){'已暂停'}else{'每 10 秒轮询'}
 $status.ForeColor=[Drawing.Color]::LightSkyBlue;$status.Text="$state   最近成功：$last   源码：$n / $all   $script:msg`r`nGitHub：$sync"
})
if(Test-Path .git/paused){Move-Item .git/paused .git/resumed -Force}
$worker=Start-Process powershell.exe -ArgumentList '-NoProfile -ExecutionPolicy Bypass -File collect.ps1' -WindowStyle Hidden -WorkingDirectory $PSScriptRoot -PassThru -RedirectStandardError .git/worker-error.txt
$script:job=$null
$script:active=$null
$script:next=[datetime]::MinValue
$script:msg='准备就绪'
$scan=New-Object Windows.Forms.Timer
$scan.Interval=250
function ScanStep {
 if(Test-Path .git/stop){$form.Close();return}
 if($script:restart){$script:job=$null;$script:active=$null;$script:restart=$false;$script:next=[datetime]::MinValue}
 if($web.CoreWebView2 -and $web.Source -and $web.Source.Scheme -eq 'https'){
  $page=$web.Source
  if($page.Host -eq 'codeforces.com'){
   $enter=$page.AbsolutePath -match '^/enter(/|$)'
   $challenge=$web.CoreWebView2.DocumentTitle -match 'Just a moment|请稍候|稍等片刻|Checking your browser'
   if($challenge){
    if(!$script:waiting){Note 'WAIT  等待网站验证';$script:waiting=$true}
    $script:msg='请在右侧完成 Codeforces 网站验证'
    $script:deadline=[datetime]::Now.AddSeconds(25)
    return
   }
   if($script:waiting){$script:waiting=$false;$script:msg='验证页面已通过'}
   if($enter -and !$script:login -and $script:active){
    $script:login=$true
    $script:loginCheck=$null
    Note 'LOGIN  抓取页要求登录'
   }
   if($script:login){UpdateLogin $page;return}
  }elseif($script:login -and $page.Host -eq 'accounts.google.com'){
   $script:loginCheck=$null
   $script:msg=if($page.AbsolutePath -match '/error(?:/|$)'){'Google 返回登录错误；可点「手动登录」改用 CF 账号密码'}else{'请在右侧完成 Google 账号选择或验证'}
   return
  }
 }
 if($script:login -or $script:paused -or [datetime]::Now -lt $script:next){return}
 if(!$script:active){
  $target=Invoke-CfArchiveLocked {
   $waiting=foreach($meta in (Get-ChildItem submissions/*/metadata.json -File)){
    $dir=$meta.DirectoryName
    if((Test-Path "$dir/source.*") -and (!(Test-Path "$dir/source.cpp") -or (Test-Path "$dir/original.txt"))){continue}
    $m=Read-CfArchiveRecord $meta.FullName
    if($m.id -and $script:retry[[string]$m.id] -lt [datetime]::Now){[pscustomobject]@{Meta=$meta;Row=$m}}
   }
   $waiting | Sort-Object {[long]$_.Row.id} -Descending | Select-Object -First 1
  }
  if(!$target){$script:msg='等待新提交或重试';$script:next=[datetime]::Now.AddSeconds(4);return}
  $script:active=$target.Meta
  $row=$target.Row
  $script:sid=[long]$row.id
  $script:cid=[int]$row.contestId
  $script:ext=if($row.programmingLanguage -match 'C\+\+'){'cpp'}elseif($row.programmingLanguage -match 'Python|PyPy'){'py'}else{'txt'}
  $script:retry[[string]$sid]=[datetime]::Now.AddMinutes(15)
  $script:deadline=[datetime]::Now.AddSeconds(25)
  $script:msg="正在读取 $sid";Note "GET  $sid"
  if(!$script:alternate){$script:alternate=@{}}
  $url=if($script:alternate[$sid] -or (!$script:alternate.ContainsKey($sid) -and (Select-String -Path .git/source.log -Pattern "TIMEOUT  $sid " -Quiet))){$script:alternate[$sid]=$false;"https://codeforces.com/problemset/submission/$cid/$sid"}else{$script:alternate[$sid]=$true;"https://codeforces.com/contest/$cid/submission/$sid"}
  $web.Source=[uri]$url
  $script:next=[datetime]::Now.AddSeconds(2);return
 }
 if([datetime]::Now -gt $script:deadline){Note "TIMEOUT  $sid  $($web.CoreWebView2.DocumentTitle)";$script:active=$null;$script:job=$null;return}
 if(!$web.CoreWebView2){return}
 if(!$script:job){
  $script:job=$web.ExecuteScriptAsync("(()=>{if(location.origin!=='https://codeforces.com'||!['/contest/$cid/submission/$sid','/problemset/submission/$cid/$sid'].includes(location.pathname))return null;const pre=document.querySelector('pre#program-source-text');if(!pre)return null;const lines=[...pre.querySelectorAll('ol > li')];return lines.length?lines.map(n=>n.textContent.replace(/^\u00a0$/,'')).join('\n'):pre.innerText;})()")
  return
 }
 if(!$script:job.IsCompleted){return}
 $raw=$script:job.Result
 $script:job=$null
 $script:next=[datetime]::Now.AddSeconds(2)
 if(!$raw -or $raw -eq 'null'){return}
 $code=$raw|ConvertFrom-Json
 if([string]::IsNullOrWhiteSpace($code)){return}
 $formatted=$code
 if($ext -eq 'cpp'){
  if($code -notmatch "`n" -and $code -match '#include.*(#include|main\s*\()'){throw '无法识别源码换行，等待重试'}
  if(!$fmt){throw '未找到 clang-format'}
  $temp="$PSScriptRoot\.git\fmt-$sid.cpp"
  [IO.File]::WriteAllText($temp,$code,(New-Object Text.UTF8Encoding($false)))
  & $fmt -i "--style=file:$PSScriptRoot\.clang-format" $temp
  if($LASTEXITCODE){throw 'clang-format 失败'}
  $formatted=[Text.Encoding]::UTF8.GetString([IO.File]::ReadAllBytes($temp))
 }
 Invoke-CfArchiveLocked {
  $entry=Find-CfArchiveRecord $sid $script:active.FullName
  if(!$entry){throw "找不到提交 $sid 的归档"}
  $dir=Split-Path $entry.Path
  if($ext -eq 'cpp' -and !(Test-Path -LiteralPath "$dir/original.txt")){Write-CfArchiveText "$dir/original.txt" $code}
  Write-CfArchiveText "$dir/source.$ext" (Add-CfSourceHeader $formatted ".$ext" $entry.Row)
 }
 Note "SOURCE  $sid  $ext  $($code.Length) chars"
 $script:msg="已保存 $sid"
 $script:active=$null
 $script:next=[datetime]::Now.AddSeconds(3)
}
$scan.Add_Tick({
 $scan.Stop()
 try {ScanStep} catch {$script:msg=$_.Exception.Message; Note "ERROR  $sid  $script:msg";$script:job=$null;$script:active=$null;$script:next=[datetime]::Now.AddSeconds(4)}
 finally {if(!$form.IsDisposed){$scan.Start()}}
})
$form.Add_Shown({
 $desk.SplitterDistance=[math]::Min([int]($desk.Width*0.44),$desk.Width-$desk.Panel2MinSize-$desk.SplitterWidth)
 $split.SplitterDistance=[int]($split.Height*0.73)
 FitProfile;$profile.Source=[uri]$profileUrl
 StartLogin $true
 Note "FONT  $($console.Font.Name) $($console.Font.Size)"
 $timer.Start();$scan.Start();$form.Activate()
})
$form.Add_FormClosing({$scan.Stop();$timer.Stop()})
try {[Windows.Forms.Application]::Run($form)}finally{
 Set-Content .git/stop stop -Encoding ascii
 $timer.Dispose();$scan.Dispose();$form.Dispose();$lock.Dispose()
}






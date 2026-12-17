$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
[Environment]::CurrentDirectory=$PSScriptRoot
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
$form.Controls.Add($web)
$bar=New-Object Windows.Forms.FlowLayoutPanel
$bar.Dock='Top'
$bar.Height=100
$bar.Padding=6
$form.Controls.Add($bar)
$bar.BringToFront()
$form.StartPosition='CenterScreen'
$form.MinimumSize=New-Object Drawing.Size(920,540)
$form.Text='CF Data | harelrin775'
function Button($title,$action){
 $btn=New-Object Windows.Forms.Button
 $btn.Text=$title
 $btn.Size=New-Object Drawing.Size(116,34)
 $btn.Add_Click($action)
 $bar.Controls.Add($btn)
}
$script:paused=$false
$script:login=$false
$script:retry=@{}
Button '暂停采集' {
 $script:paused=!$script:paused
 if($script:paused){Set-Content .git/paused 1 -Encoding ascii; $this.Text='恢复采集'}else{if(Test-Path .git/paused){Move-Item .git/paused .git/resumed -Force};$this.Text='暂停采集'}
}
Button '立即推送' {Set-Content .git/push-now 1 -Encoding ascii; $script:msg='等待推送'}
Button '登录 CF' {$script:login=$true; $web.Source=[uri]'https://codeforces.com/enter'; $script:msg='登录后点击继续抓取'}
Button '继续抓取' {$script:login=$false;$script:retry=@{};$script:restart=$true;$script:msg='继续抓取'}
Button '用 Edge 查看' {if($web.Source -and $web.Source.Host -eq 'codeforces.com'){Start-Process msedge.exe -ArgumentList $web.Source.AbsoluteUri}}
Button '打开仓库' {Start-Process explorer.exe -ArgumentList ('"'+$PSScriptRoot+'"')}
$auto=New-Object Windows.Forms.CheckBox
$auto.Text='自动推送'
$auto.Height=34
$auto.Checked=Test-Path .git/enable-push
$auto.Add_CheckedChanged({if($auto.Checked){Set-Content .git/enable-push 1 -Encoding ascii}elseif(Test-Path .git/enable-push){Move-Item .git/enable-push .git/push-disabled -Force}})
$bar.Controls.Add($auto)
$bar.SetFlowBreak($auto,$true)
$status=New-Object Windows.Forms.Label
$status.Size=New-Object Drawing.Size(860,45)
$bar.Controls.Add($status)
$timer=New-Object Windows.Forms.Timer
$timer.Interval=1500
$timer.Add_Tick({
 $last=if(Test-Path .git/last-poll.txt){(Get-Item .git/last-poll.txt).LastWriteTime.ToString('MM-dd HH:mm:ss')}
 $n=@(Get-ChildItem submissions/*/source.*).Count
 $all=@(Get-ChildItem submissions/*/metadata.json).Count
 $sync=if(Test-Path .git/sync.txt){Get-Content .git/sync.txt -Encoding utf8 -First 1}else{'尚未推送'}
 $state=if($worker.HasExited){'采集进程已退出'}elseif($script:paused){'已暂停'}else{'每 10 秒轮询'}
 $status.Text="$state   最近成功：$last   源码：$n / $all   $script:msg`r`nGitHub：$sync"
})
if(Test-Path .git/paused){Move-Item .git/paused .git/resumed -Force}
$worker=Start-Process powershell.exe -ArgumentList '-NoProfile -ExecutionPolicy Bypass -File collect.ps1' -WindowStyle Hidden -WorkingDirectory $PSScriptRoot -PassThru -RedirectStandardError .git/worker-error.txt
$timer.Start()
$form.Show()
$form.TopMost=$true; $form.Activate(); $form.TopMost=$false
$web.Source=[uri]'https://codeforces.com/'
function WaitUI($ms){$until=[datetime]::Now.AddMilliseconds($ms); while($form.Visible -and [datetime]::Now -lt $until){[Windows.Forms.Application]::DoEvents(); Start-Sleep -Milliseconds 80}}
$retry=@{}
try {
while($form.Visible -and !(Test-Path .git/stop)){
 if($script:paused -or $script:login){WaitUI 500; continue}; $script:restart=$false; $file=Get-ChildItem submissions/*/metadata.json | Sort-Object FullName -Descending | Where-Object {!(Test-Path "$($_.DirectoryName)/source.*") -and $retry[$_.FullName] -lt [datetime]::Now} | Select-Object -First 1
 if(!$file){$script:msg="等待新提交或重试";WaitUI 2500; continue}
 $row=Get-Content $file.FullName -Raw -Encoding utf8|ConvertFrom-Json
 $id=[long]$row.id
 $cid=[int]$row.contestId
 $retry[$file.FullName]=[datetime]::Now.AddMinutes(15)
 $url="https://codeforces.com/contest/$cid/submission/$id"
 $script:msg="正在读取 $id，可在下方验证"
 $web.Source=[uri]$url
 $until=[datetime]::Now.AddSeconds(90)
 while($form.Visible -and [datetime]::Now -lt $until){
 WaitUI 1800
 if(!$form.Visible -or $script:paused -or $script:login -or $script:restart -or (Test-Path .git/stop)){break}
 if(!$web.CoreWebView2){continue}
 $task=$web.ExecuteScriptAsync("location.origin==='https://codeforces.com' && location.pathname==='/contest/$cid/submission/$id' ? document.querySelector('pre#program-source-text')?.textContent : null")
 while(!$task.IsCompleted -and $form.Visible){WaitUI 100}
 if(!$form.Visible -or $script:paused -or $script:login -or $script:restart -or (Test-Path .git/stop)){break}
 [IO.File]::WriteAllText('.git/view-status.txt',"$id $($web.CoreWebView2.DocumentTitle)")
 if(!$task.Result -or $task.Result -eq 'null'){continue}
 $code=$task.Result|ConvertFrom-Json
 if([string]::IsNullOrWhiteSpace($code)){continue}
 $ext=if($row.programmingLanguage -match 'C\+\+'){'cpp'}elseif($row.programmingLanguage -match 'Python|PyPy'){'py'}else{'txt'}
 $dst="$($file.DirectoryName)/source.$ext"
 [IO.File]::WriteAllText(".git/source-$id.tmp",$code,(New-Object Text.UTF8Encoding($false)))
 [IO.File]::Move("$PSScriptRoot\.git\source-$id.tmp",$dst)
 $script:msg="已保存 $id"
 break
 }
 WaitUI 3200
}
}finally{Set-Content .git/stop stop -Encoding ascii; $timer.Stop(); $form.Dispose();$lock.Dispose()}



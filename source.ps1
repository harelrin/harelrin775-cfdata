$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
[Environment]::CurrentDirectory=$PSScriptRoot
$lock=[IO.File]::Open('.git/view.lock','OpenOrCreate','ReadWrite','None')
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
$form.Show()
function WaitUI($ms){$until=[datetime]::Now.AddMilliseconds($ms); while($form.Visible -and [datetime]::Now -lt $until){[Windows.Forms.Application]::DoEvents(); Start-Sleep -Milliseconds 80}}
$retry=@{}
try {
while($form.Visible -and !(Test-Path .git/stop)){
 $file=Get-ChildItem submissions/*/metadata.json | Sort-Object FullName -Descending | Where-Object {!(Test-Path "$($_.DirectoryName)/source.*") -and $retry[$_.FullName] -lt [datetime]::Now} | Select-Object -First 1
 if(!$file){WaitUI 4000; continue}
 $row=Get-Content $file.FullName -Raw -Encoding utf8|ConvertFrom-Json
 $id=[long]$row.id
 $cid=[int]$row.contestId
 $retry[$file.FullName]=[datetime]::Now.AddMinutes(15)
 $url="https://codeforces.com/contest/$cid/submission/$id"
 $form.Text="CF source $id - complete verification if requested"
 $web.Source=[uri]$url
 $until=[datetime]::Now.AddSeconds(90)
 while($form.Visible -and [datetime]::Now -lt $until){
 WaitUI 1800
 if(!$form.Visible){break}
 if(!$web.CoreWebView2){continue}
 $task=$web.ExecuteScriptAsync("location.origin==='https://codeforces.com' && location.pathname==='/contest/$cid/submission/$id' ? document.querySelector('pre#program-source-text')?.textContent : null")
 while(!$task.IsCompleted -and $form.Visible){WaitUI 100}
 if(!$form.Visible){break}
 [IO.File]::WriteAllText('.git/view-status.txt',"$id $($web.CoreWebView2.DocumentTitle)")
 if(!$task.Result -or $task.Result -eq 'null'){continue}
 $code=$task.Result|ConvertFrom-Json
 if([string]::IsNullOrWhiteSpace($code)){continue}
 $ext=if($row.programmingLanguage -match 'C\+\+'){'cpp'}elseif($row.programmingLanguage -match 'Python|PyPy'){'py'}else{'txt'}
 $dst="$($file.DirectoryName)/source.$ext"
 [IO.File]::WriteAllText(".git/source-$id.tmp",$code,(New-Object Text.UTF8Encoding($false)))
 [IO.File]::Move("$PSScriptRoot\.git\source-$id.tmp",$dst)
 $form.Text="CF saved $id"
 break
 }
 WaitUI 3200
}
}finally{$form.Dispose();$lock.Dispose()}

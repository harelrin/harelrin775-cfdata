function OpenArchive {
 if($script:library -and !$script:library.IsDisposed){$script:library.Activate();return}
 $script:library=New-Object Windows.Forms.Form
 $library.Text='本地提交  /  harelrin775'
 $library.Size=New-Object Drawing.Size(1160,800)
 $library.StartPosition='CenterParent'
 $library.Font=$form.Font
 $pane=New-Object Windows.Forms.SplitContainer
 $pane.Dock='Fill';$pane.Orientation='Horizontal';$pane.Height=740;$pane.SplitterDistance=300
 $library.Controls.Add($pane)
 $script:table=New-Object Windows.Forms.ListView
 $table.View='Details';$table.Dock='Fill';$table.FullRowSelect=$true;$table.HideSelection=$false;$table.MultiSelect=$false
 $table.Font=New-Object Drawing.Font('Segoe UI',10)
 $pane.Panel1.Controls.Add($table)
 foreach($col in @(@('#',105),@('When',155),@('Who',110),@('Problem',255),@('Lang',105),@('Verdict',182),@('Time',75),@('Memory',90))){[void]$table.Columns.Add($col[0],$col[1])}
 $script:viewer=New-Object Windows.Forms.RichTextBox
 $viewer.ReadOnly=$true;$viewer.WordWrap=$false;$viewer.Dock='Fill';$viewer.Font=$console.Font;$viewer.BackColor=$console.BackColor;$viewer.ForeColor=$console.ForeColor
 $pane.Panel2.Controls.Add($viewer)
 $toolbar=New-Object Windows.Forms.FlowLayoutPanel
 $toolbar.Dock='Top';$toolbar.Height=38;$pane.Panel2.Controls.Add($toolbar)
 $script:original=New-Object Windows.Forms.CheckBox
 $original.Text='查看原始源码';$original.AutoSize=$true
 $toolbar.Controls.Add($original)
 $refresh=New-Object Windows.Forms.Button;$refresh.Text='刷新';$refresh.AutoSize=$true;$toolbar.Controls.Add($refresh)
 $refresh.Add_Click({FillArchive})
 $original.Add_CheckedChanged({ReadSelection})
 $table.Add_SelectedIndexChanged({ReadSelection})
 FillArchive
 $library.Show($form)
}
function ReadSelection {
 if(!$table.SelectedItems.Count){return}
 $selected=$table.SelectedItems[0]
 $viewer.Text=Invoke-CfArchiveLocked {
  $entry=Find-CfArchiveRecord ([long]$selected.Text) (Join-Path (Split-Path $selected.Tag) 'metadata.json')
  if(!$entry){return '归档已移除，请刷新列表。'}
  $dir=Split-Path $entry.Path
  $path=Join-Path $dir (Split-Path $selected.Tag -Leaf)
  $raw=Join-Path $dir 'original.txt'
  if($original.Checked -and (Test-Path -LiteralPath $raw)){$path=$raw}
  [IO.File]::ReadAllText($path,[Text.Encoding]::UTF8)
 }
}
function FillArchive {
 $table.BeginUpdate();$table.Items.Clear();$viewer.Clear()
 try{
 $records=Invoke-CfArchiveLocked {
  foreach($src in (Get-ChildItem submissions/*/source.* -File)){
   if($src.Name -notmatch '^source\.\w+$'){continue}
   $m=Read-CfArchiveRecord "$($src.DirectoryName)/metadata.json"
   if($m.id){[pscustomobject]@{Source=$src.FullName;Row=$m}}
  }
 }
 foreach($entry in ($records | Sort-Object {[long]$_.Row.id} -Descending)){
 $m=$entry.Row
 $v=if($m.verdict -eq 'OK'){'Accepted'}else{"$($m.verdict -replace '_',' ')  $($m.passedTestCount+1)"}
 $when=[DateTimeOffset]::FromUnixTimeSeconds($m.creationTimeSeconds).LocalDateTime.ToString('yyyy-MM-dd HH:mm')
 $item=New-Object Windows.Forms.ListViewItem([string]$m.id)
 $item.UseItemStyleForSubItems=$false;$item.ForeColor=[Drawing.Color]::RoyalBlue;$item.Tag=$entry.Source
 $item.SubItems.AddRange([string[]]@($when,'harelrin775',"$($m.contestId)$($m.problem.index) - $($m.problem.name)",($m.programmingLanguage -split ' \(')[0],$v,"$($m.timeConsumedMillis) ms","$([int]($m.memoryConsumedBytes/1024)) KB"))
 $item.SubItems[5].ForeColor=if($m.verdict -eq 'OK'){[Drawing.Color]::Green}else{[Drawing.Color]::Firebrick}
 [void]$table.Items.Add($item)
 }}finally{$table.EndUpdate()}
 $library.Text="本地提交  /  harelrin775  ·  $($table.Items.Count) 份源码"
 if($table.Items.Count){$table.Items[0].Selected=$true;ReadSelection}
}

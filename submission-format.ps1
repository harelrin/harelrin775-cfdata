function Get-CfProblemId($row){
 if(!$row.problem.index){return '?'}
 if($row.problem.contestId){return "$($row.problem.contestId)$($row.problem.index)"}
 if($row.problem.problemsetName){return "$($row.problem.problemsetName)/$($row.problem.index)"}
 if($row.contestId){return "$($row.contestId)$($row.problem.index)"}
 return '?'
}

function Get-CfArchiveName($row){
 $when=[DateTimeOffset]::FromUnixTimeSeconds($row.creationTimeSeconds).ToOffset([TimeSpan]::FromHours(8)).ToString('yyMMddHHmm',[Globalization.CultureInfo]::InvariantCulture)
 $verdict=switch($row.verdict){
  'OK'{'AC'} 'WRONG_ANSWER'{'WA'} 'TIME_LIMIT_EXCEEDED'{'TLE'} 'MEMORY_LIMIT_EXCEEDED'{'MLE'}
  'RUNTIME_ERROR'{'RE'} 'COMPILATION_ERROR'{'CE'} 'PRESENTATION_ERROR'{'PE'} 'OUTPUT_LIMIT_EXCEEDED'{'OLE'}
  'IDLENESS_LIMIT_EXCEEDED'{'ILE'} 'TESTING'{'PD'} 'QUEUED'{'PD'} ''{'PD'}
  'CHALLENGED'{'HCK'} 'SKIPPED'{'SK'} 'REJECTED'{'RJ'} 'FAILED'{'FL'} 'CRASHED'{'CR'}
  'INPUT_PREPARATION_CRASHED'{'IPC'} 'SECURITY_VIOLATED'{'SV'} 'PARTIAL'{'PT'}
  default{if($null -eq $row.verdict){'PD'}else{'UNK'}}
 }
 $problem=(Get-CfProblemId $row) -replace '[^A-Za-z0-9_-]','_'
 if($problem -eq '_'){$problem='UNKNOWN'}
 return "$when-$verdict-$problem"
}

function Invoke-CfArchiveLocked([scriptblock]$action){
 # The collector can rename folders while the UI is fetching or reading source.
 $deadline=[datetime]::UtcNow.AddSeconds(3)
 while($true){
  try{$guard=[IO.File]::Open("$PSScriptRoot/.git/archive.lock",'OpenOrCreate','ReadWrite','None');break}
  catch [IO.IOException]{if([datetime]::UtcNow -ge $deadline){throw};Start-Sleep -Milliseconds 30}
 }
 try{& $action}finally{$guard.Dispose()}
}

function Read-CfArchiveRecord($path){
 if([IO.File]::Exists($path)){Get-Content -LiteralPath $path -Raw -Encoding utf8|ConvertFrom-Json}
}

function Find-CfArchiveRecord([long]$id,[string]$preferred){
 $row=Read-CfArchiveRecord $preferred
 if($row.id -eq $id){return @{Path=$preferred;Row=$row}}
 foreach($meta in (Get-ChildItem submissions/*/metadata.json -File)){
  $row=Read-CfArchiveRecord $meta.FullName
  if($row.id -eq $id){return @{Path=$meta.FullName;Row=$row}}
 }
}

function Add-CfSourceHeader([string]$body,[string]$ext,$row){
 $problem=Get-CfProblemId $row
 $when=if($null -eq $row.creationTimeSeconds){'?'}else{[DateTimeOffset]::FromUnixTimeSeconds($row.creationTimeSeconds).UtcDateTime.ToString("yyyy-MM-dd'T'HH:mm:ss'Z'",[Globalization.CultureInfo]::InvariantCulture)}
 $verdict=if($row.verdict){$row.verdict}else{'?'}
 $time=if($null -eq $row.timeConsumedMillis){'?'}else{"$($row.timeConsumedMillis)ms"}
 $memory=if($null -eq $row.memoryConsumedBytes){'?'}elseif($row.memoryConsumedBytes % 1024 -eq 0){"$($row.memoryConsumedBytes / 1024)KiB"}else{"$($row.memoryConsumedBytes)B"}
 $prefix=switch($ext){'.cpp'{'// '};'.py'{'# '};default{''}}
 $header="${prefix}CF: $problem $when $verdict $time $memory"
 $nl=if($body -match '^[^\r\n]*\r\n'){"`r`n"}else{"`n"}
 $offset=if($body.Length -and $body[0] -eq [char]0xFEFF){1}else{0}
 if($ext -eq '.py'){
  # Keep a shebang and any Python encoding declaration in their original positions.
  $coding='[ \t\f]*#[^\r\n]*?coding[:=][ \t]*[-\w.]+[^\r\n]*(?:\r?\n|\z)'
  $preamble=[regex]::Match($body.Substring($offset),"\A(?:$coding|[ \t\f]*(?:#[^\r\n]*)?\r?\n$coding|#![^\r\n]*(?:\r?\n|\z))")
  $offset+=$preamble.Length
 }
 $rest=$body.Substring($offset)
 $old=[regex]::Match($rest,'\A'+[regex]::Escape($prefix)+'CF: \S+ (?:\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z|\?) \S+ (?:\d+ms|\?) (?:\d+(?:KiB|B)|\?)(?:\r?\n|\z)')
 $sep=if($rest.Length -eq 0 -and $offset -gt 0 -and $body[$offset-1] -notin "`n",[char]0xFEFF){$nl}else{''}
 return $body.Substring(0,$offset)+$sep+$header+$nl+$rest.Substring($old.Length)
}

function Write-CfArchiveText($path,[string]$text){
 # Publish the entire file at once so readers never see a partially written header or body.
 $tmp=Join-Path "$PSScriptRoot/.git" ([guid]::NewGuid().ToString('N')+'.tmp')
 $dest=[IO.Path]::GetFullPath($path)
 try{
  [IO.File]::WriteAllText($tmp,$text,(New-Object Text.UTF8Encoding($false)))
  if([IO.File]::Exists($dest)){[IO.File]::Replace($tmp,$dest,[NullString]::Value)}else{[IO.File]::Move($tmp,$dest)}
 }finally{[IO.File]::Delete($tmp)}
}

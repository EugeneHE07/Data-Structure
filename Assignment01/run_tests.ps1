$root=$PSScriptRoot; $pass=0;$fail=0
foreach($d in @(Get-ChildItem "$root\输入案例" -Directory)+@(Get-ChildItem "$root\tests" -Directory)){ Push-Location $d.FullName
 $o=((& "$root\ticket.exe") -join "`n").Replace("`r","").Trim(); $e=([IO.File]::ReadAllText("$($d.FullName)\expected.txt")).Replace("`r","").Trim()
 if($o -eq $e){$pass++;"PASS $($d.Name)"}else{$fail++;"FAIL $($d.Name)`n--got--`n$o`n--exp--`n$e"}
 Pop-Location }
"passed=$pass failed=$fail"
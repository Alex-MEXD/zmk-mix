# Parser test only. Does not open a USB port.
. "$PSScriptRoot/Read-MixBattery.ps1"
$t = '98765432'
foreach ($p in 0..100) {
    $rows = @(ConvertFrom-MixBattery "MIXBAT1 $t R,55,3860 L,$p,-1" $t)
    $expect = if ($p -le 10) {'快闪约3秒'} elseif ($p -le 20) {'1次'} elseif ($p -le 40) {'2次'} elseif ($p -le 60) {'3次'} elseif ($p -le 80) {'4次'} else {'5次'}
    if ($rows.Count -ne 2 -or $rows[0].Percent -ne $p -or $rows[0].ExpectedLED -ne $expect -or
        $null -ne $rows[0].Millivolts -or $rows[1].Millivolts -ne 3860) { throw "level $p" }
}
if ((ConvertFrom-MixBattery "MIXBAT1 $t" $t)[1].Status -ne '未连接') { throw 'offline' }
$r = ConvertFrom-MixBattery "MIXBAT1 $t L,-1,-1" $t
if ($null -ne $r[0].Percent -or $r[0].Status -eq $r[1].Status) { throw 'no sample' }
foreach ($bad in '12345678 L,50,3900', "$t L,101,-1", "$t L,30,-1 L,50,-1", "$t ?,0,-1", "$t L,-1,3700") {
    try { ConvertFrom-MixBattery "MIXBAT1 $bad" $t | Out-Null } catch { continue }
    throw "accepted invalid input $bad"
}
'PASS: 101 levels, reversed order, missing voltage, offline, pending, invalid or stale frames'

# MIX battery reader, Windows PowerShell 5.1+. No driver packages required.
[CmdletBinding()]
param([switch]$Json)

$ErrorActionPreference = 'Stop'

function ConvertFrom-MixBattery {
    param([string]$Line, [string]$Token)
    if ($Token -notmatch '^[0-9]{8}$' -or
        $Line -cnotmatch "^MIXBAT1 $Token( [LR?],(-1|[0-9]{1,3}),(-1|[0-9]{1,5})){0,2}$") {
        throw '无效或过期的电量响应'
    }
    $rows = @{}
    foreach ($item in ($Line.Split(' ') | Select-Object -Skip 2)) {
        $side, $p, $v = $item.Split(',')
        if ($side -eq '?' -or $rows.ContainsKey($side)) {
            throw '无法可靠区分左右手，请唤醒两边后重试。旧版请确认右手触控板可用。'
        }
        $p = [int]$p
        $v = [int]$v
        if ($p -gt 100 -or ($v -ne -1 -and ($v -le 0 -or $v -gt 65535 -or $p -lt 0))) {
            throw '无效的电池数据'
        }
        $rows[$side] = @($p, $v)
    }
    foreach ($side in 'L','R') {
        $state = '未连接'
        $percent = $mv = $blink = $null
        if ($rows.ContainsKey($side)) {
            $p, $v = $rows[$side]
            $state = '已连接，等待采样'
            if ($p -ge 0) {
                $percent = $p
                $state = '已连接，仅百分比'
                if ($v -gt 0) {
                    $mv = $v
                    $state = '已连接'
                }
                $blink = if ($p -le 10) { '快闪约3秒' } else { "$([math]::Ceiling($p / 20.0))次" }
            }
        }
        [pscustomobject]@{
            Side = $side
            Status = $state
            Percent = $percent
            Millivolts = $mv
            ExpectedLED = $blink
        }
    }
}

function Read-MixPort {
    param([string]$Name)
    $serial = New-Object System.IO.Ports.SerialPort($Name, 115200)
    $serial.DtrEnable = $true
    $serial.ReadTimeout = 300
    $serial.WriteTimeout = 1000
    try {
        $serial.Open()
        $serial.DiscardInBuffer()
        $watch = [Diagnostics.Stopwatch]::StartNew()
        $token = ''
        $limit = 2100
        while ($watch.ElapsedMilliseconds -lt $limit) {
            try { $line = $serial.ReadLine().Trim() } catch [TimeoutException] { continue }
            if (!$token -and $line -ceq 'MIXBAT1 READY') {
                # Never send requests to a Studio RPC port.
                $token = [string](Get-Random -Minimum 10000000 -Maximum 100000000)
                $serial.WriteLine($token)
                $limit = $watch.ElapsedMilliseconds + 10000
            } elseif ($token -and ($line.Split(' ')[1] -ceq $token)) {
                return ConvertFrom-MixBattery $line $token
            }
        }
        if ($token) { throw '接收器读取超时，请唤醒键盘并重试。' }
    } finally {
        $serial.Dispose()
    }
}

function Get-MixBattery {
    $ports = @(Get-PnpDevice -PresentOnly -Class Ports | Where-Object {
        $_.InstanceId -like 'USB\VID_1D50&PID_615E&MI_*' -and $_.FriendlyName -match 'COM[0-9]+'
    } | Sort-Object InstanceId -Descending)
    $devices = @{}
    foreach ($port in $ports) {
        $parent = (Get-PnpDeviceProperty -InstanceId $port.InstanceId -KeyName DEVPKEY_Device_Parent).Data
        if ((Get-PnpDeviceProperty -InstanceId $parent -KeyName DEVPKEY_Device_BusReportedDeviceDesc).Data -ne 'mix') { continue }
        $devices[$parent] += @([regex]::Match($port.FriendlyName, 'COM[0-9]+').Value)
    }
    if (!$devices.Count) { throw '没有找到 MIX USB 接收器。' }
    if ($devices.Count -gt 1) { throw '请只保留要查询的一个 MIX 接收器。' }
    $names = @($devices.Values | ForEach-Object { $_ })
    if ($names.Count -lt 2) { throw '只发现一个 MIX 串口。请确认已刷入电量回传版接收器固件并重新插拔。' }
    foreach ($name in $names) {
        try { $rows = @(Read-MixPort $name) } catch [UnauthorizedAccessException] { continue }
        if ($rows.Count -eq 2) {
            if (!$Json) { Write-Host "MIX 电量串口 $name，ZMK Studio 请使用另一个串口。" }
            return $rows
        }
    }
    throw '未收到电量端口标识。请检查串口占用，必要时断开 Studio 后重试。'
}

if ($MyInvocation.InvocationName -ne '.') {
    try { $result = Get-MixBattery } catch { Write-Host $_.Exception.Message -ForegroundColor Yellow; exit 1 }
    if ($Json) { $result | ConvertTo-Json } else {
        $result | Format-Table @{n='键盘';e={if ($_.Side -eq 'L') {'左手'} else {'右手'}}},
            @{n='状态';e={$_.Status}}, @{n='电量';e={if ($null -ne $_.Percent) {"$($_.Percent)%"}}},
            @{n='电压';e={if ($_.Millivolts) {'{0:F3} V' -f ($_.Millivolts / 1000)}}},
            @{n='预计闪灯';e={$_.ExpectedLED}} -AutoSize
    }
}

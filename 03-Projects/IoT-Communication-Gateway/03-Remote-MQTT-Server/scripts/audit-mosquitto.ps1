# READ-ONLY, PRIVACY-AWARE MOSQUITTO AUDIT
# No passwords, paths to password files, hashes, or full config printed.
# Does not start/stop services, open a tunnel, or write files.

$mosqDir = Join-Path $env:ProgramFiles 'Mosquitto'
$exe = Join-Path $mosqDir 'mosquitto.exe'
$conf = Join-Path $mosqDir 'mosquitto.conf'

Write-Host '=== MOSQUITTO SAFE LOCAL INSPECTION ==='
$svc = Get-Service -Name mosquitto -ErrorAction SilentlyContinue
if ($null -ne $svc) {
    Write-Host ('Service status: ' + $svc.Status)
    Write-Host ('Startup type: ' + $svc.StartType)
} else { Write-Host 'Service: not found' }

if (Test-Path -LiteralPath $exe -PathType Leaf) {
    Write-Host 'Mosquitto executable: found'
    # The -h flag displays help/version and does not start a broker instance.
    $helpText = & $exe -h 2>&1
    $versionLine = @($helpText | Where-Object { $_ -match '(?i)mosquitto version' } | Select-Object -First 1)
    if ($versionLine.Count -gt 0) { Write-Host ('Version: ' + $versionLine[0]) }
    else { Write-Host 'Version: unable to parse' }
} else { Write-Host 'Mosquitto executable: not found' }

if (Test-Path -LiteralPath $conf -PathType Leaf) {
    Write-Host 'Default configuration file: found'
    $text = (Get-Content -LiteralPath $conf | Where-Object { $_ -notmatch '^\s*(#|$)' }) -join "`n"
    # Only presence flags; no values or source lines printed.
    $features = [ordered]@{
        'listener 1883 directive' = '(?m)^\s*listener\s+1883(?:\s|$)'
        'listener 1884 directive' = '(?m)^\s*listener\s+1884(?:\s|$)'
        'password_file directive (legacy)' = '(?m)^\s*password_file\s+'
        'acl_file directive (legacy)' = '(?m)^\s*acl_file\s+'
        'per_listener_settings directive (legacy)' = '(?m)^\s*per_listener_settings\s+'
        'listener_allow_anonymous directive' = '(?m)^\s*listener_allow_anonymous\s+'
        'allow_anonymous directive (legacy/global)' = '(?m)^\s*allow_anonymous\s+'
        'plugin_load directive (2.1+)' = '(?m)^\s*plugin_load\s+'
        'plugin_use directive (2.1+)' = '(?m)^\s*plugin_use\s+'
        'plugin or global_plugin directive' = '(?m)^\s*(?:plugin|global_plugin)\s+'
        'plugin_opt directive' = '(?m)^\s*plugin_opt_\w+\s+'
        'include_dir directive' = '(?m)^\s*include_dir\s+'
        'persistence directive' = '(?m)^\s*persistence\s+'
    }
    foreach ($entry in $features.GetEnumerator()) {
        Write-Host (('{0}: {1}' -f $entry.Key, [bool]($text -match $entry.Value)))
    }
} else { Write-Host 'Default configuration file: not found' }

# Do not print network interface addresses. Summary only.
try {
    $conns = @(Get-NetTCPConnection -State Listen -LocalPort 1883,1884 -ErrorAction Stop)
    foreach ($port in @(1883,1884)) {
        $forPort = @($conns | Where-Object { $_.LocalPort -eq $port })
        if ($forPort.Count -eq 0) { Write-Host "Port $port : no TCP listener detected"; continue }
        $allLoopback = @($forPort | Where-Object { $_.LocalAddress -notin @('127.0.0.1','::1') }).Count -eq 0
        if ($allLoopback) { Write-Host "Port $port : listening on loopback only" }
        else { Write-Host "Port $port : WARNING - listening on at least one non-loopback interface" }
    }
} catch {
    Write-Host 'TCP listener binding check: not available in this session'
}
Write-Host 'Note: directive presence does not prove effective authentication or ACL policy.'
Write-Host 'No configuration file was modified.'

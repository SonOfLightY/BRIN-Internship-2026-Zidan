param([Parameter(Mandatory=$true)][string]$Sender,[Parameter(Mandatory=$true)][string]$Receiver)
$ErrorActionPreference='Stop'
function Convert-Mac([string]$Mac) {
    if ($Mac -notmatch '^([0-9A-Fa-f]{2}:){5}[0-9A-Fa-f]{2}$' -or $Mac -eq '00:00:00:00:00:00') { throw 'Invalid MAC' }
    $first=[Convert]::ToInt32($Mac.Substring(0,2),16)
    if ($first -band 1) { throw 'Expected unicast MAC' }
    return (($Mac.Split(':') | ForEach-Object { '0x'+$_.ToUpperInvariant() }) -join ', ')
}
if ($Sender -eq $Receiver) { throw 'MACs must differ' }
$s=Convert-Mac $Sender
$r=Convert-Mac $Receiver
@"
#pragma once
#include <stdint.h>
static const uint8_t SENDER_MAC[6] = {$s};
static const uint8_t RECEIVER_MAC[6] = {$r};
"@ | Set-Content -LiteralPath (Join-Path $PSScriptRoot 'src\peer_config.h') -Encoding ASCII
Write-Host '[PASS] Local peer configuration created.'

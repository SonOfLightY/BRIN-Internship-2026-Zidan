param([Parameter(Mandatory=$true)][string]$Receiver)
$ErrorActionPreference='Stop'
if ($Receiver -notmatch '^([0-9A-Fa-f]{2}:){5}[0-9A-Fa-f]{2}$' -or $Receiver -eq '00:00:00:00:00:00' -or ([Convert]::ToInt32($Receiver.Substring(0,2),16) -band 1)) {throw 'Invalid unicast MAC'}
$bytes=($Receiver.Split(':') | ForEach-Object {'0x'+$_.ToUpperInvariant()}) -join ', '
@"
#pragma once
#include <stdint.h>
static const uint8_t RECEIVER_MAC[6] = {$bytes};
"@ | Set-Content -LiteralPath (Join-Path $PSScriptRoot 'src\peer_mac.h') -Encoding ASCII
Write-Host '[PASS] Local peer configuration created.'

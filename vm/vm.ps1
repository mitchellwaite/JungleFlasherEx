<#
.SYNOPSIS
  Runs a command in the Windows XP VM (VS .NET 2003 environment) and prints its output.

.DESCRIPTION
  Writes a job file into vm\jobs\, which vm\runner.cmd (running in the guest, over a VMware shared
  folder) picks up, then waits for vm\results\<job>.exit and prints vm\results\<job>.log. The command
  runs in cmd.exe on XP with the workbench root (%WB%) as the current directory, so use paths
  relative to it. No credentials are involved: the runner runs as whoever started it in the guest.

.EXAMPLE
  .\vm\vm.ps1 'cl'
  .\vm\vm.ps1 'cl /nologo /clr /Od /c tools\pilot\f1.cpp /Fowork\pilot\f1.obj'
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory, Position = 0)][string]$Command,
    [string]$Name,
    [int]$TimeoutSec = 900
)

$vm = $PSScriptRoot
$jobs = Join-Path $vm 'jobs'
$results = Join-Path $vm 'results'
New-Item -ItemType Directory -Force $jobs, $results | Out-Null
if (-not $Name) { $Name = 'job-' + (Get-Date -Format 'yyyyMMdd-HHmmss-fff') }

$body = "@echo off`r`ncd /d `"%WB%`"`r`n$Command`r`nexit /b %errorlevel%`r`n"
$tmp = Join-Path $jobs "$Name.tmp"
[IO.File]::WriteAllText($tmp, $body, [Text.Encoding]::ASCII)
Move-Item -LiteralPath $tmp -Destination (Join-Path $jobs "$Name.cmd") -Force   # appears complete to the runner

$exitFile = Join-Path $results "$Name.exit"
$deadline = (Get-Date).AddSeconds($TimeoutSec)
while (-not (Test-Path -LiteralPath $exitFile)) {
    if ((Get-Date) -gt $deadline) {
        if (Test-Path -LiteralPath (Join-Path $jobs "$Name.cmd")) {
            throw "job $Name was not picked up within $TimeoutSec s: is vm\runner.cmd running in the VM?"
        }
        throw "job $Name started but did not finish within $TimeoutSec s"
    }
    Start-Sleep -Milliseconds 300
}
Start-Sleep -Milliseconds 200
Get-Content -LiteralPath (Join-Path $results "$Name.log")
$code = [int]((Get-Content -LiteralPath $exitFile -Raw).Trim())
if ($code -ne 0) { Write-Warning "exit code $code" }
exit $code

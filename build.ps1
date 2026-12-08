<#
.SYNOPSIS
  Makes the reference (the released JungleFlasher 0.1.96 with only its obfuscation undone) and
  rebuilds it IL-identically: release -> tools\jfref -> ildasm -> replace the native CRT layer ->
  ilasm -> verify.

.DESCRIPTION
  1. Copies the released JungleFlasher.exe and the de4dot build into work\input and checks their SHA-1s.
  2. Checks the de4dot build against the release (tools\verify_reference.py, reports\verify_reference.txt)
     and keeps the pairing it finds (work\ref\pairs.json).
  3. Builds tools\jfref against a patched copy of dnlib (work\dnlib\src: <DnlibDir>\src plus
     tools\jfref-dnlib.patch, which makes dnlib write method headers and exception sections as the
     compiler did) and writes the reference, work\ref\JungleFlasher.exe: the release with the strings
     decrypted, the proxies and resource names put back and the obfuscator's types removed. Names come
     from the de4dot build through the pairing; code never does (reports\jfref.txt).
  4. Checks the reference against the release (reports\verify_jfref.txt). Fails unless all 870 IL
     bodies have the release's IL, byte for byte apart from token numbers, with nothing unexplained.
  5. Disassembles the reference with ildasm (work\il\jf.il plus its resources), rewrites the 141 native
     methods and the native pointers into ilasm-compatible IL (tools\rewrite_il.py,
     reports\rewrite_report.txt) and assembles work\rebuilt\JungleFlasher.exe with ilasm (CLR 2 by
     default, like the original on Windows 10).
  6. Disassembles the rebuild and compares every method with the reference (tools\il_compare.py,
     reports\il_compare.txt): all 870 managed methods identical, 136 natives now P/Invoke, and only the 5
     deliberate replacements different. Then compares what ildasm doesn't show, the method headers and
     exception sections (tools\header_compare.py, reports\header_compare.txt), allowing only the three
     things ilasm can't reproduce and that don't change behaviour.

  -Source de4dot runs steps 5 and 6 on the de4dot build instead (the earlier pipeline: 872 identical, its
  870 bodies plus the two methods de4dot added). Its bodies are de4dot's control-flow rewrite, not the
  compiled IL (docs\ANALYSIS.md section 5).

  It never runs JungleFlasher: its Form1_Load extracts and installs a kernel driver (portio32/64.sys).

.EXAMPLE
  .\build.ps1
  .\build.ps1 -Clr 4
  .\build.ps1 -Source de4dot
#>
[CmdletBinding()]
param(
    [ValidateSet('release', 'de4dot')][string]$Source = 'release',
    [string]$OriginalExe = 'Y:\Xbox 360\_Utilities\X360ISO v6 No0b3rT\Jungle Flasher V0.1.96\JungleFlasher.exe',
    [Alias('InputExe')][string]$De4dotExe = 'Y:\Xbox 360\_Utilities\X360ISO v6 No0b3rT\jfdeobfuscated\JungleFlasher.exe',
    [string]$DnlibDir = 'D:\Documents\GitHub\dnlib',
    [string]$Work = (Join-Path $PSScriptRoot 'work'),
    [ValidateSet('2', '4')][string]$Clr = '2',
    [switch]$Force
)

$ExpectedSha1 = 'CF6811B4B54121E470D9EC91DB7559D121DB0097'   # de4dot output of JungleFlasher 0.1.96
$OriginalSha1 = '88947F3968349F0049D4894859E918F9966D4053'   # JungleFlasher 0.1.96 as released (obfuscated)
$DnlibCommit = 'f618525d3f9e4733585610e1321f17b9fcb29307'    # dnlib 4.4.0, what tools\jfref-dnlib.patch is made against
$RefSha1 = '19A04A6078AA13BFCE23165B61E03709E6B6079B'        # work\ref\JungleFlasher.exe as jfref writes it (deterministic)
$Ildasm = "${env:ProgramFiles(x86)}\Microsoft SDKs\Windows\v10.0A\bin\NETFX 4.8 Tools\ildasm.exe"
$Ilasm = if ($Clr -eq '2') { "$env:WINDIR\Microsoft.NET\Framework\v2.0.50727\ilasm.exe" } else { "$env:WINDIR\Microsoft.NET\Framework\v4.0.30319\ilasm.exe" }
$Tools = Join-Path $PSScriptRoot 'tools'
$Reports = Join-Path $PSScriptRoot 'reports'
$ExpectedDifferent = @('_WinMainCRTStartup', 'std._Lockit.__ctor', 'std._Lockit.__dtor', 'std._String_base._Xlen', 'std._String_base._Xran')

function Invoke-Tool {
    param([string]$Exe, [string[]]$Arguments, [string]$Step)
    & $Exe @Arguments
    if ($LASTEXITCODE -ne 0) { throw "$Step failed (exit $LASTEXITCODE)" }
}

function Write-Report {
    param([string]$Name, [object[]]$Lines)
    [IO.File]::WriteAllLines((Join-Path $Reports $Name), [string[]]$Lines)
}

function Copy-Input {
    param([string]$From, [string]$To, [string]$Sha1, [string]$What)
    New-Item -ItemType Directory -Force (Split-Path $To) | Out-Null
    Copy-Item -LiteralPath $From -Destination $To -Force
    $sha = (Get-FileHash -Algorithm SHA1 -LiteralPath $To).Hash
    Write-Host "  $What  $From  SHA-1 $sha"
    if ($sha -ne $Sha1) {
        if (-not $Force) { throw "unexpected SHA-1 for the $What (want $Sha1); rerun with -Force to continue anyway" }
        Write-Warning "the $What differs from the analysed file; the later steps may not match"
    }
}

foreach ($t in @($Ildasm, $Ilasm)) { if (-not (Test-Path $t)) { throw "missing tool: $t" } }
New-Item -ItemType Directory -Force $Work, $Reports | Out-Null

# Python venv with pefile/dnfile (kept under work\, which is git-ignored)
$Venv = Join-Path $Work 'venv'
$Py = Join-Path $Venv 'Scripts\python.exe'
if (-not (Test-Path $Py)) {
    Write-Host '== creating Python venv'
    Invoke-Tool 'py' @('-3', '-m', 'venv', $Venv) 'venv'
    Invoke-Tool $Py @('-m', 'pip', 'install', '-q', '--disable-pip-version-check', '-r', (Join-Path $Tools 'requirements.txt')) 'pip install'
}

Write-Host '== input'
$InDir = Join-Path $Work 'input'
$De4 = Join-Path $InDir 'JungleFlasher.exe'
$Rel = Join-Path $InDir 'release\JungleFlasher.exe'
Copy-Input $De4dotExe $De4 $ExpectedSha1 'de4dot build'
$HaveRelease = Test-Path -LiteralPath $OriginalExe
if ($HaveRelease) {
    Copy-Input $OriginalExe $Rel $OriginalSha1 'release'
} elseif ($Source -eq 'release') {
    throw "released exe not found ($OriginalExe): it is the source of the reference (use -Source de4dot to rebuild the de4dot build instead)"
} else {
    Write-Warning "released exe not found ($OriginalExe): the de4dot build is not checked against it"
}

$RefDir = Join-Path $Work 'ref'
New-Item -ItemType Directory -Force $RefDir | Out-Null
$Pairs = Join-Path $RefDir 'pairs.json'
if ($HaveRelease) {
    $oinspect = & $Py -I (Join-Path $Tools 'inspect_pe.py') $Rel
    if ($LASTEXITCODE -ne 0) { throw 'inspect_pe failed' }
    Write-Report 'inspect_original.txt' (@("SHA-1 $((Get-FileHash -Algorithm SHA1 $Rel).Hash) (expected for the 0.1.96 release: $OriginalSha1)") + $oinspect)
    Write-Host '== check the de4dot build against the release'
    $vr = & $Py -I (Join-Path $Tools 'verify_reference.py') $Rel $De4 (Join-Path $Reports 'verify_reference.txt') --pairs $Pairs
    $vrExit = $LASTEXITCODE
    $vr | Where-Object { $_ -like 'Summary:*' } | ForEach-Object { Write-Host "  $_" }
    if ($vrExit -ne 0) { throw 'verify_reference found unexplained differences (see reports\verify_reference.txt)' }
}

if ($Source -eq 'release') {
    Write-Host '== dnlib (patched copy)'
    $DnlibSrc = Join-Path $Work 'dnlib\src'
    $Patch = Join-Path $Tools 'jfref-dnlib.patch'
    $Stamp = Join-Path $Work 'dnlib\patch.sha1'
    $patchSha = (Get-FileHash -Algorithm SHA1 $Patch).Hash
    if (-not (Test-Path $DnlibSrc) -or -not (Test-Path $Stamp) -or (Get-Content $Stamp) -ne $patchSha) {
        if (-not (Test-Path (Join-Path $DnlibDir 'src\dnlib.csproj'))) { throw "dnlib source not found in $DnlibDir (pass -DnlibDir)" }
        $commit = (& git -C $DnlibDir rev-parse HEAD 2>$null)
        if ($commit -ne $DnlibCommit) { Write-Warning "dnlib in $DnlibDir is at $commit, the patch was made against $DnlibCommit" }
        if (Test-Path $DnlibSrc) { Remove-Item -Recurse -Force $DnlibSrc }
        Copy-Item -Recurse (Join-Path $DnlibDir 'src') $DnlibSrc
        foreach ($d in 'bin', 'obj') { $p = Join-Path $DnlibSrc $d; if (Test-Path $p) { Remove-Item -Recurse -Force $p } }
        Push-Location $DnlibSrc
        try { Invoke-Tool 'git' @('apply', '--ignore-whitespace', '-p1', $Patch) 'applying tools\jfref-dnlib.patch' } finally { Pop-Location }
        Set-Content -Path $Stamp -Value $patchSha
        Write-Host "  $DnlibDir\src ($commit) + jfref-dnlib.patch -> $DnlibSrc"
    } else {
        Write-Host "  up to date: $DnlibSrc"
    }

    Write-Host '== build jfref'
    $JfrefOut = Join-Path $Work 'tools\jfref'
    & dotnet build (Join-Path $Tools 'jfref\jfref.csproj') -c Release -nologo -v q -o $JfrefOut "/p:DnlibSrc=$DnlibSrc"
    if ($LASTEXITCODE -ne 0) { throw 'jfref build failed' }

    Write-Host '== reference: the release minus its obfuscation'
    $Ref = Join-Path $RefDir 'JungleFlasher.exe'
    $jr = & dotnet (Join-Path $JfrefOut 'jfref.dll') $Rel $De4 $Pairs $Ref 2>&1
    $jrExit = $LASTEXITCODE
    Write-Report 'jfref.txt' ($jr | ForEach-Object { "$_" })
    $jr | Select-Object -Last 1 | ForEach-Object { Write-Host "  $_" }
    if ($jrExit -ne 0) { throw 'jfref failed (see reports\jfref.txt)' }
    $refSha = (Get-FileHash -Algorithm SHA1 $Ref).Hash
    Write-Host "  SHA-1 $refSha$(if ($refSha -eq $RefSha1) { ' (as recorded)' })"
    if ($refSha -ne $RefSha1) { Write-Warning "the reference changed (recorded SHA-1 $RefSha1): if jfref or the patch changed on purpose, update `$RefSha1 in build.ps1" }

    Write-Host '== check the reference against the release'
    $vr = & $Py -I (Join-Path $Tools 'verify_reference.py') $Rel $Ref (Join-Path $Reports 'verify_jfref.txt')
    $vrExit = $LASTEXITCODE
    $summary = $vr | Where-Object { $_ -like 'Summary:*' }
    $summary | ForEach-Object { Write-Host "  $_" }
    if ($vrExit -ne 0) { throw 'the reference differs from the release (see reports\verify_jfref.txt)' }
    if ($summary -notmatch '870 have the same IL as the release \(once the obfuscation is undone; 870 of them byte for byte' -or
        $summary -notmatch ' 0 have the same instructions under a different method header, and 0 were rewritten') {
        throw 'the reference is not the release''s compiled IL in every body (see reports\verify_jfref.txt)'
    }
    $In, $InspectReport, $WantIdentical = $Ref, 'inspect_reference.txt', 870
} else {
    $In, $InspectReport, $WantIdentical = $De4, 'inspect_deobfuscated.txt', 872
}

Write-Host '== inspect'
$inspect = & $Py -I (Join-Path $Tools 'inspect_pe.py') $In
if ($LASTEXITCODE -ne 0) { throw 'inspect_pe failed' }
Write-Report $InspectReport $inspect

Write-Host '== ildasm'
$IlDir = Join-Path $Work 'il'
if (Test-Path $IlDir) { Remove-Item -Recurse -Force $IlDir }
New-Item -ItemType Directory -Force $IlDir | Out-Null
Push-Location $IlDir
try {
    Invoke-Tool $Ildasm @('/nobar', '/utf8', "/out=$IlDir\jf.il", $In) 'ildasm'
} finally { Pop-Location }

Write-Host '== rewrite native layer'
$rw = & $Py -I (Join-Path $Tools 'rewrite_il.py') $In "$IlDir\jf.il" "$IlDir\jf_rebuild.il" (Join-Path $Reports 'rewrite_report.txt')
$rwExit = $LASTEXITCODE
$rw | ForEach-Object { Write-Host "  $_" }
if ($rwExit -ne 0) { throw 'rewrite_il reported problems (see reports\rewrite_report.txt)' }

Write-Host "== ilasm (CLR $Clr)"
$OutDir = Join-Path $Work 'rebuilt'
New-Item -ItemType Directory -Force $OutDir | Out-Null
$Out = Join-Path $OutDir 'JungleFlasher.exe'
Push-Location $IlDir
try {
    Invoke-Tool $Ilasm @('/nologo', '/quiet', '/exe', '/resource=jf.res', "/output=$Out", 'jf_rebuild.il') 'ilasm'
} finally { Pop-Location }
# Same runtime choice the original makes on Windows 10 (v1.1 metadata rolls forward to CLR 2), with CLR 4 as fallback.
[IO.File]::WriteAllText("$Out.config", @"
<?xml version="1.0"?>
<configuration>
  <startup useLegacyV2RuntimeActivationPolicy="true">
    <supportedRuntime version="v2.0.50727"/>
    <supportedRuntime version="v4.0"/>
  </startup>
</configuration>
"@)
foreach ($dir in @((Split-Path -LiteralPath $OriginalExe), (Split-Path -LiteralPath $De4dotExe))) {
    $libusb = Join-Path $dir 'libusb0.dll'
    if (Test-Path -LiteralPath $libusb) { Copy-Item -LiteralPath $libusb -Destination $OutDir -Force; break }
}
Write-Host "  $Out  $((Get-Item $Out).Length) bytes  SHA-1 $((Get-FileHash -Algorithm SHA1 $Out).Hash)"

Write-Host '== verify'
$VerDir = Join-Path $Work 'rebuilt_il'
if (Test-Path $VerDir) { Remove-Item -Recurse -Force $VerDir }
New-Item -ItemType Directory -Force $VerDir | Out-Null
Push-Location $VerDir
try {
    Invoke-Tool $Ildasm @('/nobar', '/utf8', "/out=$VerDir\rebuilt.il", $Out) 'ildasm (rebuilt)'
} finally { Pop-Location }
$cmp = & $Py -I (Join-Path $Tools 'il_compare.py') "$IlDir\jf.il" "$VerDir\rebuilt.il"
Write-Report 'il_compare.txt' $cmp
$cmp | Select-Object -First 3 | ForEach-Object { Write-Host "  $_" }
$text = $cmp -join "`n"
$m = [regex]::Match($text, 'identical: (\d+)  different: (\d+)  native->pinvoke: (\d+)  only in A: (\d+)  only in B: (\d+)')
if (-not $m.Success) { throw 'il_compare output not understood' }
$identical, $pinvoke, $onlyA, $onlyB = [int]$m.Groups[1].Value, [int]$m.Groups[3].Value, [int]$m.Groups[4].Value, [int]$m.Groups[5].Value
$different = ([regex]::Match($text, '(?m)^different: (.*)$').Groups[1].Value -split ', ') | Where-Object { $_ }
$unexpected = $different | Where-Object { $ExpectedDifferent -notcontains $_ }
if ($identical -ne $WantIdentical -or $pinvoke -ne 136 -or $onlyA -or $onlyB -or $unexpected) {
    throw "IL verification failed: $identical identical (want $WantIdentical), $pinvoke native->pinvoke (want 136), $onlyA/$onlyB unmatched, unexpected differences: $($unexpected -join ', ')"
}
$hc = & $Py -I (Join-Path $Tools 'header_compare.py') $In $Out (Join-Path $Reports 'header_compare.txt')
$hcExit = $LASTEXITCODE
$hc | Where-Object { $_ -match '^\s+\d+  |^Problems' } | ForEach-Object { Write-Host "  $_" }
if ($hcExit -ne 0) { throw 'method headers differ beyond what ilasm can''t reproduce (see reports\header_compare.txt)' }
Write-Host "OK: $identical managed methods IL-identical, $pinvoke native stubs now P/Invoke, $($different.Count) deliberate replacements."
Write-Host "Rebuilt: $Out  (not run: it installs a kernel driver at startup; test it in a VM or on a spare PC)"

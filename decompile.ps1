<#
.SYNOPSIS
  Decompile the reference (work\ref\JungleFlasher.exe from build.ps1: the release with only its
  obfuscation undone) to a C# project with ILSpy, and optionally measure how far that project is from
  compiling. -Source de4dot decompiles the de4dot build instead (its bodies went through de4dot's
  control-flow cleanup, so its C# reads more cleanly but isn't the compiled code).

.DESCRIPTION
  Writes work\cs (ILSpy whole-project output, untouched) and reports\csharp_decompile_stats.txt.
  With -CompileProbe it copies work\cs to work\cs_probe, applies only the mechanical fixes listed
  below, builds it with MSBuild for .NET Framework 4.8 x86, and writes the error tally to
  reports\csharp_compile_probe.txt. A clean compile would still not mean a working program:
  see docs\FEASIBILITY.md ("Why the ILSpy project doesn't just work").

  Mechanical fixes in the probe:
    - target net48 instead of net10; reference the extracted SHDocVw interop DLLs
    - drop AssemblyKeyFile/KeyName/DelaySign (the author's jf.snk isn't available)
    - unmanaged[Stdcall, Stdcall] -> unmanaged[Stdcall] (duplicated calling convention)
    - drop a nested interface ILSpy put inside a native struct (the obfuscator's decoy; only the
      de4dot build still has it)
    - make <Module> globals internal instead of private
    - add System.Runtime.CompilerServices.Unsafe and System.Memory (ILSpy uses Unsafe.* and Span)

.EXAMPLE
  .\decompile.ps1
  .\decompile.ps1 -CompileProbe
  .\decompile.ps1 -Source de4dot
#>
[CmdletBinding()]
param(
    [ValidateSet('release', 'de4dot')][string]$Source = 'release',
    [string]$InputExe = (Join-Path $PSScriptRoot $(if ($Source -eq 'de4dot') { 'work\input\JungleFlasher.exe' } else { 'work\ref\JungleFlasher.exe' })),
    [string]$Work = (Join-Path $PSScriptRoot 'work'),
    [string]$MSBuild = "$env:ProgramFiles\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe",
    [switch]$CompileProbe
)

$Reports = Join-Path $PSScriptRoot 'reports'
if (-not (Test-Path -LiteralPath $InputExe)) { throw "no input at ${InputExe}: run build.ps1 first, or pass -InputExe" }
New-Item -ItemType Directory -Force $Reports | Out-Null

Write-Host '== build jfdecomp (ILSpy front end)'
$ToolOut = Join-Path $Work 'tools\jfdecomp'
& dotnet build (Join-Path $PSScriptRoot 'tools\jfdecomp\jfdecomp.csproj') -c Release -nologo -v q -o $ToolOut
if ($LASTEXITCODE -ne 0) { throw 'jfdecomp build failed' }

Write-Host '== decompile'
$Cs = Join-Path $Work 'cs'
if (Test-Path $Cs) { Remove-Item -Recurse -Force $Cs }
& dotnet (Join-Path $ToolOut 'jfdecomp.dll') $InputExe $Cs
if ($LASTEXITCODE -ne 0) { throw 'decompile failed' }

$files = Get-ChildItem -Recurse -Filter *.cs $Cs
$all = $files | ForEach-Object { [IO.File]::ReadAllText($_.FullName) }
$joined = $all -join "`n"
$stats = @(
    "ILSpy whole-project decompile of $InputExe",
    "C# files: $($files.Count)   lines: $(($all | ForEach-Object { ($_ -split "`n").Count } | Measure-Object -Sum).Sum)",
    'largest files (lines):'
)
$stats += $files | Sort-Object { ([IO.File]::ReadAllLines($_.FullName)).Count } -Descending | Select-Object -First 8 |
    ForEach-Object { '  {0,7}  {1}' -f ([IO.File]::ReadAllLines($_.FullName)).Count, $_.FullName.Substring($Cs.Length + 1) }
$stats += 'constructs C# cannot express (counted in the generated source):'
$stats += '  globals with lost initial data ("Not supported: data")  {0}' -f ([regex]::Matches($joined, 'Not supported: data')).Count
$stats += '  extern methods without DllImport (MethodCodeType.Native) {0}' -f ([regex]::Matches($joined, 'MethodCodeType = MethodCodeType.Native')).Count
$stats += '  Unsafe.AsPointer (address of a native global)            {0}' -f ([regex]::Matches($joined, 'Unsafe\.AsPointer')).Count
$stats += '  Unsafe.As/AddByteOffset (byte-level struct writes)       {0}' -f ([regex]::Matches($joined, 'Unsafe\.As<')).Count
$stats += '  __arglist (C varargs calls)                              {0}' -f ([regex]::Matches($joined, '__arglist')).Count
$stats += '  __CxxCallUnwindDtor (C++ destructor-on-unwind)           {0}' -f ([regex]::Matches($joined, '__CxxCallUnwindDtor\(')).Count
[IO.File]::WriteAllLines((Join-Path $Reports 'csharp_decompile_stats.txt'), [string[]]$stats)
$stats | ForEach-Object { Write-Host "  $_" }

if (-not $CompileProbe) { return }

Write-Host '== compile probe'
if (-not (Test-Path $MSBuild)) { throw "MSBuild not found at $MSBuild (pass -MSBuild)" }
$P = Join-Path $Work 'cs_probe'
if (Test-Path $P) { Remove-Item -Recurse -Force $P }
Copy-Item -Recurse $Cs $P
$proj = Join-Path $P 'JungleFlasher.csproj'
$t = [IO.File]::ReadAllText($proj)
$t = $t.Replace('<Project Sdk="Microsoft.NET.Sdk.WindowsDesktop">', '<Project Sdk="Microsoft.NET.Sdk">')
$t = [regex]::Replace($t, '<TargetFramework>[^<]*</TargetFramework>', '<TargetFramework>net48</TargetFramework>')
$t = [regex]::Replace($t, '<Reference Include="System.Data">\s*<HintPath>[^<]*</HintPath>\s*</Reference>', '<Reference Include="System.Data" />')
$t = $t.Replace('<Reference Include="AxInterop.SHDocVw" />',
    '<Reference Include="AxInterop.SHDocVw"><HintPath>AxInterop.SHDocVw.dll</HintPath></Reference>' +
    '<Reference Include="Interop.SHDocVw"><HintPath>Interop.SHDocVw.dll</HintPath></Reference>' +
    '<Reference Include="System.Windows.Forms" /><Reference Include="System.Drawing" />' +
    '<PackageReference Include="System.Runtime.CompilerServices.Unsafe" Version="6.1.2" />' +
    '<PackageReference Include="System.Memory" Version="4.6.3" />')
[IO.File]::WriteAllText($proj, $t)
$ai = Join-Path $P 'Properties\AssemblyInfo.cs'
[IO.File]::WriteAllLines($ai, [string[]]([IO.File]::ReadAllLines($ai) | Where-Object { $_ -notmatch 'AssemblyKeyFile|AssemblyKeyName|AssemblyDelaySign' }))
foreach ($f in Get-ChildItem -Recurse -Filter *.cs $P) {
    $s = [IO.File]::ReadAllText($f.FullName)
    $n = [regex]::Replace($s, 'unmanaged\[(\w+), \1\]', 'unmanaged[$1]')
    $n = [regex]::Replace($n, '\{\s*internal interface Interface0\s*\{\s*private static string string_0;\s*\}\s*\}', '{ }')
    if ($f.Name -eq '-Module-.cs') { $n = [regex]::Replace($n, '(?m)^\tprivate (unsafe )?static', "`tinternal `$1static") }
    if ($n -ne $s) { [IO.File]::WriteAllText($f.FullName, $n) }
}
$log = Join-Path $Work 'cs_probe.log'
& $MSBuild $proj /restore /nologo /v:q /clp:NoSummary /p:Configuration=Debug > $log
$errs = Get-Content $log | Where-Object { $_ -match ' error ' } | Sort-Object -Unique
$groups = $errs | ForEach-Object { if ($_ -match 'error (\w+): (.*?) \[') { $Matches[1] + ': ' + ($Matches[2] -replace "'[^']*'", "'X'") } } |
    Group-Object | Sort-Object Count -Descending
$probe = @("compile probe (net48, x86, VS 2022 MSBuild) after the mechanical fixes: $($errs.Count) errors") +
    ($groups | ForEach-Object { '  {0,7}  {1}' -f $_.Count, $_.Name })
[IO.File]::WriteAllLines((Join-Path $Reports 'csharp_compile_probe.txt'), [string[]]$probe)
$probe | ForEach-Object { Write-Host "  $_" }

# The probe is expected to fail; the result is the report, not the exit code.
exit 0

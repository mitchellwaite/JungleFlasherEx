@echo off
rem Writes each form's .resx next to its header (src\JungleFlasher\<form>.resx) from the release's compiled resources
rem (work\res\JungleFlasher.<form>.resources, from tools\gen_resources.py), with .NET 1.1's resgen. Runs in the
rem XP VM from the workbench root:
rem   .\vm\vm.ps1 'tools\gen_resx.cmd'
rem JungleFlasher.vcproj compiles them (the designer reads and writes them). They are in the repository, as
rem this script wrote them, so it's needed only to write one again: an existing .resx is kept (the designer
rem may have changed it); delete it to write it again, or restore it with git.
rem tools\resx_language.py then writes each form's $this.Language as the release's serialized bytes, which
rem resgen writes by its display name (that compiles to a CultureInfo 1071 bytes shorter than the release's). Python is
rem the VM's 3.4 (-S: without its site-packages).
setlocal
for %%f in (Common_Barcode DataBaseView Donate DumpFile FixSerial Form1 FreeKey Job_history KeyCR ProjectName Welcome WorkingFolder) do (
  if not exist work\res\JungleFlasher.%%f.resources (
    echo work\res\JungleFlasher.%%f.resources is missing: generate it on the host ^(docs\WORKBENCH.md, "The XP VM"^).
    exit /b 1
  )
  if exist src\JungleFlasher\%%f.resx (
    echo kept src\JungleFlasher\%%f.resx
  ) else (
    resgen work\res\JungleFlasher.%%f.resources src\JungleFlasher\%%f.resx >nul
    if errorlevel 1 exit /b 1
    python -S tools\resx_language.py work\res\JungleFlasher.%%f.resources src\JungleFlasher\%%f.resx
    if errorlevel 1 exit /b 1
    echo wrote src\JungleFlasher\%%f.resx
  )
)
exit /b 0

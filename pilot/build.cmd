@echo off
rem Builds the VS .NET 2003 pilot. Runs in the XP VM from the workbench root, e.g. from the host:
rem   .\vm\vm.ps1 'pilot\build.cmd'
rem Output: work\pilot\pilot.exe (+ .obj, .pdb, .map). The flags are the ones recovered from the release
rem (docs/PLAN.md phase 3): /clr (old syntax), /Od, static multithreaded debug CRT (/MTd), /Zi, /EHsc.
rem FreeKey.h and Form1.h include files generated from the reference on the host first (README, "The XP
rem VM"): work\pilot\freekey_arrays.inc, form1_members.h and form1_ic.inc. /AI work\il finds the
rem SHDocVw interop assemblies that build.ps1 extracts there.
setlocal
set OUT=work\pilot
if not exist work mkdir work
if not exist %OUT% mkdir %OUT%
for %%f in (freekey_arrays.inc form1_members.h form1_ic.inc) do (
  if not exist %OUT%\%%f (
    echo %OUT%\%%f is missing: generate it on the host ^(README, "The XP VM"^).
    exit /b 1
  )
)
rem The import library for libusb0.dll, which JungleFlasher links (pilot\usbdev.cpp).
lib /nologo /def:pilot\libusb0.def /machine:x86 /out:%OUT%\libusb0.lib
if errorlevel 1 exit /b 1
set SRC=pilot\pilot.cpp pilot\md5.cpp pilot\md5wrapper.cpp pilot\freekey.cpp pilot\fixserial.cpp pilot\cbtproc.cpp pilot\usbdev.cpp pilot\devinst.cpp pilot\form1.cpp
cl /nologo /c /clr /AI work\il /Od /MTd /Zi /EHsc /W3 /D WIN32 /D _DEBUG /D _WINDOWS /D _MBCS /Fd%OUT%\pilot_cl.pdb /Fo%OUT%\ %SRC%
if errorlevel 1 exit /b 1
rem /FIXED:NO: JungleFlasher keeps its base relocations (file characteristics 0x10E, a .reloc section).
link /nologo /DEBUG /ASSEMBLYDEBUG /SUBSYSTEM:WINDOWS /FIXED:NO /MAP:%OUT%\pilot.map /PDB:%OUT%\pilot.pdb /LIBPATH:%OUT% /OUT:%OUT%\pilot.exe %OUT%\pilot.obj %OUT%\md5.obj %OUT%\md5wrapper.obj %OUT%\freekey.obj %OUT%\fixserial.obj %OUT%\cbtproc.obj %OUT%\usbdev.obj %OUT%\devinst.obj %OUT%\form1.obj
if errorlevel 1 exit /b 1
echo built %OUT%\pilot.exe

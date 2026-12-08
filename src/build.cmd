@echo off
rem Builds JungleFlasher from src\ with VS .NET 2003. Runs in the XP VM from the workbench root, e.g. from
rem the host:
rem   .\vm\vm.ps1 'src\build.cmd' -TimeoutSec 900
rem Output: work\src\jf.exe (+ .obj, .pdb, .map). The flags are the ones recovered from the release
rem (docs/PLAN.md phase 3): /clr (old syntax), /Od, static multithreaded debug CRT (/MTd), /Zi, /EHsc.
rem Generated from the reference on the host first (README, "The XP VM"), as they are JungleFlasher's data:
rem work\src_gen\freekey_arrays.inc, setupdi_arrays.inc and form1_data.inc. /AI work\il finds the SHDocVw interop
rem assemblies that build.ps1 extracts there.
rem   build.cmd <unit>   compiles only src\<unit>.cpp and links it with the other units' .obj from the last
rem                      full build (a quick rebuild after changing one unit; not after changing a header).
setlocal
set OUT=work\src
if not exist work mkdir work
if not exist %OUT% mkdir %OUT%
for %%f in (freekey_arrays.inc setupdi_arrays.inc form1_data.inc) do (
  if not exist work\src_gen\%%f (
    echo work\src_gen\%%f is missing: generate it on the host ^(README, "The XP VM"^).
    exit /b 1
  )
)
set CL_FLAGS=/nologo /c /clr /AI work\il /Od /MTd /Zi /EHsc /W3 /D WIN32 /D _DEBUG /D _WINDOWS /D _MBCS /Fd%OUT%\jf_cl.pdb /Fo%OUT%\
rem The include path as the VS .NET 2003 IDE has it ($(VCInstallDir)include and so on, with VCInstallDir
rem ...\Vc7\), not as vsvars32.bat spells it (...\VC7\INCLUDE): the debug STL's __FILE__ string for xdebug, a
rem native global, carries it.
set VC7=%VCINSTALLDIR%\Vc7
set INCLUDE=%VC7%\include;%VC7%\atlmfc\include;%VC7%\PlatformSDK\include\prerelease;%VC7%\PlatformSDK\include;%VCINSTALLDIR%\SDK\v1.1\include
rem The import library for libusb0.dll, which JungleFlasher links (src\usbdev.cpp).
lib /nologo /def:src\libusb0.def /machine:x86 /out:%OUT%\libusb0.lib
if errorlevel 1 exit /b 1
rem The translation units, in the order of their functions in the reference (phase C confirms the order). The
rem forms are in alphabetical order, as a VS .NET 2003 project lists its files: a form's methods are compiled in
rem its own unit and in Form1's (Form1.h includes the headers), the linker keeps the first unit's copy, and the
rem reference's __unep pointer globals show that Common_Barcode, DumpFile and FixSerial kept their own while
rem FreeKey and KeyCR use Form1's.
set UNITS=ata usbdev hooks setupdi main md5 md5wrapper devinst usbhub portio crypto Common_Barcode DataBaseView Donate DumpFile FixSerial Form1 FreeKey Job_history KeyCR ProjectName Welcome WorkingFolder
set SRC=
set OBJ=
for %%u in (%UNITS%) do call :add %%u
if not "%1"=="" set SRC=src\%1.cpp
cl %CL_FLAGS% %SRC%
if errorlevel 1 exit /b 1
rem /FIXED:NO: JungleFlasher keeps its base relocations (file characteristics 0x10E, a .reloc section).
link /nologo /DEBUG /ASSEMBLYDEBUG /SUBSYSTEM:WINDOWS /FIXED:NO /MAP:%OUT%\jf.map /PDB:%OUT%\jf.pdb /LIBPATH:%OUT% /OUT:%OUT%\jf.exe %OBJ%
if errorlevel 1 exit /b 1
echo built %OUT%\jf.exe
exit /b 0

:add
set SRC=%SRC% src\%1.cpp
set OBJ=%OBJ% %OUT%\%1.obj
exit /b 0

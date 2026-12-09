@echo off
rem Builds JungleFlasher from src\ with VS .NET 2003. Runs in the XP VM from the workbench root, e.g. from
rem the host:
rem   .\vm\vm.ps1 'src\build.cmd' -TimeoutSec 900
rem Output: work\src\JungleFlasher.exe (+ .obj, .pdb, .map). The flags are the ones recovered from the release
rem (docs/PLAN.md phase 3): /clr (old syntax), /Od, static multithreaded debug CRT (/MTd), /Zi, /EHsc.
rem src\JungleFlasher.sln (phase E) builds the same program in the IDE: this is its command-line equivalent.
rem Generated from the reference on the host first (README, "The XP VM"), as they are JungleFlasher's data:
rem work\src_gen\freekey_arrays.inc, setupdi_arrays.inc and form1_data.inc. /AI work\il finds the SHDocVw interop
rem assemblies that build.ps1 extracts there.
rem   build.cmd <unit>   compiles only src\<unit>.cpp and links it with the other units' .obj from the last
rem                      full build (a quick rebuild after changing one unit; not after changing a header).
setlocal
set OUT=work\src
if not exist work mkdir work
if not exist %OUT% mkdir %OUT%
for %%f in (src_gen\freekey_arrays.inc src_gen\setupdi_arrays.inc src_gen\form1_data.inc jf.snk res\resources.txt res\JungleFlasher.res) do (
  if not exist work\%%f (
    echo work\%%f is missing: generate it on the host ^(README, "The XP VM"^).
    exit /b 1
  )
)
rem cl runs in src\ (see below), so its paths are relative to it.
set CL_FLAGS=/nologo /c /clr /AI ..\work\il /Od /MTd /Zi /EHsc /W3 /D WIN32 /D _DEBUG /D _WINDOWS /D _MBCS /Fd..\%OUT%\jf_cl.pdb /Fo..\%OUT%\
rem The solution's References, which the IDE passes to cl as forced #usings (/FU), in their order. The designer
rem needs them, and VS .NET 2003 can't keep a reference out of the build. In a unit without #using of its own
rem (md5wrapper.cpp) they add a TypeRef to System.Object (docs/DECOMPILATION.md, phase E).
set FW=%FrameworkDir%\%FrameworkVersion%
set CL_FLAGS=%CL_FLAGS% /FU "%FW%\mscorlib.dll" /FU "%FW%\System.dll" /FU "%FW%\System.Data.dll" /FU "%FW%\System.Drawing.dll" /FU "%FW%\System.Windows.Forms.dll" /FU "%FW%\System.XML.dll" /FU ..\work\il\Interop.SHDocVw.dll /FU ..\work\il\AxInterop.SHDocVw.dll
rem The include path as the VS .NET 2003 IDE has it ($(VCInstallDir)include and so on, with VCInstallDir
rem ...\Vc7\), not as vsvars32.bat spells it (...\VC7\INCLUDE): the debug STL's __FILE__ string for xdebug, a
rem native global, carries it.
set VC7=%VCINSTALLDIR%\Vc7
set INCLUDE=%VC7%\include;%VC7%\atlmfc\include;%VC7%\PlatformSDK\include\prerelease;%VC7%\PlatformSDK\include;%VCINSTALLDIR%\SDK\v1.1\include
rem The import library for libusb0.dll, which JungleFlasher links (src\ata.cpp).
lib /nologo /def:src\libusb0.def /machine:x86 /out:%OUT%\libusb0.lib
if errorlevel 1 exit /b 1
rem The translation units in the release's link order, which gives the order of its types, methods and data
rem (docs/DECOMPILATION.md, phase C). A form's methods are compiled in its own unit and in Form1's (Form1.h
rem includes the headers), and the linker keeps the first unit's copy: Form1's for FreeKey, KeyCR, ProjectName,
rem Welcome and WorkingFolder.
set UNITS=AssemblyInfo ata hook_main hook_dvdkey hook_serial hook_spoof hook_rgh Common_Barcode DataBaseView Donate DumpFile setupdi FixSerial Form1 FreeKey Job_history KeyCR md5 md5wrapper ProjectName devinst crypto portio Welcome WorkingFolder
rem The units are compiled as the IDE compiles them: in src\, each named .\<unit>.cpp. How the source's path is
rem spelled on cl's command line changes the layout of the unit's .bss (Form1's: from src\ as .\Form1.cpp it is
rem 0x14 bytes larger than from the root as src\Form1.cpp; docs/DECOMPILATION.md, phase E). The IDE also passes
rem /FD and /TP and compiles the units in reverse order, none of which changes the output.
set SRC=
set OBJ=
for %%u in (%UNITS%) do call :add %%u
if not "%1"=="" set SRC=.\%1.cpp
pushd src
cl %CL_FLAGS% %SRC%
set RC=%errorlevel%
popd
if not "%RC%"=="0" exit /b %RC%
rem /FIXED:NO: JungleFlasher keeps its base relocations (file characteristics 0x10E, a .reloc section).
rem The link runs in work\src: AssemblyKeyFile("..\\jf.snk") is relative to the linker's directory. The managed
rem resources (work\res\resources.txt lists them in the release's order) and the Win32 resources (the icon, version
rem information and manifest) are the release's, extracted by tools\gen_resources.py (README, "The XP VM").
rem The libraries are on the command line, in the order a VS .NET 2003 project gives them: its Additional
rem Dependencies (winmm, setupapi, advapi32, libusb0), then the default libraries the IDE adds. The release has
rem their import thunks in that order, all before the CRT's functions, which a library named in the source
rem (#pragma comment(lib), searched after the CRT) doesn't give. (The IDE puts the .res before the objects and
rem passes /INCREMENTAL, which /DEBUG implies here; neither changes the output.)
set LIBS=winmm.lib setupapi.lib advapi32.lib libusb0.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib
pushd %OUT%
link /nologo /DEBUG /ASSEMBLYDEBUG /SUBSYSTEM:WINDOWS /FIXED:NO /MAP:JungleFlasher.map /PDB:JungleFlasher.pdb /OUT:JungleFlasher.exe @..\res\resources.txt %LIBS% %OBJ% ..\res\JungleFlasher.res
set RC=%errorlevel%
popd
if not "%RC%"=="0" exit /b %RC%
echo built %OUT%\JungleFlasher.exe
exit /b 0

:add
set SRC=%SRC% .\%1.cpp
set OBJ=%OBJ% %1.obj
exit /b 0

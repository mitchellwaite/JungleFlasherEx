@echo off
rem Job runner for the Windows XP VM (VS .NET 2003). Runs inside the guest.
rem
rem The workbench folder is shared into the VM (VMware Shared Folders). The host drops job files into
rem vm\jobs\ (vm\vm.ps1 does this); this window runs each one with the VS .NET 2003 environment and
rem writes vm\results\<job>.log and vm\results\<job>.exit. Start it once (double-click) and leave it open.
rem It only runs .cmd files that appear in vm\jobs\, and nothing else.

setlocal enableextensions
rem cmd can't use a UNC path as the current directory; pushd maps a drive letter for it.
pushd "%~dp0.."
set WB=%CD%
cd vm
if not exist jobs mkdir jobs
if not exist jobs\done mkdir jobs\done
if not exist results mkdir results

set VSVARS=%VS71COMNTOOLS%vsvars32.bat
if not exist "%VSVARS%" set VSVARS=C:\Program Files\Microsoft Visual Studio .NET 2003\Common7\Tools\vsvars32.bat
if not exist "%VSVARS%" (
  echo vsvars32.bat not found. Set VS71COMNTOOLS or edit VSVARS in this file.
  pause
  exit /b 1
)
call "%VSVARS%" >nul
echo Workbench: %WB%
echo Compiler:
cl 2>&1 | find "Version"
echo Watching %WB%\vm\jobs for *.cmd  (close this window to stop)

:loop
for %%J in (jobs\*.cmd) do call :run "%%~nJ"
rem XP has no timeout.exe; ping waits about a second.
ping -n 2 127.0.0.1 >nul
goto loop

:run
set JOB=%~1
move /y "jobs\%JOB%.cmd" "jobs\done\%JOB%.cmd" >nul
if errorlevel 1 goto :eof
echo [%date% %time%] %JOB%
cmd /c call "jobs\done\%JOB%.cmd" > "results\%JOB%.log" 2>&1
> "results\%JOB%.exit" echo %errorlevel%
goto :eof

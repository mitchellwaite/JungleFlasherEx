// Translation unit for FixSerial.h. Its click handlers (laserExamplePictureBox_Click, pcbExamplePictureBox_Click) pass &CBTProc
// (hook_serial.cpp) to SetWindowsHookExA, which compiles to a load of this translation unit's __unep pointer global
// (the thunk native code calls). As in the release, they install the hook into a different HHOOK from the one
// CBTProc unhooks.

#include <string>              // unused: the release's unit has the STL's globals and methods
#include <windows.h>
#include <stdio.h>
#include <string.h>
#undef GetObject
#undef MessageBox

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using <System.Xml.dll>

#include "FixSerial.h"

// Translation unit for FixSerial.h. Its click handlers (pictureBox1_Click, pictureBox2_Click) pass &CBTProc
// (hooks.cpp) to SetWindowsHookExA, which compiles to a load of this translation unit's __unep pointer global
// (the thunk native code calls). As in the release, they install the hook into a different HHOOK from the one
// CBTProc unhooks.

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

#pragma comment(lib, "user32.lib")

LRESULT CALLBACK CBTProc(int nCode, WPARAM wParam, LPARAM lParam);   // hooks.cpp

HHOOK hMsgHook;                                                 // pGstruct14_7

#include "FixSerial.h"

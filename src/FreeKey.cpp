// Translation unit for FreeKey.h. FreeKey_Load and comboBox1_SelectedIndexChanged initialize the same 132 local
// arrays (42,201 single-byte stores each), generated from the reference by tools/gen_arrays.py into
// work/src_gen/freekey_arrays.inc (JungleFlasher's data, git-ignored).

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#undef GetObject
#undef MessageBox

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using <System.Xml.dll>

#pragma comment(lib, "user32.lib")

LRESULT CALLBACK CBTProcSpoof(int nCode, WPARAM wParam, LPARAM lParam);   // hooks.cpp: the "Manual Spoof" window's CBT hook

HHOOK hFreeKeyHook;                                             // pGstruct14_12

#include "FreeKey.h"

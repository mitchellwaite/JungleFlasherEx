// Translation unit for Common_Barcode.h. Its message boxes use FixSerial's CBT hook procedure (CBTProc,
// hooks.cpp) with their own HHOOK.

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#undef GetObject
#undef MessageBox

LRESULT CALLBACK CBTProc(int nCode, WPARAM wParam, LPARAM lParam);   // hooks.cpp

HHOOK hBarcodeHook;                                             // pGstruct14_5

#include "Common_Barcode.h"

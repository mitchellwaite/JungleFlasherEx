// Translation unit for Common_Barcode.h. Its message boxes use FixSerial's CBT hook procedure (CBTProc,
// hook_serial.cpp) with their own HHOOK.

#include <string>              // unused: the release's unit has the STL's globals and methods
// WIN32_LEAN_AND_MEAN (<windows.h> without its OLE headers), in this unit as in the release's: a fault
// clause's class token is the unit's own TypeRef index of System.ClassReferenceNull, which the linker leaves
// as it is, so the unit's count of TypeRefs shows (docs/DECOMPILATION.md, "Fault clauses"). ata.cpp's
// <windows.h> has them: the release's first TypeDefs are _GUID, tagPROPVARIANT and tagVARIANT.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#undef GetObject
#undef MessageBox

LRESULT CALLBACK CBTProc(int nCode, WPARAM wParam, LPARAM lParam);   // hook_serial.cpp

HHOOK hBarcodeHook;                                             // pGstruct14_5

#include "Common_Barcode.h"

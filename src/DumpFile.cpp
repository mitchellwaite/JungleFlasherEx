// Translation unit for DumpFile.h ("Load DVDKey Extracts"). Its message boxes use the CBT hook procedure that
// centers on that window (CBTProcDvdKey, hook_dvdkey.cpp).

#include <string>              // unused: the release's unit has the STL's globals and methods
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#undef GetObject
#undef MessageBox

LRESULT CALLBACK CBTProcDvdKey(int nCode, WPARAM wParam, LPARAM lParam);   // hook_dvdkey.cpp

HHOOK hDumpFileHook;                                            // pGstruct14_6

#include "DumpFile.h"

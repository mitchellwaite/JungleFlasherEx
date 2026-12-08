// Translation unit for DumpFile.h ("Load DVDKey Extracts"). Its message boxes use the CBT hook procedure that
// centers on that window (CBTProcDvdKey, hooks.cpp).

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#undef GetObject
#undef MessageBox

LRESULT CALLBACK CBTProcDvdKey(int nCode, WPARAM wParam, LPARAM lParam);   // hooks.cpp

HHOOK hDumpFileHook;                                            // pGstruct14_6

#include "DumpFile.h"

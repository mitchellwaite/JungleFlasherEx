// Translation unit for KeyCR.h ("Load RGH Exports"). Its message boxes use the CBT hook procedure that centers
// on that window (CBTProcRgh, hooks.cpp). Its HHOOK (pGstruct14_11) follows Form1's in .bss, and its __unep
// pointer global follows Form1's, so the release compiled KeyCR's methods in Form1's translation unit: the
// HHOOK is defined in Form1.cpp (phase C settles the layout).

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#undef GetObject
#undef MessageBox

LRESULT CALLBACK CBTProcRgh(int nCode, WPARAM wParam, LPARAM lParam);   // hooks.cpp

extern HHOOK hKeyCRHook;                                        // pGstruct14_11 (Form1.cpp)

#include "KeyCR.h"

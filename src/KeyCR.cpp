// Translation unit for KeyCR.h ("Load RGH Exports"). Its message boxes use the CBT hook procedure that centers
// on that window (CBTProcRgh, hook_rgh.cpp). KeyCR.obj is linked after Form1.obj, so the release's KeyCR methods
// are the copies Form1's unit compiles.

#include <string>              // unused: the release's unit has the STL's globals and methods
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#undef GetObject
#undef MessageBox

#include "KeyCR.h"

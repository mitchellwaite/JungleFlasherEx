// Translation unit for DataBaseView.h (the key database). It sends a file to the running JungleFlasher's
// hidden text boxes with WM_SETTEXT, as WinMain does.

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#undef GetObject
#undef MessageBox

#include "Job_history.h"
#include <string>              // unused: the release's unit has the STL's globals and methods after Job_history's
                               // literals and before DataBaseView's (its STL literal types come between them)
#include "DataBaseView.h"

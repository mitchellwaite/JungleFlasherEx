// Pilot: FixSerial's MessageBox-centering CBT hook (reference: <Module>::smethod_33), in a translation
// unit of its own. JungleFlasher has five of these (smethod_31 to 35), one per form, whose HHOOKs and
// window titles sit next to each other in .data/.rdata, and the forms take their address from other
// translation units: the __unep pointer global behind &CBTProc is privatescope only when the function
// is defined in another translation unit (ANALYSIS section 8).

#include <windows.h>

#using <mscorlib.dll>

#pragma comment(lib, "user32.lib")

HHOOK hHook;                                                    // pGstruct14_2

LRESULT CALLBACK CBTProc(int nCode, WPARAM wParam, LPARAM lParam)   // smethod_33
{
	HWND hParentWnd, hChildWnd, hMainWnd;
	RECT rParent, rChild, rDesktop;
	POINT pCenter, pStart;
	INT nWidth, nHeight;

	if (nCode == HCBT_ACTIVATE)
	{
		hMainWnd = FindWindowA(NULL, "JungleFlasher 0.1.96 Beta");
		hParentWnd = FindWindowA(NULL, "Update Serial Info");
		hChildWnd = (HWND)wParam;
		if ((hParentWnd != 0) && (hMainWnd != hChildWnd) && (hChildWnd != 0) && (hParentWnd != hChildWnd) &&
			(GetWindowRect(GetDesktopWindow(), &rDesktop) != 0) &&
			(GetWindowRect(hParentWnd, &rParent) != 0) &&
			(GetWindowRect(hChildWnd, &rChild) != 0))
		{
			nWidth = (rChild.right - rChild.left);
			nHeight = (rChild.bottom - rChild.top);
			pCenter.x = rParent.left + ((rParent.right - rParent.left) / 2);
			pCenter.y = rParent.top + ((rParent.bottom - rParent.top) / 2);
			pStart.x = (pCenter.x - (nWidth / 2));
			pStart.y = (pCenter.y - (nHeight / 2));
			if (pStart.x < 0) pStart.x = 0;
			if (pStart.y < 0) pStart.y = 0;
			if (pStart.x + nWidth > rDesktop.right)
				pStart.x = rDesktop.right - nWidth;
			if (pStart.y + nHeight > rDesktop.bottom)
				pStart.y = rDesktop.bottom - nHeight;
			MoveWindow(hChildWnd, pStart.x, pStart.y, nWidth, nHeight, FALSE);
		}
		UnhookWindowsHookEx(hHook);
	}
	else
		CallNextHookEx(hHook, nCode, wParam, lParam);
	return 0;
}

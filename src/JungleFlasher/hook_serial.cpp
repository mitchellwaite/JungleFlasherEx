// The CBT hook that centers FixSerial's and Common_Barcode's message boxes (reference: <Module>::smethod_33),
// and the HHOOK it unhooks (pGstruct14_2). The release has each of the five hook procedures in a unit of its
// own: each IL body is followed by its native entry thunk, and each one's literal and HHOOK are next to each
// other in the field table. The forms take the procedure's address from other units: the __unep pointer global
// behind &CBTProc is privatescope only when the function is defined in another unit (ANALYSIS section 8).

#include <windows.h>

#using <mscorlib.dll>

HHOOK hHookSerial;

LRESULT CALLBACK CBTProc(int nCode, WPARAM wParam, LPARAM lParam)   // smethod_33
{
	HWND hParentWnd, hChildWnd, hMainWnd;
	RECT rParent, rChild, rDesktop;
	POINT pCenter, pStart;
	INT nWidth, nHeight;

	if (nCode == HCBT_ACTIVATE)
	{
		hMainWnd = FindWindowA(NULL, "JungleFlasherEx 0.1.97 Beta");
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
		UnhookWindowsHookEx(hHookSerial);
	}
	else
		CallNextHookEx(hHookSerial, nCode, wParam, lParam);
	return 0;
}

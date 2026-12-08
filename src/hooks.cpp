// JungleFlasher's MessageBox-centering CBT hooks (reference: <Module>::smethod_31 to 35), one per form, whose
// HHOOKs and window titles sit next to each other in .data/.rdata. The forms take their address from other
// translation units: the __unep pointer global behind &CBTProc is privatescope only when the function is
// defined in another translation unit (ANALYSIS section 8).

#include <windows.h>

#using <mscorlib.dll>

#pragma comment(lib, "user32.lib")

// The hooks' HHOOKs, one per window (pGstruct14_0 to 4).
HHOOK hHookMain;
HHOOK hHookDvdKey;
HHOOK hHookSerial;
HHOOK hHookSpoof;
HHOOK hHookRgh;

LRESULT CALLBACK CBTProcMain(int nCode, WPARAM wParam, LPARAM lParam)   // smethod_31
{
	HWND hParentWnd, hChildWnd;
	RECT rParent, rChild, rDesktop;
	POINT pCenter, pStart;
	INT nWidth, nHeight;

	if (nCode == HCBT_ACTIVATE)
	{
		hParentWnd = FindWindowA(NULL, "JungleFlasher 0.1.96 Beta");
		hChildWnd = (HWND)wParam;
		if ((hParentWnd != 0) && (hChildWnd != 0) && (hParentWnd != hChildWnd) &&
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
		UnhookWindowsHookEx(hHookMain);
		return 0;
	}
	else
		CallNextHookEx(hHookMain, nCode, wParam, lParam);
	return 0;
}

LRESULT CALLBACK CBTProcDvdKey(int nCode, WPARAM wParam, LPARAM lParam)   // smethod_32
{
	HWND hParentWnd, hChildWnd, hMainWnd;
	RECT rParent, rChild, rDesktop;
	POINT pCenter, pStart;
	INT nWidth, nHeight;

	if (nCode == HCBT_ACTIVATE)
	{
		hMainWnd = FindWindowA(NULL, "JungleFlasher 0.1.96 Beta");
		hParentWnd = FindWindowA(NULL, "Load DVDKey Extracts");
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
		UnhookWindowsHookEx(hHookDvdKey);
	}
	else
		CallNextHookEx(hHookDvdKey, nCode, wParam, lParam);
	return 0;
}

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
		UnhookWindowsHookEx(hHookSerial);
	}
	else
		CallNextHookEx(hHookSerial, nCode, wParam, lParam);
	return 0;
}

LRESULT CALLBACK CBTProcSpoof(int nCode, WPARAM wParam, LPARAM lParam)   // smethod_34
{
	HWND hParentWnd, hChildWnd, hMainWnd;
	RECT rParent, rChild, rDesktop;
	POINT pCenter, pStart;
	INT nWidth, nHeight;

	if (nCode == HCBT_ACTIVATE)
	{
		hMainWnd = FindWindowA(NULL, "JungleFlasher 0.1.96 Beta");
		hParentWnd = FindWindowA(NULL, "Manual Spoof");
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
		UnhookWindowsHookEx(hHookSpoof);
	}
	else
		CallNextHookEx(hHookSpoof, nCode, wParam, lParam);
	return 0;
}

LRESULT CALLBACK CBTProcRgh(int nCode, WPARAM wParam, LPARAM lParam)   // smethod_35
{
	HWND hParentWnd, hChildWnd, hMainWnd;
	RECT rParent, rChild, rDesktop;
	POINT pCenter, pStart;
	INT nWidth, nHeight;

	if (nCode == HCBT_ACTIVATE)
	{
		hMainWnd = FindWindowA(NULL, "JungleFlasher 0.1.96 Beta");
		hParentWnd = FindWindowA(NULL, "Load RGH Exports");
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
		UnhookWindowsHookEx(hHookRgh);
	}
	else
		CallNextHookEx(hHookRgh, nCode, wParam, lParam);
	return 0;
}

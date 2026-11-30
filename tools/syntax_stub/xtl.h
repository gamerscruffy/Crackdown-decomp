// Syntax-check stand-in for the XDK's xtl.h (host MSVC only; never used for matching).
#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#ifndef PAGE_WRITECOMBINE
#define PAGE_WRITECOMBINE 0x400
#endif
#ifndef MAXULONG_PTR
#define MAXULONG_PTR (~((ULONG_PTR)0))
#endif
extern "C" {
LPVOID WINAPI XPhysicalAlloc(SIZE_T dwSize, ULONG_PTR ulPhysicalAddress, ULONG_PTR ulAlignment, DWORD flProtect);
VOID WINAPI XPhysicalFree(LPVOID lpAddress);
LPVOID WINAPI XMemAlloc(SIZE_T dwSize, DWORD dwAllocAttributes);
VOID WINAPI XMemFree(PVOID pAddress, DWORD dwAllocAttributes);
}

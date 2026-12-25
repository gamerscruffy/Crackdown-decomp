// RwLegacy tool/fsyst/rtfsyst.cpp
#include <xtl.h>
extern char Glob_820C7780[]; // "xbox"
extern char Glob_820C777C[]; // default mount path
extern char Glob_820C77E0[]; // this file's path string
extern char Glob_82D990EC[]; // device list head

extern void sub_8254B120(int nError);
extern int sub_82ABD178(char* pDst, unsigned nDst, const char* szSrc, unsigned nCount);
extern char Glob_820C77D4[];
extern char Glob_820C77D8[];
extern char Glob_8209E488[];
extern char Glob_8208FEF0[];
extern char Glob_820C77DC[];
extern const char* sub_82AB93C0(const char* szStr, const char* szSub);
extern void sub_82B672C4(char* p);
extern void sub_82B672D4(char* p);
extern char Glob_82D9910C[];
extern int sub_82ABD120(const char* a, const char* b);
extern void sub_82ABD030(char* pDst, int nSize, const char* szSrc);
extern void* sub_82380E50(unsigned nSize, unsigned nAlign, int nMemType, int bZero, int nCtor, const char* szFile, int nLine);

// retail 8254B178 PROVISIONAL name: checks that another device can be registered (limit 0 = unlimited).
int rtfsyst_CanAddDevice_8254B178()
{
    int nLimit = *(int*)(Glob_82D990EC + 4);
    if (nLimit > 0 && *(int*)(Glob_82D990EC + 8) + 1 > nLimit)
    {
        sub_8254B120(5);
        return 0;
    }
    return 1;
}

// retail 8254B1D8 PROVISIONAL name: finds a registered device by name; reports error 6 and returns 0 if absent.
char* rtfsyst_FindDevice_8254B1D8(const char* szName)
{
    for (char* pDev = *(char**)Glob_82D990EC; pDev != 0; pDev = *(char**)pDev)
    {
        const char* a = pDev + 0x50;
        const char* b = szName;
        int d;
        for (;;)
        {
            d = (int)(unsigned char)*a - (int)(unsigned char)*b;
            if (*a == 0)
                break;
            a++;
            b++;
            if (d != 0)
                break;
        }
        if (d == 0)
            return pDev;
    }
    sub_8254B120(6);
    return 0;
}

// retail 8254B268 PROVISIONAL name: claims a free slot (state 1 -> 5) on the device and calls its open callback.
char* rtfsyst_OpenSlot_8254B268(char* pDev, const char* szPath, unsigned nFlags, int nUnused0, int nUnused1)
{
    char* pSlot = 0;
    if (pDev == 0)
    {
        sub_8254B120(4);
        return 0;
    }

    sub_82B672C4(Glob_82D9910C);
    for (int i = 0; i < *(int*)(pDev + 4); i++)
    {
        char* pCandidate = (*(char* (**)(char*, int))(pDev + 0x14))(pDev, i);
        if (*(int*)(pCandidate + 0x20) == 1)
        {
            *(int*)(pCandidate + 0x20) = 5;
            pSlot = pCandidate;
            break;
        }
    }
    sub_82B672D4(Glob_82D9910C);

    if (pSlot == 0)
    {
        sub_8254B120(8);
        return 0;
    }

    if ((nFlags & 0x10) != 0 || *(int*)(pSlot + 0x18) != 0)
    {
        *(int*)(pSlot + 0x28) = 2;
        *(int*)(pSlot + 0x30) = 0;
        *(int*)(pSlot + 0x34) = 0;
    }
    if (*(int*)(pDev + 0x10) != 0)
    {
        nFlags |= 0x10;
        *(int*)(pSlot + 0x28) = 2;
        *(int*)(pSlot + 0x30) = 0;
        *(int*)(pSlot + 0x34) = 0;
    }
    if ((*(int (**)(char*, char*, const char*, unsigned))(pDev + 0x28))(pDev, pSlot, szPath, nFlags) == 1)
    {
        *(int*)(pSlot + 0x1C) = 2;
        return pSlot;
    }
    *(int*)(pSlot + 0x20) = 1;
    return 0;
}

// retail 8254B3E0 PROVISIONAL name: finds a registered device by mount path (case-insensitive compare).
char* rtfsyst_FindDeviceByPath_8254B3E0(const char* szPath)
{
    for (char* pDev = *(char**)Glob_82D990EC; pDev != 0; pDev = *(char**)pDev)
    {
        if (sub_82ABD120(szPath, *(const char**)(pDev + 0xC)) == 0)
            return pDev;
    }
    return 0;
}

// retail 8254B450 PROVISIONAL name: resolves the device for a "dev:path" string; falls back to the default device.
char* rtfsyst_ResolveDevice_8254B450(const char* szPath)
{
    if (*(int*)(Glob_82D990EC + 8) != 0)
    {
        unsigned nLen = 0;
        while (szPath[nLen] != 0)
            nLen++;
        for (unsigned i = 0; i < nLen; i++)
        {
            if (szPath[i] == ':')
            {
                char szName[0x64];
                sub_82ABD178(szName, 100, szPath, i + 1);
                szName[i + 1] = 0;
                char* pDev = rtfsyst_FindDeviceByPath_8254B3E0(szName);
                if (pDev != 0)
                    return pDev;
            }
        }
        char* pDefault = *(char**)(Glob_82D990EC - 4);
        if (pDefault != 0)
            return pDefault;
    }
    sub_8254B120(6);
    return 0;
}

// retail 8254B530 PROVISIONAL name: opens a file on the device resolved from szPath, translating the
// fopen-style mode string szMode into open flags. Returns the opened file, or 0.
char* rtfsyst_Open_8254B530(const char* szPath, const char* szMode)
{
    unsigned nFlags = 0;
    int bPlus = 0;
    int bBinary = 0;
    if (sub_82AB93C0(szMode, Glob_820C77D4) != 0)
        bPlus = 1;
    if (sub_82AB93C0(szMode, Glob_820C77D8) != 0)
        bBinary = 1;
    if (sub_82AB93C0(szMode, Glob_8209E488) != 0)
    {
        nFlags = 1;
        if (bPlus != 0)
            nFlags = 0xB;
    }
    if (sub_82AB93C0(szMode, Glob_8208FEF0) != 0)
    {
        nFlags |= 6;
        if (bPlus != 0)
            nFlags |= 1;
    }
    if (sub_82AB93C0(szMode, Glob_820C77DC) != 0)
    {
        nFlags |= 0xA;
        if (bPlus != 0)
            nFlags |= 1;
        if (bBinary != 0)
            nFlags |= 4;
    }
    char* pDev = rtfsyst_ResolveDevice_8254B450(szPath);
    if (pDev == 0)
        return 0;
    return rtfsyst_OpenSlot_8254B268(pDev, szPath, nFlags, 0, 0);
}

// retail 8254B648 PROVISIONAL name: registers a file-system device ("xbox") and its 0x14 slots.
// Returns 1 on success, 2 if the file system is not initialised, 6/7 on error.
int rtfsyst_RegisterDevice_8254B648(char* pDevice)
{
    if (rtfsyst_CanAddDevice_8254B178() == 0)
        return 2;

    if (rtfsyst_FindDevice_8254B1D8(Glob_820C7780) != 0)
    {
        sub_8254B120(7);
        return 6;
    }

    sub_82ABD030(pDevice + 0x50, 5, Glob_820C7780);
    *(int*)(pDevice + 0x10) = 0;
    *(int*)(pDevice + 4) = 0x14;
    for (int i = 0; i < 0x14; i++)
    {
        char* pSlot = (*(char* (**)(char*, int))(pDevice + 0x14))(pDevice, i);
        *(int*)(pSlot + 0x20) = 1;
        *(int*)(pSlot + 0x18) = *(int*)(pDevice + 0x10);
    }

    if (rtfsyst_FindDeviceByPath_8254B3E0(Glob_820C777C) != 0)
        return 7;

    const char* p = Glob_820C777C;
    while (*p++ != 0) {}
    unsigned nLen = (unsigned)(p - Glob_820C777C);
    char* pName = (char*)sub_82380E50(nLen, 0, 3, 0, 0, Glob_820C77E0, 0x1AF);
    *(char**)(pDevice + 0xC) = pName;
    const char* s = Glob_820C777C;
    char c;
    do { c = *s++; *pName++ = c; } while (c != 0);
    *(int*)(pDevice + 0x20) = 0;
    *(int*)(pDevice + 0x24) = 0;
    *(int*)(pDevice + 8) = 2;
    return 1;
}

// retail 8254B820 PROVISIONAL name: builds "dir" + "name" into pOut (max 0xFF chars), normalizing '/' to '\\'.
// Returns pOut, or 0 if the result would be too long.
char* rtfsyst_BuildPath_8254B820(char* pOut, int nUnused, const char* szDir, const char* szName, int nSeparator)
{
    int nDirLen = 0;
    while (szDir[nDirLen] != 0)
        nDirLen++;
    int nNameLen = 0;
    while (szName[nNameLen] != 0)
        nNameLen++;
    if (nNameLen + nDirLen > 0xFF)
        return 0;

    sub_82ABD030(pOut, 0x100, szDir);
    for (int i = 0; i <= nNameLen; i++)
    {
        char c = szName[i];
        if (c == '/' || c == '\\')
            pOut[nDirLen + i] = '\\';
        else
            pOut[nDirLen + i] = c;
    }
    return pOut;
}

// retail 8254B7A0 (PROVISIONAL): skips the device prefix of a path (returns the text after the first ':'; the whole path when none)
const char* sub_8254B7A0(const char* szPath)
{
    const char* pEnd = szPath;
    while (*pEnd++ != 0)
    {
    }
    int nLen = static_cast<int>(pEnd - szPath) - 1;
    int i = 0;
    if (nLen <= 0)
        return szPath;
    do
    {
        if (szPath[i] == ':')
            return szPath + i + 1;
        i++;
        const char* pScan = szPath;
        while (*pScan++ != 0)
        {
        }
        nLen = static_cast<int>(pScan - szPath) - 1;
    } while (i < nLen);
    return szPath;
}
// retail 8254B8F0 (xbox device callback at +0x44): non-zero when the slot's position (+8/+0xC, 64-bit) is unset (-1) or
// at/past the size (+0/+4, 64-bit).
int sub_8254B8F0(unsigned* pSlot)
{
    unsigned nHigh = pSlot[3];
    if ((nHigh == 0xFFFFFFFF && pSlot[2] == 0xFFFFFFFF) || (int)pSlot[1] < (int)nHigh ||
        (nHigh == pSlot[1] && pSlot[0] <= pSlot[2]))
        return 1;
    return 0;
}

// retail 8254B938: completes a slot's pending operation: resets the state (+0x28) to 1 and, when the slot has a
// callback (+0x30), invokes it with the previous state and the slot's size/context fields.
void sub_8254B938(char* pSlot)
{
    if (pSlot == 0)
        return;
    if (*(int*)(pSlot + 0x18) == 0)
        return;
    int nState = *(int*)(pSlot + 0x28);
    void (*pfnDone)(char*, unsigned, unsigned, int, unsigned) = *(void (**)(char*, unsigned, unsigned, int, unsigned))(pSlot + 0x30);
    if (nState == 1 || pfnDone == 0)
    {
        *(int*)(pSlot + 0x28) = 1;
        return;
    }
    unsigned nResult;
    if (nState == 4)
        nResult = *(unsigned*)(pSlot + 8);
    else
        nResult = *(unsigned*)(pSlot + 0x2C);
    *(int*)(pSlot + 0x28) = 1;
    pfnDone(pSlot, nResult, *(unsigned*)(pSlot + 0x20), nState, *(unsigned*)(pSlot + 0x34));
}

// retail 8254B9A0 (xbox device callback at +0x14): returns the nIndex'th 0x60-byte slot record, or 0 when out of range.
char* sub_8254B9A0(char* pDevice, unsigned nIndex)
{
    if (nIndex < *(unsigned*)(pDevice + 4))
        return *(char**)(pDevice + 0x58) + ((nIndex * 3) & 0x7FFFFFF) * 0x20;
    return 0;
}

extern void* g_pfnUnknown82D07E38; // retail 82D07E38: free callback

// retail 8254B9D0 (xbox device callback at +0x18): releases the slot array (+0x58) through the free callback.
void sub_8254B9D0(char* pDevice)
{
    (*(void (**)(void*))&g_pfnUnknown82D07E38)(*(void**)(pDevice + 0x58));
}

extern int sub_82742B28(const char* szFile, unsigned nAccess, unsigned nShare, int pSecurity, int nDisposition, unsigned nAttrs, int hTemplate);
extern unsigned sub_82743398(int hFile, unsigned* pSizeHigh);
extern unsigned sub_827438F8(int hFile, int nDistLow, int nDistHigh, int nMethod);

// retail 8254B9E8 PROVISIONAL name: xbox device open callback; opens a host file for the slot according to nFlags.
// Returns 1 on success, 3 if CreateFile fails, 5 if the path is too long.
int rtfsyst_DeviceOpen_8254B9E8(char* pDev, char* pSlot, const char* szName, unsigned nFlags)
{
    char szPath[0x100];
    const char* szRel = sub_8254B7A0(szName);
    if (rtfsyst_BuildPath_8254B820(szPath, 0x100, *(const char**)(pDev + 0xC), szRel, 0x5C) == 0)
        return 5;

    unsigned nAccess = 0;
    unsigned nShare = 0;
    unsigned nAttrs = 0;
    int nDisposition = 3;
    int* pInts = (int*)pSlot;
    if ((nFlags & 0x10) == 0)
    {
        pInts[6] = 0;
    }
    else
    {
        nAttrs = 0x60000000;
        pInts[8] = 3;
        pInts[6] = 1;
    }
    if ((nFlags & 2) == 0)
    {
        nAttrs |= 1;
    }
    else
    {
        nAccess = 0x40000000;
        nShare = 2;
        nDisposition = ((nFlags & 8) != 0) ? 4 : 2;
        if (pInts[6] == 0)
            nAttrs = 0x80;
    }
    if ((nFlags & 1) != 0)
    {
        nAccess |= 0x80000000;
        nShare |= 1;
    }
    int hFile = sub_82742B28(szPath, nAccess, nShare, 0, nDisposition, nAttrs, 0);
    pInts[0x10] = hFile;
    if (hFile == -1)
        return 3;

    if (pInts[6] == 0)
        pInts[8] = 2;
    pInts[9] = 1;
    pInts[2] = 0;
    pInts[3] = 0;
    pInts[0] = (int)sub_82743398(hFile, (unsigned*)(pSlot + 4));
    if ((nFlags & 8) != 0)
    {
        pInts[2] = (int)sub_827438F8(pInts[0x10], 0, 0, 2);
        pInts[3] = 0;
    }
    return 1;
}

extern void sub_82742480(void* hFile); // retail 82742480 (CloseHandle)

// retail 8254BB48 (xbox device callback at +0x2C): marks the slot's state (+0x20) as 1 and closes the host file handle (+0x40).
void sub_8254BB48(char* pSlot)
{
    *(int*)(pSlot + 0x20) = 1;
    sub_82742480(*(void**)(pSlot + 0x40));
}

// retail 8254C028 PROVISIONAL name: xbox device seek callback; nWhence 1 = begin, 2 = current, otherwise end.
// Returns the 64-bit value stored at slot+8 (position low word, then 0).
long long rtfsyst_DeviceSeek_8254C028(char* pSlot, int nOffset, int nWhence)
{
    int nMethod;
    if (nWhence == 1)
        nMethod = 0;
    else
        nMethod = (nWhence != 2) + 1;
    *(unsigned*)(pSlot + 8) = sub_827438F8(*(int*)(pSlot + 0x40), nOffset, 0, nMethod);
    *(unsigned*)(pSlot + 0xC) = 0;
    return *(long long*)(pSlot + 8);
}

extern unsigned long sub_82742D10();   // retail 82742D10 (last error)

// retail 8254C090 (xbox device callback at +0x34, moved here from cPlayerStatManager.cpp): polls the pending overlapped request and returns its state.
int sub_8254C090(char* p, int bWait)
{
    if (!*(int*)(p + 0x18) || *(int*)(p + 0x20) != 3)
        return *(int*)(p + 0x20);
    char* pOwner = *(char**)(p + 0x38);
    unsigned long nBytes = 0;
    int nState = 2;
    *(int*)(p + 0x2C) = *(int*)p;
    if (*(int*)(p + 0x28) == 5)
    {
        if (!GetOverlappedResult(*(void**)(p + 0x40), (LPOVERLAPPED)(p + 0x44), &nBytes, bWait))
        {
            int nError = sub_82742D10();
            ((int*)Glob_82D990EC)[4] = nError;
            if (nError == 0x3E5 || nError == 0 || nError == 0x3E4)
                return *(int*)(p + 0x20);
            nState = 4;
            *(int*)(p + 0x2C) = 0;
        }
        else
        {
            typedef void (*tDone)(char*, unsigned long, int);
            (*(tDone*)(pOwner + 0x38))(p, nBytes, 2);
            if (*(int*)(p + 0x28) == 5)
                *(int*)(p + 0x2C) = (int)nBytes;
        }
    }
    *(int*)(p + 0x20) = nState;
    sub_8254B938(p);
    void* h = *(void**)(p + 0x58);
    if (h)
    {
        if (!CloseHandle(h))
            ((int*)Glob_82D990EC)[4] = sub_82742D10();
        else
            *(int*)(p + 0x58) = 0;
    }
    return *(int*)(p + 0x20);
}

// retail 8254C1A0 (xbox device callback at +0x40): marks the slot's state (+0x20) as 1 and reports success.
int sub_8254C1A0(char* pSlot)
{
    *(int*)(pSlot + 0x20) = 1;
    return 1;
}

// retail 8254C1B8 (xbox device callback at +0x3C, moved here from cPlayerStatManager.cpp): polls unless the slot is already in state 1.
int sub_8254C1B8(char* p)
{
    if (*(int*)(p + 0x20) != 1)
        sub_8254C090(p, 0);
    return *(int*)(p + 0x20);
}

extern int sub_827440E8(const char* szPath);

// retail 8254C1F8 PROVISIONAL name: xbox device exists callback; returns 1 if the file exists, else 0.
int rtfsyst_DeviceExists_8254C1F8(char* pDev, const char* szName)
{
    char szPath[0x100];
    const char* szRel = sub_8254B7A0(szName);
    if (rtfsyst_BuildPath_8254B820(szPath, 0x100, *(const char**)(pDev + 0xC), szRel, 0x5C) == 0)
        return 0;
    return sub_827440E8(szPath) != -1;
}

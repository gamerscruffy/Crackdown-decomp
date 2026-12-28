// z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cIO.cpp (raw-offset pass; class not modelled)
#include <string>
#include "fundamental/Memory.h"

extern char Glob_820E6DD8[]; // vtable (retail address)
extern void sub_8261F010(void* pThis, void* pPath);
extern bool sub_8261FC80(void* pThis, std::wstring& sOut, std::wstring sPath);

// retail 8261F4F8: PROVISIONAL name; XUI IO open: wraps the resolved path in a 0x34-byte ref-counted stream
int XUIFE_XUI_cIO_Open_8261F4F8(char* pThis, const wchar_t* szPath, char** ppOut)
{
    std::wstring sResolved;
    if (!sub_8261FC80(pThis, sResolved, std::wstring(szPath)))
        {
        return (int)0x8030000D;
    }
    char* pStream = 0;
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cIO.cpp", 0x1DC) char[0x34];
    if (pMem != 0)
    {
        *(void**)pMem = Glob_820E6DD8;
        sub_8261F010(pMem + 0xC, &sResolved);
        *(char**)(pMem + 4) = pThis;
        (*(void (**)(char*))(*(char**)pThis))(pThis);
        *(int*)(pMem + 8) = 1;
        pStream = pMem;
    }
    *ppOut = pStream;
    return 0;
}

extern void Dtor_82621080(void* pThis); // retail 82621080 (destroys the path member at +0xC)

// retail 826232B8 - PROVISIONAL name: deleting destructor of the 0x34-byte stream object built by XUIFE_XUI_cIO_Open_8261F4F8
// (vtable 820E6DD8): calls slot 1 of the owning cIO at +4, destroys the path at +0xC, frees the block when bit 0 of nFlags is set.
void* DeletingDtor_826232B8(char* pThis, unsigned int nFlags)
{
    *(void**)pThis = Glob_820E6DD8;
    char* pIO = *(char**)(pThis + 4);
    (*(void (**)(char*))(*(char**)pIO + 4))(pIO);
    Dtor_82621080(pThis + 0xC);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

extern unsigned int sub_826211C0(void* pStream);
extern void sub_82621108(void* pStream, void* pDst, unsigned int nSize);

// retail 82620F00: cIO vtable 820E6DD8 slot 1 (PROVISIONAL name): releases a reference, deleting on the last.
int XUIFE_XUI_cIO_Slot1_82620F00(char* pThis)
{
    int n = *(int*)(pThis + 8) - 1;
    *(int*)(pThis + 8) = n;
    if (n == 0)
    {
        typedef void (*tDelete)(void*, int);
        ((tDelete)(*(void***)pThis)[0x28 / 4])(pThis, 1);
    }
    return n;
}

// retail 82620F50: cIO vtable 820E6DD8 slot 6 (PROVISIONAL name): reads up to nSize bytes from the stream at
// +0xC; returns 1 when the request was clipped.
int XUIFE_XUI_cIO_Slot6_82620F50(char* pThis, void* pDst, unsigned int nSize, unsigned int* pnRead)
{
    char* pStream = pThis + 0xC;
    int bClipped = 0;
    if (nSize > sub_826211C0(pStream) - *(unsigned int*)(pStream + 4))
    {
        bClipped = 1;
        nSize = sub_826211C0(pStream) - *(unsigned int*)(pStream + 4);
    }
    sub_82621108(pStream, pDst, nSize);
    *pnRead = nSize;
    return bClipped;
}

extern void sub_8261F090(void* pStream, int nPos);
extern void sub_8261F100(void* pStream, int nPos);
extern void sub_82621248(void* pStream, int nOffset);

// retail 82623390: cIO vtable 820E6DD8 slot 7 (PROVISIONAL name): seeks the stream at +0xC from the start (1),
// the current position (2) or the end (4); returns 1 when the request was clipped.
int XUIFE_XUI_cIO_Slot7_82623390(char* pThis, unsigned int nOrigin, int nOffset)
{
    char* pStream = pThis + 0xC;
    switch (nOrigin)
    {
    case 1:
        if (nOffset < 0)
        {
            sub_8261F090(pStream, 0);
            return 1;
        }
        if (nOffset > (int)sub_826211C0(pStream))
        {
            sub_8261F100(pStream, 0);
            return 1;
        }
        sub_8261F090(pStream, nOffset);
        return 0;
    case 2:
        if (nOffset < 0)
        {
            int nTail = (int)(sub_826211C0(pStream) - *(unsigned int*)(pStream + 4));
            if ((int)(sub_826211C0(pStream) + (nOffset - nTail)) < 0)
            {
                sub_8261F090(pStream, 0);
                return 1;
            }
        }
        if (nOffset > 0 && (unsigned int)nOffset > sub_826211C0(pStream) - *(unsigned int*)(pStream + 4))
        {
            sub_8261F100(pStream, 0);
            return 1;
        }
        sub_82621248(pStream, nOffset);
        return 0;
    case 4:
        if (nOffset > 0)
        {
            sub_8261F100(pStream, 0);
            return 1;
        }
        sub_8261F100(pStream, -nOffset);
        return 0;
    }
    return 1;
}

struct cIOLock_82621248
{
    virtual void Lock();
    virtual void v1();
    virtual void v2();
    virtual void Unlock();
};
struct cIOStream_82621248
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void Seek(int nOrigin, int nOffset);
};
extern cIOLock_82621248* XUIFE_SingletonInstance_82692580(); // retail 82692580

// retail 82621248: PROVISIONAL name; skips forward in the stream at +0x24 and advances the position at +4.
void XUIFE_XUI_cIO_Skip_82621248(char* pThis, int nBytes)
{
    cIOLock_82621248* pLock = XUIFE_SingletonInstance_82692580();
    pLock->Lock();
    cIOStream_82621248* pStream = *(cIOStream_82621248**)(pThis + 0x24);
    if (pStream != 0)
        pStream->Seek(2, nBytes);
    *(int*)(pThis + 4) += nBytes;
    pLock->Unlock();
}

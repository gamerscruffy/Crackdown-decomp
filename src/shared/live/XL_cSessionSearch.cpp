// XL_cSessionSearch.cpp (raw-offset pass; the search class layout is not modelled).
// +0x0C state, +0x10 results buffer, +0x34 searching, +0x38 ref, +0x40/+0x44 buffers, +0x48 session vector.
#include <xtl.h>
#include <string.h>
#include "XL_cMonitorPlayer.h"
#include "XL_cLive.h"
#include "../fundamental/Memory.h"

extern char* XL_SingletonInstance_82458F58();
extern void sub_8242B320(void* pThis, int nUnknown, void* pRef, int nA, int nB, int nC);
extern void sub_8245B938(void* pRefPtr); // reference pointer destructor
extern char Vtbl_820ACE6C[];
extern char Vtbl_820ACE70[];
extern char Vtbl_820ACE68[];
extern char Vtbl_820ACE50[];
extern int* CopyRefCounted(int* dst, int* src); // retail 82459B70
extern char Vtbl_820ACE58[];
extern char Vtbl_820ACE5C[];
extern char Vtbl_820ACE24[];
extern char Vtbl_820E5958[];
extern char* XL_SingletonInstance_82458CB8();
extern void CallVirt0Range(int a, unsigned* b, unsigned* e); // retail 82452E40
extern void VectorTidy_8267E1E0(void* pThis);
extern void sub_8245B9B8(void* pRefPtr); // releases the reference held at +4
extern void sub_8245B710(void* pFirst, void* pLast, int nCount, bool bPred); // sort
extern char* sub_823C65A0(); // Live::cSingleton<Live::cLocalPlayer>::Instance, user index at +0x10
extern int sub_82418938(void* pPlayer); // sign-in state
extern void sub_82421D38(int nUnknown, WORD* pContextCount, void** ppContexts, WORD* pPropertyCount, void** ppProperties); // builds the search filters
extern void sub_82420F20(char* pThis);

void XL_cSessionSearch_Start_82420D50(char* pThis);

// retail 82420C88: PROVISIONAL name; drops the old results and enters the search state
void XL_cSessionSearch_Begin_82420C88(char* pThis)
{
    if (XL_SingletonInstance_82458CB8()[4])
        return;
    XL_SingletonInstance_82458CB8();
    char* pVector = pThis + 0x48;
    *(int*)(pThis + 0x34) = 1;
    char* pFirst = *(char**)(pVector + 4);
    char* pLast = *(char**)(pVector + 8);
    if (pLast != pFirst)
    {
        CallVirt0Range((int)pVector, (unsigned*)pFirst, (unsigned*)pLast);
        *(char**)(pVector + 8) = pFirst;
    }
    *(int*)(pThis + 0xc) = 2;
}

// retail 82420D50: PROVISIONAL name; issues the session search, growing the results buffer as asked
void XL_cSessionSearch_Start_82420D50(char* pThis)
{
    if (sub_82418938(sub_823C65A0()) != 2)
    {
        XL_SingletonInstance_82458CB8();
        *(int*)(pThis + 0xc) = 1;
        return;
    }
    DWORD nUserIndex = *(DWORD*)(sub_823C65A0() + 0x10);
    WORD nContexts;
    WORD nProperties;
    sub_82421D38(*(int*)(pThis + 0x3c), &nContexts, (void**)(pThis + 0x44), &nProperties, (void**)(pThis + 0x40));
    Live::Log(L"Begin search for session");
    DWORD* pSize = (DWORD*)(pThis + 0x14);
    XOVERLAPPED* pOverlapped = (XOVERLAPPED*)(pThis + 0x18);
    *pSize = 0x4000;
    for (;;)
    {
        void* pOld = *(void**)(pThis + 0x10);
        if (pOld)
        {
            Fun_Runtime::cMemoryBlock block(pOld, (Fun_Runtime::eMemCtorType)0);
            block.Deallocate();
            *(void**)(pThis + 0x10) = NULL;
        }
        *(char**)(pThis + 0x10) = new((eMemType)0x40, __FILE__, 0x53) char[*pSize];
        memset(pOverlapped, 0, sizeof(XOVERLAPPED));
        DWORD nAskedSize = *pSize;
        DWORD dwResult = XSessionSearchEx(2, nUserIndex, 0x32, 1, nProperties, nContexts,
            *(XUSER_PROPERTY**)(pThis + 0x40), *(XUSER_CONTEXT**)(pThis + 0x44), pSize,
            *(XSESSION_SEARCHRESULT_HEADER**)(pThis + 0x10), pOverlapped);
        if (dwResult == ERROR_SUCCESS || dwResult == ERROR_IO_PENDING)
        {
            *(int*)(pThis + 0xc) = 3;
            return;
        }
        if (dwResult != ERROR_INSUFFICIENT_BUFFER && *pSize <= nAskedSize)
            break;
        // ORIGINAL BUG: the buffer only doubles when the required size shrank, so an unchanged size retries forever
        if (*pSize < nAskedSize)
            *pSize <<= 1;
    }
    XL_SingletonInstance_82458CB8();
    *(int*)(pThis + 0xc) = 1;
}

// retail 82420BC8: PROVISIONAL name; runs the step for the pending state, entered through the base at +0x6C
void XL_cSessionSearch_Poll_82420BC8(char* pBase)
{
    switch (*(int*)(pBase - 0x60))
    {
    case 1:
        XL_cSessionSearch_Begin_82420C88(pBase - 0x6c);
        break;
    case 2:
        XL_cSessionSearch_Start_82420D50(pBase - 0x6c);
        break;
    case 3:
        sub_82420F20(pBase - 0x6c);
        break;
    case 4:
    {
        char* pLast = *(char**)(pBase - 0x1c);
        char* pFirst = *(char**)(pBase - 0x20);
        sub_8245B710(pFirst, pLast, (pLast - pFirst) >> 3, false);
        break;
    }
    }
}

// retail 82420AC0: PROVISIONAL name; destructor of the search object (vtable 820ACE58, vbtable at +8)
void XL_cSessionSearch_Dtor_82420AC0(char* pThis)
{
    *(char**)pThis = Vtbl_820ACE58;
    *(char**)(pThis + (*(int**)(pThis + 8))[1] + 8) = Vtbl_820ACE5C;
    int nOffset = (*(int**)(pThis + 8))[1];
    *(int*)(pThis + nOffset + 4) = nOffset - 0x64;
    void* pData = *(void**)(pThis + 0x10);
    if (pData)
    {
        Fun_Runtime::cMemoryBlock block(pData, (Fun_Runtime::eMemCtorType)0);
        block.Deallocate();
        *(void**)(pThis + 0x10) = NULL;
    }
    pData = *(void**)(pThis + 0x44);
    if (pData)
    {
        Fun_Runtime::cMemoryBlock block(pData, (Fun_Runtime::eMemCtorType)2);
        block.Deallocate();
        *(void**)(pThis + 0x44) = NULL;
    }
    pData = *(void**)(pThis + 0x40);
    if (pData)
    {
        Fun_Runtime::cMemoryBlock block(pData, (Fun_Runtime::eMemCtorType)2);
        block.Deallocate();
        *(void**)(pThis + 0x40) = NULL;
    }
    VectorTidy_8267E1E0(pThis + 0x58);
    VectorTidy_8267E1E0(pThis + 0x48);
    *(char**)(pThis + 0x38) = Vtbl_820ACE24;
    sub_8245B9B8(pThis + 0x38);
    *(char**)pThis = Vtbl_820E5958;
}

// retail 82421450: PROVISIONAL name; destructor of the specific-session search (vtable 820ACE6C, vbtable at +8)
void XL_cSessionSearch_SpecificDtor_82421450(char* pThis)
{
    *(char**)pThis = Vtbl_820ACE6C;
    *(char**)(pThis + (*(int**)(pThis + 8))[1] + 8) = Vtbl_820ACE70;
    int nOffset = (*(int**)(pThis + 8))[1];
    *(int*)(pThis + nOffset + 4) = nOffset - 0x64;
    void* pData = *(void**)(pThis + 0x24);
    if (pData)
    {
        Fun_Runtime::cMemoryBlock block(pData, (Fun_Runtime::eMemCtorType)0);
        block.Deallocate();
        *(void**)(pThis + 0x24) = NULL;
    }
    if (*(unsigned __int64*)(pThis + 0x60) != 0)
    {
        XUID xuid = *(XUID*)(pThis + 0x18);
        Live::cMonitorPlayer::Instance().StopMonitoring(xuid);
    }
    VectorTidy_8267E1E0(pThis + 0x48);
    *(char**)pThis = Vtbl_820E5958;
}

// retail 82421C38: PROVISIONAL name; copy constructor of a found session (XSESSION_INFO at +8, ref at +0x44)
char* XL_cSessionSearch_ResultCopy_82421C38(char* pThis, const char* pOther)
{
    *(char**)pThis = Vtbl_820ACE68;
    *(int*)(pThis + 4) = 0;
    memcpy(pThis + 8, pOther + 8, sizeof(XSESSION_INFO));
    char* pRef = pThis + 0x44;
    *(int*)(pRef + 4) = 0;
    *(char**)pRef = Vtbl_820ACE50;
    char* pObject = *(char* const*)(pOther + 0x48);
    *(char**)(pRef + 4) = pObject;
    if (pObject)
        ++*(int*)(pObject + 8);
    return pThis;
}

// retail 82423DF0: PROVISIONAL name; advances the current query, or starts the next one queued
void XL_cSessionSearch_Process_82423DF0(char* pThis)
{
    typedef bool (*tStep)(void*, void*);
    void* pCurrent = *(void**)(pThis + 0x1c);
    if (pCurrent)
    {
        if ((*(tStep**)pCurrent)[0x14 / 4](pCurrent, pThis + 0x20))
        {
            sub_8245B9B8(pThis + 0x18);
            *(int*)(pThis + 0x1c) = 0;
            XL_SingletonInstance_82458CB8();
        }
    }
    else if (*(int*)(pThis + 4) != 0)
    {
        XL_SingletonInstance_82458CB8();
        void* pNext = *(void**)(*(char**)(pThis + 0xc) + *(int*)(pThis + 4) * 8 - 4);
        if ((*(tStep**)pNext)[0x10 / 4](pNext, pThis + 0x20))
            CopyRefCounted((int*)(pThis + 0x18),
                (int*)(*(char**)(pThis + 0xc) + *(int*)(pThis + 4) * 8 - 8));
        --*(int*)(pThis + 4);
    }
}

// retail 82429018: PROVISIONAL name; hands the search manager a temporary reference to pObject
void XL_cSessionSearch_Submit_82429018(char* pObject, int nUnknown, int nA, int nB, int nC)
{
    struct { char* pVtbl; char* pObject; } ref;
    ref.pVtbl = Vtbl_820ACE50;
    ref.pObject = pObject;
    if (pObject)
        ++*(int*)(pObject + 8);
    sub_8242B320(XL_SingletonInstance_82458F58(), nUnknown, &ref, nA, nB, nC);
    ref.pVtbl = Vtbl_820ACE50;
    sub_8245B938(&ref);
}

extern char Vtbl_820ACB54[];
extern void ContainerClear_8244A670(void* pContainer);

// retail 82426688: PROVISIONAL name; deleting destructor of the class with vtable 820ACD3C (two containers)
char* XL_cSessionSearch_ResultDeletingDtor_82426688(char* pThis, unsigned flags)
{
    ContainerClear_8244A670(pThis + 0x20);
    ContainerClear_8244A670(pThis + 0x14);
    *(char**)pThis = Vtbl_820E5958;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82428368: PROVISIONAL name; deleting destructor of the class with vtable 820ACB54 (vector at +8)
char* XL_cSessionSearch_VectorDeletingDtor_82428368(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820ACB54;
    VectorTidy_8267E1E0(pThis + 8);
    *(char**)pThis = Vtbl_820E5958;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// PROVISIONAL names: search query objects. The base ctor (82426700) builds an id <-> value
// table as two std::map<int,int>, one per direction, at +0x14 and +0x20.
struct sSearchPair { int first; int second; };
struct sSearchInsertResult
{
    sSearchInsertResult(const sSearchInsertResult&); // non-POD like std::pair<iterator, bool>: returned by hidden pointer
    void* m_pNode;
    bool m_Inserted;
};
struct cSearchMap { int m_Data[3]; };
struct sSearchQuery
{
    void* m_pVtbl;
    int m_Unknown04;
    int m_nQueryId;
    int m_Unknown0C;
    bool m_Unknown10;
    cSearchMap m_Forward; // +0x14
    cSearchMap m_Reverse; // +0x20
};

extern void sub_82426700(sSearchQuery* pThis);
extern sSearchInsertResult sub_8245A250(cSearchMap& map, const sSearchPair& value);
extern sSearchInsertResult sub_8245A418(cSearchMap& map, const sSearchPair& value);
extern void sub_82459618(sSearchQuery* pThis, int a);
extern char Vtbl_820ACC5C[];
extern char Vtbl_820ACCDC[];
extern char Vtbl_820ACCFC[];
extern char Vtbl_820ACD3C[];

static __forceinline void SearchQueryAdd(sSearchQuery* pThis, int a, int b)
{
    sSearchPair forward = { a, b };
    sub_8245A250(pThis->m_Forward, forward);
    sSearchPair reverse = { b, a };
    sub_8245A418(pThis->m_Reverse, reverse);
}

sSearchQuery* XL_cSearchQuery_Ctor_82425108(sSearchQuery* pThis)
{
    sub_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACC5C;
    pThis->m_nQueryId = 0xF;
    SearchQueryAdd(pThis, 1, 0);
    SearchQueryAdd(pThis, 3, 2);
    SearchQueryAdd(pThis, 2, 1);
    SearchQueryAdd(pThis, 4, 3);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_82425218(sSearchQuery* pThis)
{
    sub_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACCFC;
    pThis->m_nQueryId = 0x800B;
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 2, 2);
    sub_82459618(pThis, 1);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_824252D0(sSearchQuery* pThis)
{
    sub_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACCFC;
    pThis->m_nQueryId = 6;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 1, 2);
    SearchQueryAdd(pThis, 2, 1);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_82425858(sSearchQuery* pThis)
{
    sub_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACD3C;
    pThis->m_nQueryId = 0xA;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 2, 2);
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 3, 3);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_82425968(sSearchQuery* pThis)
{
    sub_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACD3C;
    pThis->m_nQueryId = 0xB;
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 2, 2);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_82425A40(sSearchQuery* pThis)
{
    sub_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACCDC;
    pThis->m_nQueryId = 0xE;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 1, 1);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_82425DD8(sSearchQuery* pThis)
{
    sub_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACCDC;
    pThis->m_nQueryId = 0x12;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 2, 2);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_82426480(sSearchQuery* pThis)
{
    sub_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACD3C;
    pThis->m_nQueryId = 0xC;
    SearchQueryAdd(pThis, 0, 1);
    SearchQueryAdd(pThis, 1, 0);
    return pThis;
}

extern char Vtbl_820AC8F0[];

sSearchQuery* XL_cSearchQuery_Ctor_82426CD0(sSearchQuery* pThis)
{
    sub_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820AC8F0;
    pThis->m_nQueryId = 0x10;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 2, 2);
    sub_82459618(pThis, 0);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_82426DB8(sSearchQuery* pThis)
{
    sub_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820AC8F0;
    pThis->m_nQueryId = 0x11;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 2, 2);
    SearchQueryAdd(pThis, 3, 3);
    sub_82459618(pThis, 3);
    return pThis;
}

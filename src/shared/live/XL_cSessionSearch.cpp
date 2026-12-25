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
void XL_cSessionSearch_BuildFilters_82421D38(char* pFilters, WORD* pContextCount, void** ppContexts, WORD* pPropertyCount, void** ppProperties, int nMinLevel); // retail 82421D38 builds the search filters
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
    XL_cSessionSearch_BuildFilters_82421D38(*(char**)(pThis + 0x3c), &nContexts, (void**)(pThis + 0x44), &nProperties, (void**)(pThis + 0x40), *(int*)(pThis + 0x34));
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

void XL_cSearchQuery_BaseCtor_82426700(sSearchQuery* pThis);
extern sSearchInsertResult sub_8245A250(cSearchMap& map, const sSearchPair& value);
extern sSearchInsertResult sub_8245A418(cSearchMap& map, const sSearchPair& value);
extern void sub_82459618(sSearchQuery* pThis, int a);
extern char Vtbl_820ACC5C[];
extern char Vtbl_820AC910[];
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
    XL_cSearchQuery_BaseCtor_82426700(pThis);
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
    XL_cSearchQuery_BaseCtor_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACCFC;
    pThis->m_nQueryId = 0x800B;
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 2, 2);
    sub_82459618(pThis, 1);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_824252D0(sSearchQuery* pThis)
{
    XL_cSearchQuery_BaseCtor_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACCFC;
    pThis->m_nQueryId = 6;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 1, 2);
    SearchQueryAdd(pThis, 2, 1);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_82425858(sSearchQuery* pThis)
{
    XL_cSearchQuery_BaseCtor_82426700(pThis);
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
    XL_cSearchQuery_BaseCtor_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACD3C;
    pThis->m_nQueryId = 0xB;
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 2, 2);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_82425A40(sSearchQuery* pThis)
{
    XL_cSearchQuery_BaseCtor_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACCDC;
    pThis->m_nQueryId = 0xE;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 1, 1);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_82425DD8(sSearchQuery* pThis)
{
    XL_cSearchQuery_BaseCtor_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACCDC;
    pThis->m_nQueryId = 0x12;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 2, 2);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_82426480(sSearchQuery* pThis)
{
    XL_cSearchQuery_BaseCtor_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACD3C;
    pThis->m_nQueryId = 0xC;
    SearchQueryAdd(pThis, 0, 1);
    SearchQueryAdd(pThis, 1, 0);
    return pThis;
}

extern char Vtbl_820AC8F0[];

sSearchQuery* XL_cSearchQuery_Ctor_82426CD0(sSearchQuery* pThis)
{
    XL_cSearchQuery_BaseCtor_82426700(pThis);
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
    XL_cSearchQuery_BaseCtor_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820AC8F0;
    pThis->m_nQueryId = 0x11;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 2, 2);
    SearchQueryAdd(pThis, 3, 3);
    sub_82459618(pThis, 3);
    return pThis;
}

extern int sub_82744570();                                   // retail 82744570
extern void sub_82299000(...); // retail 82299000 SaveGameSpew: stripped debug-log stub (blr); args vary by caller
extern void sub_8244AFA8(void* pVec, unsigned nCount);       // retail 8244AFA8 (vector reserve)
extern void sub_8244AE30(void* pVec, void* pRefPtr);         // retail 8244AE30 (vector push_back of a reference pointer)
extern char* XL_SingletonInstance_82459910();                // retail 82459910
extern void* sub_8241E8A0(void* pOut, char* pSingleton, char* pSessionInfo); // retail 8241E8A0 (XL_cSessionInfo.cpp: builds a session reference from an 0x5C-byte entry)
extern const char g_szEndSearchSpecific_820AB950[];          // retail 820AB950 (L"End search for specific session")

// retail 82421AD8 - PROVISIONAL name: completion of a "search for specific session" (state at +0x2C != 0x3E5): clears the
// session vector (+0x48) and refills it from the results array (+0x24: {count, entries of 0x5C bytes}), then goes to state 2.
void XL_cSessionSearch_SpecificEnd_82421AD8(char* pThis)
{
    if (*(int*)(pThis + 0x2C) != 0x3E5)
    {
        if (sub_82744570() == 0)
        {
            sub_82299000(g_szEndSearchSpecific_820AB950);
            char* pVec = pThis + 0x48;
            unsigned* pBegin = *(unsigned**)(pVec + 4);
            unsigned* pEnd = *(unsigned**)(pVec + 8);
            if (pBegin != pEnd)
            {
                // (the original also emits an element-move loop that never runs because first == last)
                CallVirt0Range((int)pVec, pBegin, *(unsigned**)(pVec + 8));
                *(unsigned**)(pVec + 8) = pBegin;
            }
            sub_8244AFA8(pVec, **(unsigned**)(pThis + 0x24));
            unsigned nCount = **(unsigned**)(pThis + 0x24);
            if (nCount != 0)
            {
                int nOffset = 0;
                for (unsigned i = 0; i < nCount; ++i)
                {
                    char aTemp[16];
                    *(int*)(pThis + 0x58) = 0;
                    char* pEntry = (char*)*(unsigned*)(*(char**)(pThis + 0x24) + 4) + nOffset;
                    sub_8244AE30(pVec, sub_8241E8A0(aTemp, XL_SingletonInstance_82459910(), pEntry));
                    *(char**)aTemp = Vtbl_820ACE50;
                    sub_8245B938(aTemp);
                    nOffset += 0x5C;
                    nCount = **(unsigned**)(pThis + 0x24);
                }
            }
        }
        XL_SingletonInstance_82458CB8();
        *(int*)(pThis + 0x20) = 2;
    }
}

// retail 82421D38 - PROVISIONAL name: pFilters holds a vector (+0xC begin, +0x10 end) of 8-byte entries whose +4 is a filter object
// (virtual 6 = level, virtual 2 = is-context, virtual 1 = is-property, virtual 8 writes the property value). Counts the entries at
// or above nMinLevel, allocates the XUSER_CONTEXT (8 bytes) and XUSER_PROPERTY (0x18 bytes) arrays and fills them.
void XL_cSessionSearch_BuildFilters_82421D38(char* pFilters, WORD* pContextCount, void** ppContexts, WORD* pPropertyCount, void** ppProperties, int nMinLevel)
{
    typedef int (*tLevel)(void*);
    typedef char (*tIs)(void*);
    typedef void (*tWrite)(void*, void*);
    char* pEntry = *(char**)(pFilters + 0xC);
    *pContextCount = 0;
    *pPropertyCount = 0;
    if (*(char**)(pFilters + 0x10) != pEntry)
    {
        do
        {
            void* pObj = *(void**)(pEntry + 4);
            void** pVtbl = *(void***)pObj;
            if (((tLevel)pVtbl[6])(pObj) >= nMinLevel)
            {
                if (((tIs)(*(void***)pObj)[2])(pObj) != 0)
                    *pContextCount = *pContextCount + 1;
                if (((tIs)(*(void***)pObj)[1])(pObj) != 0)
                    *pPropertyCount = *pPropertyCount + 1;
            }
            pEntry += 8;
        } while (*(char**)(pFilters + 0x10) != pEntry);
    }
    if (*pContextCount != 0)
        *ppContexts = new((eMemType)0x40, __FILE__, 0x237) char[(unsigned)*pContextCount << 3];
    else
        *ppContexts = 0;
    if (*pPropertyCount != 0)
        *ppProperties = new((eMemType)0x40, __FILE__, 0x23C) char[(unsigned)*pPropertyCount * 0x18];
    else
        *ppProperties = 0;
    pEntry = *(char**)(pFilters + 0xC);
    int* pCtx = (int*)*ppContexts;
    int* pProp = (int*)*ppProperties;
    if (*(char**)(pFilters + 0x10) != pEntry)
    {
        do
        {
            char* pObj = *(char**)(pEntry + 4);
            if (((tLevel)(*(void***)pObj)[6])(pObj) >= nMinLevel)
            {
                if (((tIs)(*(void***)pObj)[2])(pObj) != 0)
                {
                    char* pF = *(char**)(pEntry + 4);
                    pCtx[0] = *(int*)(pF + 8);
                    pCtx[1] = *(int*)(pF + 0xC);
                    pCtx += 2;
                }
                if (((tIs)(*(void***)pObj)[1])(pObj) != 0)
                {
                    char* pF = *(char**)(pEntry + 4);
                    pProp[0] = *(int*)(pF + 0xC);
                    ((tWrite)(*(void***)pF)[8])(pF, pProp + 2);
                    pProp += 6;
                }
            }
            pEntry += 8;
        } while (*(char**)(pFilters + 0x10) != pEntry);
    }
}

sSearchQuery* XL_cSearchQuery_Ctor_82425AE8(sSearchQuery* pThis)
{
    XL_cSearchQuery_BaseCtor_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACD3C;
    pThis->m_nQueryId = 9;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 2, 3);
    SearchQueryAdd(pThis, 3, 4);
    SearchQueryAdd(pThis, 4, 5);
    SearchQueryAdd(pThis, 5, 2);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_82425C60(sSearchQuery* pThis)
{
    XL_cSearchQuery_BaseCtor_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820ACD3C;
    pThis->m_nQueryId = 0xD;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 2, 3);
    SearchQueryAdd(pThis, 3, 4);
    SearchQueryAdd(pThis, 4, 5);
    SearchQueryAdd(pThis, 5, 2);
    return pThis;
}

extern char Vtbl_820AC8F0[];

sSearchQuery* XL_cSearchQuery_Ctor_82426530(sSearchQuery* pThis)
{
    XL_cSearchQuery_BaseCtor_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820AC8F0;
    pThis->m_nQueryId = 3;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 2, 5);
    SearchQueryAdd(pThis, 3, 9);
    SearchQueryAdd(pThis, 4, 0xD);
    sub_82459618(pThis, 0);
    return pThis;
}

sSearchQuery* XL_cSearchQuery_Ctor_82426ED0(sSearchQuery* pThis)
{
    XL_cSearchQuery_BaseCtor_82426700(pThis);
    pThis->m_pVtbl = Vtbl_820AC8F0;
    pThis->m_nQueryId = 0x8001;
    SearchQueryAdd(pThis, 0, 0);
    SearchQueryAdd(pThis, 1, 1);
    SearchQueryAdd(pThis, 2, 2);
    SearchQueryAdd(pThis, 3, 3);
    SearchQueryAdd(pThis, 4, 4);
    SearchQueryAdd(pThis, 0xB, 0xB);
    SearchQueryAdd(pThis, 6, 6);
    SearchQueryAdd(pThis, 7, 7);
    SearchQueryAdd(pThis, 8, 8);
    SearchQueryAdd(pThis, 0xA, 0xA);
    SearchQueryAdd(pThis, 5, 5);
    SearchQueryAdd(pThis, 9, 9);
    sub_82459618(pThis, 0);
    return pThis;
}

extern void* cAllocator_Allocate_82457A68(void* pThis, unsigned n); // cAllocatorInstances.cpp

// retail 82426700 PROVISIONAL name: base ctor of the search query objects; sets the base vtable and builds two empty std::map<int,int> headers
// (sentinel node: left/parent/right at +0/+4/+8, color byte +0x14, isnil byte +0x15) at +0x14 and +0x20.
void XL_cSearchQuery_BaseCtor_82426700(sSearchQuery* pThis)
{
    pThis->m_pVtbl = Vtbl_820AC910;
    pThis->m_Unknown04 = 0;
    pThis->m_Unknown10 = false;
    char* pMapF = reinterpret_cast<char*>(&pThis->m_Forward);
    int* pHead = reinterpret_cast<int*>(cAllocator_Allocate_82457A68(pMapF + 1, 1));
    if (pHead)
        pHead[0] = 0;
    if (pHead + 1)
        pHead[1] = 0;
    if (pHead + 2)
        pHead[2] = 0;
    reinterpret_cast<char*>(pHead)[0x15] = 0;
    reinterpret_cast<char*>(pHead)[0x14] = 1;
    *reinterpret_cast<int**>(pMapF + 4) = pHead;
    reinterpret_cast<char*>(pHead)[0x15] = 1;
    pHead = *reinterpret_cast<int**>(pMapF + 4);
    pHead[1] = reinterpret_cast<int>(pHead);
    pHead = *reinterpret_cast<int**>(pMapF + 4);
    pHead[0] = reinterpret_cast<int>(pHead);
    pHead = *reinterpret_cast<int**>(pMapF + 4);
    pHead[2] = reinterpret_cast<int>(pHead);
    *reinterpret_cast<int*>(pMapF + 8) = 0;

    char* pMapR = reinterpret_cast<char*>(&pThis->m_Reverse);
    int* pHead2 = reinterpret_cast<int*>(cAllocator_Allocate_82457A68(pMapR + 1, 1));
    if (pHead2)
        pHead2[0] = 0;
    if (pHead2 + 1)
        pHead2[1] = 0;
    if (pHead2 + 2)
        pHead2[2] = 0;
    reinterpret_cast<char*>(pHead2)[0x14] = 1;
    reinterpret_cast<char*>(pHead2)[0x15] = 0;
    *reinterpret_cast<int**>(pMapR + 4) = pHead2;
    reinterpret_cast<char*>(pHead2)[0x15] = 1;
    pHead2 = *reinterpret_cast<int**>(pMapR + 4);
    pHead2[1] = reinterpret_cast<int>(pHead2);
    pHead2 = *reinterpret_cast<int**>(pMapR + 4);
    pHead2[0] = reinterpret_cast<int>(pHead2);
    pHead2 = *reinterpret_cast<int**>(pMapR + 4);
    pHead2[2] = reinterpret_cast<int>(pHead2);
    *reinterpret_cast<int*>(pMapR + 8) = 0;
}

// retail 82424068: vtable 820ACC5C slot 16 - writes a type-1 value record (tag byte 1, 32-bit value at +8) (PROVISIONAL name)
void XL_cSearchQueryInt_Slot16_82424068(char* pThis, char* pRecord)
{
    *(unsigned char*)pRecord = 1;
    *(int*)(pRecord + 8) = *(int*)(pThis + 0x10);
}

// retail 82424080: vtable 820ACC5C slot 17 - reads a type-1 value record back (PROVISIONAL name)
void XL_cSearchQueryInt_Slot17_82424080(char* pThis, char* pRecord)
{
    *(unsigned char*)(pThis + 8) = 1;
    *(int*)(pThis + 0x10) = *(int*)(pRecord + 8);
}

// retail 824240A8: vtable 820ACD3C slot 16 - writes a type-2 value record (tag byte 2, 64-bit value at +8) (PROVISIONAL name)
void XL_cSearchQueryInt64_Slot16_824240A8(char* pThis, char* pRecord)
{
    *(unsigned char*)pRecord = 2;
    *(unsigned __int64*)(pRecord + 8) = *(unsigned __int64*)(pThis + 0x10);
}

// retail 824240C0: vtable 820ACD3C slot 17 - reads a record's 64-bit value back (PROVISIONAL name; ORIGINAL BUG candidate: stores tag 1, not 2)
void XL_cSearchQueryInt64_Slot17_824240C0(char* pThis, char* pRecord)
{
    *(unsigned char*)(pThis + 8) = 1;
    *(unsigned __int64*)(pThis + 0x10) = *(unsigned __int64*)(pRecord + 8);
}

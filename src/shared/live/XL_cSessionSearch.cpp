// XL_cSessionSearch.cpp (raw-offset pass; the search class layout is not modelled).
// +0x0C state, +0x10 results buffer, +0x34 searching, +0x38 ref, +0x40/+0x44 buffers, +0x48 session vector.
#include <xtl.h>
#include <string.h>
#include <math.h>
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
void XL_cSessionSearch_End_82420F20(char* pThis);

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
        XL_cSessionSearch_End_82420F20(pBase - 0x6c);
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
    sSearchPair pair = { a, b };
    sub_8245A250(pThis->m_Forward, pair);
    pair.first = b;
    pair.second = a;
    sub_8245A418(pThis->m_Reverse, pair);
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

void XL_cSessionSearch_SpecificBegin_82421760(char* pThis);       // retail 82421760 (begin search for specific session)
extern void RefTree_Erase_824501A8(void* pTree, void* pRoot);    // retail 824501A8

// retail 82421510: PROVISIONAL name; specific-session search tick, called through a virtual base (pThis = object + 0x6C).
// State 0 begins, 1 ends; state 2 waits on the first pending entry (vector at -0x20/-0x1C) and then clears the result tree.
void XL_cSessionSearch_SpecificTick_82421510(char* pThis)
{
    unsigned int nState = *(unsigned int*)(pThis - 0x4C);
    if (nState == 0)
    {
        XL_cSessionSearch_SpecificBegin_82421760(pThis - 0x6C);
        return;
    }
    if (nState == 1)
    {
        XL_cSessionSearch_SpecificEnd_82421AD8(pThis - 0x6C);
        return;
    }
    if (nState >= 3)
        return;

    char* pBegin = *(char**)(pThis - 0x20);
    int nCount = (pBegin == 0) ? 0 : (*(int*)(pThis - 0x1C) - (int)pBegin) >> 3;
    if (nCount == 0)
    {
        *(unsigned int*)(pThis - 0x4C) = 0;
        *(int*)(pThis - 0x10) = *(int*)(pThis - 0x10) + 1;
    }

    char* pFirst = 0;
    pBegin = *(char**)(pThis - 0x20);
    nCount = (pBegin == 0) ? 0 : (*(int*)(pThis - 0x1C) - (int)pBegin) >> 3;
    if (nCount != 0)
        pFirst = *(char**)(pBegin + 4);

    bool bDone = false;
    if (pFirst != 0 && *(char*)(pFirst + 0x10) != 0)
    {
        int nResult = *(int*)(pFirst + 0x38);
        if (nResult == 1 || nResult == 3)
            bDone = true;
    }
    if (!bDone)
    {
        pBegin = *(char**)(pThis - 0x20);
        nCount = (pBegin == 0) ? 0 : (*(int*)(pThis - 0x1C) - (int)pBegin) >> 3;
        if (nCount == 0)
        {
            bDone = false;
        }
        else
        {
            pFirst = *(char**)(pBegin + 4);
            if (*(char*)(pFirst + 0x10) == 0)
            {
                unsigned int nWait = *(int*)(pThis - 0x14) + 1;
                *(unsigned int*)(pThis - 0x14) = nWait;
                bDone = (nWait > 0x708) || (*(char*)(pFirst + 0x11) != 0);
            }
            else
            {
                bDone = false;
            }
        }
        if (!bDone)
        {
            pBegin = *(char**)(pThis - 0x20);
            nCount = (pBegin == 0) ? 0 : (*(int*)(pThis - 0x1C) - (int)pBegin) >> 3;
            if (nCount == 0 || *(char*)(*(char**)(pBegin + 4) + 0x10) == 0)
                bDone = false;
            else
                bDone = !(0.0001f < *(float*)(*(char**)(pBegin + 4) + 0x14));
            if (!bDone)
                return;
        }
    }

    char* pTree = XL_SingletonInstance_82459910();
    RefTree_Erase_824501A8(pTree + 8, *(char**)(*(char**)(pTree + 0xC) + 4));
    char* pHead = *(char**)(pTree + 0xC);
    *(char**)(pHead + 4) = pHead;
    *(int*)(pTree + 0x10) = 0;
    **(char***)(pTree + 0xC) = pHead;
    *(char**)(pHead + 8) = pHead;
    *(unsigned int*)(pThis - 0x4C) = 0;
}

// retail 82421F80 - PROVISIONAL name: builds the 14 search-query objects (each ref-counted, held in an
// sRefPtr slot) and pushes a copy of each reference onto the list at +0x44.
extern char* XL_cSituation_PropertyBlock5_Ctor_82425EB0(char* pThis);
extern char* XL_cSituation_PropertyBlock_Ctor_82424DE0(char* pThis);
extern void sub_8244B230(void* pList, void* pRef); // list push_back of a ref
extern char* XL_cSearchQuery_Ctor_82425108(char* pThis);
extern char* XL_cSearchQuery_Ctor_82425218(char* pThis);
extern char* XL_cSearchQuery_Ctor_82425DD8(char* pThis);
extern char* XL_cSearchQuery_Ctor_82426480(char* pThis);
extern char* sub_82426100(char* pThis);
extern char* XL_cSearchQuery_Ctor_82425A40(char* pThis);
extern char* XL_cSearchQuery_Ctor_82425AE8(char* pThis);
extern char* XL_cSearchQuery_Ctor_82425C60(char* pThis);
extern char* XL_cSearchQuery_Ctor_82425858(char* pThis);
extern char* XL_cSearchQuery_Ctor_82425968(char* pThis);
extern char* sub_824253A8(char* pThis);
extern char Vtbl_820ACE54[];
extern char Vtbl_820ACC3C[];
extern char Vtbl_820ACCAC[];
extern char Vtbl_820ACD5C[];

// pushes a temporary copy of the ref held at pPtr (ptr value) onto the list, then releases the temporary
static void SessionSearch_PushRef(char* pThis, int nPtr)
{
    int aTmp[2];
    aTmp[1] = nPtr;
    if (nPtr != 0)
        ++*(int*)(nPtr + 4);
    sub_8244B230(pThis + 0x44, aTmp);
    aTmp[0] = (int)Vtbl_820ACE24;
    sub_8245B9B8(aTmp);
}

static void SessionSearch_SetSlot(char* pThis, int nOff, char* pObj)
{
    sub_8245B9B8(pThis + nOff);
    *(char**)(pThis + nOff + 4) = pObj;
    if (pObj != 0)
        ++*(int*)(pObj + 4);
}

#define SS_NEW(size, line) ((char*)new((eMemType)0, __FILE__, (line)) char[(size)])
#define SS_QUERY(off, line, ctor) \
    { char* q = SS_NEW(0x2c, line); if (q) q = ctor(q); SessionSearch_SetSlot(pThis, (off), q); }

char* XL_cSessionSearch_Construct_82421F80(char* pThis)
{
    *(int*)(pThis + 4) = 0;
    *(int*)(pThis + 0x48) = 0;
    *(int*)(pThis + 0x4C) = 0;
    *(int*)(pThis + 0x50) = 0;
    *(char**)(pThis + 0x54) = Vtbl_820ACE50;
    *(int*)(pThis + 0x58) = 0;
    *(char**)pThis = Vtbl_820ACE54;
    static const int aSlots[] = { 0x5C, 0x64, 0x6C, 0x74, 0x7C, 0x84, 0x8C, 0x94, 0x9C, 0xA4, 0xAC, 0xB4, 0xBC };
    for (int i = 0; i < 13; ++i)
    {
        *(char**)(pThis + aSlots[i]) = Vtbl_820ACE24;
        *(int*)(pThis + aSlots[i] + 4) = 0;
    }
    XL_cSituation_PropertyBlock5_Ctor_82425EB0(pThis + 0xC4);
    *(char**)(pThis + 0xEC) = Vtbl_820ACE24;
    *(int*)(pThis + 0xF0) = 0;
    XL_cSituation_PropertyBlock_Ctor_82424DE0(pThis + 0xF4);

    SS_QUERY(0x5C, 0x267, XL_cSearchQuery_Ctor_82425108);
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0x60));
    SS_QUERY(0x64, 0x269, XL_cSearchQuery_Ctor_82425218);
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0x68));

    char* pInt = SS_NEW(0x1c, 0x26c);
    if (pInt)
    {
        *(int*)(pInt + 4) = 0;
        *(char*)(pInt + 0x10) = 0;
        *(int*)(pInt + 0x14) = 0;
        *(char**)pInt = Vtbl_820ACC3C;
        *(int*)(pInt + 8) = 0x800a;
        *(int*)(pInt + 0x18) = 1;
    }
    SessionSearch_SetSlot(pThis, 0x6C, pInt);
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0x70));

    SS_QUERY(0x74, 0x26f, XL_cSearchQuery_Ctor_82425DD8);
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0x78));
    SS_QUERY(0x7C, 0x272, XL_cSearchQuery_Ctor_82426480);
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0x80));
    SS_QUERY(0x84, 0x274, sub_82426100);
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0x88));
    SS_QUERY(0xB4, 0x277, XL_cSearchQuery_Ctor_82425A40);
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0xB8));

    SS_QUERY(0x8C, 0x27a, XL_cSearchQuery_Ctor_82425AE8);
    SS_QUERY(0x94, 0x27b, XL_cSearchQuery_Ctor_82425C60);
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0x90));
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0x98));

    SS_QUERY(0x9C, 0x27f, XL_cSearchQuery_Ctor_82425858);
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0xA0));
    SS_QUERY(0xA4, 0x282, XL_cSearchQuery_Ctor_82425968);
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0xA8));

    char* pA = SS_NEW(0x14, 0x285);
    if (pA)
    {
        *(int*)(pA + 4) = 0;
        *(char*)(pA + 8) = 0;
        *(char**)pA = Vtbl_820ACCAC;
        *(int*)(pA + 0xC) = 0x1000000f;
    }
    SessionSearch_SetSlot(pThis, 0xAC, pA);
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0xB0));

    char* pB = SS_NEW(0x18, 0x288);
    if (pB)
    {
        *(int*)(pB + 4) = 0;
        *(char*)(pB + 8) = 0;
        *(char**)pB = Vtbl_820ACD5C;
        *(int*)(pB + 0xC) = 0x2000022e;
    }
    SessionSearch_SetSlot(pThis, 0xBC, pB);
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0xC0));

    for (int i = 0; i < 5; ++i)
        SessionSearch_PushRef(pThis, *(int*)(pThis + 0xC8 + i * 8));

    SS_QUERY(0xEC, 0x28e, sub_824253A8);
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0xF0));
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0xF8));
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0x100));
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0x108));
    SessionSearch_PushRef(pThis, *(int*)(pThis + 0x110));
    return pThis;
}
#undef SS_QUERY
#undef SS_NEW

extern int sub_82459798(void* pUnknown);

typedef char (*tSlotIsSet)(void*);
static __forceinline char SS_SlotIsSet(char* pSet, int nOff)
{
    void* pSlot = *(void**)(pSet + nOff);
    return ((tSlotIsSet)(*(void***)pSlot)[0x1C / 4])(pSlot);
}
static __forceinline int SS_SlotValue(char* pSet, int nOff)
{
    return sub_82459798(*(void**)(pSet + nOff));
}

// retail 82422C70 (PROVISIONAL name): scores a result entry (pArg, the entry being matched) against the query set pSet. Returns 0 when a
// required property differs, else 1; the weighted score (normalised by 22) is stored as a float at pSet+0x114.
char XL_cSessionSearch_ScoreMatch_82422C70(char* pSet, char* pArg)
{
    char bOk = 1;
    float* pScore = (float*)(pSet + 0x114);
    *pScore = 0.0f;
    if (SS_SlotIsSet(pSet, 0x60) != 0)
    {
        int n = SS_SlotValue(pSet, 0x60);
        bool b = (n == 1) || (n == 3);
        if (!b)
            *pScore = *pScore + 1.0f;
    }
    if (SS_SlotIsSet(pSet, 0x80) == 0 || SS_SlotIsSet(pSet, 0x88) == 0)
    {
        bOk = 0;
    }
    else
    {
        bool bCompare = true;
        if (*(char*)(pArg + 0x18) == 0)
        {
            // map lookup (lower_bound on key at slot +0xC) in the tree at slot +0x24
            char* pSlot = *(char**)(pSet + 0x80);
            char* pHead = *(char**)(pSlot + 0x24);
            char* pBest = pHead;
            char* pNode = *(char**)(pHead + 4);
            while (*(char*)(pNode + 0x15) == 0)
            {
                if (*(unsigned*)(pNode + 0xC) < *(unsigned*)(pSlot + 0xC))
                    pNode = *(char**)(pNode + 8);
                else
                {
                    pBest = pNode;
                    pNode = *(char**)pNode;
                }
            }
            char* pFound = pBest;
            if (pHead == pBest || *(unsigned*)(pSlot + 0xC) < *(unsigned*)(pBest + 0xC))
                pFound = pHead;
            if (*(int*)(pFound + 0x10) != 1)
            {
                *pScore = *pScore + 1.0f;
                bCompare = false;
            }
        }
        if (bCompare)
        {
            if (sub_82459798(*(void**)(pArg + 0x40)) != SS_SlotValue(pSet, 0x88))
                bOk = 0;
            else
                *pScore = *pScore + 1.0f;
        }
    }
    if (SS_SlotIsSet(pSet, 0x90) == 0 || SS_SlotIsSet(pSet, 0x98) == 0)
    {
        bOk = 0;
    }
    else
    {
        void* pA = *(void**)(pArg + 0x58);
        void* pB = *(void**)(pSet + 0x90);
        if (sub_82459798(pB) == sub_82459798(pA))
            *pScore = *pScore + 1.0f;
        else if (sub_82459798(pB) == 5 || sub_82459798(pA) == 5)
            *pScore = *pScore + 0.7f;
        else
            bOk = 0;
        pA = *(void**)(pArg + 0x50);
        pB = *(void**)(pSet + 0x98);
        if (sub_82459798(pB) == sub_82459798(pA))
            *pScore = *pScore + 1.0f;
        else if (sub_82459798(pB) == 5 || sub_82459798(pA) == 5)
            *pScore = *pScore + 0.7f;
        else
            bOk = 0;
    }
    if (SS_SlotIsSet(pSet, 0xA8) == 0)
    {
        bOk = 0;
    }
    else
    {
        void* pA = *(void**)(pArg + 0x68);
        void* pB = *(void**)(pSet + 0xA8);
        if (sub_82459798(pB) == sub_82459798(pA))
            *pScore = *pScore + 0.5f;
        else if (sub_82459798(pB) == 2 || sub_82459798(pA) == 2)
            *pScore = *pScore + 0.3f;
        else
            bOk = 0;
    }
    if (SS_SlotIsSet(pSet, 0xA0) == 0)
    {
        bOk = 0;
    }
    else
    {
        void* pA = *(void**)(pArg + 0x60);
        void* pB = *(void**)(pSet + 0xA0);
        if (sub_82459798(pB) == sub_82459798(pA))
            *pScore = *pScore + 1.0f;
        else if (sub_82459798(pB) == 3 || sub_82459798(pA) == 3)
            *pScore = *pScore + 0.7f;
        else
            bOk = 0;
    }
    if (SS_SlotIsSet(pSet, 0xC0) == 0)
    {
        bOk = 0;
    }
    else
    {
        __int64 nTheirs = *(__int64*)(*(char**)(pArg + 0x78) + 0x10);
        __int64 nOurs = *(__int64*)(*(char**)(pSet + 0xC0) + 0x10);
        if (nOurs != nTheirs)
            bOk = 0;
        double dOurs = (float)(double)(unsigned __int64)nOurs;
        double dTheirs = (float)(double)(unsigned __int64)nTheirs;
        double dScore = -((double)(float)fabs((double)(float)(dOurs - dTheirs)) * 0.05000000074505806 - 1.0);
        if (dScore <= 1.0)
        {
            if (dScore < 0.0)
                dScore = 0.0;
            *pScore = (float)(dScore * 0.5 + (double)*pScore);
        }
        else
            *pScore = (float)(1.0 * 0.5 + (double)*pScore);
    }
    if (SS_SlotIsSet(pSet, 0x78) == 0)
    {
        bOk = 0;
    }
    else if (sub_82459798(*(void**)(pSet + 0x78)) != sub_82459798(*(void**)(pArg + 0x38)))
        bOk = 0;
    else
        *pScore = *pScore + 6.0f;
    if (SS_SlotIsSet(pSet, 0xB8) != 0 && sub_82459798(*(void**)(pSet + 0xB8)) == sub_82459798(*(void**)(pArg + 0x48)))
        *pScore = *pScore + 10.0f;
    else
        bOk = 0;
    *pScore = *pScore * 0.045454547f;
    return bOk;
}
extern char g_b82DE293D;                                      // retail 82DE293D
extern const char g_szEndSearch_820AB8D8[];                   // retail 820AB8D8 (L"End search for session")

// retail 82420F20 - PROVISIONAL name: completion of a session search (state at +0x18 != 0x3E5). Builds one query-set object (0x118
// bytes, XL_cSessionSearch_Construct_82421F80) per result entry (0x5C bytes, array at *(+0x10)+4, count at **(+0x10)), copies the
// entry in, patches matching context/property filters from the entry, and appends the session reference to the vector at +0x48.
void XL_cSessionSearch_End_82420F20(char* pThis)
{
    typedef char (*tIs)(void*);
    typedef void (*tWrite)(void*, void*);
    if (*(int*)(pThis + 0x18) != 0x3E5)
    {
        if (sub_82744570() != 0)
        {
            XL_SingletonInstance_82458CB8();
            *(int*)(pThis + 0xC) = 1;
            return;
        }
        sub_82299000(g_szEndSearch_820AB8D8);
        unsigned nIndex = 0;
        if (**(unsigned**)(pThis + 0x10) != 0)
        {
            int nOffset = 0;
            do
            {
                char* pSet = (char*)new((eMemType)0, __FILE__, 0xC1) char[0x118];
                if (pSet)
                    pSet = XL_cSessionSearch_Construct_82421F80(pSet);
                int aRef[2];
                aRef[1] = (int)pSet;
                aRef[0] = (int)Vtbl_820ACE24;
                if (pSet)
                    ++*(int*)(pSet + 4);
                char* pEntry = *(char**)(*(char**)(pThis + 0x10) + 4) + nOffset;
                memcpy(pSet + 8, pEntry, 0x3C);

                unsigned nProps = 0;
                if (*(unsigned*)(pEntry + 0x50) != 0)
                {
                    int nPropOff = 0;
                    do
                    {
                        char* pFilter = *(char**)(pSet + 0x48);
                        int* pProp = (int*)(nPropOff + *(char**)(pEntry + 0x58));
                        while (*(char**)(pSet + 0x4C) != pFilter)
                        {
                            void* pObj = *(void**)(pFilter + 4);
                            if (((tIs)(*(void***)pObj)[2])(pObj) != 0 && *(int*)((char*)pObj + 8) == pProp[0])
                            {
                                *((char*)pObj + 0x10) = 1;
                                *(int*)((char*)pObj + 8) = pProp[0];
                                *(int*)((char*)pObj + 0xC) = pProp[1];
                            }
                            pFilter += 8;
                        }
                        ++nProps;
                        nPropOff += 8;
                    } while (nProps < *(unsigned*)(pEntry + 0x50));
                }

                unsigned nCtx = 0;
                if (*(unsigned*)(pEntry + 0x4C) != 0)
                {
                    int nCtxOff = 0;
                    do
                    {
                        char* pFilter = *(char**)(pSet + 0x48);
                        int* pCtx = (int*)(nCtxOff + *(char**)(pEntry + 0x54));
                        while (*(char**)(pSet + 0x4C) != pFilter)
                        {
                            void* pObj = *(void**)(pFilter + 4);
                            if (((tIs)(*(void***)pObj)[1])(pObj) != 0 && ((int*)pObj)[3] == pCtx[0])
                            {
                                *((char*)pObj + 8) = 1;
                                ((int*)pObj)[3] = pCtx[0];
                                ((tWrite)(*(void***)pObj)[9])(pObj, pCtx + 2);
                            }
                            pFilter += 8;
                        }
                        ++nCtx;
                        nCtxOff += 0x18;
                    } while (nCtx < *(unsigned*)(pEntry + 0x4C));
                }

                char bMatch = XL_cSessionSearch_ScoreMatch_82422C70(pSet, *(char**)(pThis + 0x3C));
                if (g_b82DE293D == 0 || bMatch != 0)
                {
                    char* pSrc = *(char**)(pThis + 0x10);
                    char aTemp[16];
                    char* pSessionRef = *(char**)((char*)sub_8241E8A0(aTemp, XL_SingletonInstance_82459910(), *(char**)(pSrc + 4) + nOffset) + 4);
                    sub_8245B938(pSet + 0x54);
                    if (pSessionRef == 0)
                        *(int*)(pSet + 0x58) = 0;
                    else
                    {
                        *(char**)(pSet + 0x58) = pSessionRef;
                        ++*(int*)(pSessionRef + 8);
                    }
                    sub_8245B938(aTemp);
                    sub_8244B230(pThis + 0x48, aRef);
                }
                sub_8245B9B8(aRef);
                ++nIndex;
                nOffset += 0x5C;
            } while (nIndex < **(unsigned**)(pThis + 0x10));
        }
        sub_8245B710(*(void**)(pThis + 0x4C), *(void**)(pThis + 0x50), (*(int*)(pThis + 0x50) - *(int*)(pThis + 0x4C)) >> 3, false);
        int nRetry = *(int*)(pThis + 0x34);
        *(int*)(pThis + 0x34) = nRetry + 1;
        if (nRetry == 3)
        {
            XL_SingletonInstance_82458CB8();
            *(int*)(pThis + 0xC) = 4;
        }
        else
            *(int*)(pThis + 0xC) = 2;
    }
}

extern char* sub_82458B88();                                  // retail 82458B88 (singleton: known-session list at +0x48..+0x4C, stride 0xD4)
extern char* sub_824594D0();                                  // retail 824594D0 (cMonitorPlayer singleton: player list at +0x7C..+0x80, stride 0xB0)
extern void sub_824371D8(char* pMonitor, unsigned long long nXuid); // retail 824371D8 Live::cMonitorPlayer::StartMonitoring
extern DWORD sub_8292B1A8(unsigned long long nSessionId, DWORD nUser, DWORD* pSize, void* pResults, void* pOverlapped); // XSessionSearchByID
extern const char g_szBeginSearchSpecific_820AB908[];         // retail 820AB908 (L"Begin search for specific session")

// retail 82421760 - PROVISIONAL name: start of a "search for specific session": resolves the session id (+0x10) through the known
// session list / cMonitorPlayer list when flag +0x5C bit 0 is set, then issues XSessionSearchByID into a buffer at +0x24
// (size at +0x28, starting at 0x4000 and doubled while the call reports ERROR_INSUFFICIENT_BUFFER), overlapped at +0x2C.
void XL_cSessionSearch_SpecificBegin_82421760(char* pThis)
{
    if (*(char*)(XL_SingletonInstance_82458CB8() + 4) != 0)
        return;
    XL_SingletonInstance_82458CB8();
    if (sub_82418938(sub_823C65A0()) != 2)
    {
        XL_SingletonInstance_82458CB8();
        *(int*)(pThis + 0x20) = 2;
        return;
    }
    DWORD nUser = *(DWORD*)(sub_823C65A0() + 0x10);
    unsigned long long uXuid = *(unsigned long long*)(pThis + 0x10);
    if ((*(unsigned*)(pThis + 0x5C) & 1) == 1)
    {
        char* pEntry = *(char**)(sub_82458B88() + 0x48);
        while (*(char**)(sub_82458B88() + 0x4C) != pEntry)
        {
            if (*(unsigned long long*)(pEntry + 6) == *(unsigned long long*)(pThis + 0x18))
            {
                // ORIGINAL BUG: only replaces the id when the entry's id is non-zero (compare against an all-zero buffer)
                if (*(unsigned long long*)(pEntry + 0x22) != 0)
                    uXuid = *(unsigned long long*)(pEntry + 0x22);
                break;
            }
            pEntry += 0xD4;
        }
        if (*(char**)(sub_82458B88() + 0x4C) == pEntry)
        {
            unsigned long long uKey = *(unsigned long long*)(pThis + 0x18);
            // ORIGINAL BUG: compares the (+0x60 == 0) boolean against the 64-bit key
            if ((unsigned long long)(*(unsigned long long*)(pThis + 0x60) == 0) != uKey)
            {
                sub_824371D8(sub_824594D0(), uKey);
                *(unsigned long long*)(pThis + 0x60) = *(unsigned long long*)(pThis + 0x18);
            }
            char* pPlayer = *(char**)(sub_824594D0() + 0x7C);
            while (*(char**)(sub_824594D0() + 0x80) != pPlayer)
            {
                if (*(unsigned long long*)(pPlayer + 4) == *(unsigned long long*)(pThis + 0x18))
                {
                    if ((*(unsigned*)(pPlayer + 0xC) & 1) != 0 && *(int*)(pPlayer + 0x18) == 0x4D5307DC)
                    {
                        bool bAny = false;
                        for (unsigned i = 0; i < 8; ++i)
                        {
                            if (*(char*)(pPlayer + 0x10 + i) != 0)
                            {
                                bAny = true;
                                break;
                            }
                        }
                        if (bAny)
                            uXuid = *(unsigned long long*)(pPlayer + 0x10);
                    }
                    break;
                }
                pPlayer += 0xB0;
            }
        }
    }
    sub_82299000(g_szBeginSearchSpecific_820AB908);
    DWORD* pSize = (DWORD*)(pThis + 0x28);
    *pSize = 0x4000;
    for (;;)
    {
        if (*(int*)(pThis + 0x24) != 0)
        {
            Fun_Runtime::cMemoryBlock freeBlock((void*)*(int*)(pThis + 0x24), (Fun_Runtime::eMemCtorType)0);
            freeBlock.Deallocate();
            *(int*)(pThis + 0x24) = 0;
        }
        Fun_Runtime::cMemoryBlock block(Fun_Runtime::cMemoryAttributes_Contiguous(*pSize, 0x10, (eMemType)0x40, 0x53));
        if (block.Attributes().MemoryPool() == Fun_Runtime::eMemoryPool_ContiguousPhysical)
            block.AllocatePhysical();
        else
            block.Allocate();
        *(int*)(pThis + 0x24) = (int)((char*)block.MemoryUser() + 0x18);
        for (int i = 0; i < 7; ++i)
            *(int*)(pThis + 0x2C + i * 4) = 0;
        DWORD nPrev = *pSize;
        DWORD r = sub_8292B1A8(uXuid, nUser, pSize, *(void**)(pThis + 0x24), pThis + 0x2C);
        if (r == 0 || r == 0x3E5)
        {
            *(int*)(pThis + 0x20) = 1;
            return;
        }
        if (r != 0x7A && *pSize <= nPrev)
            break;
        if (*pSize < nPrev)
            *pSize = *pSize << 1;
    }
    XL_SingletonInstance_82458CB8();
    *(int*)(pThis + 0x20) = 2;
}

extern int Linear_82418260(int p0);

// retail 82422AE0 - PROVISIONAL name: destructor body of the query-set object built by XL_cSessionSearch_Construct_82421F80.
void XL_cSessionSearch_DtorBody_82422AE0(char* pThis)
{
    Linear_82418260((int)(pThis + 0xF4));
    *(char**)(pThis + 0xEC) = Vtbl_820ACE24;
    sub_8245B9B8(pThis + 0xEC);
    char* pSlot = pThis + 0xEC;
    for (int i = 4; i > -1; --i)
    {
        pSlot -= 8;
        *(char**)pSlot = Vtbl_820ACE24;
        sub_8245B9B8(pSlot);
    }
    static const int aSlots[] = { 0xBC, 0xB4, 0xAC, 0xA4, 0x9C, 0x94, 0x8C, 0x84, 0x7C, 0x74, 0x6C, 0x64, 0x5C };
    for (int i = 0; i < 13; ++i)
    {
        *(char**)(pThis + aSlots[i]) = Vtbl_820ACE24;
        sub_8245B9B8(pThis + aSlots[i]);
    }
    *(char**)(pThis + 0x54) = Vtbl_820ACE50;
    sub_8245B938(pThis + 0x54);
    VectorTidy_8267E1E0(pThis + 0x44);
    *(char**)pThis = Vtbl_820E5958;
}

// retail 824231C8 - PROVISIONAL name: second query-set builder (12 ref-counted query slots at +0x1C..+0x74, list at +8).
extern char Vtbl_820ACE64[];
extern char Vtbl_820ACC7C[];
extern void sub_824596D0(int nArg);
extern void sub_82553D98();
extern int sub_82554058();
extern void sub_82459618(int nArg, char bFlag);
extern int g_Unknown_82BA9C6C;
extern unsigned int g_Unknown_82DE25DC;
extern char g_Unknown_82DE3F9A;

static void SessionSearch_PushRefList8(char* pThis, int nPtr)
{
    int aTmp[2];
    aTmp[1] = nPtr;
    if (nPtr != 0)
        ++*(int*)(nPtr + 4);
    sub_8244B230(pThis + 8, aTmp);
    aTmp[0] = (int)Vtbl_820ACE24;
    sub_8245B9B8(aTmp);
}

#define SS2_NEW(size, line) ((char*)new((eMemType)0, __FILE__, (line)) char[(size)])
#define SS2_QUERY(off, line, ctor) \
    { char* q = SS2_NEW(0x2c, line); if (q) q = ctor(q); SessionSearch_SetSlot(pThis, (off), q); \
      SessionSearch_PushRefList8(pThis, *(int*)(pThis + (off) + 4)); }

char* XL_cSessionSearch_Construct_824231C8(char* pThis)
{
    *(int*)(pThis + 4) = 0;
    *(int*)(pThis + 0xC) = 0;
    *(int*)(pThis + 0x10) = 0;
    *(int*)(pThis + 0x14) = 0;
    *(char**)pThis = Vtbl_820ACE64;
    for (int nOff = 0x1C; nOff <= 0x74; nOff += 8)
    {
        *(char**)(pThis + nOff) = Vtbl_820ACE24;
        *(int*)(pThis + nOff + 4) = 0;
    }
    XL_cSituation_PropertyBlock_Ctor_82424DE0(pThis + 0x7C);

    SS2_QUERY(0x1C, 0x39c, XL_cSearchQuery_Ctor_82425218);

    char* pA = SS2_NEW(0x1c, 0x39e);
    if (pA)
    {
        *(int*)(pA + 4) = 0;
        *(char*)(pA + 0x10) = 0;
        *(int*)(pA + 0x14) = 0;
        *(char**)pA = Vtbl_820ACC3C;
        *(int*)(pA + 8) = 0x800a;
        *(int*)(pA + 0x18) = 1;
    }
    SessionSearch_SetSlot(pThis, 0x24, pA);
    SessionSearch_PushRefList8(pThis, *(int*)(pThis + 0x28));

    char* pB = SS2_NEW(0x14, 0x3a0);
    if (pB)
    {
        *(int*)(pB + 4) = 0;
        *(char*)(pB + 8) = 0;
        *(char**)pB = Vtbl_820ACC7C;
        *(int*)(pB + 0xC) = 0x10000010;
    }
    SessionSearch_SetSlot(pThis, 0x2C, pB);
    SessionSearch_PushRefList8(pThis, *(int*)(pThis + 0x30));

    SS2_QUERY(0x34, 0x3a2, XL_cSearchQuery_Ctor_82425DD8);
    SS2_QUERY(0x3C, 0x3a5, sub_82426100);
    SS2_QUERY(0x44, 0x3a7, XL_cSearchQuery_Ctor_82425A40);
    SS2_QUERY(0x54, 0x3a9, XL_cSearchQuery_Ctor_82425C60);
    SS2_QUERY(0x4C, 0x3ab, XL_cSearchQuery_Ctor_82425AE8);
    SS2_QUERY(0x5C, 0x3ad, XL_cSearchQuery_Ctor_82425858);
    SS2_QUERY(0x64, 0x3af, XL_cSearchQuery_Ctor_82425968);

    char* pC = SS2_NEW(0x14, 0x3b1);
    if (pC)
    {
        *(int*)(pC + 4) = 0;
        *(char*)(pC + 8) = 0;
        *(char**)pC = Vtbl_820ACCAC;
        *(int*)(pC + 0xC) = 0x1000000f;
    }
    SessionSearch_SetSlot(pThis, 0x6C, pC);
    SessionSearch_PushRefList8(pThis, *(int*)(pThis + 0x70));

    char* pD = SS2_NEW(0x18, 0x3b3);
    if (pD)
    {
        *(int*)(pD + 4) = 0;
        *(char*)(pD + 8) = 0;
        *(char**)pD = Vtbl_820ACD5C;
        *(int*)(pD + 0xC) = 0x2000022e;
    }
    SessionSearch_SetSlot(pThis, 0x74, pD);
    SessionSearch_PushRefList8(pThis, *(int*)(pThis + 0x78));

    SessionSearch_PushRefList8(pThis, *(int*)(pThis + 0x80));
    SessionSearch_PushRefList8(pThis, *(int*)(pThis + 0x88));
    SessionSearch_PushRefList8(pThis, *(int*)(pThis + 0x90));
    SessionSearch_PushRefList8(pThis, *(int*)(pThis + 0x98));

    if (g_Unknown_82BA9C6C != 0x10)
        sub_824596D0(*(int*)(pThis + 0x40));
    sub_82553D98();
    int nVal = sub_82554058();
    int pQ = *(int*)(pThis + 0x30);
    *(unsigned int*)(pQ + 0x10) = ((unsigned int)nVal << 16) | 0x8000000u | (g_Unknown_82DE25DC & 0xFFFF);
    char bFlag = (g_Unknown_82DE3F9A == 0);
    *(char*)(pQ + 8) = 1;
    sub_82459618(*(int*)(pThis + 0x48), bFlag);
    return pThis;
}
#undef SS2_QUERY
#undef SS2_NEW

// retail 824277F8 - PROVISIONAL name: per-frame update; throttles sign-in refresh (0.2 s) and result requery (11 s), then Process.
extern int sub_827438A0(long long* pCounter);
extern void sub_82427910(char* pThis);
extern char g_Unknown_82DE293E;
extern float g_Unknown_82DE2670;

void XL_cSessionSearch_Update_824277F8(char* pThis)
{
    long long nNow;
    if (g_Unknown_82DE293E != 0)
        return;
    sub_827438A0(&nNow);
    if (sub_82418938(sub_823C65A0()) == 0)
        return;
    float fScale;
    if (*(long long*)(pThis + 0x170) != 0)
    {
        float fDelta = (float)(double)(unsigned __int64)(nNow - *(long long*)(pThis + 0x170));
        fScale = g_Unknown_82DE2670;
        if (!(fDelta * fScale > 0.2f))
            goto SkipRefresh;
    }
    sub_82427910(pThis);
    fScale = g_Unknown_82DE2670;
    *(long long*)(pThis + 0x170) = nNow;
SkipRefresh:
    bool bIdle = true;
    if (*(int*)(pThis + 4) != 0 || *(int*)(pThis + 0x1C) != 0)
        bIdle = false;
    if (bIdle)
    {
        if (*(long long*)(pThis + 0x168) == 0 ||
            (float)(double)(unsigned __int64)(nNow - *(long long*)(pThis + 0x168)) * fScale > 11.0f)
        {
            int nCount = *(int*)(pThis + 0xC);
            if (nCount != 0)
                nCount = (*(int*)(pThis + 0x10) - nCount) >> 3;
            *(int*)(pThis + 4) = nCount;
            *(long long*)(pThis + 0x168) = nNow;
        }
    }
    XL_cSessionSearch_Process_82423DF0(pThis);
}

// retail 82459AA0: XL_cSessionSearch vtable 820ACE6C slot 8 (PROVISIONAL name): calls the bound handler on its virtual base.
void XL_cSessionSearch_Slot8_82459AA0(const char* pThis)
{
    const char* pObject = *(const char* const*)(pThis + 4);
    int nAdjust = *(const int*)(*(const char* const*)(pObject + 0xC) + *(const int*)(pThis + 0x14));
    (*(void (**)(const char*))(pThis + 0xC))(pObject + *(const int*)(pThis + 0x10) + nAdjust + 0xC);
}

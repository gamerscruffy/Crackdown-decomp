#include "activitymanager/cActivityManager.h"
// z:\rtw\depts\prog\libraries\shared\activitymanager\cResourceHelper.cpp (raw-offset pass)

int cResourceHelper_RequestResources_82132610(char* pThis);
extern int g_n830747B4; // retail 830747B4 (key passed to the sub-object's vtbl+4)

// retail 82132610: PROVISIONAL name; unless flag bit 1 of the byte at +0xBB is set, requests resource type 0x1E through
// virtual slot +0x78 and polls the sub-object at +0x34 (vtbl+4); when that reports ready, clears the field at +0x178.
// Returns the slot's result, or 1 when the flag was set.
int cResourceHelper_RequestResources_82132610(char* pThis)
{
    int nResult = 1;
    if ((*(unsigned char*)(pThis + 0xBB) & 2) == 0)
    {
        void** pVtbl = *(void***)pThis;
        nResult = ((int (*)(void*, int))pVtbl[0x78 / 4])(pThis, 0x1E);
        void* pSub = pThis + 0x34;
        void** pSubVtbl = *(void***)pSub;
        char cReady = ((char (*)(void*, int))pSubVtbl[1])(pSub, g_n830747B4);
        if (cReady != 0)
        {
            *(int*)(pThis + 0x178) = 0;
        }
    }
    return nResult;
}

// retail 821327D8: PROVISIONAL name; polls the resource state (vtbl+4 with key 0x1E) of the sub-object at +0x98+0x18
void cResourceHelper_Update_821327D8(char* pThis)
{
    if (*(char**)(pThis + 0x98) != 0)
    {
        void** pSub = (void**)(*(char**)(pThis + 0x98) + 0x18);
        void** pVtbl = (void**)*pSub;
        unsigned int nState = ((unsigned int (*)(void*, int))pVtbl[1])(pSub, 0x1E);
        switch (nState)
        {
        case 0:
            cResourceHelper_RequestResources_82132610(pThis);
            return;
        case 6:
        case 7:
        case 8:
            ((void (*)(void*, int, int))pVtbl[0])(pSub, 0x1E, 0);
            return;
        default:
            break;
        }
    }
}

// retail 82132538: PROVISIONAL name; if virtual slot +0x100 says the helper is usable, requests the 0x1E resources
// (flag bit 1 of +0xBB clear, parameter flag bit 1 set) and, unless the net/session globals veto it and the parameter
// has flag bit 2 clear, polls the key-1 resources. Returns 1 when usable (0 when vetoed or unusable).
extern char* g_pUnknown82D98EE4; // retail 82D98EE4
extern void* g_p82DE3EA8;        // retail 82DE3EA8
void cResourceHelper_Update_821328A8(char* pThis);

int cResourceHelper_Unknown_82132538(char* pThis, char* pParam)
{
    int nResult = 0;
    void** pVtbl = *(void***)pThis;
    char cUsable = ((char (*)(void*))pVtbl[0x100 / 4])(pThis);
    if (cUsable != 0)
    {
        if ((*(unsigned char*)(pThis + 0xBB) & 2) == 0 && (*(unsigned char*)(pParam + 0x88) & 2) != 0)
        {
            cResourceHelper_Update_821327D8(pThis);
        }
        bool bVeto = (g_pUnknown82D98EE4 != 0 && g_p82DE3EA8 == 0);
        if (bVeto && (*(unsigned char*)(pParam + 0x88) & 4) == 0)
        {
            return 0;
        }
        if ((*(unsigned char*)(pThis + 0xBB) & 1) == 0)
        {
            cResourceHelper_Update_821328A8(pThis);
        }
        nResult = 1;
    }
    return nResult;
}

char cResourceHelper_Unknown_821326B0(char* pThis);

// retail 821328A8: PROVISIONAL name; same as _Update_821327D8 but polls resource key 1 and requests via 821326B0
void cResourceHelper_Update_821328A8(char* pThis)
{
    if (*(char**)(pThis + 0x98) != 0)
    {
        void** pSub = (void**)(*(char**)(pThis + 0x98) + 0x18);
        void** pVtbl = (void**)*pSub;
        unsigned int nState = ((unsigned int (*)(void*, int))pVtbl[1])(pSub, 1);
        switch (nState)
        {
        case 0:
            cResourceHelper_Unknown_821326B0(pThis);
            return;
        case 6:
        case 7:
        case 8:
            ((void (*)(void*, int, int))pVtbl[0])(pSub, 1, 0);
            return;
        default:
            break;
        }
    }
}

extern char g_Vtbl_8207B734[]; // retail 8207B734: vtable of the stack link record (see cActivityManager::Unknown82131278)
extern void sub_8252D768(void* pList, void* pWhere, void* pRecord); // retail 8252D768 (list insert)
extern char g_List82DE6D20[];  // retail 82DE6D20: list whose +4 is the sentinel node

// retail 82132D20: PROVISIONAL name; first call only (flag +0x2C1): inserts the helper into the global list at 82DE6D20
// at its first node, holding a stack link record in the member ring at +0x24 for the duration.
void cResourceHelper_Unknown_82132D20(char* pThis)
{
    if (*(char*)(pThis + 0x2C1) == 0)
    {
        struct sRecord
        {
            void* m_pVtbl;  // +0x00
            char* m_pNext;  // +0x04
            char* m_pLink;  // +0x08
            char* m_pNode;  // +0x0C
        } rec;
        char* pNode = pThis + 0x20;
        *(char*)(pThis + 0x2C1) = 1;
        rec.m_pNode = pNode;
        rec.m_pVtbl = g_Vtbl_8207B734;
        if (pNode != 0)
        {
            char* pLink = pNode + 4;
            rec.m_pLink = pLink;
            rec.m_pNext = *(char**)(pLink + 4);
            *(void**)(pLink + 4) = &rec;
            *(void**)(rec.m_pNext + 8) = &rec;
        }
        sub_8252D768(g_List82DE6D20, **(void***)(g_List82DE6D20 + 4), &rec);
        if (rec.m_pNode != 0)
        {
            *(char**)(rec.m_pLink + 4) = rec.m_pNext;
            *(char**)(rec.m_pNext + 8) = rec.m_pLink;
        }
    }
}

extern void** sub_821CFDC0(void* pResult, void* pList, void* pNode); // retail 821CFDC0 (std::list erase, returns the iterator after the erased node)

// retail 82132DD0: PROVISIONAL name; walks the global list at 82DE6D20 handling at most 2 helpers (and looking at no more
// than 49 nodes): each null-member node is erased; a helper whose 821326B0 succeeds gets its +0x2C1 flag cleared and is
// erased. ORIGINAL BUG: after an erase the loop still steps to the next node, so the node following an erased one is skipped.
void cResourceHelper_Unknown_82132DD0()
{
    unsigned short nHandled = 0;
    unsigned short nVisited = 0;
    char* pList = g_List82DE6D20;
    char* pEnd = *(char**)(pList + 4);
    char* pNode = *(char**)pEnd;
    while (pNode != pEnd && nHandled < 3 && nVisited < 0x32)
    {
        char* pMember = *(char**)(pNode + 0x14);
        char* pHelper = pMember ? pMember - 0x20 : 0;
        char aResult[8];
        ++nVisited;
        if (pHelper == 0)
        {
            pNode = (char*)*sub_821CFDC0(aResult, pList, pNode);
        }
        else if (cResourceHelper_Unknown_821326B0(pHelper) != 0)
        {
            ++nHandled;
            *(char*)(pHelper + 0x2C1) = 0;
            pNode = (char*)*sub_821CFDC0(aResult, pList, pNode);
        }
        pNode = *(char**)pNode;
        pEnd = *(char**)(pList + 4);
    }
}

extern int g_n8309820C;   // retail 8309820C (key passed to the sub-object's vtbl+4)
extern int g_n82E523D4;   // retail 82E523D4 (second key)
extern void* g_p82DE4498; // retail 82DE4498
extern char g_b82DE233C;  // retail 82DE233C: set once the first-use virtual (+0x1C) has run
extern char sub_82605F08(void* pObject, float fDistance, void* pPosition); // retail 82605F08
int cResourceHelper_Unknown_8213CD38(char* pThis);

// retail 821326B0: PROVISIONAL name; unless flag bit 0 of +0xBB is set: when the sub-object at +0x34 reports ready for
// 8309820C and the position (virtual slot 3 of the member at +0x20) is not within 5.0 of the object at 82DE4498, queues the
// helper into the global list (once, via 82132D20, after the first-use virtual +0x1C if the 82E523D4 key is ready);
// otherwise hands off to 8213CD38. Returns the result of the first-use virtual (0 when it did not run).
char cResourceHelper_Unknown_821326B0(char* pThis)
{
    char cResult = 0;
    if ((*(unsigned char*)(pThis + 0xBB) & 1) != 0)
    {
        return cResult;
    }
    void* pSub = pThis + 0x34;
    void** pSubVtbl = *(void***)pSub;
    if (((char (*)(void*, int))pSubVtbl[1])(pSub, g_n8309820C) != 0)
    {
        char aPosition[16];
        void* pMember = pThis + 0x20;
        void** pMemberVtbl = *(void***)pMember;
        void* pPosition = ((void* (*)(void*, void*))pMemberVtbl[0xC / 4])(aPosition, pMember);
        if (sub_82605F08(g_p82DE4498, 5.0f, pPosition) == 0)
        {
            if (g_b82DE233C == 0)
            {
                void** pVtbl2 = *(void***)pSub;
                if (((char (*)(void*, int))pVtbl2[1])(pSub, g_n82E523D4) != 0)
                {
                    void** pThisVtbl = *(void***)pThis;
                    cResult = ((char (*)(void*))pThisVtbl[0x1C / 4])(pThis);
                    g_b82DE233C = 1;
                }
            }
            if (cResult == 0)
            {
                cResourceHelper_Unknown_82132D20(pThis);
            }
            return cResult;
        }
    }
    cResourceHelper_Unknown_8213CD38(pThis);
    return cResult;
}

extern char sub_8213D4D0(void* pObject, float* pBounds, int nUnknown);  // retail 8213D4D0
extern char sub_8213D8A0(float* pOutMatrix, void* pObject, float* pBounds); // retail 8213D8A0
extern char sub_8213D0C8(int nMember, void* pObject, float* pBounds);   // retail 8213D0C8

char sub_8213CF08(char* pThis); // retail 8213CF08, defined below

// retail 8213CD38: PROVISIONAL name; places the helper once the position check passes. Asks the object (virtual +0x268)
// for its 8-float bounds, then either (no value at +0xE0) builds an identity placement and applies it through virtual
// +0xAC, or (value at +0xE0) registers the helper with the activity manager (82131278) and calls virtual +0x68. Falls
// through to virtual +0x1C unless the placement succeeded.
int cResourceHelper_Unknown_8213CD38(char* pThis)
{
    char cOk = 0;
    if (sub_8213CF08(pThis) != 0)
    {
        void** pVtbl = *(void***)pThis;
        float aBounds[8];
        for (int i = 0; i < 8; ++i)
        {
            aBounds[i] = 0.0f;
        }
        ((void (*)(void*, float*))pVtbl[0x268 / 4])(pThis, aBounds);
        int nMember = *(int*)(pThis + 0xE0);
        void* (*pfnGet150)(void*) = (void* (*)(void*))pVtbl[0x150 / 4];
        if (nMember == 0)
        {
            cOk = sub_8213D4D0(pfnGet150(pThis), aBounds, 0);
            if (cOk != 0)
            {
                float aMatrix[16];
                aMatrix[0] = 1.0f; aMatrix[1] = 0.0f; aMatrix[2] = 0.0f;
                aMatrix[4] = 0.0f; aMatrix[5] = 1.0f; aMatrix[6] = 0.0f;
                aMatrix[8] = 0.0f; aMatrix[9] = 0.0f; aMatrix[10] = 1.0f;
                aMatrix[12] = 0.0f; aMatrix[13] = 0.0f; aMatrix[14] = 0.0f;
                void* pObject = pfnGet150(pThis);
                if (sub_8213D8A0(aMatrix, pObject, aBounds) == 1)
                {
                    ((void (*)(void*, float*))(*(void***)pThis)[0xAC / 4])(pThis, aMatrix);
                }
                cOk = 0;
            }
        }
        else
        {
            cOk = sub_8213D0C8(nMember, pfnGet150(pThis), aBounds);
            if (cOk != 0)
            {
                Activity::cActivityManager::RetActivityManager().Unknown82131278(pThis);
                ((void (*)(void*))(*(void***)pThis)[0x68 / 4])(pThis);
            }
        }
    }
    if (cOk == 0)
    {
        return ((int (*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    }
    return 0;
}

extern int g_82E523F0;  // retail 82E523F0
extern int g_83098240;  // retail 83098240
extern int g_830A771C;  // retail 830A771C
extern int g_8309820C;  // retail 8309820C

// retail 8213CF08: PROVISIONAL name; returns 0 when virtual +0xF0 is set or when the sub-object at +0x34 (virtual +4 query) reports any of the four global ids; otherwise returns the result of the last query
char sub_8213CF08(char* pThis)
{
    if ((*(char (**)(void*))(*(char**)pThis + 0xF0))(pThis) != 0)
        return 0;
    char* pSub = pThis + 0x34;
    typedef char (*tQuery)(void*, int);
    tQuery pfn = *(tQuery*)(*(char**)pSub + 4);
    if (pfn(pSub, g_82E523F0) != 0)
        return 0;
    pfn = *(tQuery*)(*(char**)pSub + 4);
    if (pfn(pSub, g_83098240) != 0)
        return 0;
    pfn = *(tQuery*)(*(char**)pSub + 4);
    if (pfn(pSub, g_830A771C) != 0)
        return 0;
    pfn = *(tQuery*)(*(char**)pSub + 4);
    return pfn(pSub, g_8309820C);
}

namespace Fun_Runtime { class cClass; }
extern const Fun_Runtime::cClass* g_pClass_8319BB3C; // retail 8319BB3C
extern const Fun_Runtime::cClass* g_pClass_82E523F0; // retail 82E523F0
extern const Fun_Runtime::cClass* g_pClass_830A771C; // retail 830A771C

struct cResourceTyped_8213D000
{
    virtual void v0();
    virtual bool IsA(const Fun_Runtime::cClass* pClass);
};

// retail 8213D000: PROVISIONAL name; true when the object at +0x34 is none of the excluded resource classes.
bool cResourceHelper_IsAcceptedType_8213D000(char* pObject, bool bSkipFirst)
{
    cResourceTyped_8213D000* pTyped = (cResourceTyped_8213D000*)(pObject + 0x34);
    if (bSkipFirst || !pTyped->IsA(g_pClass_8319BB3C))
    {
        if (!pTyped->IsA(g_pClass_82E523F0))
            return !pTyped->IsA(g_pClass_830A771C);
    }
    return false;
}

extern const Fun_Runtime::cClass* g_pClass_8309E218; // retail 8309E218

// retail 8213DD88: PROVISIONAL name; true unless a listed vehicle entry is still waiting to stream in.
bool cResourceHelper_IsReady_8213DD88(char* pThis)
{
    if (*(int*)(pThis + 0xE0) == 0)
        return true;
    cResourceTyped_8213D000* pTyped = (cResourceTyped_8213D000*)(pThis + 0x34);
    if (pTyped->IsA(g_pClass_8319BB3C))
        return true;
    if (pTyped->IsA(g_pClass_8309E218))
    {
        char** ppEnd = (char**)(pThis + 0xC30);
        for (int i = 0; i < (int)((*ppEnd - (char*)ppEnd - 0x10) >> 2); i++)
        {
            char** pList = (char**)(pThis + 0xC40);
            if (i < (int)((*ppEnd - (char*)ppEnd - 0x10) >> 2))
            {
                int nState = *(int*)(pList[i] + 0xBC);
                if (nState != 0 && nState != 0x20 && *(int*)(nState + 0xC0) == 0)
                    return true;
            }
        }
    }
    return false;
}

// retail 8213DEA8: PROVISIONAL name; lowest streaming level across the listed entries, starting from +0xE0.
int cResourceHelper_GetLowestLevel_8213DEA8(char* pThis)
{
    int nLowest = *(int*)(pThis + 0xE0);
    cResourceTyped_8213D000* pTyped = (cResourceTyped_8213D000*)(pThis + 0x34);
    if (pTyped->IsA(g_pClass_8309E218))
    {
        char** ppEnd = (char**)(pThis + 0xC30);
        for (int i = 0; i < (int)((*ppEnd - (char*)ppEnd - 0x10) >> 2); i++)
        {
            char** pList = (char**)(pThis + 0xC40);
            if (i < (int)((*ppEnd - (char*)ppEnd - 0x10) >> 2))
            {
                int nState = *(int*)(pList[i] + 0xBC);
                if (nState != 0 && nState != 0x20 && *(int*)(nState + 0xC0) < nLowest)
                    nLowest = *(int*)(nState + 0xC0);
            }
        }
    }
    return nLowest;
}

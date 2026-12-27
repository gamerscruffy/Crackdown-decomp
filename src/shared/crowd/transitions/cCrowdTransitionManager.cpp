// Z:\RTW\Depts\Prog\Libraries\Shared\Crowd/Transitions/cCrowdTransitionManager.cpp (path from the retail assert string referenced by 823442B0; part)
#include "fundamental/Memory.h"
#include <string.h>

// The class is not modeled yet; members are touched through raw offsets.
extern char* g_pUnknown82DE27E4;                 // retail 82DE27E4 (unmodeled global object)
extern int g_n82D7B620;                          // retail 82D7B620
extern unsigned g_nCrowdMagic_82E61D30;          // retail 82E61D30 (0xACED0FF0 when ready)
extern int g_nCrowdFlag_82E61D34;                // retail 82E61D34
extern char g_b82BAA3CA;                         // retail 82BAA3CA
extern int g_n82CFE570;                          // retail 82CFE570
extern int g_n831A46A8;                          // retail 831A46A8
extern char g_b82DE25C5;                         // retail 82DE25C5
extern unsigned g_nCrowdInit_82D7FFB0;           // retail 82D7FFB0
extern int g_nCrowdInit_82D7FFB4;                // retail 82D7FFB4
extern int g_nHandle_82BAEFA8;                   // retail 82BAEFA8
extern char g_bCrowdProcessing_82DE2620;         // retail 82DE2620 (byte flag)
extern char* g_pCrowdTransitionManager_82DE261C; // retail 82DE261C (lazily created singleton, 0xFC00 bytes)
extern char* CrowdTransitionManager_Construct_82340640(char* pThis);
extern int sub_82743390(int nHandle, int nArg);  // retail 82743390
extern void sub_82342470(char* pObj);            // retail 82342470

// retail 823442B0 - PROVISIONAL name: per-frame pass over the transition manager's pending objects (flagged +0xBB bit0, not +0xEC); then empties the list at +0xFAA0.
void CrowdTransitionManager_Process_823442B0(char* pThis)
{
    if (*(int*)(g_pUnknown82DE27E4 + 0x418) == 0)
        return;
    if (*(int*)(*(int*)(g_pUnknown82DE27E4 + 0x418) + 0x1DC) == 0)
        return;
    if (g_n82D7B620 == 0)
        return;
    if (g_nCrowdMagic_82E61D30 != 0xACED0FF0)
        return;
    if (g_b82BAA3CA == 0)
        return;
    if (g_n831A46A8 == g_n82CFE570)
    {
        g_nCrowdFlag_82E61D34 = 1;
        return;
    }
    g_nCrowdFlag_82E61D34 = 0;
    if (g_b82DE25C5 == 0 || pThis[0x60] == 0)
        return;
    if (g_nCrowdInit_82D7FFB0 == 0xAC71F && g_nCrowdInit_82D7FFB4 == 1)
    {
        g_nCrowdInit_82D7FFB0 = 0;
        bool bDone;
        if (g_nHandle_82BAEFA8 == -1)
            bDone = false;
        else
            bDone = sub_82743390(g_nHandle_82BAEFA8, 0) == 0;
        if (!bDone && g_nHandle_82BAEFA8 != -1)
            sub_82743390(g_nHandle_82BAEFA8, -1);
    }
    g_bCrowdProcessing_82DE2620 = 1;
    if (g_pCrowdTransitionManager_82DE261C == 0)
    {
        void* pMem = Fun_Runtime::FunMalloc(0xFC00, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Crowd/Transitions/cCrowdTransitionManager.cpp", 0x45);
        if (pMem == 0)
            g_pCrowdTransitionManager_82DE261C = 0;
        else
            g_pCrowdTransitionManager_82DE261C = CrowdTransitionManager_Construct_82340640(static_cast<char*>(pMem));
    }
    char* pMgr = g_pCrowdTransitionManager_82DE261C;
    char** pEnd = (char**)(pMgr + 0xFA90);
    int nCount = (int)(*pEnd - (pMgr + 0xFAA0)) >> 2;
    if (nCount != 0)
    {
        char** pEl = (char**)(pMgr + 0xFAA0);
        do
        {
            char* pObj = *pEl;
            if (pObj[0xEC] == 0 && (pObj[0xBB] & 1) != 0)
            {
                g_bCrowdProcessing_82DE2620 = 1;
                sub_82342470(pObj);
                g_bCrowdProcessing_82DE2620 = 0;
            }
            nCount--;
            pEl++;
        } while (nCount != 0);
    }
    char* pBegin = pMgr + 0xFAA0;
    char* pSrc = pBegin + (((int)(*pEnd - pBegin) >> 2) * 4);
    int nRem = (int)(*pEnd - pSrc) >> 2;
    int nBytes = nRem * 4;
    if (nRem > 0)
        memmove_s(pBegin, nBytes, pSrc, nBytes);
    *pEnd = pBegin + nBytes;
    g_bCrowdProcessing_82DE2620 = 0;
}

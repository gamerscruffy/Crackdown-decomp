#include "ai/aieventmanager/cAIEventManager.h"
#include "fundamental/Memory.h"
#include "network/cNetRoleObject.h"
#include "gameobjectmanager/cGameBase.h"

// Crowd physics manager (Crowd/Physics/cCrowdPhysicsManager.cpp). The class is not modeled yet; members are touched through raw offsets.
extern char* g_pCrowdPhysicsManager_82DE2624;                 // retail 82DE2624 (lazily created singleton, 0x6B70 bytes)
extern char g_bCrowdQueueDirty_82CFF150;                      // retail 82CFF150
extern char* g_pCrowdTransitionManager_82DE261C;              // retail 82DE261C (lazily created singleton, 0xFC00 bytes)
extern char* g_pUnknown82DE2674;                              // retail 82DE2674 (unmodeled global object)
extern char* g_pUnknown82DE27E4;                              // retail 82DE27E4 (unmodeled global object)
extern int g_nCrowdInit_82D7FFA0, g_nCrowdInit_82D7FFA4, g_nCrowdInit_82D7FFA8, g_nCrowdInit_82D7FFAC, g_nCrowdInit_82D7FFB0, g_nCrowdInit_82D7FFB4; // retail 82D7FFA0..82D7FFB4
extern int g_nCrowdProcessing_82DE2620;                       // retail 82DE2620
extern char g_aCrowdActive_82E64326[];                        // retail 82E64326, stride 0x2A0 per character
extern float g_fCrowdRange_82BAAC08;                          // retail 82BAAC08
extern float g_fCrowdRangeSq_82F5A27C;                        // retail 82F5A27C
extern void sub_82331AD0();                                   // retail 82331AD0, declared only
extern void sub_82AB62C8(void* p, int nBytes);                // retail 82AB62C8, declared only
extern void sub_82335A98();                                   // retail 82335A98, declared only
extern void sub_82330038();                                   // retail 82330038, declared only
extern void CrowdPhysicsManager_RefreshBlock_82332D78();                                   // retail 82332D78, declared only
extern int g_nCrowdGlobal_82FDE4B0;                           // retail 82FDE4B0
extern float g_fCrowdA_82BAA138, g_fCrowdB_82BAA13C;          // retail 82BAA138, 82BAA13C
extern float g_fCrowdBlock_830547A0, g_fCrowdBlock_830547A4, g_fCrowdBlock_830547A8; // retail 830547A0..830547A8
extern unsigned int g_aCrowdVecDst_83058CA0[4];               // retail 83058CA0 (one vector, copy of 83057B90)
extern unsigned int g_aCrowdVecSrc_83057B90[4];               // retail 83057B90
extern unsigned int g_aCrowdVecsDst_83058BC0[28];             // retail 83058BC0 (seven vectors, copy of 83057A30..)
extern unsigned int g_aCrowdVecsSrc_83057A30[28];             // retail 83057A30
extern void sub_82343ED8();                                   // retail 82343ED8, declared only
extern void sub_82332EC8();                                   // retail 82332EC8, declared only
// retail 82346DA8 - PROVISIONAL name: trims an inline list of 48-byte elements (end pointer at +0, data from +0x10); same shape as sub_82346F08.
void sub_82346DA8(void* pList)
{
    char* pEnd = *(char**)pList;
    char* pDst = (char*)pList + 0x10;
    char* pSrc = pDst + ((int)(pEnd - pDst) / 0x30) * 0x30;
    if (pSrc != pEnd)
    {
        do
        {
            for (int i = 0; i < 6; ++i)
                ((long long*)pDst)[i] = ((long long*)pSrc)[i];
            pSrc += 0x30;
            pDst += 0x30;
        } while (pSrc != pEnd);
    }
    *(char**)pList = pDst;
}
extern void sub_82340708(char* pTransitions);                                   // retail 82340708, declared only
// retail 82346F68 - PROVISIONAL name: trims an inline list of 96-byte elements (end pointer at +0, data from +0x10); same shape as sub_82346F08.
void sub_82346F68(char* pList)
{
    char* pEnd = *(char**)pList;
    char* pDst = pList + 0x10;
    char* pSrc = pDst + ((int)(pEnd - pDst) / 0x60) * 0x60;
    if (pSrc != pEnd)
    {
        do
        {
            for (int i = 0; i < 12; ++i)
                ((long long*)pDst)[i] = ((long long*)pSrc)[i];
            pSrc += 0x60;
            pDst += 0x60;
        } while (pSrc != pEnd);
    }
    *(char**)pList = pDst;
}
// retail 82346FE8 - PROVISIONAL name: trims an inline list of 32-byte elements (end pointer at +0, data from +0x10); same shape as sub_82346F08.
void sub_82346FE8(char* pList)
{
    char* pEnd = *(char**)pList;
    char* pDst = pList + 0x10;
    char* pSrc = pDst + (((int)(pEnd - pDst) >> 5) << 5);
    if (pSrc != pEnd)
    {
        do
        {
            char* pFrom = pSrc;
            char* pTo = pDst;
            pSrc += 0x20;
            pDst += 0x20;
            for (int i = 0; i < 4; ++i)
                ((long long*)pTo)[i] = ((long long*)pFrom)[i];
        } while (pSrc != pEnd);
    }
    *(char**)pList = pDst;
}
extern char* g_pUnknown82DE2368;
extern char* g_pUnknown82DE23A4;                           // cAIEventManager

// retail 82335F90 - PROVISIONAL name: clears the threat list and drops the AI event subscription.
void CrowdPhysicsThreat_Term_82335F90(char* pThreat)
{
    sub_82346F68(pThreat + 0x660);
    pThreat[0x1C] = 0;
    if (g_pUnknown82DE2368)
    {
        int* pHandle = (int*)(pThreat + 0x183C4);
        if (*pHandle)
            *pHandle = (int)((cAIEventManager*)g_pUnknown82DE23A4)->Unsubscribe((cAIEventSubscription*)*pHandle);
    }
    sub_82346FE8(pThreat + 0x17D70);
}
extern void FixedVector_ErasePrefix_823BEDD0(int* pEnd, int nData, int nCount); // cNavigationAgent.cpp
void CrowdList_Trim_82346E98(int* pList);
extern int g_nUnknown_8305DEF0;                               // retail 8305DEF0
extern int g_nCrowdObj_82D7C620;                              // retail 82D7C620
extern int g_nCrowdObj_82D7C624;                              // retail 82D7C624
extern int g_nCrowdObj_82D7C628;                              // retail 82D7C628
extern int g_nCrowdObj_82D7C630;                              // retail 82D7C630
extern void sub_82335818(int pObj, int nFlag);                // retail 82335818, declared only
int CrowdPhysicsManager_Shutdown_82342F60(char* pThis);
// retail 82346F08 - PROVISIONAL name: trims an inline list of 64-byte elements (end pointer at +0, data from +0x10), as CrowdList_Trim_82346E98 does for 4-byte ones: the tail past the whole-element count is moved down to the front and the end pointer is reset.
void sub_82346F08(void* pList)
{
    char* pEnd = *(char**)pList;
    char* pDst = (char*)pList + 0x10;
    char* pSrc = pDst + (((int)(pEnd - pDst) >> 6) << 6);
    if (pSrc != pEnd)
    {
        do
        {
            for (int i = 0; i < 8; ++i)
                ((long long*)pDst)[i] = ((long long*)pSrc)[i];
            pSrc += 0x40;
            pDst += 0x40;
        } while (pSrc != pEnd);
    }
    *(char**)pList = pDst;
}
extern void sub_82347048(int* pList, int nData, int nCount);  // retail 82347048, declared only
void CrowdList_Trim_82346E98(int* pList);
extern char* sub_82334398(char* pThis, int nId, unsigned short nMask, unsigned short* pFlags, __vector4 vPos); // retail 82334398, declared only
extern int sub_82335070(char* pThis, __vector4 vPos);         // retail 82335070, declared only
extern int g_nCrowdEnabled_82D7B620;                          // retail 82D7B620
extern int g_nCrowdMagic_82E61D30;                            // retail 82E61D30
extern char g_bCrowdReady_82BAA3CA;                           // retail 82BAA3CA
extern int g_nCrowdTarget_82F5A224;                           // retail 82F5A224
extern int g_nCrowdCurrent_82F5A228;                          // retail 82F5A228
extern float g_aMatrices_83055AB0[];          // retail 83055AB0 (crowd physics statics)
extern void sub_82935050(void* pMatrix);      // retail 82935050 (fills the matrix), declared only

// retail 82339ED0 - PROVISIONAL name: fetch the matrix at +0x2060 and store its transpose at +0x20A0
void sub_82339ED0()
{
    float* pSrc = g_aMatrices_83055AB0 + 0x2060 / 4;
    float* pDst = g_aMatrices_83055AB0 + 0x20A0 / 4;
    sub_82935050(pSrc);
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            pDst[j * 4 + i] = pSrc[i * 4 + j];
}
extern void sub_82344F08();                                   // retail 82344F08, declared only
extern char* CrowdPhysicsManager_Ctor_82342C80(char* pThis);   // retail 82342C80
// retail 82346E28 - PROVISIONAL name: trims an inline list of 12-byte elements (end pointer at +0, data from +0x10); same shape as sub_82346F08.
void sub_82346E28(void* pQueue)
{
    char* pEnd = *(char**)pQueue;
    char* pDst = (char*)pQueue + 0x10;
    char* pSrc = pDst + ((int)(pEnd - pDst) / 12) * 12;
    if (pSrc != pEnd)
    {
        do
        {
            ((int*)pDst)[0] = ((int*)pSrc)[0];
            ((int*)pDst)[1] = ((int*)pSrc)[1];
            ((int*)pDst)[2] = ((int*)pSrc)[2];
            pSrc += 12;
            pDst += 12;
        } while (pSrc != pEnd);
    }
    *(char**)pQueue = pDst;
}
#include "fundamental/cThread.h"
extern HANDLE g_hCrowdDoneEvent_82BAEFA8;                     // retail 82BAEFA8
extern HANDLE g_hCrowdWorkEvent_82BAEFB0;                     // retail 82BAEFB0
extern int CrowdCache_ResolveQueued_82335928();                // retail 82335928, crowdCacheRTW.cpp
extern void sub_82343B50();                                   // retail 82343B50, declared only

// retail 8232FA40 - PROVISIONAL name: resets the crowd init block, then walks the manager's active-character index list (+0x6370, data at +0x6380) running sub_82331AD0 for each active one, empties the list and, if the player's world state exists, refreshes the range-squared global and runs the two follow-up updates.
void CrowdPhysicsManager_Reset_8232FA40()
{
    g_nCrowdInit_82D7FFA0 = 0;
    g_nCrowdInit_82D7FFA4 = 0;
    g_nCrowdInit_82D7FFA8 = 0;
    g_nCrowdInit_82D7FFAC = 1;
    g_nCrowdInit_82D7FFB0 = 0xAC71F;
    g_nCrowdInit_82D7FFB4 = 0;
    if (g_pCrowdPhysicsManager_82DE2624 == 0)
    {
        void* pMem = Fun_Runtime::FunMalloc(0x6B70, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0xC1);
        if (pMem == 0)
            g_pCrowdPhysicsManager_82DE2624 = 0;
        else
            g_pCrowdPhysicsManager_82DE2624 = CrowdPhysicsManager_Ctor_82342C80((char*)pMem);
    }
    char* pMgr = g_pCrowdPhysicsManager_82DE2624;
    int* pList = reinterpret_cast<int*>(pMgr + 0x6370);
    int nCount = (*pList - reinterpret_cast<int>(pList) - 0x10) >> 2;
    if (nCount != 0)
    {
        int* pIndex = reinterpret_cast<int*>(pMgr + 0x6380);
        do
        {
            if (g_aCrowdActive_82E64326[*pIndex * 0x2A0] != 0)
            {
                g_nCrowdProcessing_82DE2620 = 1;
                sub_82331AD0();
                g_nCrowdProcessing_82DE2620 = 0;
            }
            nCount--;
            pIndex++;
        } while (nCount != 0);
    }
    int nBegin = reinterpret_cast<int>(pMgr) + 0x6380;
    int nTail = (*pList - (((*pList - nBegin) >> 2) * 4 + nBegin)) >> 2;
    int nTailBytes = nTail * 4;
    if (nTail > 0)
        sub_82AB62C8(reinterpret_cast<void*>(nBegin), nTailBytes);
    *pList = nTailBytes + nBegin;
    sub_82335A98();
    char* pState = *reinterpret_cast<char**>(g_pUnknown82DE27E4 + 0x418);
    if (pState != 0)
    {
        char* pWorld = *reinterpret_cast<char**>(pState + 0x1DC);
        if (pWorld != 0 && *reinterpret_cast<int*>(pWorld + 0x163C) != 0)
        {
            g_fCrowdRangeSq_82F5A27C = g_fCrowdRange_82BAAC08 * g_fCrowdRange_82BAAC08;
            sub_82330038();
            CrowdPhysicsManager_RefreshBlock_82332D78();
        }
    }
}

// retail 82332D78 - PROVISIONAL name: when the local player and global 82FDE4B0 exist, snapshots the camera/projection vectors into the crowd block (including the squared ranges at 830547A4/830547A8), runs sub_82332EC8 and then the physics manager's refresh (sub_82343ED8), creating the manager if needed.
void CrowdPhysicsManager_RefreshBlock_82332D78()
{
    if (g_pUnknown82DE3F3C == 0 || g_nCrowdGlobal_82FDE4B0 == 0)
        return;
    g_fCrowdBlock_830547A0 = g_fCrowdB_82BAA13C;
    g_fCrowdBlock_830547A4 = g_fCrowdA_82BAA138 * g_fCrowdA_82BAA138;
    for (int i = 0; i < 4; i++)
        g_aCrowdVecDst_83058CA0[i] = g_aCrowdVecSrc_83057B90[i];
    for (int i = 0; i < 28; i++)
        g_aCrowdVecsDst_83058BC0[i] = g_aCrowdVecsSrc_83057A30[i];
    g_fCrowdBlock_830547A8 = (g_fCrowdB_82BAA13C + g_fCrowdA_82BAA138) * (g_fCrowdB_82BAA13C + g_fCrowdA_82BAA138);
    sub_82332EC8();
    if (g_pCrowdPhysicsManager_82DE2624 == 0)
    {
        void* pMem = Fun_Runtime::FunMalloc(0x6B70, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0xC1);
        if (pMem == 0)
            g_pCrowdPhysicsManager_82DE2624 = 0;
        else
            g_pCrowdPhysicsManager_82DE2624 = CrowdPhysicsManager_Ctor_82342C80((char*)pMem);
    }
    sub_82343ED8();
}

// retail 82333458 - PROVISIONAL name: queues one (a, b, c) triple (12 bytes) on the manager's fixed-capacity list at +0x5A0 (limit 1999 entries), creating the manager on first use. Returns 0.
int CrowdPhysicsManager_QueueTriple_82333458(unsigned int a, unsigned int b, unsigned int c)
{
    if (g_pCrowdPhysicsManager_82DE2624 == 0)
    {
        void* pMem = Fun_Runtime::FunMalloc(0x6B70, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0xC1);
        if (pMem == 0)
            g_pCrowdPhysicsManager_82DE2624 = 0;
        else
            g_pCrowdPhysicsManager_82DE2624 = CrowdPhysicsManager_Ctor_82342C80((char*)pMem);
    }
    char* pMgr = g_pCrowdPhysicsManager_82DE2624;
    if (g_bCrowdQueueDirty_82CFF150 != 0)
    {
        sub_82346E28(pMgr + 0x5A0);
        g_bCrowdQueueDirty_82CFF150 = 0;
    }
    char** pList = reinterpret_cast<char**>(pMgr + 0x5A0);
    int nCount = (reinterpret_cast<int>(*pList) - reinterpret_cast<int>(pList) - 0x10) / 0xC;
    if (static_cast<unsigned int>(nCount) < 1999)
    {
        unsigned int* pEntry = reinterpret_cast<unsigned int*>(*pList);
        if (pEntry != 0)
        {
            pEntry[0] = a;
            pEntry[1] = b;
            pEntry[2] = c;
        }
        *pList += 0xC;
    }
    return 0;
}

// retail 82335168 - PROVISIONAL name: links a node from the free list (+0x574) into the entry's list (+0x38) tagged with nId, bumps the entry's count (+0x34) and sets nMask in *pFlags. Always returns 0.
int CrowdPhysicsManager_AttachNode_82335168(char* pThis, int nId, unsigned short nMask, unsigned short* pFlags, __vector4 vPos)
{
    char* pEntry = sub_82334398(pThis, nId, nMask, pFlags, vPos);
    if (pEntry != 0)
    {
        int* pNode = *reinterpret_cast<int**>(pThis + 0x574);
        *reinterpret_cast<int*>(pThis + 0x574) = pNode[1];
        pNode[0] = nId;
        pNode[1] = *reinterpret_cast<int*>(pEntry + 0x38);
        *reinterpret_cast<int**>(pEntry + 0x38) = pNode;
        *reinterpret_cast<short*>(pEntry + 0x34) = *reinterpret_cast<short*>(pEntry + 0x34) + 1;
        *pFlags = *pFlags | nMask;
    }
    return 0;
}

// retail 823351D8 - PROVISIONAL name: inverse of AttachNode; unlinks the node tagged nId from the entry's list (+0x38) back onto the free list (+0x574), decrements the count (+0x34) even when no node was found, and clears nMask in *pFlags. Always returns 0.
int CrowdPhysicsManager_DetachNode_823351D8(char* pThis, int nId, unsigned short nMask, unsigned short* pFlags, __vector4 vPos)
{
    char* pEntry = sub_82334398(pThis, nId, nMask, pFlags, vPos);
    if (pEntry != 0)
    {
        int** ppLink = reinterpret_cast<int**>(pEntry + 0x38);
        int* pNode = *ppLink;
        while (pNode != 0)
        {
            if (nId == pNode[0])
            {
                *ppLink = reinterpret_cast<int*>(pNode[1]);
                pNode[1] = *reinterpret_cast<int*>(pThis + 0x574);
                *reinterpret_cast<int**>(pThis + 0x574) = pNode;
                pNode[0] = 0;
                break;
            }
            ppLink = reinterpret_cast<int**>(pNode + 1);
            pNode = *ppLink;
        }
        *reinterpret_cast<short*>(pEntry + 0x34) = *reinterpret_cast<short*>(pEntry + 0x34) - 1;
    }
    *pFlags = *pFlags & ~nMask;
    return 0;
}

// retail 82335278 - PROVISIONAL name: re-files a node when its position's cell changed. If any bit of nMask is already set in *pFlags and the two positions map to different cells (82335070), detaches the node; then attaches it again at vNew.
int CrowdPhysicsManager_MoveNode_82335278(char* pThis, int nId, unsigned short nMask, unsigned short* pFlags, __vector4 vOld, __vector4 vNew)
{
    if ((nMask & *pFlags) != 0)
    {
        int nOldCell = sub_82335070(pThis, vOld);
        int nNewCell = sub_82335070(pThis, vNew);
        if (nOldCell == nNewCell)
            return 0;
        CrowdPhysicsManager_DetachNode_823351D8(pThis, nId, nMask, pFlags, vOld);
    }
    CrowdPhysicsManager_AttachNode_82335168(pThis, nId, nMask, pFlags, vOld);
    return 0;
}

// retail 82335C80 - PROVISIONAL name: returns true when the slot (cursor at +0x14, length at +0x18) is invalid or has run past the end counter in the object at global 82DE2674 (+0x274 -> +0x20); otherwise clears the slot (+0x10/+0x14/+0x18 and the aligned 16-byte vector at the object's base). Creates the physics manager as a side effect.
bool CrowdPhysicsManager_IsSlotExpired_82335C80(char* pThis)
{
    bool bExpired;
    if (*reinterpret_cast<int*>(pThis + 0x14) >= 0)
    {
        if (g_pCrowdPhysicsManager_82DE2624 == 0)
        {
            void* pMem = Fun_Runtime::FunMalloc(0x6B70, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0xC1);
            if (pMem == 0)
                g_pCrowdPhysicsManager_82DE2624 = 0;
            else
                g_pCrowdPhysicsManager_82DE2624 = CrowdPhysicsManager_Ctor_82342C80((char*)pMem);
        }
        bExpired = false;
        unsigned int nEnd = *reinterpret_cast<unsigned int*>(pThis + 0x18) + *reinterpret_cast<unsigned int*>(pThis + 0x14);
        if (nEnd > *reinterpret_cast<unsigned int*>(*reinterpret_cast<char**>(g_pUnknown82DE2674 + 0x274) + 0x20))
            bExpired = true;
    }
    else
        bExpired = true;
    if (!bExpired)
    {
        *reinterpret_cast<int*>(pThis + 0x14) = 0;
        *reinterpret_cast<int*>(pThis + 0x18) = 0;
        *reinterpret_cast<int*>(pThis + 0x10) = 0;
        unsigned int* pVec = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned int>(pThis) & 0xFFFFFFF0);
        pVec[0] = 0;
        pVec[1] = 0;
        pVec[2] = 0;
        pVec[3] = 0;
    }
    return bExpired;
}

// retail 82336020 - PROVISIONAL name: records a (vector, float) sample in the manager owner's queue at +0x17D70 (32-byte entries, limit 50) when bQueue is set, then claims the first of the 50 following 32-byte slots (starting at +0x20) that the expiry check reports as free: stores the float at +0x10, the vector at the aligned base, nValue at +0x14 and the current end counter (global 82DE2674 +0x274 -> +0x20) at +0x18.
void CrowdPhysicsManager_AddSample_82336020(char* pThis, __vector4 vPos, int nValue, unsigned char bQueue, float fValue)
{
    if (bQueue != 0)
    {
        char** pQueue = reinterpret_cast<char**>(pThis + 0x17D70);
        if (static_cast<unsigned int>((reinterpret_cast<int>(*pQueue) - reinterpret_cast<int>(pQueue) - 0x10) >> 5) < 0x32)
        {
            __vector4* pEntry = reinterpret_cast<__vector4*>(*pQueue);
            if (pEntry != 0)
            {
                // ORIGINAL BUG: the last three words of the entry are copied from uninitialised stack; zeroed here
                float aEntry[8] = { 0, 0, 0, 0, fValue, 0, 0, 0 };
                pEntry[0] = vPos;
                memcpy(reinterpret_cast<char*>(pEntry) + 0x10, aEntry + 4, 0x10);
            }
            *pQueue += 0x20;
        }
    }
    unsigned int nIndex = 0;
    char* pSlot = pThis;
    do
    {
        pSlot += 0x20;
        if (!CrowdPhysicsManager_IsSlotExpired_82335C80(pSlot))
        {
            char* pTarget = pThis + (nIndex + 1) * 0x20;
            if (g_pCrowdPhysicsManager_82DE2624 == 0)
            {
                void* pMem = Fun_Runtime::FunMalloc(0x6B70, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0xC1);
                if (pMem == 0)
                    g_pCrowdPhysicsManager_82DE2624 = 0;
                else
                    g_pCrowdPhysicsManager_82DE2624 = CrowdPhysicsManager_Ctor_82342C80((char*)pMem);
            }
            int nEnd = *reinterpret_cast<int*>(*reinterpret_cast<char**>(g_pUnknown82DE2674 + 0x274) + 0x20);
            *reinterpret_cast<float*>(pTarget + 0x10) = fValue;
            *reinterpret_cast<__vector4*>(reinterpret_cast<unsigned int>(pTarget) & 0xFFFFFFF0) = vPos;
            *reinterpret_cast<int*>(pTarget + 0x14) = nValue;
            *reinterpret_cast<int*>(pTarget + 0x18) = nEnd;
            return;
        }
        nIndex++;
    } while (nIndex < 0x32);
}

// retail 823375E0 - PROVISIONAL name: initialises a crowd handle block (+0 flag = 0, +4 = 3.0f, +8 = threat manager, +0xC = physics manager, +0x10 = transition manager), creating each singleton on demand.
char* CrowdThreatManager_Create_82335F28();
char* CrowdTransitionManager_Construct_82340640(char* pThis);
char* CrowdHandle_Init_823375E0(char* pThis)
{
    *(float*)(pThis + 4) = 3.0f;
    *pThis = 0;
    *(char**)(pThis + 8) = CrowdThreatManager_Create_82335F28();
    if (g_pCrowdPhysicsManager_82DE2624 == 0)
    {
        void* pMem = Fun_Runtime::FunMalloc(0x6B70, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0xC1);
        if (pMem == 0)
            g_pCrowdPhysicsManager_82DE2624 = 0;
        else
            g_pCrowdPhysicsManager_82DE2624 = CrowdPhysicsManager_Ctor_82342C80((char*)pMem);
    }
    *(char**)(pThis + 0xC) = g_pCrowdPhysicsManager_82DE2624;
    if (g_pCrowdTransitionManager_82DE261C == 0)
    {
        void* pMem = Fun_Runtime::FunMalloc(0xFC00, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Crowd/Transitions/cCrowdTransitionManager.cpp", 0x45);
        if (pMem == 0)
            g_pCrowdTransitionManager_82DE261C = 0;
        else
            g_pCrowdTransitionManager_82DE261C = CrowdTransitionManager_Construct_82340640(static_cast<char*>(pMem));
    }
    *(char**)(pThis + 0x10) = g_pCrowdTransitionManager_82DE261C;
    return pThis;
}

// retail 82338BF8 - PROVISIONAL name: when the player's world state exists, the crowd is enabled, the magic value is 0xACED0FF0 and the ready flag is set, and the target setting (82F5A224) differs from the current one (82F5A228), copies it over and rebuilds the crowd (82339ED0, 82344F08, Reset).
void CrowdPhysicsManager_ApplySetting_82338BF8()
{
    char* pState = *reinterpret_cast<char**>(g_pUnknown82DE27E4 + 0x418);
    if (pState != 0 && *reinterpret_cast<int*>(pState + 0x1DC) != 0 && g_nCrowdEnabled_82D7B620 != 0
        && g_nCrowdMagic_82E61D30 == -0x5312F010 && g_bCrowdReady_82BAA3CA != 0)
    {
        if (g_nCrowdTarget_82F5A224 != g_nCrowdCurrent_82F5A228)
        {
            g_nCrowdCurrent_82F5A228 = g_nCrowdTarget_82F5A224;
            sub_82339ED0();
            sub_82344F08();
            CrowdPhysicsManager_Reset_8232FA40();
        }
    }
}

// retail 82340640 - PROVISIONAL name: constructor of the crowd transition manager (0xFC00 bytes). Registers itself as the singleton, points its four inline lists at their storage and links the physics manager (creating it if needed) at +0.
char* CrowdTransitionManager_Construct_82340640(char* pThis)
{
    int* pInts = reinterpret_cast<int*>(pThis);
    g_pCrowdTransitionManager_82DE261C = pThis;
    pInts[4] = reinterpret_cast<int>(pInts + 8);
    pInts[0x1C] = reinterpret_cast<int>(pInts + 0x20);
    pInts[0x1F60] = reinterpret_cast<int>(pInts + 0x1F64);
    pInts[0x3EA4] = reinterpret_cast<int>(pInts + 0x3EA8);
    pInts[0x3EDC] = reinterpret_cast<int>(pInts + 0x3EE0);
    bool bNeedCreate = g_pCrowdPhysicsManager_82DE2624 == 0;
    pThis[0xC] = 0;
    if (bNeedCreate)
    {
        void* pMem = Fun_Runtime::FunMalloc(0x6B70, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0xC1);
        if (pMem != 0)
        {
            g_pCrowdPhysicsManager_82DE2624 = CrowdPhysicsManager_Ctor_82342C80((char*)pMem);
            *reinterpret_cast<char**>(pThis) = g_pCrowdPhysicsManager_82DE2624;
            return pThis;
        }
        g_pCrowdPhysicsManager_82DE2624 = 0;
    }
    *reinterpret_cast<char**>(pThis) = g_pCrowdPhysicsManager_82DE2624;
    return pThis;
}

// retail 82340708 - PROVISIONAL name: shutdown of the crowd transition manager (0xFC00 bytes); trims its lists at +0x10, +0xFA90 (twice) and +0xFB70, runs 82346F08 on the blocks at +0x70 / +0x7D80 and clears the active flag at +0xC.
void CrowdTransitionManager_Shutdown_82340708(char* pThis)
{
    CrowdList_Trim_82346E98(reinterpret_cast<int*>(pThis + 0x10));
    sub_82346F08(pThis + 0x70);
    sub_82346F08(pThis + 0x7D80);
    int* pList = reinterpret_cast<int*>(pThis + 0xFB70);
    sub_82347048(pList, reinterpret_cast<int>(pThis) + 0xFB80, (*pList - (reinterpret_cast<int>(pThis) + 0xFB80)) >> 6);
    CrowdList_Trim_82346E98(reinterpret_cast<int*>(pThis + 0xFA90));
    pThis[0xC] = 0;
    CrowdList_Trim_82346E98(reinterpret_cast<int*>(pThis + 0xFA90));
}

extern char* g_pCrowdHandle_82DE2618;                         // retail 82DE2618 (lazily created 0x14-byte handle block)
extern char g_bCrowd_82DE2622;                                // retail 82DE2622

// retail 82342E58 - PROVISIONAL name: physics manager start-up (run once, guarded by the flag at +0x60): caches the threat manager (+0x6B50), the crowd handle block (+0x6B54, created on demand) and the transition manager (+0x6B58), clears 82DE2622, trims the active list at +0x6370, sets the flag and zeroes +0x6B60. Returns 1 when it ran, else 0.
int CrowdPhysicsManager_Start_82342E58(char* pThis)
{
    if (*(pThis + 0x60) != 0)
        return 0;
    *(char**)(pThis + 0x6B50) = CrowdThreatManager_Create_82335F28();
    if (g_pCrowdHandle_82DE2618 == 0)
    {
        void* pMem = Fun_Runtime::FunMalloc(0x14, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Crowd/Crowd/crowdSteeringRTW.cpp", 0x82);
        if (pMem == 0)
            g_pCrowdHandle_82DE2618 = 0;
        else
            g_pCrowdHandle_82DE2618 = CrowdHandle_Init_823375E0(static_cast<char*>(pMem));
    }
    *(char**)(pThis + 0x6B54) = g_pCrowdHandle_82DE2618;
    if (g_pCrowdTransitionManager_82DE261C == 0)
    {
        void* pMem = Fun_Runtime::FunMalloc(0xFC00, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Crowd/Transitions/cCrowdTransitionManager.cpp", 0x45);
        if (pMem == 0)
            g_pCrowdTransitionManager_82DE261C = 0;
        else
            g_pCrowdTransitionManager_82DE261C = CrowdTransitionManager_Construct_82340640(static_cast<char*>(pMem));
    }
    *(char**)(pThis + 0x6B58) = g_pCrowdTransitionManager_82DE261C;
    g_bCrowd_82DE2622 = 0;
    CrowdList_Trim_82346E98(reinterpret_cast<int*>(pThis + 0x6370));
    *(pThis + 0x60) = 1;
    *(int*)(pThis + 0x6B60) = 0;
    return 1;
}

extern char Vtbl_CrowdPhysicsManager_82096B98[];  // retail 82096B98
extern char Vtbl_CrowdPhysicsManagerBase_82096BB0[]; // retail 82096BB0 (secondary base at +0x58)
extern char Vtbl_CrowdPhysicsBase_82080E3C[];     // retail 82080E3C
extern char Vtbl_CrowdPhysicsBase_8208E040[];     // retail 8208E040
extern HANDLE g_hCrowdEvent_82BAEFAC;             // retail 82BAEFAC

// retail 82342DB0 - PROVISIONAL name: scalar deleting destructor of the crowd physics manager (vtable 82096B98): shuts the manager down, stops the sync thread at +0x6B5C, restores the base vtables and frees on bit 0.
void* CrowdPhysicsManager_DeletingDtor_82342DB0(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_CrowdPhysicsManager_82096B98;
    *(char**)(pThis + 0x58) = Vtbl_CrowdPhysicsManagerBase_82096BB0;
    CrowdPhysicsManager_Shutdown_82342F60(pThis);
    Fun_Runtime::cThreadManager::ShutDownThread((Fun_Runtime::cThread**)(pThis + 0x6B5C), (Fun_Runtime::cThreadSyncEvent*)&g_hCrowdEvent_82BAEFAC, true);
    *(char**)(pThis + 0x58) = Vtbl_CrowdPhysicsBase_82080E3C;
    *(char**)pThis = Vtbl_CrowdPhysicsBase_8208E040;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

// retail 82342C80 - PROVISIONAL name: constructor of the crowd physics manager (0x6B70 bytes). Builds the cNetRoleObject base, stores the vtables, points the four lists (+0x80, +0x3B0, +0x5A0, +0x6370) at their inline storage, sets the vector at +0x70, then starts the "Crowd Sync Work Thread" on processor 2 (handle kept at +0x6B5C).
extern float g_f82071E8C, g_f82071FE0, g_f820722CC;           // retail 82071E8C / 82071FE0 / 820722CC
void CrowdPhysicsManager_SyncWorkThread_82344E50();
char* CrowdPhysicsManager_Ctor_82342C80(char* pThis)
{
    new (pThis) Network::cNetRoleObject();
    float* pVec = (float*)(pThis + 0x70);
    pVec[0] = g_f82071FE0;
    pVec[1] = g_f82071FE0;
    pVec[2] = g_f820722CC;
    pVec[3] = g_f82071E8C;
    *(int*)(pThis + 0x58) = 0x82080E3C;                   // vtable of a secondary base
    *(int*)(pThis + 0x5C) = 1;
    *(int*)pThis = 0x82096B98;                            // vtable
    *(int*)(pThis + 0x58) = 0x82096BB0;                   // secondary vtable
    *(int*)(pThis + 0x80) = (int)(pThis + 0x90);
    *(int*)(pThis + 0x3B0) = (int)(pThis + 0x3C0);
    *(int*)(pThis + 0x5A0) = (int)(pThis + 0x5B0);
    *(int*)(pThis + 0x6370) = (int)(pThis + 0x6380);
    pThis[0x60] = 0;
    FixedVector_ErasePrefix_823BEDD0((int*)(pThis + 0x80), (int)(pThis + 0x90), (*(int*)(pThis + 0x80) - (int)(pThis + 0x90)) >> 2);
    sub_82346DA8(pThis + 0x3B0);
    Fun_Runtime::cThread* pThread = Fun_Runtime::cThreadManager::CreateThread(L"Crowd Sync Work Thread", (LPTHREAD_START_ROUTINE)CrowdPhysicsManager_SyncWorkThread_82344E50, 0, true);
    *(Fun_Runtime::cThread**)(pThis + 0x6B5C) = pThread;
    XSetThreadProcessor(*(HANDLE*)((char*)pThread + 4), 2);
    ResumeThread(*(HANDLE*)((char*)*(Fun_Runtime::cThread**)(pThis + 0x6B5C) + 4));
    return pThis;
}

// retail 82342F60 - PROVISIONAL name: shuts down the physics manager's per-run state when its active flag (+0x60) is set: resets the lists at +0x3B0, +0x80 and +0x6370, clears the flag and the byte pointed to by +0x6B54 and runs the two cleanup calls when +0x6B58 / +0x6B50 are set. Returns whether it was active.
int CrowdPhysicsManager_Shutdown_82342F60(char* pThis)
{
    if (pThis[0x60] == 0)
        return 0;
    sub_82346DA8(pThis + 0x3B0);
    pThis[0x60] = 0;
    if (*reinterpret_cast<int*>(pThis + 0x6B58) != 0)
        sub_82340708(*reinterpret_cast<char**>(pThis + 0x6B58));
    if (*reinterpret_cast<char**>(pThis + 0x6B54) != 0)
        **reinterpret_cast<char**>(pThis + 0x6B54) = 0;
    if (*reinterpret_cast<int*>(pThis + 0x6B50) != 0)
        CrowdPhysicsThreat_Term_82335F90(*reinterpret_cast<char**>(pThis + 0x6B50));
    int* pList = reinterpret_cast<int*>(pThis + 0x80);
    FixedVector_ErasePrefix_823BEDD0(pList, reinterpret_cast<int>(pThis) + 0x90, (*pList - (reinterpret_cast<int>(pThis) + 0x90)) >> 2);
    CrowdList_Trim_82346E98(reinterpret_cast<int*>(pThis + 0x6370));
    return 1;
}

// retail 82344E50 - PROVISIONAL name: body of the "Crowd Sync Work Thread". Loops forever: waits (INFINITE) on the work event 82BAEFB0 when it is set up, waits until the current thread is registered and its flag byte (+9) is clear, runs the per-frame sync 82335928, lazily creates the physics manager, runs 82343B50 and signals the done event 82BAEFA8.
void CrowdPhysicsManager_SyncWorkThread_82344E50()
{
    for (;;)
    {
        for (;;)
        {
            if (g_hCrowdWorkEvent_82BAEFB0 != (HANDLE)-1)
                WaitForSingleObject(g_hCrowdWorkEvent_82BAEFB0, INFINITE);
            if (Fun_Runtime::cThreadManager::RetCurrentThread() != 0
                && *(char*)((char*)Fun_Runtime::cThreadManager::RetCurrentThread() + 9) == 0)
                break;
        }
        CrowdCache_ResolveQueued_82335928();
        if (g_pCrowdPhysicsManager_82DE2624 == 0)
        {
            void* pMem = Fun_Runtime::FunMalloc(0x6B70, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0xC1);
            if (pMem != 0)
            {
                g_pCrowdPhysicsManager_82DE2624 = CrowdPhysicsManager_Ctor_82342C80((char*)pMem);
                sub_82343B50();
                SetEvent(g_hCrowdDoneEvent_82BAEFA8);
                continue;
            }
            g_pCrowdPhysicsManager_82DE2624 = 0;
        }
        sub_82343B50();
        SetEvent(g_hCrowdDoneEvent_82BAEFA8);
    }
}

// retail 823457F0 - PROVISIONAL name: global crowd teardown. Raises the 8305DEF0 flag, releases the three crowd objects at 82D7C620/24/28 (clearing 82D7C630 after each of the last two), creates the physics manager if missing and shuts it down.
void CrowdPhysicsManager_Teardown_823457F0()
{
    g_nUnknown_8305DEF0 = 1;
    if (g_nCrowdObj_82D7C620 != 0)
        sub_82335818(g_nCrowdObj_82D7C620, 1);
    if (g_nCrowdObj_82D7C624 != 0)
        sub_82335818(g_nCrowdObj_82D7C624, 1);
    g_nCrowdObj_82D7C630 = 0;
    if (g_nCrowdObj_82D7C628 != 0)
        sub_82335818(g_nCrowdObj_82D7C628, 1);
    g_nCrowdObj_82D7C630 = 0;
    if (g_pCrowdPhysicsManager_82DE2624 == 0)
    {
        void* pMem = Fun_Runtime::FunMalloc(0x6B70, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0xC1);
        if (pMem == 0)
            g_pCrowdPhysicsManager_82DE2624 = 0;
        else
            g_pCrowdPhysicsManager_82DE2624 = CrowdPhysicsManager_Ctor_82342C80((char*)pMem);
    }
    CrowdPhysicsManager_Shutdown_82342F60(g_pCrowdPhysicsManager_82DE2624);
}

// retail 82346E98 - PROVISIONAL name: trims an inline 4-byte-element list (end pointer at +0, data from +0x10): the elements past the (already trimmed) front are moved down through sub_82AB62C8 and the end pointer is reset to the data start plus the remaining count.
void CrowdList_Trim_82346E98(int* pList)
{
    int* pData = pList + 4;
    int nTail = (*pList - reinterpret_cast<int>(pData + ((*pList - reinterpret_cast<int>(pData)) >> 2))) >> 2;
    if (nTail > 0)
        sub_82AB62C8(pData, nTail * 4);
    *pList = reinterpret_cast<int>(pData + nTail);
}

extern char Glob_820E62D4[];
extern char Glob_82083EB0[];
extern char Glob_82096B80[];
extern char Glob_8207C2F0[];

// retail 82335D98 - PROVISIONAL name: constructor of the object holding 50 {vector, float} slots and two inline 4-byte lists; ensures the physics manager exists and caches it at +0x183C0.
char* CrowdObject_Construct_82335D98(char* pThis)
{
    char* pSub = pThis + 4;
    *(void**)pSub = Glob_820E62D4;
    *(int*)(pSub + 0xc) = 0;
    *(char**)(pSub + 4) = pSub;
    *(char**)(pSub + 8) = pSub;
    *(void**)(pThis + 0x14) = Glob_82083EB0;
    pThis[0x18] = 0;
    *(void**)pThis = Glob_82096B80;
    *(void**)(pThis + 0x14) = Glob_8207C2F0;
    char* pSlot = pThis + 0x20;
    for (int i = 0; i < 50; ++i, pSlot += 0x20)
    {
        *(float*)(pSlot + 0x10) = 1.0f;
        ((int*)pSlot)[0] = 0;
        ((int*)pSlot)[1] = 0;
        ((int*)pSlot)[2] = 0;
        ((int*)pSlot)[3] = 0;
    }
    *(char**)(pThis + 0x660) = pThis + 0x670;
    *(char**)(pThis + 0x17d70) = pThis + 0x17d80;
    pThis[0x1c] = 0;
    if (g_pCrowdPhysicsManager_82DE2624 == 0)
    {
        void* pMem = new((eMemType)0x2F, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Crowd/Physics/cCrowdPhysicsManager.cpp", 0xC1) char[0x6B70];
        g_pCrowdPhysicsManager_82DE2624 = pMem ? CrowdPhysicsManager_Ctor_82342C80((char*)pMem) : 0;
    }
    *(char**)(pThis + 0x183c0) = g_pCrowdPhysicsManager_82DE2624;
    *(int*)(pThis + 0x183c4) = 0;
    return pThis;
}

extern void sub_82346FE8(char* pList);

__declspec(align(16)) struct sCrowdTransitionRequest // 0x40 bytes, only these fields are written by 82337388
{
    int m_nState;            // +0x00
    int m_aUnknown04[3];
    unsigned m_aPosition[4]; // +0x10
    float m_fValue;          // +0x20
    int m_aUnknown24[3];
    int m_nUnknown30;        // +0x30
    int m_nUnknown34;        // +0x34
    int m_aUnknown38[2];
};

// retail 82337388 - PROVISIONAL name: moves the pending 0x20-byte entries (+0x17D70) into the transition manager's request queue (max 499).
void CrowdObject_FlushTransitions_82337388(char* pThis)
{
    char* pList = pThis + 0x17d70;
    unsigned nCount = (*(char**)pList - pList - 0x10) >> 5;
    char* pEntry = pThis + 0x17d90;
    for (; nCount != 0; --nCount, pEntry += 0x20)
    {
        sCrowdTransitionRequest request;
        request.m_fValue = *(float*)pEntry;
        request.m_nState = 0;
        request.m_nUnknown34 = 7;
        request.m_nUnknown30 = 0;
        unsigned* pVector = (unsigned*)(pEntry - 0x10);
        for (int i = 0; i < 4; ++i)
            request.m_aPosition[i] = pVector[i];
        if (g_pCrowdTransitionManager_82DE261C == 0)
        {
            void* pMem = new((eMemType)0x2F, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Crowd/Transitions/cCrowdTransitionManager.cpp", 0x45) char[0xFC00];
            g_pCrowdTransitionManager_82DE261C = pMem ? CrowdTransitionManager_Construct_82340640(static_cast<char*>(pMem)) : 0;
        }
        char* pQueue = g_pCrowdTransitionManager_82DE261C + 0x70;
        if ((unsigned)((*(char**)pQueue - pQueue - 0x10) >> 6) < 0x1f3)
        {
            sCrowdTransitionRequest* pDest = *(sCrowdTransitionRequest**)pQueue;
            if (pDest)
                *pDest = request;
            *(char**)pQueue += 0x40;
        }
    }
    sub_82346FE8(pList);
}

extern void sub_82334180(void* pThis, void* pEntry, int nUnknown);

// retail 82335818 - PROVISIONAL name: destroys a crowd object and frees it (the second argument is unused).
void sub_82335818(int pObj, int nFlag)
{
    char* p = (char*)pObj;
    for (unsigned i = 0; i < *(unsigned*)(p + 0x10); ++i)
        sub_82334180(p, *(char**)(p + 0x56c) + i * 0x40, 0);
    if (*(void**)(p + 0x56c))
    {
        Fun_Runtime::cMemoryBlock block(*(void**)(p + 0x56c), Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    if (*(void**)(p + 0x570))
    {
        Fun_Runtime::cMemoryBlock block(*(void**)(p + 0x570), Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    if (*(void**)(p + 0x568))
    {
        Fun_Runtime::cMemoryBlock block(*(void**)(p + 0x568), Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    *(unsigned*)(p + 0x688) = 0x8208E040; // retail vtable 8208E040
    Fun_Runtime::cMemoryBlock block(p, Fun_Runtime::eMemCtorType_New);
    block.Deallocate();
}

extern void sub_82220080(void* pDst, void* pSrc); // retail 82220080
extern int g_831A46A8;      // retail 831A46A8 (event id)
extern int g_i_82CFE570;    // retail 82CFE570
extern unsigned int g_nRenderIndex; // retail 82BA9060

// retail 82220170 - PROVISIONAL name: flips the double-buffer selectors at +0xFC0/+0xFC4, then for every flagged entry
// (bitset pointer at +0x164, count at +0xFDC, 0x28-byte records, per-entry object pointers at +0xFB4) copies the record
// between the two buffers (pointers at +0x16C + 4*selector) and points the entry's per-render-index slot at the new record.
void CrowdPhysicsManager_FlipBuffers_82220170(char* pThis)
{
    int nOffset = 0;
    if (*(int*)(pThis + 0xFC0) == 0)
    {
        *(int*)(pThis + 0xFC0) = 1;
        *(int*)(pThis + 0xFC4) = 0;
    }
    else
    {
        *(int*)(pThis + 0xFC0) = 0;
        *(int*)(pThis + 0xFC4) = 1;
    }
    unsigned int i = 0;
    if (*(unsigned int*)(pThis + 0xFDC) != 0)
    {
        int nPtrOffset = 0;
        do
        {
            if (((1 << (i & 7)) & *(unsigned char*)((i >> 3) + *(int*)(pThis + 0x164))) != 0 &&
                *(int*)(*(int*)(pThis + 0xFB4) + nPtrOffset) != 0)
            {
                int nBufA = *(int*)(pThis + (*(int*)(pThis + 0xFC4) + 0x5B) * 4);
                int nBufB;
                if (g_831A46A8 == g_i_82CFE570)
                {
                    nBufB = *(int*)(pThis + (*(int*)(pThis + 0xFC0) + 0x5B) * 4) + nOffset;
                    sub_82220080((void*)(nBufA + nOffset), (void*)nBufB);
                }
                else
                {
                    nBufB = nBufA + nOffset;
                    if (*(char*)(nBufB + 6) != 0)
                    {
                        nBufA = *(int*)(pThis + (*(int*)(pThis + 0xFC0) + 0x5B) * 4);
                        sub_82220080((void*)(nBufA + nOffset), (void*)nBufB);
                    }
                }
                int nEntry = g_nRenderIndex * 0x340 + *(int*)(*(int*)(pThis + 0xFB4) + nPtrOffset);
                if (*(char*)(nEntry + 0x331) != 0 && nEntry != -0x10)
                {
                    *(int*)(nEntry + 0x31C) = *(int*)(pThis + (*(int*)(pThis + 0xFC4) + 0x5B) * 4) + nOffset;
                }
            }
            i++;
            nPtrOffset += 4;
            nOffset += 0x28;
        } while (i < *(unsigned int*)(pThis + 0xFDC));
    }
}

extern int g_nCrowdFlag_82DE4F18;                              // retail 82DE4F18
extern char g_bCrowd_82DE25C5;                                 // retail 82DE25C5
extern int g_nCrowdSlotState_82E61D34;                         // retail 82E61D34
extern HANDLE g_hCrowdEvent_82BAEFAC;                          // retail 82BAEFAC
extern int g_aCrowdCacheSlots_82D7C660[];                      // retail 82D7C660 (stride 0x30)
extern void sub_82333E80(int);                                 // retail 82333E80, declared only

extern float g_fCrowdPlaneLimit_82072204;                     // retail 82072204
// retail 82343480 - PROVISIONAL name: appends pOwner to the fixed-capacity (200) pointer list whose end pointer is at +0x80 and storage starts at +0x90, unless it is full or already listed.
void sub_82343480(char* pManager, char* pOwner)
{
    char** ppEnd = (char**)(pManager + 0x80);
    unsigned nCount = (unsigned)(((int)*ppEnd - (int)ppEnd - 0x10) >> 2);
    if (nCount > 0xC7)
        return;
    char** pData = (char**)(pManager + 0x90);
    for (unsigned i = 0; i < nCount; ++i)
    {
        if (pData[i] == pOwner)
            return;
    }
    if (*ppEnd != 0)
        **(char***)ppEnd = pOwner;
    *ppEnd = *ppEnd + 4;
}

// retail 823434E8 - PROVISIONAL name: when the point stored at (+0xA4)+4 lies in front of the plane through the three vectors at +0x130/+0x140/+0x150 (offset by +0x80) by less than the limit, clears +0x120 and queues the owner with the lazily created manager.
void CrowdPhysicsManager_PlaneCheck_823434E8(char* pThis)
{
    XMVECTOR vBase = *(XMVECTOR*)(pThis + 0x130);
    XMVECTOR vEdgeB = XMVectorSubtract(*(XMVECTOR*)(pThis + 0x140), vBase);
    XMVECTOR vEdgeC = XMVectorSubtract(*(XMVECTOR*)(pThis + 0x150), vBase);
    const float* pPoint = (const float*)(*(char**)(pThis + 0xA4) + 4);
    XMVECTOR vPoint = XMVectorSet(pPoint[0], pPoint[1], pPoint[2], pPoint[3]);
    XMVECTOR vDelta = XMVectorSubtract(vPoint, *(XMVECTOR*)(pThis + 0x80));
    XMVECTOR vNormal = XMVector3Cross(vEdgeC, vEdgeB);
    XMVECTOR vDot = XMVector3Dot(vDelta, vNormal);
    if (XMVector4Greater(XMVectorReplicate(g_fCrowdPlaneLimit_82072204), vDot))
    {
        pThis[0x120] = 0;
        if (g_pCrowdPhysicsManager_82DE2624 == 0)
        {
            void* pMem = new((eMemType)0x2F, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Crowd/Physics/cCrowdPhysicsManager.cpp", 0xC1) char[0x6B70];
            g_pCrowdPhysicsManager_82DE2624 = pMem ? CrowdPhysicsManager_Ctor_82342C80((char*)pMem) : 0;
        }
        sub_82343480(g_pCrowdPhysicsManager_82DE2624, pThis);
    }
}

// retail 82343600 - PROVISIONAL name: signals the crowd cache sync thread when the pool is valid and caching is active.
void CrowdPhysicsManager_SignalSync_82343600()
{
    if (g_nCrowdEnabled_82D7B620 == 0 || g_nCrowdMagic_82E61D30 != -0x5312F010 || g_bCrowdReady_82BAA3CA == 0 || g_nCrowdFlag_82DE4F18 == 0)
        return;
    if (g_831A46A8 == g_i_82CFE570)
    {
        g_nCrowdSlotState_82E61D34 = 1;
        return;
    }
    g_nCrowdSlotState_82E61D34 = 0;
    if (g_bCrowd_82DE25C5 == 0 || g_bCrowd_82DE2622 == 0 || g_nCrowdInit_82D7FFB0 != 0xAC71F)
        return;
    g_nCrowdInit_82D7FFB4 = 1;
    g_nCrowdInit_82D7FFA8 = 1;
    if (g_nCrowdInit_82D7FFA4 != 0)
    {
        unsigned int i = 0;
        int* p = g_aCrowdCacheSlots_82D7C660;
        do
        {
            sub_82333E80(*p);
            i++;
            p += 0xC;
        } while (i < (unsigned int)g_nCrowdInit_82D7FFA4);
    }
    g_nCrowdInit_82D7FFA8 = 0;
    SetEvent(g_hCrowdEvent_82BAEFAC);
}

// retail 82347170 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x58) tail-calling the scalar deleting destructor
void CrowdPhysicsManager_Slot0_82347170(char* pThis, unsigned flags)
{
    CrowdPhysicsManager_DeletingDtor_82342DB0(pThis - 0x58, flags);
}

// retail 8236F120 (PROVISIONAL name): false when pPos is further from the player's view position than the range (longer
// for objects with flag bit 7 at +0x234D) or lies behind it; also returns the squared distance and the projection
extern const float g_f820716F0, g_f820716F4; // retail 820716F0 / 820716F4
extern float g_f820722DC;                       // retail 820722DC
bool CrowdPhysics_IsInView_8236F120(const void* pObject, const __vector4* pPos, float* pfDot, float* pfDistSq)
{
    float fRangeSq = g_f820716F0;
    if (pObject && (((const unsigned char*)pObject)[0x234D] & 0x80))
        fRangeSq = g_f820716F4;
    char* pPlayer = (char*)g_pUnknown82DE3F3C;
    if (!pPlayer)
        return false;
    char* pView = *(char**)(pPlayer + 0x163C) + 0x110;
    XMVECTOR vDiff = XMVectorSubtract(*pPos, *(XMVECTOR*)(pView + 0x30));
    XMStoreScalar(pfDistSq, XMVector3Dot(vDiff, vDiff));
    if (*pfDistSq > fRangeSq)
        return false;
    XMVECTOR vForward = *(XMVECTOR*)(pView + 0x20);
    XMVECTOR vDir = XMVectorScale(vDiff, 1.0f / sqrtf(*pfDistSq));
    XMStoreScalar(pfDot, XMVector3Dot(vDir, vForward));
    return *pfDot >= g_f820722DC;
}

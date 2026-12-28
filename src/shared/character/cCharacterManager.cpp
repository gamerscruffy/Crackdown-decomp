#include "gameobjectmanager/cManagerBase.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/GOMManager.h"
#include "gameobjectmanager/cSpawner.h"
#include "fundamental/cClass.h"
#include "fundamental/Memory.h"

extern char Glob_82089424[];   // retail 82089424 "Civilian1"

// cCharacterManager (z:\rtw\depts\prog\libraries\shared\character\cCharacterManager.cpp) - raw-offset functional pass.

extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine);
extern void* sub_82297498(void* pThis, int nArg);          // GOM::cMemoryBlockList::cMemoryBlockList
extern void sub_825F52B8(void* pVec, void* pValue);        // Fun_Runtime::cVector<...>::push_back
extern void sub_82297560(void* pList, int nArg, int nMode); // GOM::cMemoryBlockList::Init
extern char Glob_82089458[];   // retail 82089458 (source file path string)
extern char* g_pUnknown82E52ACC;
extern char* g_pUnknown82E5253C;

extern void sub_82392140(void* pObj);   // retail 82392140 (cNonGameBase::Unknown82392140)
extern void sub_8239B2E0(void* pThis);  // retail 8239B2E0 (cLimboListManager::DestroyLimboObjects, base of cCharacterManager)

extern void sub_8213C980(void* pDst, const void* pSrc);    // retail 8213C980 (matrix copy)
extern char g_Mtx82C3E430[];                                // retail 82C3E430 (identity transform)
extern float g_f8207288C;                                   // retail 8207288C
extern float g_f82072F24;                                   // retail 82072F24
extern float g_f820722DC;                                   // retail 820722DC (0.0f)

extern int Linear_8239ADE8(int p0, int p1, int p2);        // retail 8239ADE8 (base constructor)
extern char Glob_82080E3C[], Glob_820A1B44[], Glob_8208A6E0[], Glob_8208A728[], Glob_8208A740[], Glob_8208A74C[], Glob_820A1900[], Glob_8208A750[];

// retail 82299358 - PROVISIONAL name (constructor): runs the base constructor with 0x98, installs the vtables and builds the two inline fixed pools (0x20 nodes of 0x1E0 bytes at +0x60, five slots at +0x3D30) plus the intrusive list heads at +0x3D00/+0x3DF0, then sets the list sizes (+0x3D18 = 2, +0x3D1C = 0x96) and clears the counters.
char* AI_cCharacterManager_Construct_82299358(char* pThis, int nArg)
{
    Linear_8239ADE8((int)pThis, nArg, 0x98);
    char* pPool = pThis + 0x60;
    *(int*)(pThis + 0x54) = (int)Glob_82080E3C;
    *(int*)(pThis + 0x58) = 1;
    *(int*)(pThis + 0x5C) = (int)Glob_820A1B44;
    *(int*)pThis = (int)Glob_8208A6E0;
    *(int*)(pThis + 0x54) = (int)Glob_8208A728;
    *(int*)(pThis + 0x5C) = (int)Glob_8208A740;
    *(int*)(pPool + 8) = 0;
    *(int*)(pPool + 0xC) = 0;
    *(int*)(pPool + 0x10) = 0;
    *(int*)(pPool + 4) = 0x20;
    *(int*)(pPool + 0x1C) = 0;
    *(int*)pPool = (int)Glob_8208A74C;
    *(int*)(pPool + 0x14) = (int)(pPool + 0x20);
    *(int*)(pPool + 0x18) = (int)(pPool + 0xA0);
    {
        int* pSlot = (int*)(pPool + 0x20);
        char* pNode = pPool + 0xA0;
        int nLeft = 0x20;
        do
        {
            *pSlot = (int)pNode;
            pSlot++;
            pNode += 0x1E0;
            nLeft--;
        } while (nLeft != 0);
    }
    char* pList0 = pThis + 0x3D00;
    *(int*)(pList0 + 4) = (int)pPool;
    *(int*)pList0 = (int)Glob_820A1900;
    *(int*)(pList0 + 0xC) = 0;
    *(int*)(pList0 + 8) = 0;
    *(int*)(pList0 + 0x10) = 0;
    *(int*)(pPool + 0x1C) = (int)pList0;
    *(int*)(pThis + 0x3D18) = 2;
    char* pPool2 = pThis + 0x3D30;
    *(int*)(pThis + 0x3D1C) = 0x96;
    *(int*)(pPool2 + 4) = 5;
    *(int*)(pPool2 + 8) = 0;
    *(int*)(pPool2 + 0xC) = 0;
    *(int*)(pPool2 + 0x10) = 0;
    *(int*)(pPool2 + 0x1C) = 0;
    *(int*)pPool2 = (int)Glob_8208A750;
    *(int*)(pPool2 + 0x14) = (int)(pPool2 + 0x20);
    *(int*)(pPool2 + 0x18) = (int)(pPool2 + 0x40);
    *(int*)(pPool2 + 0x20) = (int)(pPool2 + 0x40);
    *(int*)(pPool2 + 0x24) = (int)(pPool2 + 0x58);
    *(int*)(pPool2 + 0x28) = (int)(pPool2 + 0x70);
    *(int*)(pPool2 + 0x2C) = (int)(pPool2 + 0x88);
    *(int*)(pPool2 + 0x30) = (int)(pPool2 + 0xA0);
    char* pList1 = pThis + 0x3DF0;
    *(int*)pList1 = (int)Glob_820A1900;
    *(int*)(pList1 + 0xC) = 0;
    *(int*)(pList1 + 8) = 0;
    *(int*)(pList1 + 0x10) = 0;
    *(int*)(pList1 + 4) = (int)pPool2;
    *(int*)(pPool2 + 0x1C) = (int)pList1;
    *(int*)(pThis + 0x3D20) = 0;
    *(unsigned char*)(pThis + 0x3D14) = 0;
    *(unsigned char*)(pThis + 0x3D15) = 0;
    *(unsigned char*)(pThis + 0x3D16) = 0;
    return pThis;
}

extern void sub_82316548(void* pList);                      // retail 82316548 (list teardown)
extern void sub_82316A00(void* pPool);                      // retail 82316A00
extern void sub_823163D0(void* pList);                      // retail 823163D0
extern void sub_82316900(void* pPool);                      // retail 82316900
extern void sub_8234E560(void* pThis);                      // retail 8234E560 (cPoolBase<T>::~cPoolBase)
extern void DtorBody8239AE50(int* p);                       // retail 8239AE50

// retail 822994E0 - PROVISIONAL name (scalar deleting destructor, vtable 820F5E08): resets the vtables, tears down the two list heads and the two inline pools, runs the base destructor body and frees the object when bit 0 of nFlags is set.
char* AI_cCharacterManager_Destruct_822994E0(char* pThis, int nFlags)
{
    *(int*)pThis = (int)Glob_8208A6E0;
    *(int*)(pThis + 0x54) = (int)Glob_8208A728;
    *(int*)(pThis + 0x5C) = (int)Glob_8208A740;
    sub_82316548(pThis + 0x3DF0);
    char* pPool2 = pThis + 0x3D30;
    *(int*)pPool2 = (int)Glob_8208A750;
    sub_82316A00(pPool2);
    sub_8234E560(pPool2);
    sub_823163D0(pThis + 0x3D00);
    char* pPool = pThis + 0x60;
    *(int*)pPool = (int)Glob_8208A74C;
    sub_82316900(pPool);
    sub_8234E560(pPool);
    *(int*)(pThis + 0x5C) = (int)Glob_820A1B44;
    *(int*)(pThis + 0x54) = (int)Glob_82080E3C;
    DtorBody8239AE50((int*)pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

// retail 822995B8 - PROVISIONAL name (vtable 820F5E08 slot): spawns one "Civilian1" per character-list slot (count at +0x3D1C) in a row, then hands every spawned object to virtual slot 0xC and clears the +0x3D14..+0x3D16 group counters.
void AI_cCharacterManager_SpawnTestCrowd_822995B8(char* pThis)
{
    int aSpawned[172];
    unsigned int nCount = *(unsigned int*)(pThis + 0x3D1C);
    // ORIGINAL BUG: nothing limits nCount to the size of the local array.
    for (unsigned int i = 0; i < nCount; i++)
        aSpawned[i] = 0;

    __declspec(align(16)) char mtx[0x40];
    sub_8213C980(mtx, g_Mtx82C3E430);
    unsigned int nIndex = 0;
    if (nCount != 0)
    {
        float fZero = g_f820722DC;
        float fStep = g_f8207288C;
        float fZ = g_f82072F24;
        do
        {
            GOM::cGameObjectManager* pGOM = GOM::g_pGameObjectManager;
            GOM::cSpawner spawner;
            spawner.m_pObject = 0;
            spawner.m_pPrototype = pGOM->FindPrototype(Glob_82089424, **(const Fun_Runtime::cClass**)(pThis + 8));
            spawner.m_pLocation = (const Fun_Runtime::Mtx*)mtx;
            spawner.m_pOwner = 0;
            spawner.m_nUnknown10 = 2;
            spawner.m_nUniqueID = 0;
            spawner.m_fUnknown18 = fZero;
            spawner.m_bUnknown1C = false;
            spawner.m_bUnknown1D = false;
            *(float*)(mtx + 0x30) = (float)(long long)nIndex * fStep;
            *(float*)(mtx + 0x34) = fStep;
            *(float*)(mtx + 0x38) = fZ;
            pGOM->SpawnGameObject(&spawner);
            aSpawned[nIndex] = (int)spawner.m_pObject;
            nIndex++;
        } while (nIndex < *(unsigned int*)(pThis + 0x3D1C));
    }
    for (unsigned int j = 0; j < *(unsigned int*)(pThis + 0x3D1C); j++)
    {
        if (aSpawned[j] != 0)
            ((void (*)(void*, int))(*(void***)pThis)[0x30 / 4])(pThis, aSpawned[j]);
    }
    *(unsigned char*)(pThis + 0x3D14) = 0;
    *(unsigned char*)(pThis + 0x3D15) = 0;
    *(unsigned char*)(pThis + 0x3D16) = 0;
}

// retail 82299740 - PROVISIONAL name: despawns every character in the list at +0x10..+0x14 (the callee removes each entry; the loop re-reads the vector every pass), then flushes the limbo list.
void AI_cCharacterManager_DestroyAll_82299740(char* pThis)
{
    if (*(int*)(pThis + 0x14) != *(int*)(pThis + 0x10))
    {
        do
        {
            char* pChar = **(char***)(pThis + 0x10);
            char* pTarget = pChar; // the object itself when it has no link at +0x141C
            int nLink = *(int*)(pChar + 0x141C);
            if (nLink != 0 && nLink - 0x20 != 0)
                pTarget = (char*)(nLink - 0x20);
            sub_82392140(pTarget);
        } while (*(int*)(pThis + 0x14) != *(int*)(pThis + 0x10));
    }
    sub_8239B2E0(pThis);
}

// retail 82299B18 - PROVISIONAL name: create the two memory block lists (sizes at +0x3D18 / +0x3D1C) and init them
void AI_cCharacterManager_InitMemoryLists_82299B18(char* pThis)
{
    void* pList = sub_82381650(0xC, 3, Glob_82089458, 0x126);
    void* pStored = 0;
    if (pList != 0)
        pStored = sub_82297498(pList, *(int*)(pThis + 0x3D18));
    sub_825F52B8(pThis + 0x34, &pStored);
    sub_82297560(**(void***)(pThis + 0x38), *(int*)(g_pUnknown82E52ACC + 8), 3);
    pList = sub_82381650(0xC, 3, Glob_82089458, 0x12D);
    pStored = 0;
    if (pList != 0)
        pStored = sub_82297498(pList, *(int*)(pThis + 0x3D1C));
    sub_825F52B8(pThis + 0x34, &pStored);
    sub_82297560(*(void**)(*(char**)(pThis + 0x38) + 4), *(int*)(g_pUnknown82E5253C + 8), 3);
}

extern float g_f82072F40;                                   // retail 82072F40 (2.0f)
void AI_cCharacterManager_UpdatePass2_8229A600(char* pThis, float fTime, float fDouble); // retail 8229A600 (defined below)
void AI_cCharacterManager_UpdatePass3_8229AB58(char* pThis, float fTime, float fDouble); // retail 8229AB58 (defined below)
void AI_cCharacterManager_UpdateActive_8229A738(char* pThis, float fTime, float fDouble); // retail 8229A738 (defined below)

void AI_cCharacterManager_UpdatePass1_8229A498(char* pThis, float fTime, float fDouble); // retail 8229A498 (defined below)
char AI_cCharacterManager_CanUpdate_8229AA28(char* pChar, char bArg);          // retail 8229AA28 (defined below)
extern void sub_822A0C30(void* pChar, float fTime);                // retail 822A0C30

// retail 82299C00 - PROVISIONAL name: per-frame character update; characters whose +0x234A byte matches +0x3D16 of the manager get the doubled time.
void AI_cCharacterManager_TickCharacters_82299C00(char* pThis, float fTime)
{
    float fDouble = fTime * g_f82072F40;
    AI_cCharacterManager_UpdatePass1_8229A498(pThis, fTime, fDouble);
    int* pIt = *(int**)(pThis + 0x10);
    if (*(int**)(pThis + 0x14) != pIt)
    {
        do
        {
            char* pChar = (char*)*pIt;
            if ((*(unsigned char*)(pChar + 0x234D) & 0x80) != 0)
            {
                if (AI_cCharacterManager_CanUpdate_8229AA28(pChar, 1) != 0)
                {
                    if (*(unsigned char*)(pChar + 0x234A) == *(unsigned char*)(pThis + 0x3D16))
                        sub_822A0C30(pChar, fDouble);
                }
                else
                    sub_822A0C30(pChar, fTime);
            }
            else
                sub_822A0C30(pChar, fTime);
            pIt++;
        } while (*(int**)(pThis + 0x14) != pIt);
    }
}

// retail 82299CE0 - PROVISIONAL name: tick that runs the three character update passes with the time and its double.
void AI_cCharacterManager_Tick_82299CE0(char* pThis, float fTime)
{
    float fDouble = g_f82072F40 * fTime;
    AI_cCharacterManager_UpdatePass2_8229A600(pThis, fTime, fDouble);
    AI_cCharacterManager_UpdatePass3_8229AB58(pThis, fTime, fDouble);
    AI_cCharacterManager_UpdateActive_8229A738(pThis, fTime, fDouble);
}

extern void sub_8239AEC8(void* pThis, void* pObj);         // retail 8239AEC8 (cLimboListManager::AddToLimbo)

// retail 8229A0D8 - PROVISIONAL name (vtable 8208A710 slot, destroy-object override): a character linked through +0x141C is destroyed via its owner object; the object being ticked (82DE2688) is only flagged for deferred deletion; anything else goes to the limbo list.
void AI_cCharacterManager_DestroyObject_8229A0D8(char* pThis, char* pChar)
{
    int nLink = *(int*)(pChar + 0x141C);
    if (nLink != 0 && nLink - 0x20 != 0)
    {
        sub_82392140((void*)(nLink - 0x20));
        return;
    }
    if (g_pProtectedObject82DE2688 != 0 && (cNonGameBase*)pChar == g_pProtectedObject82DE2688)
    {
        g_bDeleteDeferred82DE2685 = true;
        return;
    }
    sub_8239AEC8(pThis, pChar);
}

extern int g_n82BAE760;                                                      // retail 82BAE760
extern unsigned char g_b82DE2581;                                            // retail 82DE2581
extern char* sub_8239AF78(void* pThis, void* pProto);                        // retail 8239AF78 (cLimboListManager::TakeObjectWithPrototype)
extern char* sub_8239B030(void* pThis, void* pSpawner, char* pObj);          // retail 8239B030 (cLimboListManager::SpawnFromObject)
extern char* sub_8239B0B0(void* pThis, void* pSpawner, char* pObj);          // retail 8239B0B0 (cLimboListManager::ReuseObject)
extern char* sub_8239B118(void* pThis, void* pSpawner);                      // retail 8239B118 (cLimboListManager::TakeMatchingObject)
extern char sub_8239B278(void* pThis, void* pProto);                         // retail 8239B278 (cLimboListManager::HasSpareCapacity)
struct sSpawnInfo_Raw { int n; int a; int b; int c; };

extern void* g_p82DE2584;                                                    // retail 82DE2584 (character manager singleton)
extern char g_Vtbl8207B734[];                                                // retail 8207B734 (scoped link node vtable)
extern int* sub_8236AF60(void* pList);                                       // retail 8236AF60

// retail 82299DF0 - PROVISIONAL name (vtable 8208A710 slot): if the character has the 0x80 flag at +0x234D and the list at manager+0x3DF0 is non-empty, takes a node from that list and relinks it onto the intrusive link at pChar+0x20. Returns 1 when relinked.
int AI_cCharacterManager_RelinkToList_82299DF0(void* pThis, char* pChar)
{
    char* pMgr = (char*)g_p82DE2584;
    if ((*(unsigned char*)(pChar + 0x234D) & 0x80) == 0)
        return 0;
    if (*(int*)(*(char**)(pMgr + 0x3DF4) + 4) == *(int*)(pMgr + 0x3E00))
        return 0;
    int* pSlot = sub_8236AF60(pMgr + 0x3DF0);
    int aLink[4];                       // scoped link node
    aLink[3] = (int)(pChar + 0x20);
    aLink[0] = (int)g_Vtbl8207B734;
    if (aLink[3] != 0)
    {
        int* p = (int*)(pChar + 0x24);
        aLink[2] = (int)p;
        aLink[1] = p[1];
        p[1] = (int)aLink;
        ((int*)aLink[1])[2] = (int)aLink;
    }
    if (pSlot[3] != 0)
    {
        ((int*)pSlot[2])[1] = pSlot[1];
        ((int*)pSlot[1])[2] = pSlot[2];
    }
    pSlot[3] = aLink[3];
    if (aLink[3] != 0)
    {
        int* q = (int*)(aLink[3] + 4);
        pSlot[2] = (int)q;
        pSlot[1] = q[1];
        q[1] = (int)pSlot;
        ((int*)pSlot[1])[2] = (int)pSlot;
        if (aLink[3] != 0)
        {
            ((int*)aLink[2])[1] = aLink[1];
            ((int*)aLink[1])[2] = aLink[2];
        }
    }
    return 1;
}

// retail 82299F28 - PROVISIONAL name (Spawn override, vtable 8208A710): spawns the object for pSpawner, reusing a parked (limbo) object of the same prototype/class when one exists. Returns the spawned object (0 when virtual slot 0x34 reports the "none" id).
char* AI_cCharacterManager_Spawn_82299F28(char* pThis, char* pSpawner)
{
    sSpawnInfo_Raw info;
    sSpawnInfo_Raw* pInfo = ((sSpawnInfo_Raw* (*)(sSpawnInfo_Raw*, void*, void*))(*(void***)pThis)[0x34 / 4])(&info, pThis, pSpawner);
    if (g_n82BAE760 == pInfo->n)
        return 0;
    if (g_b82DE2581 == 0)
    {
        char* pObj = sub_8239AF78(pThis, *(void**)(pSpawner + 4));
        if (pObj != 0)
            return sub_8239B030(pThis, pSpawner, pObj);
        int* pBegin = *(int**)(pThis + 0x48);
        int* pEnd = *(int**)(pThis + 0x4C);
        int* pClassSrc = *(int**)(*(char**)(pSpawner + 4) + 0x3C);
        if (pBegin != pEnd)
        {
            int nWanted = *pClassSrc;
            do
            {
                char* pFoundObj = (char*)pBegin[0];
                int* pCls = (int*)pBegin[2];
                int nCls = *pCls;
                pBegin += 3;
                if (nWanted == nCls)
                {
                    // found: erase the entry (shift the rest down by one 12-byte slot)
                    int* pDst = pBegin - 3;
                    int* pLast = *(int**)(pThis + 0x4C);
                    if (pBegin != pLast)
                    {
                        do
                        {
                            pDst[0] = pBegin[0];
                            pDst[1] = pBegin[1];
                            pDst[2] = pBegin[2];
                            pBegin += 3;
                            pDst += 3;
                        } while (pBegin != pLast);
                    }
                    *(int*)(pThis + 0x4C) = *(int*)(pThis + 0x4C) - 0xC;
                    if (pFoundObj != 0)
                        return sub_8239B0B0(pThis, pSpawner, pFoundObj);
                    goto NoReuse;
                }
            } while (pBegin != pEnd);
        }
NoReuse:
        if (sub_8239B278(pThis, *(void**)(pSpawner + 4)) == 0)
            return sub_8239B118(pThis, pSpawner);
    }
    GOM::g_pGameObjectManager->SpawnGameObject((GOM::cSpawner*)pSpawner);
    return *(char**)pSpawner;
}

// retail 8229A128 - PROVISIONAL name (RegisterGameObject override, vslot 0x3C): adds the character to the sorted list at +0xC and assigns it to a group (+0x234A) by the +0x3D14/+0x3D15 counters.
void AI_cCharacterManager_RegisterGameObject_8229A128(char* pThis, char* pChar)
{
    InsertSortedObject(*(cManagerBase::tObjectList*)(pThis + 0xC), (cNonGameBase*)pChar);
    *(int*)(pThis + 0x3D20) = *(int*)(pThis + 0x3D20) + 1;
    *(unsigned char*)(pChar + 0xEC) = 0;
    if ((*(unsigned char*)(pChar + 0x234D) & 0x80) != 0)
    {
        unsigned char nB = *(unsigned char*)(pThis + 0x3D15);
        unsigned char nA = *(unsigned char*)(pThis + 0x3D14);
        if (nA > nB)
        {
            *(unsigned char*)(pThis + 0x3D15) = nB + 1;
            *(unsigned char*)(pChar + 0x234A) = 1;
        }
        else
        {
            *(unsigned char*)(pThis + 0x3D14) = nA + 1;
            *(unsigned char*)(pChar + 0x234A) = 0;
        }
    }
    else
        *(unsigned char*)(pChar + 0x234A) = 2;
}

// retail 8229A1C8 - PROVISIONAL name (UnRegisterGameObject override, vslot 0x40): removes the character from the sorted list at +0xC (lower-bound search) when found and not yet unregistered (+0xEC), and gives its group slot back (+0x234A set to 0xFE).
void AI_cCharacterManager_UnRegisterGameObject_8229A1C8(char* pThis, char* pChar)
{
    cManagerBase::tObjectList& list = *(cManagerBase::tObjectList*)(pThis + 0xC);
    cManagerBase::tObjectList::iterator it = list.begin();
    int nCount = list.end() - list.begin();
    while (nCount > 0)
    {
        int nHalf = nCount / 2;
        if ((char*)it[nHalf] < pChar)
        {
            it += nHalf + 1;
            nCount -= nHalf + 1;
        }
        else
        {
            nCount = nHalf;
        }
    }
    if ((char*)*it == pChar && *(unsigned char*)(pChar + 0xEC) == 0)
    {
        *(int*)(pThis + 0x3D20) = *(int*)(pThis + 0x3D20) - 1;
        list.erase(it);
        *(unsigned char*)(pChar + 0xEC) = 1;
        unsigned char nGroup = *(unsigned char*)(pChar + 0x234A);
        if (nGroup < 1)
        {
            *(unsigned char*)(pThis + 0x3D14) = *(unsigned char*)(pThis + 0x3D14) - 1;
            *(unsigned char*)(pChar + 0x234A) = 0xFE;
        }
        else if (nGroup == 1)
        {
            *(unsigned char*)(pThis + 0x3D15) = *(unsigned char*)(pThis + 0x3D15) - 1;
            *(unsigned char*)(pChar + 0x234A) = 0xFE;
        }
        else if (nGroup < 3)
        {
            *(unsigned char*)(pChar + 0x234A) = 0xFE;
        }
    }
}

// retail 82299D50 (PROVISIONAL name): re-buckets a character between the manager's two byte counters (+0x3D14 / +0x3D15) according to the mode byte at +0x3D16: counts it into the new bucket, takes it out of the old one (flag at obj+0x234A) and stores the new bucket flag. Does nothing unless the object's +0x107B or +0x107A byte is zero.
void sub_82299D50(void* pThis, void* pObj)
{
    char* pMgr = (char*)pThis;
    char* pChr = (char*)pObj;
    bool bRun = false;
    if (pChr[0x107B] == 0 || pChr[0x107A] == 0)
        bRun = true;
    if (!bRun)
        return;
    bool bNew;
    if ((unsigned char)pMgr[0x3D16] == 1)
    {
        bNew = false;
        pMgr[0x3D14] = (char)(pMgr[0x3D14] + 1);
    }
    else
    {
        bNew = true;
        pMgr[0x3D15] = (char)(pMgr[0x3D15] + 1);
    }
    if ((unsigned char)pChr[0x234A] == 1)
        pMgr[0x3D15] = (char)(pMgr[0x3D15] - 1);
    else
        pMgr[0x3D14] = (char)(pMgr[0x3D14] - 1);
    pChr[0x234A] = (char)bNew;
}
extern void sub_823C7310(void* pPool, void* pNode); // retail 823C7310 (node free)
extern char* g_pUnknown82DE2674;                     // retail 82DE2674 (cGameManager instance)
extern unsigned int g_nUnknown8307107C;              // retail 8307107C (game tick count, bit 0 tested)

// retail 8229A3A0 - PROVISIONAL name: empties the intrusive list at +0x3DF0 (first/last at +8/+0xC, count at +0x10, node pool at +4), passing each node's object (link at node+0x14, object = link-0x20) to 82299D50 first; then caches bit 0 of the game tick in +0x3D16.
void AI_cCharacterManager_ClearList_8229A3A0(char* pThis, float fTime, float fDouble)
{
    if (*(int*)(pThis + 0x3DF8) != 0)
    {
        char* pList = pThis + 0x3DF0;
        do
        {
            int nLink = *(int*)(*(char**)(pThis + 0x3DF8) + 0x14);
            if (nLink != 0 && nLink - 0x20 != 0)
                sub_82299D50(pThis, (void*)(nLink - 0x20));
            int* pNode = *(int**)(pThis + 0x3DF8);
            if (*(int**)(pList + 0xC) == pNode)
                *(int*)(pList + 0xC) = pNode[0];
            if (*(int**)(pList + 0x8) == pNode)
                *(int*)(pList + 0x8) = pNode[1];
            if (pNode[0] != 0)
                *(int*)(pNode[0] + 4) = pNode[1];
            if (pNode[1] != 0)
                *(int*)(pNode[1]) = pNode[0];
            pNode[1] = 0;
            pNode[0] = 0;
            *(int*)(pList + 0x10) = *(int*)(pList + 0x10) - 1;
            sub_823C7310(*(void**)(pList + 0x4), pNode);
        } while (*(int*)(pThis + 0x3DF8) != 0);
    }
    if (g_pUnknown82DE2674 != 0)
        *(unsigned char*)(pThis + 0x3D16) = (g_nUnknown8307107C & 1) != 0;
}

extern char sub_822A0088(void* pChar);              // retail 822A0088
extern void sub_822A11D8(void* pChar);              // retail 822A11D8
extern void sub_822A28D0(void* pChar, float fTime); // retail 822A28D0

// retail 8229A498 - PROVISIONAL name: first update pass over the character list at +0x10..+0x14 (flagged characters of the active group use the doubled time and virtual slots 0x54/0x58).
void AI_cCharacterManager_UpdatePass1_8229A498(char* pThis, float fTime, float fDouble)
{
    int* pIt = *(int**)(pThis + 0x10);
    if (*(int**)(pThis + 0x14) != pIt)
    {
        do
        {
            char* pChar = (char*)*pIt;
            if ((*(unsigned char*)(pChar + 0x234D) & 0x80) != 0)
            {
                if (sub_822A0088(pChar) != 0)
                {
                    unsigned char bDone = 0;
                    if (*(unsigned char*)(pChar + 0x234B) == 1)
                    {
                        sub_822A28D0(pChar, fDouble);
                        bDone = 1;
                    }
                    if (*(unsigned char*)(pChar + 0x234A) == *(unsigned char*)(pThis + 0x3D16))
                    {
                        sub_822A11D8(pChar);
                        if (bDone == 0)
                            sub_822A28D0(pChar, fDouble);
                        ((void (*)(void*, float))(*(void***)pChar)[0x54 / 4])(pChar, fDouble);
                        ((void (*)(void*, float))(*(void***)pChar)[0x58 / 4])(pChar, fDouble);
                    }
                }
            }
            else if (sub_822A0088(pChar) != 0)
            {
                sub_822A11D8(pChar);
                sub_822A28D0(pChar, fTime);
                ((void (*)(void*, float))(*(void***)pChar)[0x54 / 4])(pChar, fTime);
                ((void (*)(void*, float))(*(void***)pChar)[0x58 / 4])(pChar, fTime);
            }
            pIt++;
        } while (*(int**)(pThis + 0x14) != pIt);
    }
}

extern void sub_822DA9E0(void* pSub, int nValue, unsigned char nA, unsigned char nB); // retail 822DA9E0
extern void sub_822DAD00(void* pSub, int nValue, unsigned char nA, unsigned char nB); // retail 822DAD00

// retail 8229A600 - PROVISIONAL name: second update pass; calls virtual slot 0x5C (active-group flagged characters get the doubled time), then runs the character's +0x1430 sub-object action (bit 0x10 / 0x04 of +0x121).
void AI_cCharacterManager_UpdatePass2_8229A600(char* pThis, float fTime, float fDouble)
{
    int* pIt = *(int**)(pThis + 0x10);
    if (*(int**)(pThis + 0x14) != pIt)
    {
        do
        {
            char* pChar = (char*)*pIt;
            float fUse;
            bool bCall;
            if ((*(unsigned char*)(pChar + 0x234D) & 0x80) != 0)
            {
                bCall = sub_822A0088(pChar) != 0 && *(unsigned char*)(pChar + 0x234A) == *(unsigned char*)(pThis + 0x3D16);
                fUse = fDouble;
            }
            else
            {
                bCall = sub_822A0088(pChar) != 0;
                fUse = fTime;
            }
            if (bCall)
                ((void (*)(void*, float))(*(void***)pChar)[0x5C / 4])(pChar, fUse);
            char* pSub = pChar + 0x1430;
            int nVal = *(int*)(pSub + 0x19C);
            if (nVal != 0)
            {
                unsigned char nFl = *(unsigned char*)(pSub + 0x121);
                if ((nFl & 0x10) != 0)
                    sub_822DA9E0(pSub, nVal, *(unsigned char*)(pSub + 0x12E), *(unsigned char*)(pSub + 0x12F));
                else if ((nFl & 0x04) != 0)
                    sub_822DAD00(pSub, nVal, *(unsigned char*)(pSub + 0x12E), *(unsigned char*)(pSub + 0x12F));
            }
            pIt++;
        } while (*(int**)(pThis + 0x14) != pIt);
    }
}

extern char* sub_8213BD68(void* pMgr, int nType);  // returns object with vector begin at +4, end at +8
extern char* g_pUnknown82DE267C;                    // retail 82DE267C
extern int g_nTrait_830A33AC;                       // retail 830A33AC
extern float g_f82070E6C;                           // retail 82070E6C
extern float g_f82BAE7F4;                           // retail 82BAE7F4

extern float g_f82BAE7E0;                                                    // retail 82BAE7E0
extern float g_f820701F0;                                                    // retail 820701F0 (900.0f)
extern float g_f82070DD0;                                                    // retail 82070DD0 (0.3f)
extern int g_n82DE2708;                                                      // retail 82DE2708
extern char sub_822A0088(void* pChar);                                       // retail 822A0088
extern void sub_822A06B0(void* pChar, float fTime);                          // retail 822A06B0
extern void sub_822A52E0(void* pChar, float fTime);                          // retail 822A52E0
extern void sub_82395678(void* pChar);                                       // retail 82395678

// retail 8229A738 - PROVISIONAL name (called from Tick): walks the active character list (+0x10..+0x14), updates each character that is active this frame (fDouble when it is the next-frame bucket, fTime otherwise), and drops far-away idle characters (state > 4, no pending action, beyond the distance limit, not flagged) from the list via cNonGameBase::Unknown82392140.
void AI_cCharacterManager_UpdateActive_8229A738(char* pThis, float fTime, float fDouble)
{
    char*** ppCur = (char***)*(char****)(pThis + 0x10);
    if (*(char****)(pThis + 0x14) == (char***)ppCur)
        return;
    float fLimitTime = g_f820701F0;
    float fLimitRate = g_f82070DD0;
    do
    {
        char* pChar = (char*)*ppCur;
        bool bUpdate;
        float fUse = fTime;
        bool bSkip = false;
        if ((*(unsigned char*)(pChar + 0x234D) & 0x80) != 0 && sub_822A0088(pChar) != 0)
        {
            bUpdate = true;
            if (*(unsigned char*)(pChar + 0x234B) >= 4)
            {
                char* pRef = *(char**)(pChar + 0x934);
                char bRef = pRef != 0 ? *(pRef + 0x524) : 0;
                if (bRef == 0)
                {
                    if (*(unsigned char*)(pChar + 0x234A) != *(unsigned char*)(pThis + 0x3D16))
                        bSkip = true;
                    else
                        fUse = fDouble;
                }
            }
        }
        else
        {
            int nC4 = *(int*)(pChar + 0xC4);
            int nLink = *(int*)(pChar + 0x141C);
            bUpdate = (*(unsigned char*)(pChar + 0xBB) & 1) != 0 && (nC4 == 0 || (nLink != 0 && nLink != 0x20));
            bSkip = !bUpdate;
        }
        if (!bSkip)
        {
            sub_822A06B0(pChar, fUse);
            sub_822A52E0(pChar, fUse);
            ((void (*)(void*))(*(void***)pChar)[0x64 / 4])(pChar);
        }
        char* pPool = *(char**)(pChar + 0x170);
        if (*(pPool + (g_n82DE2708 + 1) * 0x340) != 0 && pPool != 0)
            sub_82395678(pChar);
        bool bAdvance = true;
        if (((char (*)(void*))(*(void***)pChar)[0xC4 / 4])(pChar) == 0
            && *(unsigned char*)(pChar + 0x234B) > 4 && *(int*)(pChar + 0xE0) != 0)
        {
            float* v = (float*)((unsigned int)((void* (*)(void*))(*(void***)pChar)[0xBC / 4])(pChar) & ~15u);
            float fDistSq = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
            if (fDistSq < g_f82BAE7E0
                && ((char (*)(void*))(*(void***)pChar)[0x214 / 4])(pChar) == 0
                && (*(unsigned char*)(pChar + 0x1551) & 0x10) == 0
                && *(float*)(pChar + 0x2340) > fLimitTime
                && *(float*)(pChar + 0x2344) < fLimitRate)
            {
                int nIndex = ((char*)ppCur - *(char**)(pThis + 0x10)) >> 2;
                int nOwnerLink = *(int*)(pChar + 0x141C);
                if (nOwnerLink != 0 && nOwnerLink != 0x20)
                    sub_82392140((char*)nOwnerLink - 0x20);
                else
                    sub_82392140(pChar);
                ppCur = (char***)(*(char**)(pThis + 0x10) + nIndex * 4);
                bAdvance = false;
            }
        }
        if (bAdvance)
            ppCur = ppCur + 1;
    } while (*(char****)(pThis + 0x14) != (char***)ppCur);
}

// retail 8229AA28 - PROVISIONAL name: whether the character may be updated this frame (state +0x234B: >4 always, 4 only when not out of range or the trait list holds no character linked to it).
char AI_cCharacterManager_CanUpdate_8229AA28(char* pChar, char bArg)
{
    unsigned int nState = *(unsigned char*)(pChar + 0x234B);
    if ((int)nState > 4)
        return 1;
    if (nState == 4)
    {
        if (!(*(float*)(pChar + 0x2344) > g_f82070E6C) || !(*(float*)(pChar + 0x233C) < g_f82BAE7F4))
        {
            if (bArg == 0)
                return 1;
            char* pList = sub_8213BD68(g_pUnknown82DE267C, g_nTrait_830A33AC);
            int* pIt = *(int**)(pList + 4);
            if (*(int**)(pList + 8) != pIt)
            {
                do
                {
                    int nLink = *(int*)(*(char**)pIt + 0x124);
                    char* pOwner = (char*)(nLink - 0x20);
                    if (nLink == 0)
                        pOwner = 0;
                    void* pSub = *(void**)(pOwner + 0x1420);
                    void* pResult = ((void* (*)(void*))(*(void***)pSub)[0x1C / 4])(pSub);
                    if (pResult == pChar + 0x20)
                        return 0;
                    pIt++;
                } while (*(int**)(pList + 8) != pIt);
            }
            if (!((char (*)(void*))(*(void***)pChar)[0xC4 / 4])(pChar))
            {
                // ORIGINAL BUG: the +0x53C flag is read and its result discarded; the function returns 0 either way.
                (void)(*(unsigned char*)(pChar + 0x53C) & 0x40);
            }
        }
    }
    return 0;
}

extern void sub_822A0780(void* pChar, float fTime); // retail 822A0780
extern char* g_pUnknown82DE23D4;                     // retail 82DE23D4

// retail 8229AB58 - PROVISIONAL name: third update pass; calls virtual slot 0x64 then 822A0780 for characters that may update (active-group flagged characters use the doubled time and mark their slot in the 82DE23D4 table).
void AI_cCharacterManager_UpdatePass3_8229AB58(char* pThis, float fTime, float fDouble)
{
    int* pIt = *(int**)(pThis + 0x10);
    if (*(int**)(pThis + 0x14) != pIt)
    {
        do
        {
            char* pChar = (char*)*pIt;
            if ((*(unsigned char*)(pChar + 0x234D) & 0x80) != 0 && sub_822A0088(pChar) != 0)
            {
                if (AI_cCharacterManager_CanUpdate_8229AA28(pChar, 0) != 0)
                {
                    if (*(unsigned char*)(pChar + 0x234A) == *(unsigned char*)(pThis + 0x3D16))
                    {
                        ((void (*)(void*))(*(void***)pChar)[0x64 / 4])(pChar);
                        sub_822A0780(pChar, fDouble);
                        char* pMgr = g_pUnknown82DE23D4;
                        char* pTable = *(char**)(pMgr + (*(int*)(pMgr + 0xFC0) + 0x5B) * 4);
                        *(unsigned char*)(pTable + *(int*)(pChar + 0x19A4) * 0x28 + 6) = 1;
                    }
                    else
                    {
                        ((void (*)(void*))(*(void***)pChar)[0x64 / 4])(pChar);
                    }
                }
                else
                {
                    ((void (*)(void*))(*(void***)pChar)[0x64 / 4])(pChar);
                    sub_822A0780(pChar, fTime);
                }
            }
            else if (sub_822A0088(pChar) != 0)
            {
                ((void (*)(void*))(*(void***)pChar)[0x64 / 4])(pChar);
                sub_822A0780(pChar, fTime);
            }
            pIt++;
        } while (*(int**)(pThis + 0x14) != pIt);
    }
}

// retail 82299A70 - PROVISIONAL name: maps the key *pKey to list 0 (key == *82E52ACC) or list 1 (key == *82E5253C) of the block lists at +0x38 and returns the first 8-byte entry whose first byte is set (0 when none).
char* AI_cCharacterManager_FindActiveEntry_82299A70(char* pThis, int* pKey)
{
    int nKey = *pKey;
    int nIdx;
    if (nKey == *(int*)g_pUnknown82E52ACC)
        nIdx = 0;
    else if (nKey == *(int*)g_pUnknown82E5253C)
        nIdx = 1;
    else
        return 0;
    char** ppLists = *(char***)(pThis + 0x38);
    unsigned int nCount = *(unsigned int*)(ppLists[nIdx] + 4);
    for (unsigned int i = 0; i < nCount; i++)
    {
        char* pEntry = *(char**)ppLists[nIdx] + i * 8;
        if (*(unsigned char*)pEntry != 0)
            return pEntry;
    }
    return 0;
}

// retail 82299BF0 - PROVISIONAL name: forwards to ClearList with the time and its double (x 2.0f, same constant as the Tick functions)
void AI_cCharacterManager_ClearListScaled_82299BF0(char* pThis, float fTime)
{
    AI_cCharacterManager_ClearList_8229A3A0(pThis, fTime, fTime * g_f82072F40);
}

// retail 823172E8 (PROVISIONAL name): secondary vtable slot 0 (vtable 8208A748) - this-adjusting thunk (-0x5C) tail-calling the cCharacterManager scalar deleting destructor
char* AI_cCharacterManager_Slot0_823172E8(char* pThis, int nFlags)
{
    return AI_cCharacterManager_Destruct_822994E0(pThis - 0x5C, nFlags);
}

// retail 82317440 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x54) tail-calling the cCharacterManager scalar deleting destructor
char* AI_cCharacterManager_Slot0_82317440(char* pThis, int nFlags)
{
    return AI_cCharacterManager_Destruct_822994E0(pThis - 0x54, nFlags);
}

#include <xtl.h>

extern void Linear_82297E40(void* pProfile);                    // retail 82297E40 (ragdoll profile constructor)
extern void cRagdollProfile_DtorBody_82297F10(void* pProfile);  // retail 82297F10
extern void sub_829D3560(void* pThis, void* pTransform);        // retail 829D3560

// retail 822BE400: cCharacterManager vtable 8208A748 slot 15 (PROVISIONAL name): runs slot 0x14 with a fresh profile.
void cCharacterManager_Slot15_822BE400(char* pThis, void* pA, void* pB)
{
    __declspec(align(16)) char acProfile[0x1C0];
    Linear_82297E40(acProfile);
    (*(void (**)(char*, void*, void*, void*))(*(char**)pThis + 0x14))(pThis, pA, pB, acProfile);
    cRagdollProfile_DtorBody_82297F10(acProfile);
}

// retail 822BE368: cCharacterManager vtable 8208A748 slot 13 (PROVISIONAL name): leaves the pending state, then runs slot 0xC.
void cCharacterManager_Slot13_822BE368(char* pThis, void* pA, void* pB)
{
    if (*(unsigned char*)(pThis + 0xB0))
    {
        sub_829D3560(pThis, *(char**)(*(char**)(pThis + 0x30) + 0x1C) + 0x30);
        __stvx(__vzero(), pThis, 0x20);
        *(unsigned char*)(pThis + 0xB0) = 0;
    }
    __declspec(align(16)) char acProfileA[0x1C0];
    __declspec(align(16)) char acProfileB[0x1C0];
    Linear_82297E40(acProfileA);
    Linear_82297E40(acProfileB);
    (*(void (**)(char*, void*, void*, void*, void*))(*(char**)pThis + 0xC))(pThis, pA, pB, acProfileA, acProfileB);
    cRagdollProfile_DtorBody_82297F10(acProfileB);
    cRagdollProfile_DtorBody_82297F10(acProfileA);
}

extern "C" void* vtbl_PoolList_820A1900[];
extern void Dtor_8229D9D8(void* p);                    // retail 8229D9D8, declared only
extern void sub_823C7310(void* pPool, void* pNode);    // retail 823C7310, declared only

// retail 82316B58: PROVISIONAL name; destroys a pooled node and returns it to the pool's ring of free slots.
void cCharacterManager_PoolFree_82316B58(unsigned* pPool, char* pNode)
{
    Dtor_8229D9D8(pNode + 8);
    ((char**)pPool[5])[pPool[4]] = pNode;
    unsigned n = pPool[4] + 1;
    pPool[4] = n;
    pPool[2]--;
    if (n >= pPool[1])
        pPool[4] = 0;
}

#define CHARMGR_RESET_LIST(NAME, FREE, CAST)                  \
    void NAME(void** pThis)                                   \
    {                                                         \
        pThis[0] = vtbl_PoolList_820A1900;                    \
        if (pThis[1] != 0)                                    \
        {                                                     \
            void* pNode = pThis[2];                           \
            while (pNode != 0)                                \
            {                                                 \
                void* pNext = ((void**)pNode)[1];             \
                FREE((CAST)pThis[1], (char*)pNode);           \
                pNode = pNext;                                \
            }                                                 \
            pThis[4] = 0;                                     \
            pThis[3] = 0;                                     \
            pThis[2] = 0;                                     \
            ((void**)pThis[1])[7] = 0;                        \
        }                                                     \
        pThis[3] = 0;                                         \
        pThis[2] = 0;                                         \
        pThis[4] = 0;                                         \
        pThis[1] = 0;                                         \
    }

// retail 82316548 / 823163D0: PROVISIONAL names; empty and detach a pooled list.
CHARMGR_RESET_LIST(cCharacterManager_ResetList_82316548, sub_823C7310, void*)
CHARMGR_RESET_LIST(cCharacterManager_ResetList_823163D0, cCharacterManager_PoolFree_82316B58, unsigned*)

extern long long* sub_8213BD00(long long* pOut, void* pObj, int nArg); // retail 8213BD00
extern void sub_822BDB70(void* pThis, void* pArg1, void* pArg2, void* pArg3); // retail 822BDB70
extern void sub_822BCE60(void* pThis, void* pArg1, void* pArg2, void* pArg3); // retail 822BCE60
extern float Glob_82BAE744;

// retail 822BCDB0 - PROVISIONAL name: unless the hit object belongs to this manager's owner,
// notifies it (virtual 0x228) and runs the two handlers.
void cCharacterManager_HandleHit_822BCDB0(char* pThis, void* pArg1, char* pHit, void* pArg3)
{
    if (*(unsigned char*)(pThis + 0x26F) == 0)
        return;
    void* pBody = *(void**)(pHit + 0x30);
    if (pBody == 0)
        return;
    long long aTmp[1];
    void* pObj = (void*)*sub_8213BD00(aTmp, pBody, 0);
    if (*(void**)(pThis + 4) == pObj)
        return;
    (*(void (***)(void*, float))pObj)[0x228 / 4](pObj, Glob_82BAE744);
    sub_822BDB70(pThis, pArg1, pHit, pArg3);
    if ((*(unsigned char*)(*(char**)(pThis + 4) + 0x234E) & 0x20) == 0)
        sub_822BCE60(pThis, pArg1, pHit, pArg3);
}

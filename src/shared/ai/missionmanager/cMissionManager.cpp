// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cMissionManager.cpp (part; PROVISIONAL raw layout)
#include "fundamental/cClass.h"
#include "ai/missionmanager/cBaseMission.h"
#include <string.h>
#include "savegame/cLoadStream.h"
#include "savegame/cSaveStream.h"

extern const char g_sMissionInfoName_8207CAA8[]; // PROVISIONAL
extern char Vtbl_82084150[]; // PROVISIONAL: cMissionManager sub-interface at +0x80
extern char Vtbl_820840FC[]; // PROVISIONAL: cMissionManager primary vtable
extern char Vtbl_82083DFC[]; // PROVISIONAL: cRegisteredClass interface at +0x14
extern char Vtbl_82084134[]; // PROVISIONAL: interface at +0x1C
extern char Vtbl_82083E20[]; // cMissionSaveIF default vtable at +0x24
extern char* sub_8220D210(char* pThis); // retail 8220D210 (constructs the 0x4C10-byte mission table)

// Concrete stand-in so the base constructor can run on raw storage.
struct sMissionMgrBase : public cBaseMission
{
    sMissionMgrBase() : cBaseMission(0, g_sMissionInfoName_8207CAA8) {}
    virtual void IF2Slot4() {}
    virtual void IF2Slot5() {}
};

struct sMissionMgrPair { int nId; int nValue; }; // layout of the stack pair passed to 821399A0
extern void sub_821399A0(void* pResult, void* pMap, const sMissionMgrPair* pPair); // retail 821399A0 (see XUIFE)

extern char* g_pMissionManager_82DE23C8;
extern char* g_p82DE3FB4;
extern float g_fMissionDefault_82BADDD8;
extern char g_aMissionTable_82D33620[0x68];
extern int g_aMissionCounts_82D33614[3];
extern int g_aMissionState_82D33600[5];

// retail 822024E8: cMissionManager constructor (class name from the source path).
char* AI_cMissionManager_Ctor_822024E8(char* pThis)
{
    new(pThis) sMissionMgrBase();
    char* pSub80 = pThis + 0x80;
    *(char**)pSub80 = Vtbl_82084150;
    *(char**)pThis = Vtbl_820840FC;
    *(char**)(pThis + 0x14) = Vtbl_82083DFC;
    *(char**)(pThis + 0x1C) = Vtbl_82084134;
    *(char**)(pThis + 0x24) = Vtbl_82083E20;
    *(int*)(pThis + 0x88) = 0;
    *(int*)(pThis + 0x8C) = 0;
    g_pMissionManager_82DE23C8 = pThis;
    *(int*)(pThis + 0x90) = 0;
    char* pTable = (char*)new((eMemType)0x26, "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\missionmanager\\cMissionManager.cpp", 0x5C) char[0x4C10];
    *(char**)(pThis + 0x164) = pTable ? sub_8220D210(pTable) : 0;
    float* pF = (float*)(pThis + 0x94);
    for (int i = 0; i < 0x1A; i++)
    {
        pF[0] = g_fMissionDefault_82BADDD8;
        pF[1] = g_fMissionDefault_82BADDD8;
        pF += 2;
    }
    memset(g_aMissionTable_82D33620, 0, 0x68);
    g_aMissionCounts_82D33614[0] = 0;
    g_aMissionCounts_82D33614[1] = 0;
    g_aMissionCounts_82D33614[2] = 0;
    char aResult[8];
    sMissionMgrPair pair;
    pair.nId = 8;
    pair.nValue = (int)(pThis + 0x24);
    sub_821399A0(aResult, g_p82DE3FB4 + 0xC, &pair);
    pair.nId = 9;
    pair.nValue = (int)pSub80;
    sub_821399A0(aResult, g_p82DE3FB4 + 0x18, &pair);
    pair.nId = 9;
    pair.nValue = (int)pSub80;
    sub_821399A0(aResult, g_p82DE3FB4 + 0x24, &pair);
    for (int i = 0; i < 5; i++)
        g_aMissionState_82D33600[i] = 0;
    if (*(int*)(pThis + 0x1C + 4) != 1)
    {
        char* pIF = pThis + 0x1C;
        if (*(int*)(pIF + 4) != 0)
            ((void(*)(char*))(*(void***)pIF)[3])(pIF);
        *(int*)(pIF + 4) = 1;
        ((void(*)(char*))(*(void***)pIF)[2])(pIF);
    }
    return pThis;
}

// ---- destructor body (retail 82202730; called by DeletingDtor_822026C8) ----
// Symbol name kept so that the existing deleting destructor links against it.
extern char Vtbl_82084188[]; // PROVISIONAL: vtable of the 0x4C10-byte mission table at +0x164
extern void sub_82551C78(void* pOutIter, void* pTree, const void* pKey); // retail 82551C78 (tree find)
extern void sub_82551D30(void* pOutIter, void* pTree);                   // retail 82551D30 (tree erase)
extern void sub_8254E940(void* pSaveGame, int nId, void* pHandler, int nFlag); // retail 8254E940 (cSaveGame::Unregister)
extern void sub_8220D8F8(void* pThis);   // retail 8220D8F8
extern void sub_8220F900(void* pThis);   // retail 8220F900
extern void sub_8239B8B0(void* pThis);   // retail 8239B8B0
extern void sub_8234E560(void* pThis);   // retail 8234E560 (cPoolBase<T>::~cPoolBase)
extern void sub_821FF1D0(void* pThis);   // retail 821FF1D0 (cVector<T*>::~cVector)
extern char* g_pMissionTableOwner_82DE23CC; // retail 82DE23CC (cleared with the table; PROVISIONAL)

void Dtor_82202730(void* pThis)
{
    char* p = (char*)pThis;
    *(char**)p = Vtbl_820840FC;
    *(char**)(p + 0x14) = Vtbl_82083DFC;
    *(char**)(p + 0x1C) = Vtbl_82084134;
    *(char**)(p + 0x24) = Vtbl_82083E20;
    g_pMissionManager_82DE23C8 = 0;
    char* pSub80 = p + 0x80;
    *(char**)pSub80 = Vtbl_82084150;
    char* pSave = g_p82DE3FB4;
    int nKey = 8;
    int pFound;
    char aErase[16];
    sub_82551C78(&pFound, pSave + 0xC, &nKey);
    if (*(int*)(pSave + 0x10) != pFound)
    {
        sub_82551D30(aErase, pSave + 0xC);
        pSave = g_p82DE3FB4;
    }
    sub_8254E940(pSave, 9, pSub80, 0);
    sub_8254E940(g_p82DE3FB4, 9, pSub80, 1);
    char* pTable = *(char**)(p + 0x164);
    if (pTable != 0)
    {
        char* pBlk = pTable + 0x4B20;
        g_pMissionTableOwner_82DE23CC = 0;
        if (*(void**)(pBlk + 4) != 0)
        {
            Fun_Runtime::cMemoryBlock block(*(void**)(pBlk + 4), (Fun_Runtime::eMemCtorType)0);
            block.Deallocate();
        }
        *(int*)(pBlk + 4) = 0;
        *(int*)(pBlk + 8) = 0;
        *(int*)(pBlk + 0xC) = 0;
        sub_8220D8F8(pTable + 0x25F0);
        sub_8220D8F8(pTable + 0xC0);
        for (int i = 3; i >= 0; i--)
            sub_8239B8B0(pTable + 0xB0 - 0x14 * (4 - i));
        *(char**)pTable = Vtbl_82084188;
        sub_8220F900(pTable);
        sub_8234E560(pTable);
        Fun_Runtime::cMemoryBlock block(pTable, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
        *(int*)(p + 0x164) = 0;
    }
    sub_821FF1D0(p + 0x84);
    ((cBaseMission*)p)->Unknown821FFA38();
}

// retail 822029B0 (PROVISIONAL name): removes pMission from the manager's mission list (+0x88 begin / +0x8C end) if present.
void AI_cMissionManager_Unknown822029B0(cBaseMission* pMission)
{
    char* pMgr = g_pMissionManager_82DE23C8;
    cBaseMission** pIt = *(cBaseMission***)(pMgr + 0x88);
    while (*(cBaseMission***)(pMgr + 0x8C) != pIt && *pIt != pMission)
        ++pIt;
    if (*(cBaseMission***)(pMgr + 0x8C) != pIt)
    {
        int nCount = (*(int*)(pMgr + 0x8C) - (int)(pIt + 1)) >> 2;
        if (nCount > 0)
            memmove_s(pIt, nCount * 4, pIt + 1, nCount * 4);
        *(int*)(pMgr + 0x8C) -= 4;
    }
}

// retail 822028D0 (PROVISIONAL name; slot 13 of the primary vtable 820840FC): calls its own virtual 0x18 and then 0x1C(3),
// then walks the pointer vector of the manager singleton (+0x88..+0x8C) and calls virtual 0x24 (kind 2) or 0x20 (kind 3)
// on every entry.
void AI_cMissionManager_Slot13_822028D0(char* pThis)
{
    ((void (*)(char*))(*(void***)pThis)[0x18 / 4])(pThis);
    ((void (*)(char*, int))(*(void***)pThis)[0x1C / 4])(pThis, 3);
    char** pCur = *(char***)(g_pMissionManager_82DE23C8 + 0x88);
    char** pEnd = *(char***)(g_pMissionManager_82DE23C8 + 0x8C);
    while (pCur != pEnd)
    {
        char* pObj = *pCur;
        ++pCur;
        int nKind = *(int*)(pObj + 0x20);
        if (nKind == 2)
            ((void (*)(char*))(*(void***)pObj)[0x24 / 4])(pObj);
        else if (nKind == 3)
            ((void (*)(char*))(*(void***)pObj)[0x20 / 4])(pObj);
    }
}

// retail 82202A80 (PROVISIONAL name; slot 0 of the sub-interface vtable 82084150): reads 26 floats (stride 8 bytes,
// starting at word nIndex + 5) from the stream into the block.
void AI_cMissionManager_LoadFloats_82202A80(char* pThis, SaveGame::cLoadStream* pStream, int nIndex)
{
    char* p = pThis + (nIndex + 5) * 4;
    for (unsigned int i = 26; i != 0; --i)
    {
        pStream->Read(p, 4);
        p += 8;
    }
}

// retail 82202AC8 (PROVISIONAL name; slot 1 of the sub-interface vtable 82084150): writes the same 26 floats to the stream.
void AI_cMissionManager_SaveFloats_82202AC8(char* pThis, SaveGame::cSaveStream* pStream, int nIndex)
{
    char* p = pThis + (nIndex + 5) * 4;
    for (unsigned int i = 26; i != 0; --i)
    {
        pStream->WriteValue<float>(*(float*)p);
        p += 8;
    }
}

// retail 821FE6B0 (PROVISIONAL name; vtable 820840FC slot 1): returns the address of the global at 82BADE74.
extern char g_Unknown82BADE74[]; // retail 82BADE74
char* AI_cMissionManager_Slot1_821FE6B0(char* pThis)
{
    return g_Unknown82BADE74;
}

// retail 82213340 (PROVISIONAL name; vtable 82084078 slot 47): this-adjusting thunk (-0x1C) to the scalar deleting destructor DeletingDtor_822026C8
extern void* DeletingDtor_822026C8(void* pThis, unsigned nFlags);
void* AI_cMissionManager_Slot47_82213340(char* pThis, unsigned nFlags)
{
    return DeletingDtor_822026C8(pThis - 0x1C, nFlags);
}

extern "C" void* vtbl_820A1900[];
extern void sub_82210770(void* pMap, void* pNode); // retail 82210770, declared only

// retail 8220F050: PROVISIONAL name; empties and detaches the owned list (vtable 820A1900).
void cMissionManager_ResetList_8220F050(void** pThis)
{
    pThis[0] = vtbl_820A1900;
    if (pThis[1] != 0)
    {
        void* pNode = pThis[2];
        while (pNode != 0)
        {
            void* pNext = ((void**)pNode)[1];
            sub_82210770(pThis[1], pNode);
            pNode = pNext;
        }
        pThis[4] = 0;
        pThis[3] = 0;
        pThis[2] = 0;
        ((void**)pThis[1])[7] = 0;
    }
    pThis[3] = 0;
    pThis[2] = 0;
    pThis[4] = 0;
    pThis[1] = 0;
}

extern "C" void* vtbl_82084188[];
extern "C" void* vtbl_8208418C[];

// retail 8220ECE8: PROVISIONAL name; constructs the small fixed pool (4 embedded lists).
void cMissionManager_SmallPoolCtor_8220ECE8(int* p)
{
    p[1] = 2;
    p[0] = (int)vtbl_82084188;
    p[5] = (int)(p + 8);
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[7] = 0;
    p[6] = (int)(p + 12);
    p[8] = (int)(p + 12);
    p[9] = (int)(p + 18);
    for (int i = 0x18; i < 0x2C; i += 5)
    {
        p[i] = (int)vtbl_820A1900;
        p[i + 3] = 0;
        p[i + 2] = 0;
        p[i + 4] = 0;
        p[i + 1] = 0;
    }
    p[0x2C] = 4;
    p[0x2D] = 3;
    int* pList = p + 0x18;
    unsigned n = 0;
    do
    {
        pList[1] = (int)p;
        n++;
        p[7] = (int)pList;
        pList += 5;
    } while (n < (unsigned)p[0x2C]);
}

// retail 8220EEC8: PROVISIONAL name; constructs the large pool (64 slots, 256 embedded lists).
void cMissionManager_LargePoolCtor_8220EEC8(int* p)
{
    int* pSlot = p + 8;
    p[5] = (int)pSlot;
    p[0] = (int)vtbl_8208418C;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[1] = 0x40;
    p[7] = 0;
    p[6] = (int)(p + 0x48);
    int* pBlock = p + 0x48;
    for (int i = 0x40; i != 0; i--)
    {
        *pSlot++ = (int)pBlock;
        pBlock += 0x10;
    }
    int* pList = p + 0x448;
    for (int j = 0xFF; j >= 0; j--)
    {
        pList[3] = 0;
        pList[0] = (int)vtbl_820A1900;
        pList[2] = 0;
        pList[4] = 0;
        pList[1] = 0;
        pList += 5;
    }
    p[0x948] = 0x100;
    p[0x949] = 0xFF;
    pList = p + 0x448;
    unsigned n = 0;
    do
    {
        pList[1] = (int)p;
        n++;
        p[7] = (int)pList;
        pList += 5;
    } while (n < (unsigned)p[0x948]);
}

// retail 8220EDC0. PROVISIONAL name: unlink the entry keyed *pKey from its hash bucket (stride 0x14, mask +0xB4) and
// return the node to the bucket's ring pool. Node: prev +0, next +4, key +8 and +0x10.
void cMissionManager_RemoveEntry_8220EDC0(char* pThis, const unsigned int* pKey)
{
    unsigned int nKey = *pKey;
    char* pBucket = pThis + (*(unsigned int*)(pThis + 0xB4) & nKey) * 0x14;
    for (int* pNode = *(int**)(pBucket + 0x68); pNode != 0; pNode = (int*)pNode[1]) {
        if ((unsigned int)pNode[2] == nKey && *pKey == (unsigned int)pNode[4]) {
            if (*(int**)(pBucket + 0x6C) == pNode) {
                *(int*)(pBucket + 0x6C) = pNode[0];
            }
            if (*(int**)(pBucket + 0x68) == pNode) {
                *(int*)(pBucket + 0x68) = pNode[1];
            }
            if (pNode[0] != 0) {
                ((int*)pNode[0])[1] = pNode[1];
            }
            if (pNode[1] != 0) {
                *(int*)pNode[1] = pNode[0];
            }
            pNode[1] = 0;
            pNode[0] = 0;
            char* pPool = *(char**)(pBucket + 0x64);
            *(int*)(pBucket + 0x70) -= 1;
            (*(int***)(pPool + 0x14))[*(int*)(pPool + 0x10)] = pNode;
            unsigned int nNext = *(int*)(pPool + 0x10) + 1;
            *(unsigned int*)(pPool + 0x10) = nNext;
            *(int*)(pPool + 8) -= 1;
            if (*(unsigned int*)(pPool + 4) <= nNext) {
                *(int*)(pPool + 0x10) = 0;
            }
        }
    }
}

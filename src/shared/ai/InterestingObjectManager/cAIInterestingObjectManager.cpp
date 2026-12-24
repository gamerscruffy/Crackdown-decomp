// Z:\RTW\Depts\Prog\Libraries\Shared\AI/InterestingObjectManager/cAIInterestingObjectManager.cpp (part: only the singleton pointer so far)
#include "cAIInterestingObjectManager.h"
#include "physics/vehiclepartnames.h"

cAIInterestingObjectManager* cAIInterestingObjectManager::ms_pInstance; // retail 82DE23BC

#include "script/cExposeObject.h"

// PROVISIONAL class name and owner file (address 821FC228 follows this file's 821FBxxx functions): the exposed enum
// "eNotifyPriority" (one cExposeObject subclass per enum).
class cExposedEnum_eNotifyPriority : public cExposeObject
{
public:
    virtual const char* RetName() const; // retail 821FACF0 (no .pdata)
    virtual void Expose(lua_State* L);   // retail 821FC228
};

const char* cExposedEnum_eNotifyPriority::RetName() const { return "eNotifyPriority"; }

void cExposedEnum_eNotifyPriority::Expose(lua_State* L)
{
    ExposeSetTableNumber(this, L, "eNP_Lowest", 10, 0.0f);
    ExposeSetTableNumber(this, L, "eNP_Low", 7, 1.0f);
    ExposeSetTableNumber(this, L, "eNP_Normal", 10, 2.0f);
    ExposeSetTableNumber(this, L, "eNP_AboveNormal", 15, 3.0f);
    ExposeSetTableNumber(this, L, "eNP_High", 8, 4.0f);
    ExposeSetTableNumber(this, L, "eNP_Critical", 12, 5.0f);
}

// ---- raw-offset constructor (retail 821FB308); the member layout is only partly modeled in the header ----
#include "fundamental/Memory.h"

extern char Glob_820E62D4[]; // vtables (retail addresses)
extern char Glob_82083EB0[];
extern char Glob_82082ED4[];
extern char Glob_8207C2F0[];
extern char Glob_82082FB0[];
extern char Glob_820A1900[];
extern void* cAllocator_Allocate_82211258(void* pThis, unsigned n);
extern void* sub_823782A8(void* pThis); // cRandGen::cRandGen

// retail 821FB308: PROVISIONAL name; constructor: inlined cScriptHost base, node allocator, 64-entry free list,
// 16 empty slots, then registers itself in the singleton pointer (82DE23BC) and creates the 8-byte cRandGen at +0x244
cAIInterestingObjectManager* cAIInterestingObjectManager_Ctor_821FB308(char* pThis)
{
    int* p = (int*)pThis;
    char* pRand = 0;
    p[1] = (int)Glob_820E62D4;
    p[4] = 0;
    p[2] = (int)(p + 1);
    p[3] = (int)(p + 1);
    p[5] = (int)Glob_82083EB0;
    *(char*)(p + 6) = 0;
    p[0] = (int)Glob_82082ED4;
    p[5] = (int)Glob_8207C2F0;
    p[8] = (int)(p + 0xC);
    char* pNode = (char*)cAllocator_Allocate_82211258(p + 0x8C, 1);
    if (pNode != 0)
        *(char**)pNode = pNode;
    if (pNode + 4 != 0)
        *(char**)(pNode + 4) = pNode;
    p[0x8D] = (int)pNode;
    p[0x8E] = 0;
    *(char*)(p + 0x90) = 0;
    int* pSlot = p + 0x9C;
    p[0x96] = 0;
    p[0x97] = 0;
    p[0x98] = 0;
    p[0x95] = 0x40;
    p[0x94] = (int)Glob_82082FB0;
    p[0x9B] = 0;
    p[0x99] = (int)pSlot;
    p[0x9A] = (int)(p + 0xDC);
    int* pItem = p + 0xDC;
    for (int n = 0x40; n != 0; --n)
    {
        *pSlot = (int)pItem;
        ++pSlot;
        pItem += 7;
    }
    int* pEntry = p + 0x29C;
    for (int n = 0xF; n >= 0; --n)
    {
        pEntry[3] = 0;
        pEntry[0] = (int)Glob_820A1900;
        pEntry[2] = 0;
        pEntry[4] = 0;
        pEntry[1] = 0;
        pEntry += 5;
    }
    unsigned nIndex = 0;
    p[0x2EC] = 0x10;
    p[0x2ED] = 0xF;
    pEntry = p + 0x29C;
    do
    {
        pEntry[1] = (int)(p + 0x94);
        ++nIndex;
        p[0x9B] = (int)pEntry;
        pEntry += 5;
    } while (nIndex < (unsigned)p[0x2EC]);
    *(short*)(p + 0x8F) = 0;
    *(short*)(pThis + 0x23E) = 0;
    cAIInterestingObjectManager::ms_pInstance = (cAIInterestingObjectManager*)pThis;
    char* pMem = new ((eMemType)38, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\AI/InterestingObjectManager/cAIInterestingObjectManager.cpp", 0x3E) char[8];
    if (pMem != 0)
        pRand = (char*)sub_823782A8(pMem);
    p[0x91] = (int)pRand;
    return (cAIInterestingObjectManager*)pThis;
}

// ---- raw-offset destructor body (retail 821FB518, called by DeletingDtor_821FB4B0) ----
extern void* g_pRandManager_82DE2648; // PROVISIONAL name (cRandManager singleton)
extern void sub_821FBF20();
extern void sub_823781C0(void* pRandMgr, void* pGen);
extern void sub_8239B8B0(void* pThis);
extern void sub_821FDBF8(void* pThis);
extern void sub_8234E560(void* pThis);
extern void sub_821398F8(void* pList);
extern void sub_8255CF80(void* pThis);

void sub_821FB518(void* pObj)
{
    int* p = (int*)pObj;
    p[0] = (int)Glob_82082ED4;
    p[5] = (int)Glob_8207C2F0;
    cAIInterestingObjectManager::ms_pInstance = 0;
    sub_821FBF20();
    void* pRand = (void*)p[0x91];
    if (pRand != 0)
    {
        sub_823781C0(g_pRandManager_82DE2648, pRand);
        Fun_Runtime::cMemoryBlock block(pRand, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        p[0x91] = 0;
    }
    int* pPool = p + 0x94;
    int* pEntry = p + 0x2EC;
    for (int n = 0xF; n >= 0; --n)
    {
        pEntry -= 5;
        sub_8239B8B0(pEntry);
    }
    pPool[0] = (int)Glob_82082FB0;
    sub_821FDBF8(pPool);
    sub_8234E560(pPool);
    sub_821398F8(p + 0x8C);
    if (p[0x8D] != 0)
    {
        Fun_Runtime::cMemoryBlock block((void*)p[0x8D],Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    p[0x8D] = 0;
    sub_8255CF80(p);
}

// Z:\RTW\Depts\Prog\Libraries\Shared\AI/InterestingObjectManager/cAIInterestingObjectManager.cpp (part: only the singleton pointer so far)
#include "cAIInterestingObjectManager.h"
#include "physics/vehiclepartnames.h"
#include <stdexcept>

cAIInterestingObjectManager* cAIInterestingObjectManager::ms_pInstance; // retail 82DE23BC

// retail 82144E90, script "RetInterestingObjectManager" (static getter registered in exposure 821FB1A8).
cAIInterestingObjectManager* cAIInterestingObjectManager::RetInterestingObjectManager()
{
    return ms_pInstance;
}

extern unsigned char* sub_821FDE48(unsigned char* pBucket); // retail 821FDE48: allocates a node from the bucket's pool (null on failure)

// The per-type limits live in a hash map embedded at this+0x250 (unmodelled): mask at +0x964, 20-byte buckets from +0x828
// (list head at +0). Node: +4 next, +8 key, +0x10 16-bit key, +0x14 value pair. Key is the type truncated to 16 bits.
static unsigned char* FindLimitNode(unsigned char* pMap, unsigned int nKey)
{
    unsigned int nHash = *(unsigned int*)(pMap + 0x964) & nKey;
    unsigned char* pNode = *(unsigned char**)(pMap + 0x828 + nHash * 20);
    while (pNode)
    {
        if (*(unsigned int*)(pNode + 8) == nKey && *(unsigned short*)(pNode + 0x10) == nKey)
            return pNode;
        pNode = *(unsigned char**)(pNode + 4);
    }
    return 0;
}

// retail 821FB870, script "SetMaxDynamicObjectsOfType": find-or-insert the limit record for the type (the retail code
// searches twice, as the insert is an inlined find-or-add).
void cAIInterestingObjectManager::SetMaxDynamicObjectsOfType(int nType, int nMax)
{
    unsigned char* pMap = reinterpret_cast<unsigned char*>(this) + 0x250;
    unsigned int nKey = (unsigned short)nType;
    unsigned char* pNode = FindLimitNode(pMap, nKey);
    if (pNode)
    {
        // ORIGINAL BUG?: the value is written at +0x14 although RetMaxDynamicObjectsOfType reads +0x18 (inserts write +0x18).
        *(int*)(pNode + 0x14) = nMax;
        return;
    }
    int aValue[2];
    aValue[0] = 0;
    aValue[1] = nMax;
    nKey = (unsigned short)nKey;
    pNode = FindLimitNode(pMap, nKey);
    if (pNode)
    {
        *(long long*)(pNode + 0x14) = *(long long*)aValue;
        return;
    }
    unsigned int nHash = *(unsigned int*)(pMap + 0x964) & nKey;
    unsigned char* pNew = sub_821FDE48(pMap + (nHash + 0x68) * 20);
    if (pNew)
    {
        *(unsigned int*)(pNew + 0) = nKey;
        *(unsigned int*)(pNew + 4) = nHash;
        *(unsigned short*)(pNew + 8) = (unsigned short)nType;
        *(long long*)(pNew + 0xC) = *(long long*)aValue;
    }
}

// retail 821FB9A8, script "RetMaxDynamicObjectsOfType": -1 if no limit was set for the type.
int cAIInterestingObjectManager::RetMaxDynamicObjectsOfType(int nType) const
{
    unsigned char* pNode = FindLimitNode(const_cast<unsigned char*>(reinterpret_cast<const unsigned char*>(this)) + 0x250,
                                         (unsigned short)nType);
    if (!pNode)
        return -1;
    return *(int*)(pNode + 0x18);
}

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
extern void sub_821FBF20(void* pThis);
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
    sub_821FBF20(pObj);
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

#include "cDynamicInterestingObject.h"

// Node of the dynamic-object list at +0x230 (sentinel pointer at +0x234, count at +0x238): next, prev, then the safe pointer.
struct sDynamicObjectNode
{
    sDynamicObjectNode* m_pNext;
    sDynamicObjectNode* m_pPrev;
    Fun_Runtime::cSafeDeletablePointer<cDynamicInterestingObject> m_pObject; // +0x08 (pointer at +0x14)
};

// retail 821FB610 (PROVISIONAL name; called from cAiManager::Update 821472F8 with the frame time). Walks the dynamic
// objects: live ones age and periodically look for reacting characters, deleted ones with no reactions pending are
// destroyed and removed from the list.
void cAIInterestingObjectManager::UpdateDynamicObjects(float fDeltaTime)
{
    unsigned char* pThis = reinterpret_cast<unsigned char*>(this);
    sDynamicObjectNode* pEnd = *(sDynamicObjectNode**)(pThis + 0x234);
    sDynamicObjectNode* pNode = pEnd->m_pNext;
    while (pNode != *(sDynamicObjectNode**)(pThis + 0x234))
    {
        cDynamicInterestingObject* pObj = pNode->m_pObject;
        unsigned char* pRaw = reinterpret_cast<unsigned char*>(pObj);
        if (!pObj->m_bUnknown5D)
        {
            if (!pObj->m_bUnknown5C)
            {
                ++pObj->m_nUnknown58;
                if (pObj->m_pObject.m_pPtr == 0)
                {
                    pObj->m_bUnknown5D = true;
                }
                else
                {
                    pObj->m_fUnknown54 = fDeltaTime + pObj->m_fUnknown54;
                    if (!(pObj->m_fUnknown54 < pObj->m_fUpdateInterval))
                    {
                        unsigned short nMax = *(unsigned short*)(pRaw + 0x36);
                        if (nMax == 0 || *(unsigned short*)(pRaw + 0x34) < nMax)
                        {
                            pObj->m_fUnknown54 = 0.0f;
                            pObj->FindReactingCharacters();
                        }
                    }
                }
            }
            pNode = pNode->m_pNext;
        }
        else if (*(unsigned short*)(pRaw + 0x34) != 0)
        {
            pNode = pNode->m_pNext;
        }
        else
        {
            if (pObj)
                delete pObj; // virtual deleting destructor
            sDynamicObjectNode* pNext = pNode->m_pNext;
            pNode->m_pObject = Fun_Runtime::cSafeDeletablePointer<cDynamicInterestingObject>(0);
            pNode->m_pNext->m_pPrev = pNode->m_pPrev;
            pNode->m_pPrev->m_pNext = pNode->m_pNext;
            pNode->m_pObject.~cSafeDeletablePointer();
            Fun_Runtime::cMemoryBlock block(pNode, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
            --*(int*)(pThis + 0x238);
            pNode = pNext;
        }
    }
}

extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine); // operator new (file/line)
extern void sub_821FDAF0(void* pList, void* pPos, void* pValue); // list<T>::insert(pos, value)
static const char s_cAIInterestingObjectManager_File[] =
    "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\AI/InterestingObjectManager/cAIInterestingObjectManager.cpp";

// retail 821FBA20 (PROVISIONAL name; callers: cCharacterEntityIF::OnDied, the flee agents, the agency spawners with the
// "Config\InterestingObjects\Types\..." script type). Creates a dynamic object for pObject, runs its type script and keeps it
// if the per-type limit (hash map at +0x250, 20-byte buckets from +0xA78) allows another one. Returns its ID, 0 on failure.
// The retail code wraps the new object in an inlined intrusive-list smart pointer (stack nodes); not modelled here.
unsigned short cAIInterestingObjectManager::AddDynamicObject(cNonGameBase* pObject, const char* pTypeScript)
{
    unsigned char* pThis = reinterpret_cast<unsigned char*>(this);
    if (*(unsigned int*)(pThis + 0x238) >= 0x20)
        return 0;

    cDynamicInterestingObject* pNew = 0;
    void* pMem = sub_82381650(0x60, 0x26, s_cAIInterestingObjectManager_File, 0x187);
    if (pMem)
        pNew = new (pMem) cDynamicInterestingObject(pObject);

    if (pNew && pNew->RunScript(pTypeScript, ""))
    {
        unsigned int nKey = *(unsigned int*)((unsigned char*)pNew + 0x20) & 0xFFFF;
        unsigned char* pNode = *(unsigned char**)(pThis + ((*(unsigned int*)(pThis + 0xBB4) & nKey) * 0x14) + 0xA78);
        for (; pNode; pNode = *(unsigned char**)(pNode + 4))
        {
            if (*(unsigned int*)(pNode + 8) == nKey && nKey == *(unsigned short*)(pNode + 0x10))
            {
                unsigned int* pCount = (unsigned int*)(pNode + 0x14);
                if (*pCount < *(unsigned int*)(pNode + 0x18))
                {
                    ++*pCount;
                    void* aSlot = pNew;
                    sub_821FDAF0(pThis + 0x230, *(void**)(pThis + 0x234), &aSlot);
                    return *(unsigned short*)((unsigned char*)pNew + 0x38);
                }
                break;
            }
        }
    }
    if (pNew)
        delete pNew; // virtual deleting destructor
    return 0;
}

// retail 821FDE48 (callers: SetMaxDynamicObjectsOfType): takes a node from the bucket's free-node ring (pool at +4: capacity
// +4, used +8, ring head +0xC, node-pointer array +0x14), links it at the head of the bucket's list (head +8, tail +0xC,
// count +0x10) and returns the node payload (node + 8); null when the pool is exhausted.
unsigned char* sub_821FDE48(unsigned char* pBucket)
{
    unsigned int* pPool = *(unsigned int**)(pBucket + 4);
    if (pPool[2] >= pPool[1])
        return 0;
    unsigned char** apNodes = (unsigned char**)pPool[5];
    unsigned char* pNode = apNodes[pPool[3]];
    if (pNode)
    {
        *(unsigned int*)(pNode + 0x14) = 0;
        *(unsigned int*)(pNode + 0x18) = 0;
    }
    else
        pNode = 0;
    apNodes[pPool[3]] = 0;
    unsigned int nNext = pPool[3] + 1;
    pPool[3] = nNext;
    if (nNext >= pPool[1])
        pPool[3] = 0;
    pPool[2] = pPool[2] + 1;
    if (pNode == 0)
        return 0;
    unsigned char* pHead = *(unsigned char**)(pBucket + 8);
    if (pHead == 0)
    {
        *(unsigned char**)(pBucket + 8) = pNode;
        *(unsigned int*)(pNode + 0) = 0;
        *(unsigned int*)(*(unsigned char**)(pBucket + 8) + 4) = 0;
        *(unsigned char**)(pBucket + 0xC) = *(unsigned char**)(pBucket + 8);
        *(unsigned int*)(pBucket + 0x10) += 1;
        return pNode + 8;
    }
    *(unsigned int*)(pNode + 0) = 0;
    *(unsigned char**)(pNode + 4) = *(unsigned char**)(pBucket + 8);
    **(unsigned char***)(pBucket + 8) = pNode; // old head's +0 = new node
    *(unsigned char**)(pBucket + 8) = pNode;
    *(unsigned int*)(pBucket + 0x10) += 1;
    return pNode + 8;
}

// retail 821FDAF0 (caller: AddDynamicObject): list<cSafeDeletablePointer<cDynamicInterestingObject>>::insert(pos, value) on the
// list at +0x230 (sentinel at +4, size at +8). Copy-constructs the node's safe pointer into the target object's intrusive list.
void sub_821FDAF0(void* pList, void* pPos, void* pValue)
{
    sDynamicObjectNode* pPosNode = (sDynamicObjectNode*)pPos;
    sDynamicObjectNode* pPrev = pPosNode->m_pPrev;
    sDynamicObjectNode* pNew = (sDynamicObjectNode*)cAllocator_Allocate_82211258(pList, 1);
    if (pNew)
        pNew->m_pNext = pPosNode;
    pNew->m_pPrev = pPrev;
    unsigned int* pSafe = (unsigned int*)((unsigned char*)pNew + 8);
    unsigned int pTarget = *(unsigned int*)((unsigned char*)pValue + 0xC);
    pSafe[3] = pTarget;
    pSafe[0] = 0x8207B734; // safe-pointer vtable
    if (pTarget != 0)
    {
        unsigned int* pLink = (unsigned int*)(pTarget + 4);
        pSafe[2] = (unsigned int)pLink;
        pSafe[1] = pLink[1];
        pLink[1] = (unsigned int)pSafe;
        *(unsigned int*)(pSafe[1] + 8) = (unsigned int)pSafe;
    }
    if (0x0FFFFFFF - *(unsigned int*)((unsigned char*)pList + 8) < 1)
        _THROW(std::out_of_range, "list<T> too long");
    *(unsigned int*)((unsigned char*)pList + 8) += 1;
    pPosNode->m_pPrev = pNew;
    pPrev->m_pNext = pNew;
}

// retail 821FBF20 (called from the destructor body 821FB518 with the manager): deletes every dynamic object still alive in the
// list at +0x230, releases each node's safe pointer, then clears the list (retail 821398F8).
void sub_821FBF20(void* pThis)
{
    sDynamicObjectNode* pSentinel = *(sDynamicObjectNode**)((unsigned char*)pThis + 0x234);
    sDynamicObjectNode* pNode = pSentinel->m_pNext;
    while (pNode != pSentinel)
    {
        cDynamicInterestingObject* pObj = pNode->m_pObject;
        if (pObj != 0)
        {
            delete pObj; // virtual deleting destructor
            pNode->m_pObject = Fun_Runtime::cSafeDeletablePointer<cDynamicInterestingObject>(0);
        }
        pNode = pNode->m_pNext;
    }
    sub_821398F8((unsigned char*)pThis + 0x230);
}

// retail 821FDBF8 (called from the destructor body 821FB518 with the node pool embedded at this+0x250): returns every
// node still handed out to the pool's free ring. Pool: capacity +4, used +8, ring write index +0x10, ring pointer +0x14,
// node base +0x18, ring storage +0x20 (64 entries), 64 nodes of 0x1C bytes from +0x120.
void sub_821FDBF8(void* pThis)
{
    unsigned int* pPool = (unsigned int*)pThis;
    if (pPool[2] == 0)
        return;
    unsigned char aInUse[64];
    for (int i = 0; i < 64; ++i)
        aInUse[i] = 1;
    unsigned int* aFree = pPool + 8;
    for (int i = 0; i < 64; ++i)
    {
        if (aFree[i] != 0)
            aInUse[(int)(aFree[i] - pPool[6]) / 0x1C] = 0;
    }
    unsigned int** aRing = (unsigned int**)pPool[5];
    for (int i = 0; i < 64; ++i)
    {
        if (aInUse[i])
        {
            aRing[pPool[4]] = (unsigned int*)((unsigned char*)pPool + 0x120 + i * 0x1C);
            ++pPool[4];
            --pPool[2];
            if (pPool[4] >= pPool[1])
                pPool[4] = 0;
        }
    }
}

extern void* sub_82140960(void* pPool, int nSize);  // cSmallBlockAllocator::Allocate
extern void sub_82140A40(void* pMgr, void* pEvent); // cAIEventManager::Post
extern void sub_8213FE38(void* pEvent, int nType, void* pSource); // cAIEvent::cAIEvent
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;
extern char Vtbl_82082EB0[];
extern char Vtbl_820C49A0[];

// retail 821FBD60 (PROVISIONAL name RemoveDynamicObject; callers: cAiPlayer::Term 821544E8, the flee/move agents' releases):
// finds the dynamic object with the given 16-bit ID, gives its type's limit record back (count at +0x14 of the hash node),
// flags the object (+0x5D) and posts two type-0x80 events about it (retail checks the queue limit 0x5DC before each).
void sub_821FBD60(void* pThis, int nId)
{
    unsigned char* pRaw = (unsigned char*)pThis;
    sDynamicObjectNode* pSentinel = *(sDynamicObjectNode**)(pRaw + 0x234);
    sDynamicObjectNode* pNode = pSentinel->m_pNext;
    unsigned int nWanted = nId & 0xFFFF;
    for (;;)
    {
        if (pNode == pSentinel)
            return;
        if (*(unsigned short*)((unsigned char*)(cDynamicInterestingObject*)pNode->m_pObject + 0x38) == nWanted)
            break;
        pNode = pNode->m_pNext;
    }
    unsigned char* pObj = (unsigned char*)(cDynamicInterestingObject*)pNode->m_pObject;
    unsigned int nKey = *(unsigned int*)(pObj + 0x20) & 0xFFFF;
    unsigned char* pLimit = FindLimitNode(pRaw + 0x250, nKey);
    if (pLimit)
    {
        unsigned int* pCount = (unsigned int*)(pLimit + 0x14);
        *pCount = *pCount - 1;
    }
    pObj = (unsigned char*)(cDynamicInterestingObject*)pNode->m_pObject;
    pObj[0x5D] = 1;
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (*(unsigned int*)(pMgr + 0xA8) < 0x5DC)
    {
        int* p = (int*)sub_82140960(g_AIEventPool_82BACF90, 0x40);
        if (p)
        {
            sub_8213FE38(p, 0x80, pObj);
            p[0] = (int)Vtbl_82082EB0;
            p[5] = (int)Glob_8207C2F0;
            p[7] = (int)Vtbl_820C49A0;
        }
        sub_82140A40(pMgr, p);
        pMgr = g_pAIEventMgr_82DE23A4;
    }
    if (*(unsigned int*)(pMgr + 0xA8) < 0x5DC)
    {
        int* p = (int*)sub_82140960(g_AIEventPool_82BACF90, 0x40);
        if (p)
        {
            sub_8213FE38(p, 0x80, (void*)(cDynamicInterestingObject*)pNode->m_pObject);
            p[0] = (int)Vtbl_82082EB0;
            p[5] = (int)Glob_8207C2F0;
            p[7] = (int)Vtbl_820C49A0;
        }
        sub_82140A40(pMgr, p);
    }
}

extern float g_afUnknown82BADCD4[8];

// retail 821FC060 (PROVISIONAL name; callers: cDynamicInterestingObject::FindReactingCharacters 821FD5B0, 821987E0): rolls the
// manager's random generator (this+0x244, LCG x*0x41C64E6D+0x3039, 15 bits) against the object's basic-reaction probability
// and calls the character's virtual +0x1AC (basic reaction) or +0x1A8 (normal reaction) with a safe pointer to the object.
void sub_821FC060(void* pThis, void* pCharacter, cDynamicInterestingObject* pObject)
{
    unsigned int* pRand = *(unsigned int**)((unsigned char*)pThis + 0x244);
    pRand[1] = 0;
    unsigned int nSeed = pRand[0] * 0x41C64E6D + 0x3039;
    pRand[0] = nSeed;
    float fRoll = (float)((nSeed >> 16) & 0x7FFF) * g_afUnknown82BADCD4[5] * 3.051851e-05f;
    Fun_Runtime::cSafeDeletablePointer<cDynamicInterestingObject> ref(pObject);
    int nSlot = (fRoll <= *(float*)((unsigned char*)pObject + 0x28) && fRoll > g_afUnknown82BADCD4[4]) ? 0x1AC : 0x1A8;
    void** pVtbl = *(void***)pCharacter;
    ((void (*)(void*, void*))*(void**)((unsigned char*)pVtbl + nSlot))(pCharacter, &ref);
}

extern char g_Unknown82BADD38[]; // retail 82BADD38 (data object)

// retail 821FB048: vtable 82082EB0 slot 10 - returns the address of the data object at 82BADD38 (PROVISIONAL name)
void* cAIInterestingObjectManager_Slot10_821FB048()
{
    return g_Unknown82BADD38;
}

// z:\rtw\depts\prog\libraries\shared\equipment\Inventory/cCharacterInventory.cpp (PARTIAL; members of the provisional cEquipmentInventory sub-object, see character/cCharacterInterface.h)
#include "fundamental/Memory.h"
#include "character/cCharacterInterface.h"

extern bool sub_82356FC8(cEquipmentInventory* pThis, char* pItem); // retail 82356FC8, declared only
extern char* sub_823578E8(cEquipmentInventory* pThis);        // retail 823578E8, declared only

extern void sub_8236AE88(char* pBlock);                       // retail 8236AE88, declared only
extern void sub_823C7310(void* pPool, void* pNode); // retail 823C7310, declared only

extern char Glob_82099D80[]; // retail 82099D80 (vtable)
extern char Glob_820A1900[]; // retail 820A1900
extern char Glob_82099D88[]; // retail 82099D88
extern char Glob_82099D8C[]; // retail 82099D8C
extern char Glob_82099D74[]; // retail 82099D74

// retail 82356080 (cEquipmentInventory constructor, raw): sets the vtables, two empty lists (+0x10 / +0x150 areas), the 15-entry free list at +0x50 and the 10-entry table at +0x190, then clears the current/extra/owner slots at +0x2B0..+0x2B8.
unsigned* sub_82356080(unsigned* p)
{
    p[0] = (unsigned)Glob_82099D80;
    int n = 0xF;
    p[5] = (unsigned)(p + 0xC);
    p[4] = (unsigned)Glob_820A1900;
    p[7] = 0;
    p[6] = 0;
    p[8] = 0;
    p[0x13] = (unsigned)(p + 4);
    unsigned* pEntry = p + 0x14;
    p[0xE] = 0;
    p[0xF] = 0;
    p[0x10] = 0;
    p[0xD] = 0xF;
    p[0x13] = 0;
    p[0xC] = (unsigned)Glob_82099D88;
    p[0x11] = (unsigned)pEntry;
    p[0x12] = (unsigned)(p + 0x24);
    unsigned* pSlot = p + 0x24;
    do
    {
        --n;
        *pEntry = (unsigned)pSlot;
        ++pEntry;
        pSlot += 3;
    } while (n != 0);
    p[0x57] = 0;
    p[0x54] = (unsigned)Glob_820A1900;
    p[0x56] = 0;
    p[0x58] = 0;
    p[0x55] = (unsigned)(p + 0x5C);
    p[99] = (unsigned)(p + 0x54);
    p[0x5D] = 10;
    p[0x5C] = (unsigned)Glob_82099D8C;
    p[0x5E] = 0;
    p[0x5F] = 0;
    p[0x60] = 0;
    p[99] = 0;
    p[0x61] = (unsigned)(p + 100);
    p[0x62] = (unsigned)(p + 0x70);
    p[100] = (unsigned)(p + 0x70);
    p[0x65] = (unsigned)(p + 0x76);
    p[0x66] = (unsigned)(p + 0x7C);
    p[0x67] = (unsigned)(p + 0x82);
    p[0x68] = (unsigned)(p + 0x88);
    p[0x69] = (unsigned)(p + 0x8E);
    p[0x6A] = (unsigned)(p + 0x94);
    p[0x6B] = (unsigned)(p + 0x9A);
    p[0x6C] = (unsigned)(p + 0xA0);
    p[0x6D] = (unsigned)(p + 0xA6);
    p[0xAC] = 0;
    p[0xAD] = 0;
    p[0xAE] = 0;
    *(unsigned short*)(p + 0xAF) = 2;
    *((char*)p + 0x2BE) = 0;
    *((char*)p + 0x2BF) = 0;
    p[0xB0] = (unsigned)Glob_82099D74;
    p[0xB1] = 0xFFFFFFFF;
    return p;
}

// retail 8236AEF8 - PROVISIONAL name: return every list node to the pool at +4 and empty the list
void sub_8236AEF8(char* pBlock)
{
    char* pNode = *(char**)(pBlock + 8);
    while (pNode != 0)
    {
        char* pNext = *(char**)(pNode + 4);
        sub_823C7310(*(void**)(pBlock + 4), pNode);
        pNode = pNext;
    }
    *(int*)(pBlock + 0x10) = 0;
    *(int*)(pBlock + 0xC) = 0;
    *(int*)(pBlock + 8) = 0;
}

extern void* g_pClass_8306BC08;                               // retail 8306BC08
extern void* g_pClass_8306BC78;                               // retail 8306BC78
extern int* sub_8246DEF8(char* pBlock);                       // retail 8246DEF8, declared only (allocates a list node)
extern int g_nUnknown_82DE2708;                               // retail 82DE2708
extern int g_nUnknown_82E523F0;                               // retail 82E523F0

extern char Glob_82098C28[]; // retail 82098C28
extern char Glob_82096EC8[]; // retail 82096EC8
extern void sub_823C7408(void* pPool); // retail 823C7408 (cPool<cQNode<sGangEnforcerEntry>;10>::Reset), declared only
extern void sub_8236B1C0(char* pBlock); // retail 8236B1C0, declared only

// retail 82356258 - cEquipmentInventory destructor body (called by DeletingDtor_823561F0): resets the vtable, releases every held item (virtual 0x424 with 1, then cNonGameBase::Unknown82392140), then tears down the sub-pools/lists at +0x170, +0x150, +0x30 and +0x10.
void Dtor_82356258(void* pThis)
{
    char* c = reinterpret_cast<char*>(pThis);
    *reinterpret_cast<char**>(c) = Glob_82099D80;
    for (char* pNode = *reinterpret_cast<char**>(c + 0x18); pNode != 0; pNode = *reinterpret_cast<char**>(pNode + 4))
    {
        char* pItem = *reinterpret_cast<char**>(pNode + 8);
        if (pItem != 0)
        {
            (*reinterpret_cast<void (**)(char*, int)>(*reinterpret_cast<char**>(pItem) + 0x424))(pItem, 1);
            reinterpret_cast<cNonGameBase*>(pItem)->Unknown82392140();
        }
    }
    char* pExtra = *reinterpret_cast<char**>(c + 0x2B4);
    if (pExtra != 0)
    {
        (*reinterpret_cast<void (**)(char*, int)>(*reinterpret_cast<char**>(pExtra) + 0x424))(pExtra, 1);
        reinterpret_cast<cNonGameBase*>(*reinterpret_cast<char**>(c + 0x2B4))->Unknown82392140();
    }
    *reinterpret_cast<char**>(c + 0x2C0) = Glob_82098C28;
    char* pPool = c + 0x170;
    *reinterpret_cast<char**>(pPool) = Glob_82099D8C;
    sub_823C7408(pPool);
    *reinterpret_cast<char**>(pPool) = Glob_82096EC8;
    char* pObj = *reinterpret_cast<char**>(pPool + 0x1C);
    if (pObj != 0)
    {
        (*reinterpret_cast<void (**)(char*)>(*reinterpret_cast<char**>(pObj)))(pObj);
        *reinterpret_cast<char**>(pPool + 0x1C) = 0;
    }
    char* pList = c + 0x150;
    *reinterpret_cast<char**>(pList) = Glob_820A1900;
    if (*reinterpret_cast<char**>(pList + 4) != 0)
    {
        sub_8236AEF8(pList);
        *reinterpret_cast<int*>(*reinterpret_cast<char**>(pList + 4) + 0x1C) = 0;
    }
    *reinterpret_cast<int*>(pList + 0xC) = 0;
    *reinterpret_cast<int*>(pList + 8) = 0;
    *reinterpret_cast<int*>(pList + 0x10) = 0;
    *reinterpret_cast<int*>(pList + 4) = 0;
    char* pPool2 = c + 0x30;
    *reinterpret_cast<char**>(pPool2) = Glob_82099D88;
    sub_8236B1C0(pPool2);
    *reinterpret_cast<char**>(pPool2) = Glob_82096EC8;
    pObj = *reinterpret_cast<char**>(pPool2 + 0x1C);
    if (pObj != 0)
    {
        (*reinterpret_cast<void (**)(char*)>(*reinterpret_cast<char**>(pObj)))(pObj);
        *reinterpret_cast<char**>(pPool2 + 0x1C) = 0;
    }
    char* pList2 = c + 0x10;
    *reinterpret_cast<char**>(pList2) = Glob_820A1900;
    if (*reinterpret_cast<char**>(pList2 + 4) != 0)
    {
        sub_8236AE88(pList2);
        *reinterpret_cast<int*>(*reinterpret_cast<char**>(pList2 + 4) + 0x1C) = 0;
    }
    *reinterpret_cast<int*>(pList2 + 0xC) = 0;
    *reinterpret_cast<int*>(pList2 + 8) = 0;
    *reinterpret_cast<int*>(pList2 + 0x10) = 0;
    *reinterpret_cast<int*>(pList2 + 4) = 0;
}

// retail 82356608 - PROVISIONAL name: walks the item list (head at +0x18, next link at +4, item at +8) and the extra item at +0x2B4; for each calls virtual slot 0x424 / 4 with 1 and then cNonGameBase::Unknown82392140. Clears +0x2B0 / +0x2B4 and runs 8236AE88 / 8236AEF8 on the blocks at +0x10 / +0x150.
void cEquipmentInventory::Unknown82356608()
{
    char* pThis = reinterpret_cast<char*>(this);
    for (char* pNode = *reinterpret_cast<char**>(pThis + 0x18); pNode != 0; pNode = *reinterpret_cast<char**>(pNode + 4))
    {
        char* pItem = *reinterpret_cast<char**>(pNode + 8);
        if (pItem != 0)
        {
            (*reinterpret_cast<void (**)(char*, int)>(*reinterpret_cast<char**>(pItem) + 0x424))(pItem, 1);
            reinterpret_cast<cNonGameBase*>(pItem)->Unknown82392140();
        }
    }
    cGameBase* pExtra = m_pUnknown2B4;
    if (pExtra != 0)
    {
        (*reinterpret_cast<void (**)(cGameBase*, int)>(*reinterpret_cast<char**>(pExtra) + 0x424))(pExtra, 1);
        reinterpret_cast<cNonGameBase*>(m_pUnknown2B4)->Unknown82392140();
    }
    m_pCurrentItem = 0;
    m_pUnknown2B4 = 0;
    sub_8236AE88(pThis + 0x10);
    sub_8236AEF8(pThis + 0x150);
}

// retail 823566A8 - PROVISIONAL name: tries to add pObj to the inventory. Returns 0 when the lock byte (+0x2BE) is set, when pObj's virtual 0x47C rejects the value at +0x2B8, or when pObj answers the 8306BC08 interface query. When no item of pObj's type (+0x98) is held (82357DD0) it adds through 82356BB8 (0/1). Otherwise, for two items of the same kind (+0x234 == 1 or == 2) it merges: transfers the amount (virtual 0x458 / 0x504 / 0x4A8) into the held item and releases pObj (82392140) when it is emptied, else flags it (virtual 0x424). Returns 2 after a merge attempt.
int sub_823566A8(cEquipmentInventory* pThis, char* pObj)
{
    typedef char (*QueryFn)(void*, void*);
    typedef int (*GetFn)(void*);
    typedef int (*GetFn1)(void*, int);
    typedef void (*SetFn)(void*, int);
    char* pSelf = reinterpret_cast<char*>(pThis);
    if (*(pSelf + 0x2BE) != 0)
        return 0;
    char* pObjVt = *reinterpret_cast<char**>(pObj);
    if ((*reinterpret_cast<char (**)(char*, int)>(pObjVt + 0x47C))(pObj, *reinterpret_cast<int*>(pSelf + 0x2B8)) == 0)
        return 0;
    char* pObjIf = pObj + 0x34;
    if ((*reinterpret_cast<QueryFn*>(*reinterpret_cast<char**>(pObjIf) + 4))(pObjIf, g_pClass_8306BC08) != 0)
        return 0;
    char* pHeld = reinterpret_cast<char*>(pThis->Unknown82357DD0(*reinterpret_cast<int*>(pObj + 0x98)));
    if (pHeld == 0)
        return pThis->Unknown82356BB8(pObj) != 0;
    int nTypeNew = *reinterpret_cast<int*>(*reinterpret_cast<char**>(pObj + 0x98) + 0x234);
    int nTypeHeld = *reinterpret_cast<int*>(*reinterpret_cast<char**>(pHeld + 0x98) + 0x234);
    if ((nTypeNew == 2 && nTypeHeld == 2) || (nTypeNew == 1 && nTypeHeld == 1))
    {
        char* pTarget = pObj;
        if ((*reinterpret_cast<QueryFn*>(*reinterpret_cast<char**>(pObjIf) + 4))(pObjIf, g_pClass_8306BC78) == 0)
            pTarget = 0;
        char* pHeldIf = pHeld + 0x34;
        if ((*reinterpret_cast<QueryFn*>(*reinterpret_cast<char**>(pHeldIf) + 4))(pHeldIf, g_pClass_8306BC78) == 0)
            pHeld = 0;
        // ORIGINAL BUG: pTarget / pHeld are dereferenced below without a null check
        int nAmount = (*reinterpret_cast<GetFn*>(*reinterpret_cast<char**>(pTarget) + 0x458))(pTarget);
        int nAccepted = (*reinterpret_cast<GetFn1*>(*reinterpret_cast<char**>(pHeld) + 0x504))(pHeld, nAmount);
        int nCur = (*reinterpret_cast<GetFn*>(*reinterpret_cast<char**>(pTarget) + 0x458))(pTarget);
        (*reinterpret_cast<SetFn*>(*reinterpret_cast<char**>(pTarget) + 0x4A8))(pTarget, nCur - nAccepted);
        if ((*reinterpret_cast<GetFn*>(*reinterpret_cast<char**>(pTarget) + 0x458))(pTarget) == 0)
        {
            reinterpret_cast<cNonGameBase*>(pTarget)->Unknown82392140();
            return 2;
        }
        (*reinterpret_cast<SetFn*>(pObjVt + 0x424))(pObj, 1);
    }
    return 2;
}

// retail 823568B0 - PROVISIONAL name: tries to add pObj. Fails when null or when an item of its type (+0x98) is already held (82357DD0); type 2 items need the extra slot (+0x2B4) free, type 1 items need room under the 16-entry cap (counter ushort at +0x2BC against +0x20); other types fail. Then adds through 823566A8. Returns whether it was added.
bool cEquipmentInventory::Unknown823568B0(char* pObj)
{
    bool bAdded = false;
    if (pObj != 0)
    {
        if (Unknown82357DD0(*reinterpret_cast<int*>(pObj + 0x98)) == 0)
        {
            int nType = *reinterpret_cast<int*>(*reinterpret_cast<char**>(pObj + 0x98) + 0x234);
            if (nType == 2)
            {
                if (m_pUnknown2B4 != 0)
                    return false;
            }
            else
            {
                if (nType != 1)
                    return false;
                unsigned short nCount = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x2BC);
                if (static_cast<unsigned int>(nCount) == *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x20))
                {
                    if (nCount == 0xF)
                        return false;
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x2BC) = nCount + 1;
                }
            }
            if (sub_823566A8(this, pObj) != 0)
                bAdded = true;
        }
    }
    return bAdded;
}

extern void* g_pClass_8306BC4C; // retail 8306BC4C
extern void* g_pClass_830747B4; // retail 830747B4

// retail 82356BB8 - PROVISIONAL name: adds pObj as a held item. Returns 0 when the lock byte (+0x2BE) is set or pObj's type (+0x234 of its +0x98 descriptor) is neither 1 nor 2.
// Type 2 replaces the extra item (+0x2B4); type 1 first drops the first listed item (or the current item) when the 16-entry counter (+0x2BC) has caught up with +0x20, then inserts through 82356E18.
// Either way pObj gets the owning character (+0x2B8) as its owner. NOTE: retail walks with an inline safe-iterator (vtable 820E5958) around the drop; omitted as in 82356E18.
char cEquipmentInventory::Unknown82356BB8(char* pObj)
{
    typedef char (*QueryFn)(void*, void*);
    typedef void (*SetFn)(void*, void*);
    char* pThis = reinterpret_cast<char*>(this);
    unsigned int nLimit = *reinterpret_cast<unsigned int*>(pThis + 0x20) & 0xFF;
    char nResult = 0;
    if (pThis[0x2BE] != 0)
        return nResult;
    int nType = *reinterpret_cast<int*>(*reinterpret_cast<char**>(pObj + 0x98) + 0x234);
    if (nType == 1)
    {
        unsigned short nCount = *reinterpret_cast<unsigned short*>(pThis + 0x2BC);
        if (nLimit >= nCount)
        {
            if (m_pCurrentItem != 0)
            {
                Unknown82356F38(m_pCurrentItem);
            }
            else
            {
                char* pFirst = *reinterpret_cast<char**>(*reinterpret_cast<char**>(pThis + 0x18) + 8);
                Unknown82356F38(pFirst);
            }
        }
        nResult = static_cast<char>(Unknown82356E18(pObj));
        if (nResult != 0)
        {
            reinterpret_cast<cNonGameBase*>(pObj)->SetOwner(reinterpret_cast<cNonGameBase*>(m_pOwner));
            char* pOwnerIf = m_pOwner != 0 ? m_pOwner + 0x34 : 0;
            char* pArg = 0;
            if (m_pOwner != 0 && (*reinterpret_cast<QueryFn*>(*reinterpret_cast<char**>(pOwnerIf) + 4))(pOwnerIf, g_pClass_830747B4) != 0)
                pArg = m_pOwner;
            (*reinterpret_cast<SetFn*>(*reinterpret_cast<char**>(pObj) + 0x21C))(pObj, pArg);
            Unknown82357D38(pObj);
        }
        return nResult;
    }
    if (nType != 2)
        return nResult;
    if (m_pUnknown2B4 != 0)
        Unknown82356F38(reinterpret_cast<char*>(m_pUnknown2B4));
    char* pObjIf = pObj + 0x34;
    m_pUnknown2B4 = (*reinterpret_cast<QueryFn*>(*reinterpret_cast<char**>(pObjIf) + 4))(pObjIf, g_pClass_8306BC4C) != 0 ? reinterpret_cast<cGameBase*>(pObj) : 0;
    reinterpret_cast<cNonGameBase*>(pObj)->SetOwner(reinterpret_cast<cNonGameBase*>(m_pOwner));
    char* pArg = 0;
    if (m_pOwner != 0)
    {
        char* pOwnerIf = m_pOwner + 0x34;
        if ((*reinterpret_cast<QueryFn*>(*reinterpret_cast<char**>(pOwnerIf) + 4))(pOwnerIf, g_pClass_830747B4) != 0)
            pArg = m_pOwner;
    }
    (*reinterpret_cast<SetFn*>(*reinterpret_cast<char**>(pObj) + 0x21C))(pObj, pArg);
    return 1;
}

// retail 82356E18 - PROVISIONAL name: walks the item list (head +0x18, next at +4, item at +8) for the first node whose item's key (+0x98) is greater than pObj's, then allocates a node from the pool block at +0x10 (8246DEF8) and stores pObj in it. Always returns 1. NOTE: retail walks with an inline safe-iterator (vtable 820E5958) registered on each item's sub-list at +0x20; its register/unregister pair has no net effect, so it is omitted here.
int cEquipmentInventory::Unknown82356E18(char* pObj)
{
    char* pThis = reinterpret_cast<char*>(this);
    for (char* pNode = *reinterpret_cast<char**>(pThis + 0x18); pNode != 0; pNode = *reinterpret_cast<char**>(pNode + 4))
    {
        char* pItem = *reinterpret_cast<char**>(pNode + 8);
        if (*reinterpret_cast<unsigned int*>(pObj + 0x98) < *reinterpret_cast<unsigned int*>(pItem + 0x98))
            break;
    }
    int* pNew = sub_8246DEF8(pThis + 0x10);
    *pNew = reinterpret_cast<int>(pObj);
    return 1;
}

// retail 82356F38 - PROVISIONAL name: asks 82356FC8 about pItem; when it answers yes and pItem is the current item (+0x2B0), clears the current item and, unless the flag at +0x2BE is set, picks a replacement (823578E8) whose virtual slot 0x480 / 4 accepts it and makes it current. Returns the 82356FC8 answer.
bool cEquipmentInventory::Unknown82356F38(char* pItem)
{
    bool bResult = sub_82356FC8(this, pItem);
    if (bResult && pItem == m_pCurrentItem)
    {
        m_pCurrentItem = 0;
        if (reinterpret_cast<char*>(this)[0x2BE] == 0)
        {
            char* pNew = sub_823578E8(this);
            if (pNew != 0 && (*reinterpret_cast<unsigned char (**)(char*)>(*reinterpret_cast<char**>(pNew) + 0x480))(pNew) != 0)
                Unknown82357D38(pNew);
        }
    }
    return bResult;
}

extern void sub_82399B58(char* pItem, int nArg); // retail 82399B58

// retail 82356FC8: removes pItem from the inventory. Type 1 items are unlinked from the item list (head +0x18, tail +0x1C, count +0x20)
// and their node goes back to the pool (+0x14: +4 capacity, +8 used, +0x10 free index, +0x14 table); type 2 is the extra item (+0x2B4).
// Either way the item is released through 82399B58 and its virtual slot 0x21C(pItem, 0). Returns 1 when something was removed.
// NOTE: retail walks with an inline safe-iterator (vtable 8207B734 on each item's sub-list at +0x20); its register/unregister pair
// has no net effect, so it is omitted as in 82356E18.
bool sub_82356FC8(cEquipmentInventory* pThisInv, char* pItem)
{
    typedef void (*SetFn)(void*, void*);
    char* pThis = reinterpret_cast<char*>(pThisInv);
    int nType = *reinterpret_cast<int*>(*reinterpret_cast<char**>(pItem + 0x98) + 0x234);
    if (nType == 1)
    {
        for (char** pNode = *reinterpret_cast<char***>(pThis + 0x18); pNode != 0; pNode = reinterpret_cast<char**>(pNode[1]))
        {
            if (pNode[2] == pItem)
            {
                if (*reinterpret_cast<char***>(pThis + 0x1C) == pNode)
                    *reinterpret_cast<char**>(pThis + 0x1C) = pNode[0];
                if (*reinterpret_cast<char***>(pThis + 0x18) == pNode)
                    *reinterpret_cast<char**>(pThis + 0x18) = pNode[1];
                if (pNode[0] != 0)
                    reinterpret_cast<char**>(pNode[0])[1] = pNode[1];
                if (pNode[1] != 0)
                    reinterpret_cast<char**>(pNode[1])[0] = pNode[0];
                pNode[1] = 0;
                pNode[0] = 0;
                char* pPool = *reinterpret_cast<char**>(pThis + 0x14);
                *reinterpret_cast<int*>(pThis + 0x20) = *reinterpret_cast<int*>(pThis + 0x20) - 1;
                (*reinterpret_cast<char***>(pPool + 0x14))[*reinterpret_cast<int*>(pPool + 0x10)] = reinterpret_cast<char*>(pNode);
                int nFree = *reinterpret_cast<int*>(pPool + 0x10);
                *reinterpret_cast<int*>(pPool + 0x10) = nFree + 1;
                *reinterpret_cast<int*>(pPool + 8) = *reinterpret_cast<int*>(pPool + 8) - 1;
                if (*reinterpret_cast<unsigned int*>(pPool + 4) <= (unsigned int)(nFree + 1))
                    *reinterpret_cast<int*>(pPool + 0x10) = 0;
                sub_82399B58(pItem, 0);
                (*reinterpret_cast<SetFn*>(*reinterpret_cast<char**>(pItem) + 0x21C))(pItem, 0);
                return true;
            }
        }
    }
    else if (nType == 2 && pItem == *reinterpret_cast<char**>(pThis + 0x2B4))
    {
        sub_82399B58(pItem, 0);
        (*reinterpret_cast<SetFn*>(*reinterpret_cast<char**>(pItem) + 0x21C))(pItem, 0);
        *reinterpret_cast<int*>(pThis + 0x2B4) = 0;
        return true;
    }
    return false;
}

// retail 82357728 - PROVISIONAL name: returns the owning character (+0x2B8) when it is set and its sub-object (+0x34) answers virtual slot 1 with 82E523F0, else null.
char* cEquipmentInventory::Unknown82357728()
{
    if (m_pOwner == 0)
        return 0;
    char* pSub = m_pOwner + 0x34;
    if ((*reinterpret_cast<char (**)(char*, int)>(*reinterpret_cast<char**>(pSub) + 4))(pSub, g_nUnknown_82E523F0) == 0)
        return 0;
    return m_pOwner;
}

// retail 823577A0 - PROVISIONAL name: true when pItem is in the item list (head +0x18, next at +4, item at +8) or equals the word at +0x2B4. NOTE: retail walks with an inline safe-iterator (vtable 8207B734 on each item's sub-list at +0x20); its register/unregister pair has no net effect, so it is omitted here.
bool cEquipmentInventory::Unknown823577A0(char* pItem)
{
    char* pThis = reinterpret_cast<char*>(this);
    for (char* pNode = *reinterpret_cast<char**>(pThis + 0x18); pNode != 0; pNode = *reinterpret_cast<char**>(pNode + 4))
    {
        if (*reinterpret_cast<char**>(pNode + 8) == pItem)
            return true;
    }
    return *reinterpret_cast<char**>(pThis + 0x2B4) == pItem;
}

// retail 82357890 - PROVISIONAL name: looks up the item of the given type (82357DD0) and, when found, makes it the current item (82357D38). Returns whether one was found.
bool cEquipmentInventory::Unknown82357890(int nEquipmentType)
{
    cGameBase* pItem = Unknown82357DD0(nEquipmentType);
    if (pItem != 0)
    {
        Unknown82357D38(reinterpret_cast<char*>(pItem));
        return true;
    }
    return false;
}

// retail 823578E8 - PROVISIONAL name: unless the flag at +0x2BE is set, finds the list node holding the current item (+0x2B0; the head when none matches), then steps forward (wrapping to the head) at most count (+0x20) times and returns the first item whose virtual slot 0x480 / 4 answers non-zero; null otherwise. NOTE: the retail safe-iterator (vtable 820E5958) registration around each item is omitted, as in 82356E18.
char* cEquipmentInventory::Unknown823578E8()
{
    char* pThis = reinterpret_cast<char*>(this);
    if (pThis[0x2BE] == 0)
    {
        char* pNode = *reinterpret_cast<char**>(pThis + 0x18);
        for (; pNode != 0; pNode = *reinterpret_cast<char**>(pNode + 4))
        {
            if (*reinterpret_cast<char**>(pNode + 8) == m_pCurrentItem)
                break;
        }
        if (pNode == 0)
            pNode = *reinterpret_cast<char**>(pThis + 0x18);
        unsigned int nTries = 0;
        if (*reinterpret_cast<unsigned int*>(pThis + 0x20) != 0)
        {
            do
            {
                pNode = *reinterpret_cast<char**>(pNode + 4);
                if (pNode == 0)
                    pNode = *reinterpret_cast<char**>(pThis + 0x18);
                char* pItem = *reinterpret_cast<char**>(pNode + 8);
                if (pItem != 0 && (*reinterpret_cast<unsigned char (**)(char*)>(*reinterpret_cast<char**>(pItem) + 0x480))(pItem) != 0)
                    return pItem;
                nTries++;
            } while (nTries < *reinterpret_cast<unsigned int*>(pThis + 0x20));
        }
    }
    return 0;
}

// retail 82357B10 - PROVISIONAL name: unless locked (+0x2BE), finds the list node (head +0x1C, next at +0, item at +8) holding the current item (+0x2B0), then steps circularly through at most +0x20 nodes after it (starting over from the second node when it was not found) and returns the first item whose virtual 0x480 answers true; 0 otherwise. NOTE: retail wraps each step in an inline safe-iterator (vtable 820E5958) registered on the item's sub-list at +0x20; it has no net effect and is omitted here.
char* sub_82357B10(cEquipmentInventory* pThis)
{
    char* pSelf = reinterpret_cast<char*>(pThis);
    if (*(pSelf + 0x2BE) != 0)
        return 0;
    char* pHead = *reinterpret_cast<char**>(pSelf + 0x1C);
    char* pNode = pHead;
    char* pCurrent = *reinterpret_cast<char**>(pSelf + 0x2B0);
    for (; pNode != 0; pNode = *reinterpret_cast<char**>(pNode))
    {
        if (*reinterpret_cast<char**>(pNode + 8) == pCurrent)
            break;
    }
    if (pNode == 0)
        pNode = *reinterpret_cast<char**>(pSelf + 0x1C);
    unsigned int nCount = *reinterpret_cast<unsigned int*>(pSelf + 0x20);
    unsigned int i = 0;
    if (nCount != 0)
    {
        do
        {
            pNode = *reinterpret_cast<char**>(pNode);
            if (pNode == 0)
                pNode = *reinterpret_cast<char**>(pSelf + 0x1C);
            char* pItem = *reinterpret_cast<char**>(pNode + 8);
            if (pItem != 0)
            {
                if ((*reinterpret_cast<unsigned char (**)(char*)>(*reinterpret_cast<char**>(pItem) + 0x480))(pItem) != 0)
                    return pItem;
            }
            ++i;
        } while (i < nCount);
    }
    return 0;
}

// retail 82357D38 - PROVISIONAL name: stores the new current item (+0x2B0) when it changed; unless the owner's slot table entry (stride 0x340, from owner+0x170) is set and the owner's +0x107B flag is clear, calls virtual slot 0x438 / 4 on the item with 0. Always returns 1.
int cEquipmentInventory::Unknown82357D38(char* pItem)
{
    if (pItem != m_pCurrentItem)
    {
        m_pCurrentItem = pItem;
        char* pOwner = Unknown82357728();
        bool bSkip = true;
        if ((*reinterpret_cast<char*>((g_nUnknown_82DE2708 + 1) * 0x340 + *reinterpret_cast<int*>(pOwner + 0x170))) == 0 || pOwner[0x107B] != 0)
            bSkip = false;
        if (!bSkip)
            (*reinterpret_cast<void (**)(char*, int)>(*reinterpret_cast<char**>(m_pCurrentItem) + 0x438))(m_pCurrentItem, 0);
    }
    return 1;
}

extern float g_f82C3E12C; // retail 82C3E12C

// retail 823563F8 (cEquipmentInventory): float total of the secondary-base virtual (slot 1 at obj+0x18) over the held items (+0x2B8/+0x2B4/+0x2B0, item list at +0x18, node list at +0x158 with the item at node+0x14-0x20), plus the counters at +0x2C4/+0x2BF/+0x2BC/+0x2BE.
float sub_823563F8(char* pThis)
{
    typedef int (*tVal)(void*);
    float fSum = g_f82C3E12C;
    char* pItem = *(char**)(pThis + 0x2B8);
    if (pItem != 0)
    {
        void* pSub = pItem + 0x18;
        fSum = (float)(*(tVal**)pSub)[1](pSub) + fSum;
    }
    pItem = *(char**)(pThis + 0x2B4);
    if (pItem != 0)
    {
        void* pSub = pItem + 0x18;
        fSum = (float)(*(tVal**)pSub)[1](pSub) + fSum;
    }
    pItem = *(char**)(pThis + 0x2B0);
    if (pItem != 0)
    {
        void* pSub = pItem + 0x18;
        fSum = (float)(*(tVal**)pSub)[1](pSub) + fSum;
    }
    fSum = (float)*(int*)(pThis + 0x2C4) + fSum + (float)*(unsigned char*)(pThis + 0x2BF) + (float)*(unsigned short*)(pThis + 0x2BC) + (float)*(unsigned char*)(pThis + 0x2BE);
    for (char** pNode = *(char***)(pThis + 0x18); pNode != 0; pNode = (char**)pNode[1])
    {
        char* pObj = pNode[2];
        if (pObj != 0)
        {
            void* pSub = pObj + 0x18;
            fSum = (float)(*(tVal**)pSub)[1](pSub) + fSum;
        }
    }
    for (char** pNode = *(char***)(pThis + 0x158); pNode != 0; pNode = (char**)pNode[1])
    {
        char* pObj = pNode[5];
        if (pObj != 0)
        {
            pObj -= 0x20;
            void* pSub = pObj + 0x18;
            fSum = (float)(*(tVal**)pSub)[1](pSub) + fSum;
        }
    }
    return fSum;
}

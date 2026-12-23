// z:\rtw\depts\prog\libraries\shared\damage\cVehicleDamageManager.cpp (PARTIAL; class not modeled, members are touched through raw offsets)
#include "fundamental/Memory.h"

extern char sub_8234E300(int nA, char nB, char nC);           // retail 8234E300, declared only
extern void sub_82348AD0(char* pEntry, int nA, bool bFlag);   // retail 82348AD0, declared only

extern char g_aPool_82BAF1C0[];                                // retail 82BAF1C0 (damage entry pool: +4 capacity, +8 used, +0xC cursor, +0x14 slot array)

// retail 82348458 - PROVISIONAL name: takes an entry from the pool at 82BAF1C0 (cleared to level 0xFF), fills it (+8 nKind, +0 nA, +4 nB, +9 nC, +0xA 0) and appends it to the manager's entry list (pointers from +8, count byte at +0x88). Returns 1.
int VehicleDamageManager_AddEntry_82348458(char* pThis, unsigned char nKind, int nA, int nB, unsigned char nC)
{
    char* pPool = g_aPool_82BAF1C0;
    char* pEntry = 0;
    if (*reinterpret_cast<unsigned int*>(pPool + 8) < *reinterpret_cast<unsigned int*>(pPool + 4))
    {
        int* pSlots = *reinterpret_cast<int**>(pPool + 0x14);
        unsigned int nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        char* pFree = reinterpret_cast<char*>(pSlots[nCursor]);
        if (pFree)
        {
            *reinterpret_cast<int*>(pFree) = 0;
            pFree[9] = 0;
            pFree[0xA] = 0;
            pFree[8] = static_cast<char>(0xFF);
            pEntry = pFree;
            pSlots = *reinterpret_cast<int**>(pPool + 0x14);
            nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        }
        pSlots[nCursor] = 0;
        nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC) + 1;
        *reinterpret_cast<unsigned int*>(pPool + 0xC) = nCursor;
        if (nCursor >= *reinterpret_cast<unsigned int*>(pPool + 4))
            *reinterpret_cast<unsigned int*>(pPool + 0xC) = 0;
        *reinterpret_cast<int*>(pPool + 8) += 1;
    }
    // ORIGINAL BUG: a full pool leaves pEntry null and the stores below fault
    pEntry[8] = static_cast<char>(nKind);
    *reinterpret_cast<int*>(pEntry) = nA;
    *reinterpret_cast<int*>(pEntry + 4) = nB;
    pEntry[9] = static_cast<char>(nC);
    pEntry[0xA] = 0;
    reinterpret_cast<char**>(pThis)[2 + (pThis[0x88] & 0xFF)] = pEntry;
    pThis[0x88] = static_cast<char>(pThis[0x88] + 1);
    return 1;
}

extern int g_nUnknown_82DE2708;                                // retail 82DE2708 (index into the 0x340-byte records at (this+4)->+0x170)
int VehicleDamageManager_AddEntry_82348458(char* pThis, unsigned char nKind, int nA, int nB, unsigned char nC);

// retail 82348358 - PROVISIONAL name: finds the 0x70-byte record (array +0x24, count +0x20 of the definition at record[+0x320]) whose +0x64 equals (*pArg)->+0x40, records the end of this manager's entry list at pArg+8, zeroes pArg+0xC, then walks the record chain (next index byte +0x6B, start byte +0x6A, 0xFF ends) adding an entry (82348458, nB = pArg) for each record whose +0x6C is 1 and counting them in pArg+0xC.
void VehicleDamageManager_BuildEntryChain_82348358(char* pThis, char* pArg)
{
    char* pDef = *reinterpret_cast<char**>(*reinterpret_cast<char**>(pThis + 4) + 0x170 + g_nUnknown_82DE2708 * 0x340 + 0x320);
    unsigned int nKey = *reinterpret_cast<unsigned int*>(*reinterpret_cast<char**>(pArg) + 0x40);
    unsigned int nCount = *reinterpret_cast<unsigned int*>(pDef + 0x20);
    char* pRecs = *reinterpret_cast<char**>(pDef + 0x24);
    char* pFirst = 0;
    if (nCount != 0)
    {
        unsigned short i = 0;
        do
        {
            if (*reinterpret_cast<unsigned int*>(pRecs + i * 0x70 + 0x64) == nKey)
            {
                pFirst = pRecs + i * 0x70;
                break;
            }
            i++;
        } while (i < nCount);
    }
    *reinterpret_cast<char**>(pArg + 8) = pThis + ((pThis[0x88] & 0xFF) + 2) * 4;
    pArg[0xC] = 0;
    // ORIGINAL BUG: pFirst is null when no record matches and is dereferenced below
    unsigned int nIdx = static_cast<unsigned char>(pFirst[0x6A]);
    while (nIdx != 0xFF)
    {
        char* pRec = *reinterpret_cast<char**>(pDef + 0x24) + nIdx * 0x70;
        if (static_cast<unsigned char>(pRec[0x6C]) == 1)
        {
            VehicleDamageManager_AddEntry_82348458(pThis, pArg[0xC], *reinterpret_cast<int*>(pRec + 0x64), reinterpret_cast<int>(pArg), 0);
            pArg[0xC] = static_cast<char>(pArg[0xC] + 1);
        }
        nIdx = static_cast<unsigned char>(pRec[0x6B]);
    }
}

extern void sub_82348138(char* pThis, char* pEntry, int nFlag);   // retail 82348138, declared only
extern const float g_fScale_820ED464;                          // retail 820ED464

// retail 82348610 - PROVISIONAL name: scales fScale by 820ED464, truncates it to a byte and stores it at +9 of every entry (pointers from +8, count byte at +0x88), re-running 82348138 on each.
void VehicleDamageManager_SetEntryLevels_82348610(char* pThis, float fScale)
{
    int* pItem = reinterpret_cast<int*>(pThis + 8);
    int* pEnd = reinterpret_cast<int*>(pThis) + (pThis[0x88] & 0xFF) + 2;
    unsigned char nLevel = static_cast<unsigned char>(static_cast<long long>(fScale * g_fScale_820ED464));
    for (; pItem != pEnd; pItem++)
    {
        reinterpret_cast<char*>(*pItem)[9] = nLevel;
        sub_82348138(pThis, reinterpret_cast<char*>(*pItem), 1);
    }
}

// retail 82349B30 - PROVISIONAL name: calls virtual slot 2 (+8) on each object of the manager's component list (from +0x94, count byte at +0x314; same object layout as the slot list at +0x214 / +0x31A used by 8234A260).
void VehicleDamageManager_NotifyComponents_82349B30(char* pThis)
{
    int* pItem = reinterpret_cast<int*>(pThis + 0x94);
    int* pEnd = reinterpret_cast<int*>(pThis) + (pThis[0x314] & 0xFF) + 0x25;
    for (; pItem != pEnd; pItem++)
        (*reinterpret_cast<void (**)(void*)>(*reinterpret_cast<char**>(*pItem) + 8))(reinterpret_cast<void*>(*pItem));
}

extern void sub_82349118(char* pThis);                         // retail 82349118, declared only
extern void sub_824D6EB0(void* pThis);                         // retail 824D6EB0 (also declared in cCar.cpp)
extern const float g_fScale_8206F3D4;                          // retail 8206F3D4

// retail 82349B98 - PROVISIONAL name: runs 82349118, then (when +0x31C is set and +0xD8 clear) pushes every active entry's byte +9 * 8206F3D4 into virtual slot 0 of each slot object (list from +0x214, count byte +0x31A; per-object entry array at +0xC, count byte +0x10), clears byte +0xA of the entries from +0x10 (count byte +0x90, list based at +8), and notifies 824D6EB0 on the owner (+4) when anything was pushed and its +0xBF0 byte is set.
void VehicleDamageManager_UpdateSlotLevels_82349B98(char* pThis)
{
    int nPushed = 0;
    sub_82349118(pThis);
    if (pThis[0x31C] != 0 && pThis[0xD8] == 0)
    {
        char** pSlot = reinterpret_cast<char**>(pThis + 0x214);
        char** pEnd = reinterpret_cast<char**>(pThis) + (pThis[0x31A] & 0xFF) + 0x85;
        float fScale = g_fScale_8206F3D4;
        for (; pSlot != pEnd; pSlot++)
        {
            char* pObj = *pSlot;
            if ((pObj[0x10] & 0xFF) != 0)
            {
                unsigned int i = 0;
                do
                {
                    char* pEntry = (*reinterpret_cast<char***>(pObj + 0xC))[i];
                    if (pEntry[0xA] != 0)
                    {
                        nPushed = 1;
                        (*reinterpret_cast<void (**)(char*, unsigned int, float)>(*reinterpret_cast<char**>(pObj)))(pObj, i, static_cast<float>(static_cast<unsigned char>(pEntry[9])) * fScale);
                    }
                    pObj = *pSlot;
                    i = (i + 1) & 0xFF;
                } while (i < static_cast<unsigned int>(pObj[0x10] & 0xFF));
            }
        }
    }
    char** pEntry = reinterpret_cast<char**>(pThis) + 4;
    char** pEntryEnd = reinterpret_cast<char**>(pThis + 8) + (pThis[0x90] & 0xFF) + 2;
    for (; pEntry != pEntryEnd; pEntry++)
        (*pEntry)[0xA] = 0;
    if ((nPushed & 0xFF) != 0)
    {
        char* pOwner = *reinterpret_cast<char**>(pThis + 4);
        if (pOwner[0xBF0] != 0)
            sub_824D6EB0(pOwner);
    }
}

extern char g_aPool_82BE9D00[];                               // retail 82BE9D00 (entry pool object)
extern int sub_8234EAB8(char* pPool);                         // retail 8234EAB8, declared only
extern float g_fUnknown_82BAF160;                             // retail 82BAF160
extern float g_fUnknown_82BAF164;                             // retail 82BAF164

extern char sub_8234C4B8(char* pEntry);                       // retail 8234C4B8, declared only
extern int g_nUnknown_8309E1D8;                               // retail 8309E1D8
extern int g_nUnknown_82DE3F20;                               // retail 82DE3F20

extern int GetSlotPtr85(int pThis);                           // retail 8234A110 (legacy HandSmall33.cpp)
extern char* sub_8234A4E0(char* pThis, int nParam, int* pSlot); // retail 8234A4E0 (cVehicleDamageManager.cpp, not written yet)
extern void sub_8252CE70(int pTarget, char* pObj);            // retail 8252CE70, declared only
extern int g_pUnknown82DE3F88;                                // retail 82DE3F88
extern char g_bUnknown82DE3F54;                               // retail 82DE3F54
void VehicleDamageManager_UpdateSlots_8234A260(char* pThis, int* pOther);

// retail 8234A188 - PROVISIONAL name: resolves the slot for this manager (GetSlotPtr85); when it exists and is not flagged (+0xE), builds the damage object (8234A4E0, with 82DE3F54 holding the slot owner's byte +0x114 during the call), hands it to 8252CE70 when its vtable slot 0x260 returns non-zero and nKind is outside 6..9, then updates the slots. Returns the built object or 0.
char* VehicleDamageManager_Build_8234A188(char* pThis, unsigned char nKind, int nParam)
{
    char* pObj = 0;
    int* pSlot = reinterpret_cast<int*>(GetSlotPtr85(reinterpret_cast<int>(pThis)));
    if (pSlot != 0 && reinterpret_cast<char*>(pSlot)[0xE] == 0)
    {
        g_bUnknown82DE3F54 = (*reinterpret_cast<char**>(pSlot))[0x114];
        pObj = sub_8234A4E0(pThis, nParam, pSlot);
        g_bUnknown82DE3F54 = 0;
        if (pObj != 0 && (*reinterpret_cast<int (**)(char*)>(*reinterpret_cast<char**>(pObj) + 0x260))(pObj) != 0)
        {
            if (nKind < 6 || nKind > 9)
                sub_8252CE70(g_pUnknown82DE3F88, pObj);
        }
        VehicleDamageManager_UpdateSlots_8234A260(pThis, pSlot);
    }
    return pObj;
}

// retail 8234A260 - PROVISIONAL name: walks the manager's slot list (from +0x214, count byte at +0x31A). For each slot, flags it (+0x12) when 8234E300 accepts the slot's and the passed object's byte at +0x114, then runs 82348AD0 on the slot's sub-record with that flag inverted.
void VehicleDamageManager_UpdateSlots_8234A260(char* pThis, int* pOther)
{
    int* pSlot = reinterpret_cast<int*>(pThis + 0x214);
    int* pEnd = reinterpret_cast<int*>(pThis) + (pThis[0x31A] & 0xFF) + 0x85;
    if (pSlot != pEnd)
    {
        do
        {
            char* pEntry = reinterpret_cast<char*>(*pSlot);
            if (sub_8234E300(*reinterpret_cast<int*>(*reinterpret_cast<char**>(pThis + 4) + 0x170),
                             (*reinterpret_cast<char**>(pEntry + 4))[0x114],
                             reinterpret_cast<char*>(*pOther)[0x114]) != 0)
                pEntry[0x12] = 1;
            sub_82348AD0(reinterpret_cast<char*>(*pSlot) + 4, *reinterpret_cast<int*>(*reinterpret_cast<char**>(pThis + 4) + 0x170),
                         reinterpret_cast<char*>(*pSlot)[0x12] == 0);
            pSlot++;
        } while (pSlot != pEnd);
    }
}

// retail 8234A488 - PROVISIONAL name: queries virtual slot 1 of the owner's sub-object (+0x34 of the object at +4) with 8309E1D8 and returns 82DE3F20 + 0x3C when it answers non-zero, else 82DE3F20 + 0x20.
int VehicleDamageManager_GetProfile_8234A488(char* pThis)
{
    char* pSub = *reinterpret_cast<char**>(pThis + 4) + 0x34;
    char bResult = (*reinterpret_cast<char (**)(char*, int)>(*reinterpret_cast<char**>(pSub) + 4))(pSub, g_nUnknown_8309E1D8);
    int nBase = g_nUnknown_82DE3F20 + 0x3C;
    if (bResult == 0)
        nBase = g_nUnknown_82DE3F20 + 0x20;
    return nBase;
}

// retail 8234AAA8 - PROVISIONAL name: allocates an entry from the 82BE9D00 pool into the manager's list at +0xDC (count byte +0x316), points it back at the owner (+4), stores nKind (+0x14), a scale (+8: 82BAF160, or 82BAF164 / pParams[0] when pParams[0] exceeds 82BAF160) and pParams[1] * scale (+0x1C).
void VehicleDamageManager_AddEntry_8234AAA8(char* pThis, unsigned char nKind, float* pParams)
{
    int* pList = reinterpret_cast<int*>(pThis + 0xDC);
    int nIdx = static_cast<unsigned char>(pThis[0x316]);
    pList[nIdx] = sub_8234EAB8(g_aPool_82BE9D00);
    char* pEntry = reinterpret_cast<char*>(pList[static_cast<unsigned char>(pThis[0x316])]);
    pThis[0x316] = pThis[0x316] + 1;
    *reinterpret_cast<int*>(pEntry + 0x18) = *reinterpret_cast<int*>(pThis + 4);
    pEntry[0x14] = nKind;
    float fScale = g_fUnknown_82BAF160;
    if (g_fUnknown_82BAF160 < pParams[0])
        fScale = g_fUnknown_82BAF164 / pParams[0];
    *reinterpret_cast<float*>(pEntry + 8) = fScale;
    *reinterpret_cast<float*>(pEntry + 0x1C) = pParams[1] * fScale;
}

// retail 8234ACC8 - PROVISIONAL name: returns 1 when any component in the list (+0x94, count +0x314) is flagged (+0x12), passes 8234C4B8 with a zero result, and has a non-zero +0x44; otherwise 0.
int VehicleDamageManager_HasActiveComponent_8234ACC8(char* pThis)
{
    int* pItem = reinterpret_cast<int*>(pThis + 0x94);
    int* pEnd = reinterpret_cast<int*>(pThis) + (pThis[0x314] & 0xFF) + 0x25;
    for (; pItem != pEnd; pItem++)
    {
        char* pEntry = reinterpret_cast<char*>(*pItem);
        bool bActive = true;
        if (pEntry[0x12] == 0 || sub_8234C4B8(pEntry) != 0 || *reinterpret_cast<int*>(pEntry + 0x44) == 0)
            bActive = false;
        if (bActive)
            return 1;
    }
    return 0;
}

// retail 8234B298 - PROVISIONAL name: fTime (f1) is compared against the float at +0x1C; when the entry is unflagged (+0x12 == 0) and the time has been reached, builds the damage object on the owner (+0x18) manager from virtual slot 0x4D8, using the kind byte at +0x14 and parameter 3.
void VehicleDamageManager_EntryTimeout_8234B298(float fTime, char* pEntry)
{
    if (pEntry[0x12] == 0 && !(fTime < *reinterpret_cast<float*>(pEntry + 0x1C)))
    {
        unsigned char nKind = static_cast<unsigned char>(pEntry[0x14]);
        char* pOwner = *reinterpret_cast<char**>(pEntry + 0x18);
        char* pMgr = (*reinterpret_cast<char* (**)(char*)>(*reinterpret_cast<char**>(pOwner) + 0x4D8))(pOwner);
        VehicleDamageManager_Build_8234A188(pMgr, nKind, 3);
    }
}

// retail 8234B300 - PROVISIONAL name: same as 8234B298 without the flag/time test; builds only when the kind byte (+0x14) is below 0x62.
void VehicleDamageManager_EntryBuild_8234B300(char* pEntry)
{
    unsigned char nKind = static_cast<unsigned char>(pEntry[0x14]);
    if (nKind < 0x62)
    {
        char* pOwner = *reinterpret_cast<char**>(pEntry + 0x18);
        char* pMgr = (*reinterpret_cast<char* (**)(char*)>(*reinterpret_cast<char**>(pOwner) + 0x4D8))(pOwner);
        VehicleDamageManager_Build_8234A188(pMgr, nKind, 3);
    }
}

// retail 8234D2B0 - PROVISIONAL name: builds the damage object on the owner (+0x18) manager (virtual slot 0x4D8) with the entry's kind byte (+0x14) and parameter 3.
void VehicleDamageManager_EntryBuildAlways_8234D2B0(char* pEntry)
{
    char* pOwner = *reinterpret_cast<char**>(pEntry + 0x18);
    char* pMgr = (*reinterpret_cast<char* (**)(char*)>(*reinterpret_cast<char**>(pOwner) + 0x4D8))(pOwner);
    VehicleDamageManager_Build_8234A188(pMgr, static_cast<unsigned char>(pEntry[0x14]), 3);
}

extern char* g_p82DE3EA0;                                      // retail 82DE3EA0 (net session)
extern void* g_p82DE3EA8;                                      // retail 82DE3EA8
extern unsigned int g_nNextLocalUniqueID;                      // retail 82BA9AA0 (counts down for locally assigned IDs)
extern char sub_82466358();                                    // retail 82466358

// retail 8234E288 - PROVISIONAL name: hands out the next local unique ID (counting down) unless a net session is up and 82466358 refuses; returns 0 when refused.
unsigned int VehicleDamageManager_NextLocalID_8234E288()
{
    if (g_p82DE3EA0 == 0 || g_p82DE3EA8 != 0)
    {
        if (sub_82466358() == 0)
            return 0;
    }
    return g_nNextLocalUniqueID--;
}

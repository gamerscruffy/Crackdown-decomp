// z:\rtw\depts\prog\libraries\shared\damage\cVehicleDamageManager.cpp (PARTIAL; class not modeled, members are touched through raw offsets)
#include "fundamental/Memory.h"

extern char sub_8234E300(int nA, char nB, char nC);           // retail 8234E300, declared only
extern void sub_82348AD0(char* pEntry, int nA, bool bFlag);   // retail 82348AD0, declared only

// retail 82349B30 - PROVISIONAL name: calls virtual slot 2 (+8) on each object of the manager's component list (from +0x94, count byte at +0x314; same object layout as the slot list at +0x214 / +0x31A used by 8234A260).
void VehicleDamageManager_NotifyComponents_82349B30(char* pThis)
{
    int* pItem = reinterpret_cast<int*>(pThis + 0x94);
    int* pEnd = reinterpret_cast<int*>(pThis) + (pThis[0x314] & 0xFF) + 0x25;
    for (; pItem != pEnd; pItem++)
        (*reinterpret_cast<void (**)(void*)>(*reinterpret_cast<char**>(*pItem) + 8))(reinterpret_cast<void*>(*pItem));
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

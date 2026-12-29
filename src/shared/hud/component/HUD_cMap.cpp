// z:\rtw\depts\prog\libraries\shared\hud\Component/HUD_cMap.cpp (part; PROVISIONAL layout)
#include "fundamental/Vector.h"
#include "hud/cHud.h"
extern char* g_pHUDMapGlobal_82DE3F3C; // PROVISIONAL: object with a pointer at +0x1720

// declared only
extern char** sub_823EE0B8();                 // retail 823EE0B8: returns the boss-info object (object with a vtable)


// retail 823EE288 (PROVISIONAL name): linear search of the element-pointer vector at +0x19C/+0x1A0 for the element whose id (+0x378 -> +0x64) equals nKey; returns it or 0.
unsigned sub_823EE288(void* pThis, unsigned nKey)
{
    unsigned* pIt = *(unsigned**)((char*)pThis + 0x19C);
    unsigned* pEnd = *(unsigned**)((char*)pThis + 0x1A0);
    if (pIt != pEnd)
    {
        do
        {
            if (*(unsigned*)(*(char**)(*pIt + 0x378) + 0x64) == nKey)
                return *pIt;
            pIt++;
        } while (pIt != pEnd);
    }
    return 0;
}

// retail 823ED858 - PROVISIONAL name: clears each of the three 12-byte tracked slots (+0x70/+0x7C/+0x88) whose first word equals the resolved key
void HUD_cMap_ClearSlotsFor_823ED858(char* pThis, unsigned nKey)
{
    unsigned nRes = sub_823EE288(pThis, nKey);
    if (nRes == *(unsigned*)(pThis + 0x70)) { *(unsigned*)(pThis + 0x70) = 0; *(int*)(pThis + 0x74) = -1; *(unsigned*)(pThis + 0x78) = 0; }
    if (nRes == *(unsigned*)(pThis + 0x7C)) { *(unsigned*)(pThis + 0x7C) = 0; *(int*)(pThis + 0x80) = -1; *(unsigned*)(pThis + 0x84) = 0; }
    if (nRes == *(unsigned*)(pThis + 0x88)) { *(unsigned*)(pThis + 0x88) = 0; *(int*)(pThis + 0x8C) = -1; *(unsigned*)(pThis + 0x90) = 0; }
}

extern unsigned HUD_cMap_FindIconByOwnerId_823EE000(char* pThis);
extern cHud* g_pHud_82DE40A8; // retail 82DE40A8

typedef void (*tHudVoidSlot)(void* pThis);
typedef int (*tHudIntSlot)(void* pThis);
typedef char* (*tHudPtrSlot)(void* pThis);
#define HUD_VSLOT(obj, off) ((*(void***)(obj))[(off) / 4])

// retail 823EDB58 - PROVISIONAL name: assigns the boss object pBoss to the tracked slot of gang nGang (4/5/6 -> 0/1/2; slots are
// 12 bytes at +0x70: object, kind, unknown), unhighlights the previous object and caches the new object's id at +0x78+slot*12.
void HUD_cMap_SetBossSlot_823EDB58(char* pThis, char* pBoss, unsigned nGang)
{
    if (nGang == 4)
        nGang = 0;
    else if (nGang == 5)
        nGang = 1;
    else if (nGang == 6)
        nGang = 2;
    char* pSlot = pThis + nGang * 12;
    char* pOld = *(char**)(pSlot + 0x70);
    if (pOld == pBoss)
        return;
    if (pOld != 0)
    {
        ((tHudVoidSlot)HUD_VSLOT(pOld, 0x38))(pOld);
        if (*(int*)(pSlot + 0x74) == 1)
        {
            char* pPrev = *(char**)(pSlot + 0x70);
            if (pPrev == (char*)HUD_cMap_FindIconByOwnerId_823EE000(pThis)
                && *(unsigned*)(*(char**)(*(char**)((char*)g_pHud_82DE40A8 + 0x6C) + 0x10) + 0xC) < 3)
            {
                char* pIcon = ((tHudPtrSlot)HUD_VSLOT(pPrev, 0x2C))(pPrev);
                pIcon[4] = 1;
            }
            else
            {
                char* pIcon = ((tHudPtrSlot)HUD_VSLOT(pPrev, 0x2C))(pPrev);
                pIcon[4] = 0;
            }
        }
    }
    *(char**)(pSlot + 0x70) = pBoss;
    int nKind = ((tHudIntSlot)HUD_VSLOT(pBoss, 0x30))(pBoss);
    *(int*)(pSlot + 0x74) = nKind;
    if (nKind == 0)
    {
        *(int*)(pSlot + 0x78) = *(int*)(*(char**)(pBoss + 0x374) + 0x20);
        pThis[0xFC] = 1;
    }
    else if (nKind == 1)
    {
        char* pIcon = ((tHudPtrSlot)HUD_VSLOT(pBoss, 0x44))(pBoss);
        pIcon[4] = 1;
        *(int*)(pSlot + 0x78) = *(int*)(pIcon + 8);
        pThis[0x124] = 1;
    }
    else if (nKind == 3)
    {
        *(int*)(pSlot + 0x78) = *(int*)(*(char**)(pBoss + 0x378) + 0x64);
        pThis[0xD4] = 1;
    }
    char* pNew = *(char**)(pSlot + 0x70);
    ((tHudVoidSlot)HUD_VSLOT(pNew, 0x34))(pNew);
}

// retail 823EDD10: shows the boss marker when the boss's rank is within the player's tier.
void HUD_cMap_UpdateBoss_823EDD10(void* pThis)
{
    char* pPlayer = *(char**)(g_pHUDMapGlobal_82DE3F3C + 0x1720);
    char** pBoss = sub_823EE0B8();
    if (pBoss != 0)
    {
        typedef char* (*tGetInfo)(void*);
        char* pInfo = ((tGetInfo)(*(void***)pBoss)[0x44 / 4])(pBoss);
        unsigned nRank = *(unsigned*)(pInfo + 8);
        unsigned nTier = *(unsigned*)(*(char**)(pPlayer + 0x40) + 0x64);
        if ((nRank <= 5 && nTier == 4) || (nRank <= 10 && nTier == 5) || (nRank <= 14 && nTier == 6))
        {
            HUD_cMap_SetBossSlot_823EDB58((char*)pThis, (char*)pBoss, nTier);
        }
    }
}

extern char* g_pUnknown82DE27F4; // retail 82DE27F4 (gang manager object; gang pointers at +0xA0, +0xA4, +0xA8)

// retail 823EDE20 (PROVISIONAL name): HUD callback; when the gang at +0xA0 of the manager has a boss (+0xE8), flags it (+0xEC = 1) and, for gang tiers 4..6, puts the boss on the map via SetBossSlot
void sub_823EDE20(char* pThis)
{
    if (g_pUnknown82DE27F4 == 0)
        return;
    char* pGang = *(char**)(g_pUnknown82DE27F4 + 0xA0);
    if (pGang == 0)
        return;
    char* pBoss = *(char**)(pGang + 0xE8);
    if (pBoss == 0)
        return;
    unsigned nTier = *(unsigned*)(pGang + 0x64);
    pGang[0xEC] = 1;
    switch (nTier)
    {
    case 4:
        HUD_cMap_SetBossSlot_823EDB58(pThis, pBoss, 4);
        break;
    case 5:
        HUD_cMap_SetBossSlot_823EDB58(pThis, pBoss, 5);
        break;
    case 6:
        HUD_cMap_SetBossSlot_823EDB58(pThis, pBoss, 6);
        break;
    }
}

// retail 823EDE88 (PROVISIONAL name): HUD callback; when the gang at +0xA4 of the manager has a boss (+0xE8), flags it (+0xEC = 1) and, for gang tiers 4..6, puts the boss on the map via SetBossSlot
void sub_823EDE88(char* pThis)
{
    if (g_pUnknown82DE27F4 == 0)
        return;
    char* pGang = *(char**)(g_pUnknown82DE27F4 + 0xA4);
    if (pGang == 0)
        return;
    char* pBoss = *(char**)(pGang + 0xE8);
    if (pBoss == 0)
        return;
    unsigned nTier = *(unsigned*)(pGang + 0x64);
    pGang[0xEC] = 1;
    switch (nTier)
    {
    case 4:
        HUD_cMap_SetBossSlot_823EDB58(pThis, pBoss, 4);
        break;
    case 5:
        HUD_cMap_SetBossSlot_823EDB58(pThis, pBoss, 5);
        break;
    case 6:
        HUD_cMap_SetBossSlot_823EDB58(pThis, pBoss, 6);
        break;
    }
}

// retail 823EDEF0 (PROVISIONAL name): HUD callback; when the gang at +0xA8 of the manager has a boss (+0xE8), flags it (+0xEC = 1) and, for gang tiers 4..6, puts the boss on the map via SetBossSlot
void sub_823EDEF0(char* pThis)
{
    if (g_pUnknown82DE27F4 == 0)
        return;
    char* pGang = *(char**)(g_pUnknown82DE27F4 + 0xA8);
    if (pGang == 0)
        return;
    char* pBoss = *(char**)(pGang + 0xE8);
    if (pBoss == 0)
        return;
    unsigned nTier = *(unsigned*)(pGang + 0x64);
    pGang[0xEC] = 1;
    switch (nTier)
    {
    case 4:
        HUD_cMap_SetBossSlot_823EDB58(pThis, pBoss, 4);
        break;
    case 5:
        HUD_cMap_SetBossSlot_823EDB58(pThis, pBoss, 5);
        break;
    case 6:
        HUD_cMap_SetBossSlot_823EDB58(pThis, pBoss, 6);
        break;
    }
}

extern char Vtbl_820A83E0[];
extern int Linear_823D6398(int p0);
extern void sub_823D6978(char* pThis);
extern void HUD_cElementSub_Construct_823D03C0(char* p);

// retail 823E9970: base constructor of the map icon elements (PROVISIONAL name).
char* HUD_cMapIcon_Ctor_823E9970(char* pThis)
{
    *(int*)(pThis + 0x1C) = 0;
    *(int*)(pThis + 0x20) = 0;
    *(int*)(pThis + 0x24) = 0;
    pThis[0xC] = 1;
    *(int*)(pThis + 4) = 0;
    *(int*)(pThis + 8) = 0;
    *(char**)pThis = Vtbl_820A83E0;
    *(float*)(pThis + 0x10) = 1.0f;
    *(int*)(pThis + 0x14) = 0;
    Linear_823D6398((int)(pThis + 0x28));
    sub_823D6978(pThis + 0x58);
    HUD_cElementSub_Construct_823D03C0(pThis + 0x90);
    HUD_cElementSub_Construct_823D03C0(pThis + 0x1F4);
    *(float*)(pThis + 0x360) = 48.0f;
    *(float*)(pThis + 0x35C) = 1.0f;
    pThis[0x358] = 0;
    return pThis;
}

#include <string.h>
#include <string>
extern char Vtbl_820A8428[];
extern char Vtbl_820A83B0[];
extern void sub_823D0550(char* pThis, std::wstring* pName, int nA, int nB); // retail 823D0550 (set image file)
extern void sub_82400520(char* pList, char** ppItem);                       // retail 82400520 (push_back)

// retail 823E9FB8: boss map icon constructor (PROVISIONAL name); pInfo is the boss info (flag at +4, id at +8).
char* HUD_cMapBossIcon_Ctor_823E9FB8(char* pThis, char* pInfo)
{
    HUD_cMapIcon_Ctor_823E9970(pThis);
    *(char**)pThis = Vtbl_820A8428;
    pThis[0x36C] = 0;
    *(char**)(pThis + 0x368) = Vtbl_820A83B0;
    *(int*)(pThis + 0x370) = 0;
    HUD_cElementSub_Construct_823D03C0(pThis + 0x374);
    *(float*)(pThis + 0x360) = 24.0f;
    pThis[0x36C] = pInfo[4];
    *(int*)(pThis + 0x370) = *(int*)(pInfo + 8);
    pThis[0x3DD] = 1;
    char* pSheet = pThis + 0x374;
    {
        std::wstring sName(L"map_icons.png");
        sub_823D0550(pSheet, &sName, 0, 0);
    }
    *(unsigned*)(pSheet + 0x7C) = 0x1F;
    *(float*)(pSheet + 0x70) = ((float)*(unsigned*)(pSheet + 0x7C) * 4.0f) / (float)*(unsigned*)(pSheet + 0x4C);
    *(float*)(pSheet + 0x78) = ((float)*(unsigned*)(pSheet + 0x7C) * 5.0f) / (float)*(unsigned*)(pSheet + 0x4C);
    *(int*)(pThis + 0x464) = 0;
    *(int*)(pThis + 0x468) = 0;
    *(int*)(pThis + 0x46C) = 0;
    pThis[0x39C] = 1;
    *(float*)(pThis + 0x3A0) = 24.0f;
    *(float*)(pThis + 0x3A4) = 24.0f;
    char* pItem = pSheet;
    sub_82400520(pThis + 0x18, &pItem);
    pThis[0xF9] = 1;
    char* pSheet2 = pThis + 0x90;
    {
        std::wstring sName(L"map_icons.png");
        sub_823D0550(pSheet2, &sName, 0, 0);
    }
    *(unsigned*)(pSheet2 + 0x7C) = 0x1F;
    pThis[0xB8] = 1;
    *(float*)(pThis + 0xBC) = 24.0f;
    *(float*)(pThis + 0xC0) = 24.0f;
    pItem = pSheet2;
    sub_82400520(pThis + 0x18, &pItem);
    *(float*)(pSheet2 + 0x78) = (float)*(unsigned*)(pSheet2 + 0x7C) / (float)*(unsigned*)(pSheet2 + 0x4C);
    *(float*)(pSheet2 + 0x70) = ((float)*(unsigned*)(pSheet2 + 0x7C) * 0.0f) / (float)*(unsigned*)(pSheet2 + 0x4C);
    return pThis;
}

extern char Vtbl_820A8360[];
extern char Vtbl_820A83D8[];
extern float g_fHUDMapIconScale_82BA8634; // PROVISIONAL name
extern void* HUD_SingletonInstance_823ECE08();

// retail 823EBC38: map icon constructor that also registers itself with the map (PROVISIONAL name).
char* HUD_cMapIconRegistered_Ctor_823EBC38(char* pThis, int nParam)
{
    HUD_cMapIcon_Ctor_823E9970(pThis);
    *(char**)pThis = Vtbl_820A8360;
    pThis[0x36C] = 0;
    *(char**)(pThis + 0x368) = Vtbl_820A83D8;
    *(int*)(pThis + 0x370) = 0;
    pThis[0x36C] = 0;
    *(int*)(pThis + 0x370) = nParam;
    *(int*)(pThis + 0x374) = 0;
    pThis[0xF9] = 1;
    char* pSheet = pThis + 0x90;
    {
        std::wstring sName(L"map_icons.png");
        sub_823D0550(pSheet, &sName, 0, 0);
    }
    *(unsigned*)(pSheet + 0x7C) = 0x1F;
    *(float*)(pSheet + 0x70) = (float)*(unsigned*)(pSheet + 0x7C) / (float)*(unsigned*)(pSheet + 0x4C);
    *(float*)(pSheet + 0x78) = ((float)*(unsigned*)(pSheet + 0x7C) * 2.0f) / (float)*(unsigned*)(pSheet + 0x4C);
    pThis[0xB8] = 1;
    *(float*)(pThis + 0xBC) = g_fHUDMapIconScale_82BA8634;
    *(float*)(pThis + 0xC0) = g_fHUDMapIconScale_82BA8634;
    *(float*)(pThis + 0xA0) = 0.7f;
    char* pItem = pSheet;
    sub_82400520(pThis + 0x18, &pItem);
    char* pMap = (char*)HUD_SingletonInstance_823ECE08();
    for (int i = 0; i < 200; i++)
    {
        if (*(int*)(pMap + 0x1D4 + i * 4) == 0)
        {
            pItem = pSheet;
            sub_82400520(pMap + 0x180, &pItem);
            *(char**)(pMap + 0x1D4 + i * 4) = pThis;
            return pThis;
        }
    }
    return pThis;
}

extern char* Linear_823E8C90(char* pThis);
void HUD_cMap_RemoveListEntry_823CF9A8(char* pObj, void* pItem);

// retail 823EBE00: destructor body of the registered map icon; unregisters itself from the map's icon table (PROVISIONAL name).
char* HUD_cMapIconRegistered_Dtor_823EBE00(char* pThis)
{
    *(char**)pThis = Vtbl_820A8360;
    char* pMap = (char*)HUD_SingletonInstance_823ECE08();
    for (int i = 0; i < 200; i++)
    {
        if (*(char**)(pMap + 0x1D4 + i * 4) == pThis)
        {
            HUD_cMap_RemoveListEntry_823CF9A8(pMap + 0x168, pThis);
            *(int*)(pMap + (i + 0x75) * 4) = 0;
            break;
        }
    }
    return Linear_823E8C90(pThis);
}

extern char Vtbl_820A8470[];
extern char Vtbl_820A83B8[];

struct HUD_Vec2 { float x, y; };
struct HUD_Vec3 { float x, y, z; };

// retail 823EA270: map icon with a direction arrow (PROVISIONAL name; called by cGangInfo.cpp).
char* HUD_cMapGangIcon_Ctor_823EA270(char* pThis, int nId, HUD_Vec2 vPos, HUD_Vec3 vExtra)
{
    HUD_cMapIcon_Ctor_823E9970(pThis);
    *(char**)pThis = Vtbl_820A8470;
    *(char**)(pThis + 0x368) = Vtbl_820A83B8;
    pThis[0x36C] = 0;
    *(int*)(pThis + 0x378) = 0;
    HUD_cElementSub_Construct_823D03C0(pThis + 0x37C);
    *(float*)(pThis + 0x360) = 24.0f;
    char* pItem;

    char* pSheetA = pThis + 0x1F4;
    pThis[0x25D] = 1;
    {
        std::wstring sName(L"map.png");
        sub_823D0550(pSheetA, &sName, 0, 0);
    }
    *(unsigned*)(pSheetA + 0x7C) = 0x100;
    *(float*)(pSheetA + 0x70) = ((float)*(unsigned*)(pSheetA + 0x7C) * 3.0f) / (float)*(unsigned*)(pSheetA + 0x4C);
    *(float*)(pSheetA + 0x78) = ((float)*(unsigned*)(pSheetA + 0x7C) * 4.0f) / (float)*(unsigned*)(pSheetA + 0x4C);
    pThis[0x21C] = 1;
    *(float*)(pThis + 0x220) = 48.0f;
    *(float*)(pThis + 0x224) = 48.0f;
    pThis[0x200] = 0;
    pItem = pSheetA;
    sub_82400520(pThis + 0x18, &pItem);

    char* pSheetB = pThis + 0x37C;
    pThis[0x3E5] = 1;
    {
        std::wstring sName(L"map_icons.png");
        sub_823D0550(pSheetB, &sName, 0, 0);
    }
    *(unsigned*)(pSheetB + 0x7C) = 0x1F;
    *(float*)(pSheetB + 0x70) = ((float)*(unsigned*)(pSheetB + 0x7C) * 7.0f) / (float)*(unsigned*)(pSheetB + 0x4C);
    *(float*)(pSheetB + 0x78) = ((float)*(unsigned*)(pSheetB + 0x7C) * 8.0f) / (float)*(unsigned*)(pSheetB + 0x4C);
    *(int*)(pThis + 0x46C) = 0;
    *(int*)(pThis + 0x470) = 0;
    *(int*)(pThis + 0x474) = 0;
    pThis[0x3A4] = 1;
    *(float*)(pThis + 0x3A8) = 24.0f;
    *(float*)(pThis + 0x3AC) = 24.0f;
    pItem = pSheetB;
    sub_82400520(pThis + 0x18, &pItem);

    char* pSheetC = pThis + 0x90;
    pThis[0xF9] = 1;
    {
        std::wstring sName(L"map_icons.png");
        sub_823D0550(pSheetC, &sName, 0, 0);
    }
    *(unsigned*)(pSheetC + 0x7C) = 0x1F;
    *(float*)(pSheetC + 0x70) = ((float)*(unsigned*)(pSheetC + 0x7C) * 3.0f) / (float)*(unsigned*)(pSheetC + 0x4C);
    *(float*)(pSheetC + 0x78) = ((float)*(unsigned*)(pSheetC + 0x7C) * 4.0f) / (float)*(unsigned*)(pSheetC + 0x4C);
    *(float*)(pThis + 0x180) = vExtra.x;
    *(float*)(pThis + 0x184) = vExtra.y;
    *(float*)(pThis + 0x188) = vExtra.z;
    pThis[0xB8] = 1;
    *(float*)(pThis + 0xBC) = 24.0f;
    *(float*)(pThis + 0xC0) = 24.0f;
    pItem = pSheetC;
    sub_82400520(pThis + 0x18, &pItem);

    *(float*)(pThis + 0x370) = vPos.x;
    *(float*)(pThis + 0x374) = vPos.y;
    *(int*)(pThis + 0x378) = nId;
    return pThis;
}

extern char Vtbl_820A8318[];
extern char Vtbl_820A83C0[];
extern void sub_82402180(char* pList, unsigned nValue, char** ppItem); // retail 82402180 (list insert), declared only

// retail 823EA658: boss map icon (PROVISIONAL name; called by cBossInfo::cBossInfo).
char* HUD_cMapEnforcerIcon_Ctor_823EA658(char* pThis, int nParam)
{
    HUD_cMapIcon_Ctor_823E9970(pThis);
    *(char**)pThis = Vtbl_820A8318;
    pThis[0x36C] = 0;
    *(char**)(pThis + 0x368) = Vtbl_820A83C0;
    *(int*)(pThis + 0x370) = 0;
    *(int*)(pThis + 0x374) = 0;
    *(int*)(pThis + 0x378) = 0;
    pThis[0x37C] = 0;
    HUD_cElementSub_Construct_823D03C0(pThis + 0x380);
    *(int*)(pThis + 0x4E4) = 0;
    char* pItem;

    char* pSheetA = pThis + 0x1F4;
    pThis[0x25D] = 1;
    {
        std::wstring sName(L"map.png");
        sub_823D0550(pSheetA, &sName, 0, 0);
    }
    *(unsigned*)(pSheetA + 0x7C) = 0x100;
    *(float*)(pSheetA + 0x70) = ((float)*(unsigned*)(pSheetA + 0x7C) * 3.0f) / (float)*(unsigned*)(pSheetA + 0x4C);
    *(float*)(pSheetA + 0x78) = ((float)*(unsigned*)(pSheetA + 0x7C) * 4.0f) / (float)*(unsigned*)(pSheetA + 0x4C);
    pThis[0x21C] = 1;
    *(float*)(pThis + 0x220) = 48.0f;
    *(float*)(pThis + 0x224) = 48.0f;
    pItem = pSheetA;
    sub_82400520(pThis + 0x18, &pItem);
    pThis[0x200] = 0;

    char* pSheetB = pThis + 0x380;
    pThis[0x3E9] = 1;
    {
        std::wstring sName(L"EnforcerRatingIcons.png");
        sub_823D0550(pSheetB, &sName, 0, 0);
    }
    *(unsigned*)(pSheetB + 0x7C) = 0x40;
    *(float*)(pSheetB + 0x70) = ((float)*(unsigned*)(pSheetB + 0x7C) * 10.0f) / (float)*(unsigned*)(pSheetB + 0x4C);
    *(float*)(pSheetB + 0x78) = ((float)*(unsigned*)(pSheetB + 0x7C) * 11.0f) / (float)*(unsigned*)(pSheetB + 0x4C);
    pThis[0x3A8] = 1;
    *(float*)(pThis + 0x3AC) = 48.0f;
    *(float*)(pThis + 0x3B0) = 48.0f;
    *(float*)(pSheetB + 0x10) = 1.0f;
    *(int*)(pThis + 0x470) = 0;
    *(int*)(pThis + 0x474) = 0;
    *(int*)(pThis + 0x478) = 0;
    pItem = pSheetB;
    sub_82400520(pThis + 0x18, &pItem);

    char* pSheetC = pThis + 0x90;
    pThis[0xF9] = 1;
    {
        std::wstring sName(L"EnforcerRatingIcons.png");
        sub_823D0550(pSheetC, &sName, 0, 0);
    }
    *(unsigned*)(pSheetC + 0x7C) = 0x40;
    *(float*)(pSheetC + 0x70) = ((float)*(unsigned*)(pSheetC + 0x7C) * 6.0f) / (float)*(unsigned*)(pSheetC + 0x4C);
    *(float*)(pSheetC + 0x78) = ((float)*(unsigned*)(pSheetC + 0x7C) * 7.0f) / (float)*(unsigned*)(pSheetC + 0x4C);
    pThis[0xB8] = 1;
    *(float*)(pThis + 0xBC) = 48.0f;
    *(float*)(pThis + 0xC0) = 48.0f;
    pItem = pSheetC;
    sub_82400520(pThis + 0x18, &pItem);

    *(int*)(pThis + 0x374) = nParam;
    char* pMap = (char*)HUD_SingletonInstance_823ECE08();
    pItem = pSheetC;
    sub_82400520(pMap + 0x108, &pItem);
    sub_82402180(pMap + 0x1A8, **(unsigned**)(pMap + 0x1AC), &pItem);
    *(unsigned*)(pThis + 0x4E4) = **(unsigned**)(pMap + 0x1AC);
    return pThis;
}

extern char* g_pMapOwner_82DE2678; // retail DAT_82DE2678, unmodeled owner object (byte +5 = id)

// retail 823EE000: find the map icon whose slot-0x44 object has the id held by the owner (PROVISIONAL name).
unsigned HUD_cMap_FindIconByOwnerId_823EE000(char* pThis)
{
    if (g_pMapOwner_82DE2678 != 0) {
        void** pIt  = *(void***)(pThis + 0x1B8);
        void** pEnd = *(void***)(pThis + 0x1BC);
        while (pEnd != pIt) {
            void* pObj = *pIt;
            char* pId = ((char* (*)(void*))(*(void***)pObj)[0x44 / 4])(pObj);
            if ((unsigned)(unsigned char)g_pMapOwner_82DE2678[5] == *(unsigned*)(pId + 8))
                return (unsigned)*pIt;
            ++pIt;
        }
    }
    return 0;
}

// retail 823EDF58 (PROVISIONAL name): like 823EE000, but compares the slot-0x44 object's id (+8) against nId (guarded by the same owner global).
unsigned HUD_cMap_FindIconById_823EDF58(char* pThis, unsigned nId)
{
    if (g_pMapOwner_82DE2678 != 0) {
        void** pIt  = *(void***)(pThis + 0x1B8);
        void** pEnd = *(void***)(pThis + 0x1BC);
        while (pEnd != pIt) {
            void* pObj = *pIt;
            char* pId = ((char* (*)(void*))(*(void***)pObj)[0x44 / 4])(pObj);
            if (*(unsigned*)(pId + 8) == nId)
                return (unsigned)*pIt;
            ++pIt;
        }
    }
    return 0;
}

// retail 823CF9A8 - PROVISIONAL name: removes pItem from the pointer vector at +0x18 (begin +0x1C, end +0x20), if present.
void HUD_cMap_RemoveListEntry_823CF9A8(char* pObj, void* pItem)
{
    void** ppBegin = *(void***)(pObj + 0x1C);
    void** ppEnd = *(void***)(pObj + 0x20);
    void** pp = ppBegin;
    while (pp != ppEnd && *pp != pItem)
        ++pp;
    if (pp == ppEnd)
        return;
    int nAfter = (int)(*(void***)(pObj + 0x20) - (pp + 1));
    if (nAfter > 0)
        memmove_s(pp, nAfter * 4, pp + 1, nAfter * 4);
    *(void***)(pObj + 0x20) -= 1;
}

// retail 823EE2F8: remove an item from the vector at +0x19C/+0x1A0 (PROVISIONAL name).
void HUD_cMap_RemoveItem_823EE2F8(char* pThis, int pItem)
{
    int* pIt = *(int**)(pThis + 0x19C);
    while (*(int**)(pThis + 0x1A0) != pIt && *pIt != pItem)
        ++pIt;
    if (*(int**)(pThis + 0x1A0) != pIt) {
        HUD_cMap_RemoveListEntry_823CF9A8(pThis + 200, (void*)pItem);
        int nCount = (*(int*)(pThis + 0x1A0) - (int)(pIt + 1)) >> 2;
        if (nCount > 0)
            memmove_s(pIt, nCount << 2, pIt + 1, nCount << 2); // retail 82AB62C8
        *(int*)(pThis + 0x1A0) = *(int*)(pThis + 0x1A0) - 4;
    }
}

// retail 823EE3D8: lock, then remove an item from the vector at +0x1C8/+0x1CC (PROVISIONAL name).
void HUD_cMap_RemoveItemLocked_823EE3D8(char* pThis, int pItem)
{
    HUD_cMap_RemoveListEntry_823CF9A8(pThis + 0x140, (void*)pItem);
    int* pIt = *(int**)(pThis + 0x1C8);
    while (*(int**)(pThis + 0x1CC) != pIt && *pIt != pItem)
        ++pIt;
    if (*(int**)(pThis + 0x1CC) != pIt) {
        int nCount = (*(int*)(pThis + 0x1CC) - (int)(pIt + 1)) >> 2;
        if (nCount > 0)
            memmove_s(pIt, nCount << 2, pIt + 1, nCount << 2); // retail 82AB62C8
        *(int*)(pThis + 0x1CC) = *(int*)(pThis + 0x1CC) - 4;
    }
}

// ---- vtable 820A8360 / 820A8470 (constructed above) slots found by vtable scan; PROVISIONAL names ----
// retail 823EBF40 (PROVISIONAL name; vtable 820A8360 slot 9): true while the state at (+0x370)+0xB88 is 2, 3 or 4.
int HUD_cMap_Slot9_823EBF40(char* pThis)
{
    switch (*(int*)(*(char**)(pThis + 0x370) + 0xB88))
    {
    case 2:
    case 3:
    case 4:
        return 1;
    default:
        return 0;
    }
}

// retail 823EC0B0 (PROVISIONAL name; vtable 820A8360 slot 15): stores (f + 1) * 0.5 at +0xA0.
void HUD_cMap_Slot15_823EC0B0(float f, char* pThis)
{
    *(float*)(pThis + 0xA0) = (f + 1.0f) * 0.5f;
}

// retail 823EA600 (PROVISIONAL name; vtable 820A8470 slot 15): scales the +0x35C value by f, sets +0x21C and derives the
// size (+0x220/+0x224) and offset (+0x1F8/+0x1FC) pairs.
void HUD_cMap_Slot15_823EA600(float f, char* pThis)
{
    float fScaled = *(float*)(pThis + 0x35C) * f;
    pThis[0x21C] = 1;
    float fSize = (fScaled + 0.5f) * 48.0f;
    *(float*)(pThis + 0x220) = fSize;
    *(float*)(pThis + 0x224) = fSize;
    float fOff = (fScaled * -24.0f + 12.0f) - 12.0f;
    *(float*)(pThis + 0x1F8) = fOff;
    *(float*)(pThis + 0x1FC) = fOff;
}

extern float g_f820722CC;

// retail 823E9B68 (PROVISIONAL name; vtable 820A8318 slot 16): stores the constant at 820722CC into +0x35C.
void HUD_cMap_Slot16_823E9B68(char* pThis)
{
    *(float*)(pThis + 0x35C) = g_f820722CC;
}

// retail 823E8BF0 (PROVISIONAL name; vtable 820A83B8 slot 0): copies the 8 bytes at src+8 into *pThis.
void HUD_cMap_Slot0_823E8BF0(char* pThis, char* pSrc)
{
    int a = *(int*)(pSrc + 8);
    int b = *(int*)(pSrc + 12);
    *(int*)pThis = a;
    *(int*)(pThis + 4) = b;
}

// retail 823E8D10 (vtable 820A8360 slots 11 and 17; PROVISIONAL name): address of the sub-object at +0x368
char* HUD_cMap_GetSubObject_823E8D10(char* pThis)
{
    return pThis + 0x368;
}

// ---- larger vtable rows (PROVISIONAL names) ----
extern float g_f8207047C; // retail 8207047C (0.5f)
extern float g_f82071FE0; // retail 82071FE0
extern float g_f820ED468; // retail 820ED468
extern float g_f820722DC; // retail 820722DC (0.0f)

// retail 823E9BD0 (vtable 820A8318 slot 15): scales +0x35C by fScale, stores flag +0x21C and the derived extents at +0x220/+0x224 and +0x1F8/+0x1FC
void HUD_cMap_Slot15_823E9BD0(char* pThis, float fScale)
{
    float fBase = *(float*)(pThis + 0x35C) * fScale;
    pThis[0x21C] = 1;
    float fExt = (fBase + g_f8207047C) * *(float*)(pThis + 0x360);
    *(float*)(pThis + 0x220) = fExt;
    *(float*)(pThis + 0x224) = fExt;
    float fH = *(float*)(pThis + 0x360);
    float fRes = (fH * g_f820ED468) * fBase + fH * g_f82071FE0;
    *(float*)(pThis + 0x1F8) = fRes;
    *(float*)(pThis + 0x1FC) = fRes;
}

// retail 823E96F8 (vtable 820A83C0 slot 2): returns (by hidden out pointer) two floats of the owner's 64-byte entry [index at this+8], or (0,0)
void HUD_cMap_Slot2_823E96F8(float* pOut, char* pThis)
{
    char* pOwner = g_pMapOwner_82DE2678;
    if (pOwner != 0)
    {
        unsigned nIndex = *(unsigned*)(pThis + 8);
        if (nIndex < *(unsigned*)(pOwner + 8))
        {
            char* pEntry = pOwner + (nIndex << 6) + 0x40;
            float fX = *(float*)(pEntry + 0);
            float fY = *(float*)(pEntry + 8);
            pOut[0] = fX;
            pOut[1] = fY;
            return;
        }
    }
    pOut[0] = g_f820722DC;
    pOut[1] = g_f820722DC;
}

// retail 823E9850 (vtable 820A83D8 slot 0): out(x, z) = components 0 and 2 of the 16-byte value returned by virtual slot 3 of the object at (*(this+8) + 0x20)
void HUD_cMap_Slot0_823E9850(float* pOut, char* pThis)
{
    char* pSub = *(char**)(pThis + 8) + 0x20;
    float tmp[4];
    ((void (*)(float*, char*))(*(char***)pSub)[3])(tmp, pSub);
    float fX = tmp[0];
    float fZ = tmp[2];
    pOut[0] = fX;
    pOut[1] = fZ;
}

extern bool sub_822B7570(char* p, char* pOther); // retail 822B7570 (cCharacter.cpp)

// retail 823E98A8 (vtable 820A83D8 slot 1): true when there is no tracked object, or when the tracked object passes the check against the player's secondary object
bool HUD_cMap_Slot1_823E98A8(char* pThis)
{
    char* pTracked = *(char**)(pThis + 8);
    if (pTracked == 0)
        return false;
    if (((unsigned char (*)(char*))(*(char***)pTracked)[0xC4 / 4])(pTracked) == 0)
        return false;
    char* pGlobal = g_pHUDMapGlobal_82DE3F3C;
    if (pGlobal != 0)
    {
        char* pA = *(char**)(pGlobal + 0x124);
        if (pA != 0)
        {
            pA -= 0x20;
            if (pA != 0)
            {
                char* pB = *(char**)(pA + 0x141C);
                if (pB != 0)
                {
                    char* pOther = pB - 0x20;
                    if (pOther != 0)
                    {
                        if (!sub_822B7570(*(char**)(pThis + 8), pOther))
                            return false;
                    }
                }
            }
        }
    }
    return true;
}

// retail 823E91B8 (vtable 820A83C0 slot 0): position getter - via the object at +0x10 when set, otherwise (x, z) of the object at +0xC
float* HUD_cMap_Slot0_823E91B8(float* pOut, char* pThis)
{
    char* pLink = *(char**)(pThis + 0x10);
    if (pLink != 0)
    {
        char* pObj = ((char* (*)(char*))(*(char***)pLink)[0x2C / 4])(pLink);
        ((void (*)(float*, char*))(*(char***)pObj)[0])(pOut, pObj);
    }
    else
    {
        char* pSrc = *(char**)(pThis + 0xC);
        float tmp[4];
        ((void (*)(float*, char*))(*(char***)pSrc)[3])(tmp, pSrc);
        float fX = tmp[0];
        float fZ = tmp[2];
        pOut[0] = fX;
        pOut[1] = fZ;
    }
    return pOut;
}

extern int g_82DE2840; // retail 82DE2840
extern char* g_82DE27E4; // retail 82DE27E4 (object with state at +0x304)

// retail 823E93E0 (vtable 820A83B8 slot 1): true when the tracked object (+0x10) is flagged, not hidden, matches the global at 82DE2840 and the state at 82DE27E4+0x304 is not 3 or 4; otherwise the byte at +4 != 0
bool HUD_cMap_Slot1_823E93E0(char* pThis)
{
    char* pObj = *(char**)(pThis + 0x10);
    bool bMatch = *(int*)(pObj + 0x64) == g_82DE2840;
    bool bState = false;
    if (g_82DE27E4 != 0)
        bState = (unsigned)(*(int*)(g_82DE27E4 + 0x304) - 3) <= 1;
    if (*(unsigned char*)(pObj + 0xEC) != 0 && *(unsigned char*)(pObj + 0xC5) == 0 && bMatch && !bState)
        return true;
    return *(unsigned char*)(pThis + 4) != 0;
}

extern char* g_pHUDMap_82DE3F3C; // retail 82DE3F3C (unmodeled global object, +0x20 sub-object has a position getter in slot 3)
extern char* g_p835AA6C4;        // retail 835AA6C4 (global object, flag byte at +0x29C)
extern float g_f820716F0;        // retail 820716F0

// retail 823E9248 (vtable 820A8360 slot 25; PROVISIONAL name): true when the tracked object is the 82DE2840 match, flagged or near the
// global object, not hidden, or the byte at +4 is set; then (state 3/4 of 82DE27E4) whether its target equals the tracked object's +0x20
bool HUD_cMap_Slot25_823E9248(char* pThis)
{
    char* pPlayerMgr = g_82DE27E4;
    bool bMatch = *(int*)(pThis + 8) == g_82DE2840;
    char* pTracked = *(char**)(pThis + 0xC);
    unsigned char bFlag = *(unsigned char*)(pTracked + 0x93);
    unsigned char bHidden;
    if (pPlayerMgr != 0 && (unsigned)(*(int*)(pPlayerMgr + 0x304) - 3) <= 1)
        bHidden = 0;
    else if (*(unsigned char*)(g_p835AA6C4 + 0x29C) != 0)
        bHidden = 1;
    else
        bHidden = *(unsigned char*)(pTracked + 0x94);
    bool bVisible = bHidden == 0;
    bool bNear = false;
    if (g_pHUDMap_82DE3F3C != 0)
    {
        float vA[4];
        float vB[4];
        char* pGlobalSub = g_pHUDMap_82DE3F3C + 0x20;
        ((void (*)(float*, char*))(*(char***)pGlobalSub)[3])(vA, pGlobalSub);
        pPlayerMgr = g_82DE27E4;
        ((void (*)(float*, char*))(*(char***)pTracked)[3])(vB, pTracked);
        float fDx = vA[0] - vB[0];
        float fDy = vA[1] - vB[1];
        float fDz = vA[2] - vB[2];
        if (fDx * fDx + fDy * fDy + fDz * fDz < g_f820716F0)
            bNear = true;
    }
    bool bResult;
    if (bMatch && (bFlag != 0 || bNear) && bVisible)
        bResult = true;
    else
        bResult = *(unsigned char*)(pThis + 4) != 0;
    if (bResult)
    {
        int nState = *(int*)(pPlayerMgr + 0x304);
        if (nState == 3 || nState == 4)
        {
            // ORIGINAL BUG: pPlayerMgr is dereferenced without a null check here
            return *(int*)(*(char**)(pPlayerMgr + 0x4DC) + 0x190) == *(int*)(*(char**)(pThis + 0xC) + 0x20);
        }
    }
    return false;
}

extern char* sub_823E9118(char* pOwner); // retail 823E9118 (resolves the tracked player-like object)

// retail 823E8E58 (vtable 820A83B0 slot 0): out(x, z) of the secondary object at (*(obj+0x124)), or (0, 0) when unavailable
float* HUD_cMap_Slot0_823E8E58(float* pOut, char* pThis)
{
    char* pObj = sub_823E9118(pThis);
    float fX;
    if (pObj != 0 && *(char**)(pObj + 0x124) != 0 && *(char**)(pObj + 0x124) - 0x20 != 0)
    {
        char* pSec = *(char**)(pObj + 0x124);
        pSec = (pSec != 0) ? pSec - 0x20 : 0;
        pSec += 0x20;
        float tmp[4];
        ((void (*)(float*, char*))(*(char***)pSec)[3])(tmp, pSec);
        pOut[1] = tmp[2];
        fX = tmp[0];
    }
    else
    {
        fX = g_f820722DC;
        pOut[1] = fX;
    }
    pOut[0] = fX;
    return pOut;
}

extern bool sub_823E9C30(char* pThis);              // retail 823E9C30
extern void sub_823EADA8(char* pThis, char* pArg);  // retail 823EADA8
extern void sub_823EAA00(int nArg, unsigned char* pFlag, float* pVec, int* pState); // retail 823EAA00

// retail 823EAB18 (vtable 820A8318 slot 10): refreshes the cached position at +0x180..+0x188 from the object at +0x378; false when 823E9C30 rejects
bool HUD_cMap_Slot10_823EAB18(char* pThis)
{
    if (!sub_823E9C30(pThis))
        return false;
    sub_823EADA8(pThis, *(char**)(pThis + 0x378));
    char* pObj = *(char**)(pThis + 0x378);
    int nArg = 1;
    if (pObj != 0)
    {
        char* pRes = ((char* (*)(char*))(*(char***)pObj)[0x44 / 4])(pObj);
        nArg = *(int*)(*(char**)(pRes + 8) + 0xB88);
    }
    unsigned char nFlag;
    int nState;
    float vPos[3];
    sub_823EAA00(nArg, &nFlag, vPos, &nState);
    *(float*)(pThis + 0x180) = vPos[0];
    *(float*)(pThis + 0x184) = vPos[1];
    *(float*)(pThis + 0x188) = vPos[2];
    pThis[0xC] = 1;
    return true;
}

extern void HUDMapTimer_SetState(char* pThis, int nState);

// retail 823EBE88 (vtable 820A8360 slot 10): refreshes the cached position and state from the object at +0x370; false when +0x374 is set or 823E9C30 rejects
bool HUD_cMap_Slot10_823EBE88(char* pThis)
{
    if (*(int*)(pThis + 0x374) != 0)
        return false;
    if (!sub_823E9C30(pThis))
        return false;
    unsigned char nFlag = 0;
    int nState = 0;
    float vPos[3];
    sub_823EAA00(*(int*)(*(char**)(pThis + 0x370) + 0xB88), &nFlag, vPos, &nState);
    *(float*)(pThis + 0x180) = vPos[0];
    *(float*)(pThis + 0x184) = vPos[1];
    *(float*)(pThis + 0x188) = vPos[2];
    pThis[0x9C] = nFlag;
    HUDMapTimer_SetState(pThis, nState);
    return true;
}

extern float g_f820ED5F0;                // retail 820ED5F0
extern float g_f82BA8A8C;                // retail 82BA8A8C
extern float g_f820EDC54;                // retail 820EDC54

// retail 823E8F28 (PROVISIONAL name): map heading of the tracked object - its direction vector (vtable +0x2C4) when
// it has one, otherwise the angle at +0x1040.
float HUD_cMap_GetHeading_823E8F28(char* pSub)
{
    if (sub_823E9118(pSub) == 0)
        return 0.0f;
    char* pObj = *(char**)(sub_823E9118(pSub) + 0x124);
    if (pObj == 0 || pObj - 0x20 == 0)
        return 0.0f;
    pObj = *(char**)(sub_823E9118(pSub) + 0x124);
    pObj = (pObj != 0) ? pObj - 0x20 : 0;
    char* pDir = *(char**)(pObj + 0x15CC);
    float fX = 0.0f;
    float fZ = 0.0f;
    if (pDir != 0)
    {
        if ((*(unsigned char*)(pDir + 0xBB) & 1) == 0)
            return 0.0f;
        float* pVec = ((float* (*)(char*))(*(void***)pDir)[0x2C4 / 4])(pDir);
        fX = pVec[0];
        fZ = pVec[2];
    }
    else
    {
        pObj = *(char**)(sub_823E9118(pSub) + 0x124);
        pObj = (pObj != 0) ? pObj - 0x20 : 0;
        Fun_Runtime::Vec3 vHeading = Fun_Runtime::HeadingFromAngle(*(float*)(pObj + 0x1040));
        fX = ((float*)&vHeading)[0];
        fZ = ((float*)&vHeading)[2];
    }
    return (float)atan2(fZ, fX);
}

// retail 823EA198 (vtable 820A8428 slot 10): updates the two cached extents (+0xC4, +0x3A8) from the sub-object at +0x368 and
// sets the colour triple at +0x180..+0x188 depending on whether the tracked object is the global map object
bool HUD_cMap_Slot10_823EA198(char* pThis, char* pOther)
{
    if (!sub_823E9C30(pThis))
        return false;
    char* pSub = pThis + 0x368;
    *(float*)(pThis + 0xC4) = (HUD_cMap_GetHeading_823E8F28(pSub) + *(float*)(pOther + 0xC)) + g_f820ED5F0;
    *(float*)(pThis + 0x3A8) = (HUD_cMap_GetHeading_823E8F28(pSub) + *(float*)(pOther + 0xC)) + g_f820ED5F0;
    char* pTracked = sub_823E9118(pSub);
    *(float*)(pThis + 0x180) = g_f820722CC;
    if (pTracked == g_pHUDMapGlobal_82DE3F3C)
    {
        *(float*)(pThis + 0x184) = g_f820722CC;
        *(float*)(pThis + 0x188) = g_f820722CC;
    }
    else
    {
        *(float*)(pThis + 0x184) = g_f82BA8A8C;
        *(float*)(pThis + 0x188) = g_f820EDC54;
    }
    return true;
}

// ---- scalar deleting destructors of the map icon classes (PROVISIONAL names; vtable slot 0 of 820A8428 / 820A8470 / 820A8318) ----
extern void sub_821FF1D0(void* pVector); // retail 821FF1D0 (cVector dtor)
extern char Vtbl_820A7B4C[];             // retail 820A7B4C (HUD element base vtable)

// retail 823E8C08
char* HUD_cMapBossIcon_DeletingDtor_823E8C08(char* pThis, unsigned nFlags)
{
    char* pSub = pThis + 0x374;
    *(char**)pSub = Vtbl_820A7B4C;
    sub_821FF1D0(pSub + 0x18);
    Linear_823E8C90(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// retail 823EA538
char* HUD_cMapGangIcon_DeletingDtor_823EA538(char* pThis, unsigned nFlags)
{
    *(char**)pThis = Vtbl_820A8470;
    HUD_cMap_RemoveItem_823EE2F8((char*)HUD_SingletonInstance_823ECE08(), (int)pThis);
    char* pSub = pThis + 0x37C;
    *(char**)pSub = Vtbl_820A7B4C;
    sub_821FF1D0(pSub + 0x18);
    Linear_823E8C90(pThis);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}

// retail 823EA928: also unlinks the icon's list node (+0x4E4) from the map's node list (+0x1A8).
char* HUD_cMapEnforcerIcon_DeletingDtor_823EA928(char* pThis, unsigned nFlags)
{
    char* pNode = *(char**)(pThis + 0x4E4);
    *(char**)pThis = Vtbl_820A8318;
    char* pMap = (char*)HUD_SingletonInstance_823ECE08();
    HUD_cMap_RemoveListEntry_823CF9A8(pMap + 0xF0, *(void**)(pNode + 8));
    char* pList = pMap + 0x1A8;
    if (pNode != *(char**)(pList + 4))
    {
        **(char***)(pNode + 4) = *(char**)pNode;
        *(char**)(*(char**)pNode + 4) = *(char**)(pNode + 4);
        operator delete(pNode);
        (*(int*)(pList + 8))--;
    }
    char* pSub = pThis + 0x380;
    *(char**)pSub = Vtbl_820A7B4C;
    sub_821FF1D0(pSub + 0x18);
    Linear_823E8C90(pThis);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}

// retail 823EB3D8 (PROVISIONAL name; vtable 820A8470 slot 18): scalar deleting destructor. Tears down the timed sub-element at +0x4D8,
// the vector element at +0x374, then the Linear_823E8C90 base part.
struct sHUDElementBase;
extern char Vtbl_820A7BEC[];                                        // retail 820A7BEC
extern char Vtbl_820A7B4C[];                                        // retail 820A7B4C
extern void DtorBodyVT7BD8(unsigned* p);                            // retail 82404800
extern void HUDElementBase_Term_823D6078(sHUDElementBase* pThis);   // retail 823D6078
extern void sub_821FF1D0(void* pVector);                            // retail 821FF1D0 (vector dtor)
char* HUD_cMap_DeletingDtor_823EB3D8(char* pThis, unsigned nFlags)
{
    char* pSub = pThis + 0x4D8;
    *(char**)pSub = Vtbl_820A7BEC;
    DtorBodyVT7BD8((unsigned*)(pSub + 0x24));
    DtorBodyVT7BD8((unsigned*)(pSub + 0x1C));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pSub);
    pSub = pThis + 0x374;
    *(char**)pSub = Vtbl_820A7B4C;
    sub_821FF1D0(pSub + 0x18);
    Linear_823E8C90(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern char g_cUnknown82DE282E; // retail 82DE282E

// retail 823EAA00: PROVISIONAL name; picks the visibility flag, colour and layer for a map blip type.
void HUD_cMap_GetBlipStyle_823EAA00(int nType, bool* pVisible, float* pColour, int* pLayer)
{
    switch (nType)
    {
    case 1:
        pColour[2] = 1.0f;
        pColour[0] = 1.0f;
        *pVisible = true;
        pColour[1] = 1.0f;
        *pLayer = 0;
        g_cUnknown82DE282E++;
        break;
    case 2:
    case 4:
        pColour[0] = 1.0f;
        *pVisible = true;
        pColour[2] = 0.0f;
        *pLayer = 2;
        pColour[1] = 0.0f;
        g_cUnknown82DE282E++;
        break;
    case 3:
        pColour[2] = 0.0f;
        *pVisible = true;
        pColour[0] = 1.0f;
        *pLayer = 1;
        pColour[1] = 1.0f;
        g_cUnknown82DE282E++;
        break;
    default:
        *pVisible = true;
        pColour[2] = 1.0f;
        pColour[0] = 1.0f;
        pColour[1] = 1.0f;
        *pLayer = 0;
        break;
    }
}

extern unsigned char g_bUnknown82DE262F; // retail 82DE262F

// retail 823EE0B8 - PROVISIONAL name: returns the entry of +0x1B8..+0x1BC nearest to the map owner on the map plane,
// skipping entries already flagged in the map owner's table.
void* HUD_cMap_FindNearestTarget_823EE0B8(char* pThis)
{
    if (g_pMapOwner_82DE2678 == 0 || g_pHUDMap_82DE3F3C == 0)
        return 0;
    float fBest = 0.0f;
    void* pBest = 0;
    char** pEnd = *(char***)(pThis + 0x1BC);
    for (char** it = *(char***)(pThis + 0x1B8); it != pEnd; ++it)
    {
        int nPlayer = *(int*)(g_pHUDMap_82DE3F3C + 0x1710);
        typedef char* (*tGetInfo)(char*);
        int nIndex = *(int*)((*(tGetInfo**)*it)[0x44 / 4](*it) + 8);
        if (g_bUnknown82DE262F != 0 ||
            *(unsigned char*)(g_pMapOwner_82DE2678 + nPlayer * 40 + nIndex + 0xA38) != 0)
            continue;
        typedef char* (*tGetObject)(char*);
        char* pObject = (*(tGetObject**)*it)[0x2C / 4](*it);
        float vTemp[4];
        typedef const float* (*tGetPoint)(float*, char*);
        const float* pItem = (*(tGetPoint**)pObject)[0](vTemp, pObject);
        float fItemX = pItem[0];
        float fItemY = pItem[1];
        char* pSub = g_pHUDMap_82DE3F3C + 0x20;
        float vOwner[4];
        const float* pOwner = (*(tGetPoint**)pSub)[3](vOwner, pSub);
        float fDx = fItemX - pOwner[0];
        float fDy = fItemY - pOwner[2];
        float fDist = fDx * fDx + fDy * fDy;
        if (fBest == 0.0f || fDist < fBest)
        {
            pBest = *it;
            fBest = fDist;
        }
    }
    return pBest;
}

// retail 823EBB28 (PROVISIONAL name; vtable 820A8500 slot 15): as 823EA600, for a value passed in; also keeps the
// value at +0xA0 and +0x38C when it is above 0.2.
void HUD_cMap_Slot15_823EBB28(char* pThis, float f)
{
    pThis[0x21C] = 1;
    float fSize = (f + 0.5f) * 24.0f;
    *(float*)(pThis + 0x220) = fSize;
    *(float*)(pThis + 0x224) = fSize;
    float fOff = f * (f < 1.0f ? -12.0f : 12.0f) + 6.0f;
    *(float*)(pThis + 0x1F8) = fOff;
    *(float*)(pThis + 0x1FC) = fOff;
    if (f > 0.2f)
    {
        *(float*)(pThis + 0xA0) = f;
        *(float*)(pThis + 0x38C) = f;
    }
}

// retail 823EBBA0 (PROVISIONAL name; vtable 820A8500 slot 10): refreshes through 823E9C30 and, while +0x358 is set,
// posts HUD message 0x16 (+0x374 clear) or 0x15.
bool HUD_cMap_Slot10_823EBBA0(char* pThis)
{
    bool bResult = sub_823E9C30(pThis);
    if (pThis[0x358])
    {
        if (!*(int*)(pThis + 0x374))
        {
            sHudMessage message = { 0x16, 0 };
            g_pHud_82DE40A8->PostMessage(message);
        }
        else
        {
            sHudMessage message = { 0x15, 0 };
            g_pHud_82DE40A8->PostMessage(message);
        }
    }
    return bResult;
}

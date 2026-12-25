// z:\rtw\depts\prog\libraries\shared\hud\Component/HUD_cMap.cpp (part; PROVISIONAL layout)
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
extern void sub_82AB62C8(void* pDst, int nBytes);  // retail 82AB62C8 (memmove-style helper), declared only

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
            sub_82AB62C8(pIt, nCount << 2);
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
            sub_82AB62C8(pIt, nCount << 2);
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

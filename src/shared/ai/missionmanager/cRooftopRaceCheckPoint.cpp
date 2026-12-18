// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cRooftopRaceCheckPoint.cpp (part: map icon creation only)
#include "fundamental/cClass.h"

extern char Vtbl_820A83D0[]; // retail 820A83D0: rooftop-race map icon parameter block
extern char* HUD_SingletonInstance_823ECE08();
extern char* HUD_cMapRaceIcon_Ctor_823EB6A8(void* pMem, void* pParams); // retail 823EB6A8 (blocked: smart-ptr tail), declared only
extern void sub_82400520(void* pList, void* pItem);                     // retail 82400520 (vector push_back)

// Constructor parameter block for 823EB6A8 (built on the stack by the caller).
struct sRooftopRaceIconParams
{
    char* m_pVTable;      // +0x00
    unsigned char m_b04;  // +0x04
    char* m_pOwner;       // +0x08
    int m_nType;          // +0x0C
    unsigned char m_bArg; // +0x10
};

// retail 8220D0C0: lazily create the checkpoint's map icon at +0x38 and register it with the map (PROVISIONAL name).
void RooftopRaceCheckPoint_CreateMapIcon_8220D0C0(char* pThis, unsigned char bArg)
{
    if (*(int*)(pThis + 0x38) != 0)
        return;
    unsigned nFlags = *(unsigned*)(*(char**)(pThis + 0xC) + 0x130);
    if ((nFlags & 1) != 0)
        *(int*)(pThis + 0x30) = 1;
    else if ((~nFlags & 1) != 0)
        *(int*)(pThis + 0x30) = 0; // redundant test in retail (bit 0 is already clear)
    void* pMem = new((eMemType)0x33, __FILE__, 0x11C) char[0x510];
    char* pIcon = 0;
    if (pMem != 0)
    {
        sRooftopRaceIconParams params;
        params.m_b04 = 0;
        params.m_pOwner = pThis;
        params.m_nType = *(int*)(pThis + 0x30);
        params.m_bArg = bArg;
        params.m_pVTable = Vtbl_820A83D0;
        pIcon = HUD_cMapRaceIcon_Ctor_823EB6A8(pMem, &params);
    }
    *(char**)(pThis + 0x38) = pIcon;
    char* pMap = HUD_SingletonInstance_823ECE08();
    char* pItemA = pIcon;
    sub_82400520(pMap + 0x158, &pItemA);
    char* pItemB = pIcon;
    sub_82400520(pMap + 0x1C4, &pItemB);
}

extern void HUD_cMap_RemoveItemLocked_823EE3D8(char* pMap, int pItem); // retail 823EE3D8

// retail 8220D1A0: unregister and destroy the checkpoint's map icon (PROVISIONAL name).
void RooftopRaceCheckPoint_DestroyMapIcon_8220D1A0(char* pThis)
{
    int pIcon = *(int*)(pThis + 0x38);
    if (pIcon != 0)
    {
        HUD_cMap_RemoveItemLocked_823EE3D8(HUD_SingletonInstance_823ECE08(), pIcon);
        void** pObj = *(void***)(pThis + 0x38);
        if (pObj != 0)
        {
            ((void (*)(void*, int))(*(void***)pObj)[0])(pObj, 1);
            *(int*)(pThis + 0x38) = 0;
        }
    }
}

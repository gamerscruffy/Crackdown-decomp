// z:\rtw\depts\prog\libraries\shared\physics\cPickupManager.cpp (part)
#include "fundamental/Memory.h"

extern char g_Unknown82083EB0[];  // retail 82083EB0 (vtable)
extern char g_Unknown820B3B1C[];  // retail 820B3B1C (vtable)
extern char g_Unknown820B3B34[];  // retail 820B3B34 (vtable)
extern int g_nUnknown831A4688;    // retail 831A4688
extern int g_nUnknown831A4BD8;    // retail 831A4BD8
extern void* g_p82DE3F34;         // retail 82DE3F34
extern char* g_p82DE3FB4;         // retail 82DE3FB4
extern void sub_827102D0(void* pThis, void* pEvent, int nFlags);                // retail 827102D0
extern void sub_821399A0(void* pOut, void* pList, const void* pDelegate);       // retail 821399A0

// retail 824EEEE8: cPickupManager constructor.
void* sub_824EEEE8(void* pMem)
{
    struct sDelegate
    {
        int m_nType;
        void* m_pObject;
    };
    char* p = (char*)pMem;
    void* pSub = p + 0x8;
    *(int*)(p + 4) = 1;
    *(void**)pSub = g_Unknown82083EB0;
    *(void**)p = g_Unknown820B3B1C;
    *(void**)pSub = g_Unknown820B3B34;
    memset(p + 0xC, 0, 0xFA0);
    for (int i = 0; i < 0x9C4; ++i)
        ((int*)(p + 0xFC8))[i] = 0;
    *(int*)(p + 0xFAC) = 0;
    *(int*)(p + 0xFB0) = 0;
    *(int*)(p + 0xFB4) = 0;
    *(int*)(p + 0xFC0) = -1;
    *(int*)(p + 0xFC4) = -1;
    *(int*)(p + 0xFB8) = -1;
    *(int*)(p + 0xFBC) = -1;
    g_p82DE3F34 = pMem;
    if (g_nUnknown831A4688 != g_nUnknown831A4BD8)
        sub_827102D0(pMem, &g_nUnknown831A4688, -0x8000);
    __declspec(align(16)) float aResult[4];
    sDelegate delegate;
    delegate.m_pObject = pSub;
    delegate.m_nType = 12;
    sub_821399A0(aResult, g_p82DE3FB4 + 0x18, &delegate);
    delegate.m_nType = 12;
    delegate.m_pObject = pSub;
    sub_821399A0(aResult, g_p82DE3FB4 + 0x24, &delegate);
    return pMem;
}

void* g_pPickupManager; // retail 82DE3F34

// retail 824EEE80
void cPickupManager_Create()
{
    void* pMem = new((eMemType)5, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cPickupManager.cpp", 0x16) char[0x36D8];
    if (pMem)
        g_pPickupManager = sub_824EEEE8(pMem);
    else
        g_pPickupManager = 0;
}

#include "savegame/cSaveGame.h"
extern char g_Unknown82080E3C[];  // retail 82080E3C (vtable)
extern void sub_827101E0(void* pThis, void* pData); // retail 827101E0

// retail 824EF068: cPickupManager destructor body; restores the constructor's vtables, unregisters the secondary
// object (+8) from the save game's chunk 0xC for both players, then clears the global instance pointer.
void cPickupManager_DtorBody_824EF068(void* pThis)
{
    char* p = (char*)pThis;
    char* pSub = p + 0x8;
    *(void**)p = g_Unknown820B3B1C;
    *(void**)pSub = g_Unknown820B3B34;
    SaveGame::cSaveGame* pSaveGame = (SaveGame::cSaveGame*)g_p82DE3FB4;
    if (pSaveGame)
    {
        pSaveGame->Unregister(0xC, (SaveGame::cPlayerLoadSaveObject*)pSub, 0);
        ((SaveGame::cSaveGame*)g_p82DE3FB4)->Unregister(0xC, (SaveGame::cPlayerLoadSaveObject*)pSub, 1);
    }
    sub_827101E0(pThis, &g_nUnknown831A4688);
    *(void**)p = g_Unknown82080E3C;
    g_pPickupManager = 0;
}

class cPickup;
extern const float g_f82070478; // 0.01

// retail 824EFA08 - PROVISIONAL name: the 100-unit cell (x offset by 1000, z negated) of a position, clamped to
// the 50x50 grid. Returns pThis.
char* cPickupManager_GetGridCell_824EFA08(void* pThis, const float* pPos, int* pX, int* pY)
{
    float fX = pPos[0] + 1000.0f;
    float fZ = -pPos[2] + 0.0f;
    *pX = (int)(fX * g_f82070478);
    int nY = (int)(fZ * g_f82070478);
    *pY = nY;
    if (*pX >= 50)
        *pX = 49;
    if (*pY >= 50)
        *pY = 49;
    if (*pX < 0)
        *pX = 0;
    if (*pY < 0)
        *pY = 0;
    return (char*)pThis;
}

// retail 824EF458 - PROVISIONAL name: add a pickup to the list (+0xC) and the 50-wide spatial grid (+0xFC8).
void* sub_824EF458(void* pOwner, cPickup* pPickup)
{
    char* mgr = (char*)pOwner;
    char* p = (char*)pPickup;
    float aPos[4];
    int x = 0;
    int y = 0;
    aPos[3] = 1.0f;
    aPos[0] = *(float*)(p + 0x110);
    aPos[1] = *(float*)(p + 0x114);
    aPos[2] = *(float*)(p + 0x118);
    *(char**)(mgr + (*(int*)(mgr + 0xFAC) + 3) * 4) = p;
    int nIndex = *(int*)(mgr + 0xFAC);
    cPickupManager_GetGridCell_824EFA08(mgr, aPos, &x, &y);
    int nCell = (x * 50 + y + 0x3F2) * 4;
    char* pHead = *(char**)(mgr + nCell);
    if (pHead != 0)
    {
        while (*(char**)(pHead + 0x104) != 0)
            pHead = *(char**)(pHead + 0x104);
        *(char**)(pHead + 0x104) = p;
    }
    else
        *(char**)(mgr + nCell) = p;
    ++*(int*)(mgr + 0xFAC);
    int nType = *(int*)(p + 0x108);
    if (nType == 4)
        ++*(int*)(mgr + 0xFB0);
    else if (nType == 0 || nType == 1 || nType == 2 || nType == 3)
        ++*(int*)(mgr + 0xFB4);
    return (void*)nIndex;
}

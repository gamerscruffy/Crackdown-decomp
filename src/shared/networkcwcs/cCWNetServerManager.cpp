// z:\rtw\depts\prog\libraries\shared\networkcwcs\cCWNetServerManager.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

extern int* sub_8246D978(void* pMap); // std::map operator[] (returns the value slot)
extern char Vtbl_820AE210[];
extern char Vtbl_820AE2D8[];

// retail 824711C8: PROVISIONAL name; creates the player session (client or server variant) and records it in the session map
int* cCWNetServerManager_CreatePlayerSession_824711C8(char* pThis, char bFlag8, unsigned char bClient, int nValue)
{
    int* pSlot = sub_8246D978(pThis + 0x2A0);
    char* pNode = *(char**)(pThis + 0x2A8);
    while (pNode != 0)
    {
        if (pNode + 8 == (char*)pSlot)
            break;
        pNode = *(char**)(pNode + 4);
    }
    *pSlot = ((int)pNode - *(int*)(pThis + 0xD8)) / 0x18;
    int* pSession;
    if (bClient != 0)
    {
        pSession = (int*)new((eMemType)0x3D, "z:\\rtw\\depts\\prog\\libraries\\shared\\networkcwcs\\cCWNetServerManager.cpp", 0x45) char[0x9C];
        if (pSession)
        {
            pSession[1] = 0;
            pSession[10] = 0;
            *(void**)pSession = Vtbl_820AE2D8;
        }
    }
    else
    {
        pSession = (int*)new((eMemType)0x3D, "z:\\rtw\\depts\\prog\\libraries\\shared\\networkcwcs\\cCWNetServerManager.cpp", 0x52) char[0x9C];
        if (pSession)
        {
            pSession[1] = 0;
            pSession[10] = 0;
            *(void**)pSession = Vtbl_820AE210;
        }
    }
    // ORIGINAL BUG: pSession is dereferenced below without a null check after the allocation
    *(char*)(pSession + 0x14) = (char)*pSlot;
    pSlot[1] = (int)pSession;
    char scratch[16];
    ((void (*)(void*, void*))(*(void***)pSession)[7])(scratch, pSession);
    pSlot[3] = nValue;
    *(char*)(pSlot + 2) = bFlag8;
    *((char*)pSlot + 9) = bClient;
    return pSession;
}

extern void* g_pInst_82D98F04;       // retail 82D98F04 (PROVISIONAL name: cCWNetServerManager instance alias)
extern void* g_pInst_82DE3E9C;       // retail 82DE3E9C (PROVISIONAL name)
extern void* g_pInst_82DE3EA0;       // retail 82DE3EA0 (session state pointer)
extern void* g_pInst_82D98EF4;       // retail 82D98EF4 (PROVISIONAL name)
extern void* g_pInst_82D98F00;       // retail 82D98F00 (PROVISIONAL name)
extern void* g_pInst_82DE3EA4;       // retail 82DE3EA4 (PROVISIONAL name)
extern int g_n8308F9F8;              // retail 8308F9F8

// retail 82470EF0: vtable 820AE210 slot 21 - registers this object in four global instance pointers (PROVISIONAL name)
void cCWNetServerManager_Slot21_82470EF0(void* pThis)
{
    g_pInst_82D98F04 = pThis;
    g_pInst_82DE3E9C = pThis;
    g_pInst_82DE3EA0 = pThis;
    g_pInst_82D98EF4 = pThis;
}

// retail 82471048: vtable 820AE2D8 slot 12 - stores the global word at 8308F9F8 into the result slot (PROVISIONAL name)
void cCWNetServerManager_Slot12_82471048(int* pResult)
{
    *pResult = g_n8308F9F8;
}

// retail 824711A0: vtable 820AE2D8 slot 21 - registers this object in four global instance pointers (PROVISIONAL name)
void cCWNetServerManager_Slot21_824711A0(void* pThis)
{
    g_pInst_82D98F00 = pThis;
    g_pInst_82DE3EA4 = pThis;
    g_pInst_82D98EF4 = pThis;
    g_pInst_82DE3EA0 = pThis;
}

extern char* g_pUnknown82D98EFC; // retail 82D98EFC
extern char* g_pUnknown82DE27E4; // retail 82DE27E4 (game session manager)
extern void cGameSessionManager_RemovePlayer(char* pThis, char* pPlayer);

// retail 824709B0: vtable 820AE210 slot 14
void cCWNetServerManager_Slot14_824709B0(char* pThis)
{
    char* pHead = *(char**)(g_pUnknown82D98EFC + 0xC);
    for (char* pNode = pHead; pNode; pNode = *(char**)(pNode + 4))
    {
        if ((int)(unsigned short)*(unsigned*)(*(char**)(pNode + 8) + 0x30) == *(int*)(pThis + 0x94))
        {
            char* pEntry = *(char**)(pNode + 8);
            if (pEntry)
            {
                char* pFound = 0;
                for (char* pOther = pHead; pOther; pOther = *(char**)(pOther + 4))
                {
                    if ((unsigned short)*(unsigned*)(*(char**)(pOther + 8) + 0x30) == (unsigned short)*(unsigned*)(pEntry + 0x140))
                    {
                        pFound = *(char**)(pOther + 8);
                        break;
                    }
                }
                // ORIGINAL BUG: pFound is written through even when no player matched.
                *(pFound + 0x1E) = 1;
                *(pEntry + 0x1E) = 1;
            }
            break;
        }
    }
    char* pPlayer = *(char**)(pThis + 0x98);
    if (pPlayer)
    {
        *(int*)(pPlayer + 0xC4) = 0;
        cGameSessionManager_RemovePlayer(g_pUnknown82DE27E4, pPlayer);
    }
}

extern char* g_pNetGame82DE27E4;

// retail 82470C20: vtable 820AE210 slot 6 (PROVISIONAL name): per-client step; binds the local player object at
// +0x98 first, then the object it controls.
bool cCWNetServerManager_Slot6_82470C20(char* pThis, char* pClient)
{
    char* pObj = *(char**)(pClient + 0x40);
    if (!pObj)
        return false;
    char* pPlayer = *(char**)(pThis + 0x98);
    if (pPlayer)
    {
        if (!*(unsigned char*)(pPlayer + 0x140))
        {
            typedef bool (*tCheck)(void*);
            return !((tCheck)(*(void***)pObj)[0x48 / 4])(pObj);
        }
        if (!*(unsigned char*)(pClient + 0x22))
        {
            void** ppTarget = *(void***)(pThis + 0x68);
            if (ppTarget)
            {
                if (!*ppTarget)
                {
                    char* pHeld = *(char**)(pPlayer + 0x1DC);
                    if (!pHeld)
                        return false;
                    *ppTarget = *(void**)(pHeld + 0x150C);
                    return true;
                }
                void** pTargetVt = *(void***)*ppTarget;
                char* pIdSource = pObj + 0x20;
                typedef void* (*tGetId)(void*, void*);
                __int64 nId;
                void* pId = ((tGetId)(*(void***)pIdSource)[0xC / 4])(&nId, pIdSource);
                typedef bool (*tAccept)(void*, void*);
                if (!((tAccept)pTargetVt[0xC / 4])(**(void***)(pThis + 0x68), pId))
                    return false;
                char* pSink = pObj + 0x18;
                typedef void (*tDone)(void*);
                ((tDone)(*(void***)pSink)[4 / 4])(pSink);
            }
        }
        return true;
    }
    char* pGame = g_pNetGame82DE27E4;
    for (int i = 0; i < 0x10; i++)
    {
        char* p = *(char**)(pGame + 0x418 + i * 4);
        if (p && *(unsigned char*)(*(char**)(p + 0xC4) + 0x23) == *(unsigned char*)(pThis + 0x50))
        {
            *(char**)(pThis + 0x98) = *(char**)(pGame + (i + 0x106) * 4);
            break;
        }
    }
    return false;
}

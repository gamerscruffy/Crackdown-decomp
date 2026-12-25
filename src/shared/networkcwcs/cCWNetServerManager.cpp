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

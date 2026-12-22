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

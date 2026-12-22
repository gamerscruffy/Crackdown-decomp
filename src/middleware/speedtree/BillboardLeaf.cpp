// \Rtw\Depts\Prog\Libraries\Middleware\SpeedTree\Source\BillboardLeaf.cpp (raw-offset pass; file tail of the path is a guess)
#include "fundamental/Memory.h"

extern void sub_82727290(void* pThis);              // retail 82727290 (base constructor)
extern void sub_827272C8(void* pThis, void* pOther); // retail 827272C8 (base assignment)
extern char Vtbl_820022CC[];                         // retail 820022CC
extern const float Glob_82000A94;                    // retail 82000A94

// retail 827401D0 (PROVISIONAL name)
void* BillboardLeaf_Construct_827401D0(char* pThis)
{
    sub_82727290(pThis);
    *(char**)pThis = Vtbl_820022CC;
    float f = Glob_82000A94;
    pThis[0x20] = 0;
    *(float*)(pThis + 0x38) = f;
    *(float*)(pThis + 0x34) = f;
    *(float*)(pThis + 0x30) = f;
    pThis[0x40] = 0;
    *(float*)(pThis + 0x44) = f;
    *(int*)(pThis + 0x48) = 0;
    return pThis;
}

// retail 82740238 (PROVISIONAL name): copy-assigns from pOther
void* BillboardLeaf_Assign_82740238(char* pThis, char* pOther)
{
    if (pOther != pThis)
    {
        sub_827272C8(pThis, pOther);
        pThis[0x20] = pOther[0x20];
        *(long long*)(pThis + 0x30) = *(long long*)(pOther + 0x30);
        *(long long*)(pThis + 0x38) = *(long long*)(pOther + 0x38);
        pThis[0x40] = pOther[0x40];
        *(float*)(pThis + 0x44) = *(float*)(pOther + 0x44);
        *(int*)(pThis + 0x48) = *(int*)(pOther + 0x48);
    }
    return pThis;
}

// retail 827402B8: PROVISIONAL name; allocate (0x50 bytes), construct and initialise a billboard leaf from pArg
void* BillboardLeaf_Create_827402B8(void* pArg)
{
    void* pMem = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\BillboardLeaf.cpp", 0x70) char[0x50];
    void* pObj = 0;
    if (pMem != 0)
        pObj = BillboardLeaf_Construct_827401D0((char*)pMem);
    BillboardLeaf_Assign_82740238((char*)pObj, (char*)pArg);
    return pObj;
}

// \Rtw\Depts\Prog\Libraries\Middleware\SpeedTree\Source\BillboardLeaf.cpp (raw-offset pass; file tail of the path is a guess)
#include "fundamental/Memory.h"

extern void* sub_827401D0(void* pMem);
extern void sub_82740238(void* pThis, void* pArg);

// retail 827402B8: PROVISIONAL name; allocate (0x50 bytes), construct and initialise a billboard leaf from pArg
void* BillboardLeaf_Create_827402B8(void* pArg)
{
    void* pMem = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\BillboardLeaf.cpp", 0x70) char[0x50];
    void* pObj = 0;
    if (pMem != 0)
        pObj = sub_827401D0(pMem);
    sub_82740238(pObj, pArg);
    return pObj;
}

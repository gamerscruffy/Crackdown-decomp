// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Map/XUIFE_S_M_cIsland.cpp (raw-offset pass)
#include "fundamental/Memory.h"

extern char Glob_820E617C[]; // vtables (retail addresses)
extern char Glob_820E61E8[];
extern char Glob_820E691C[];
extern char Glob_820E5F68[];
extern char Glob_820E681C[];
extern int g_n82DE44A8;      // instance counter
extern void sub_82627528(void* pThis, int a, void* pB, int nZero); // base constructor
extern void sub_82695300(void* pThis);
extern void* sub_82639970(void* pMem, void* pArg, int nIsland); // cIslandController ctor

// retail 82638050: PROVISIONAL name; constructor, maps the screen id (0x51..0x54) to an island index and builds the
// 0x3D0-byte cIslandController held by ref at +0x88
void* XUIFE_S_M_cIsland_Ctor_82638050(int* pThis, int nScreenId, void* pArg)
{
    int nController = 0;
    pThis[1] = (int)Glob_820E617C;
    pThis[0x24] = (int)Glob_820E61E8;
    pThis[0x25] = 0;
    ++g_n82DE44A8;
    sub_82627528(pThis, nScreenId, pArg, 0);
    pThis[0] = (int)Glob_820E691C;
    *(void**)((char*)pThis + *(int*)(pThis[1] + 4) + 4) = Glob_820E5F68;
    pThis[0x22] = (int)Glob_820E681C;
    pThis[0x23] = 0;
    int nIsland;
    switch (nScreenId - 0x51)
    {
    case 0: nIsland = 2; break;
    case 1: nIsland = 0; break;
    case 2: nIsland = 1; break;
    case 3: nIsland = 3; break;
    default: nIsland = 4; break;
    }
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/Map/XUIFE_S_M_cIsland.cpp", 0x4C) char[0x3D0];
    if (pMem != 0)
        nController = (int)sub_82639970(pMem, pArg, nIsland);
    sub_82695300(pThis + 0x22);
    pThis[0x23] = nController;
    if (nController != 0)
        ++*(int*)(nController + 4);
    return pThis;
}

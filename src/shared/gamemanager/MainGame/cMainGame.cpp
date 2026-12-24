// z:\rtw\depts\prog\libraries\shared\gamemanager\MainGame\cMainGame.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cMainGame.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cMainGame::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 32) Fun_Runtime::cClass(257, "cMainGame", 0x2C0);
    return s_pClass;
}

// retail 82B207A8: static initialiser caching the class descriptor in 830710F8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cMainGame = cMainGame::StaticCreateClass();

// retail 82B20838: static initialiser registering the class with the RWS class factory (object 830710FD).
RWS_REGISTERCLASS_FN(cMainGame, cMainGame::MakePrototype, 0x2C0);

// retail 82B20888: static initialiser registering the class's spawn function with the GOM (object 830710FE).
GOM_REGISTER_SPAWNABLE(cMainGame);

// retail 82B207D0: cMainGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cMainGame_cGameManager(*cMainGame::StaticCreateClass(), *cGameManager::StaticCreateClass());

// retail 8238F570 (no .pdata)
const Fun_Runtime::cClass& cMainGame::RetClass() const
{
    return *g_pClass_cMainGame;
}

// retail 8238F580 (no .pdata)
bool cMainGame::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cMainGame->IsA(testClass);
}

// retail 8238F670 (no .pdata)
const char* cMainGame::RetName() const
{
    return "cMainGame";
}

// retail 8238F680
cNonGameBase* cMainGame::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    return new (pMem) cMainGame(*reinterpret_cast<const RWS::CAttributePacket*>(pProto));
}

cMainGame::~cMainGame() // retail 8238F7C8
{
}

#include "fundamental/tGlobalConstants.h"

extern char* g_pUnknown82DE2678; // retail 82DE2678 (the player spawn table, see cSpawnPoint.cpp)
extern char g_bUnknown82DE262F;  // retail 82DE262F
extern int sub_82391118(char* pTable, int nIndex, int nPlayer);       // retail 82391118
extern void sub_82390F78(int nSlot, void* pMatrix, unsigned char nPlayer); // retail 82390F78 (fills the matrix's translation column)

// A 4x4 float matrix copied with aligned vector moves.
struct __declspec(align(16)) sMainGameMatrix
{
    float m[4][4];
};

// retail 8238F870 (vtable +0x16C): returns the player info's cached spawn matrix (+0x150). On first use it picks the
// first spawn slot enabled for the player's team (+0x138), builds an identity matrix with the slot's position and caches it;
// without a slot it falls back to Virtual_168.
void* cMainGame::Virtual_16C(char* pPlayer)
{
    char* pInfo = *(char**)(pPlayer + 0x1320);
    if (pInfo[0x145] != 0)
    {
        return pInfo + 0x150;
    }
    int nCount = *(int*)(g_pUnknown82DE2678 + 8);
    for (int i = 0; i < nCount; i++)
    {
        char bEnabled;
        if (g_bUnknown82DE262F == 0)
        {
            bEnabled = g_pUnknown82DE2678[(unsigned char)pInfo[0x138] * 0x28 + i + 0xA38];
        }
        else
        {
            bEnabled = 1;
        }
        if (bEnabled != 0)
        {
            sMainGameMatrix mat;
            mat.m[0][0] = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_1;
            mat.m[0][1] = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0;
            mat.m[0][2] = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0;
            mat.m[1][0] = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0;
            mat.m[1][1] = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_1;
            mat.m[1][2] = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0;
            mat.m[2][0] = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0;
            mat.m[2][1] = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0;
            mat.m[2][2] = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_1;
            mat.m[3][0] = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0;
            mat.m[3][1] = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0;
            mat.m[3][2] = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0;
            int nSlot = sub_82391118(g_pUnknown82DE2678, i, (unsigned char)pInfo[0x138]);
            sub_82390F78(nSlot, &mat, (unsigned char)pInfo[0x138]);
            pInfo[0x145] = 1;
            *(sMainGameMatrix*)(pInfo + 0x150) = mat;
            return pInfo + 0x150;
        }
    }
    return Virtual_168(*(unsigned char*)(pInfo + 0x144), (unsigned char)*(unsigned int*)(pPlayer + 0x1710));
}

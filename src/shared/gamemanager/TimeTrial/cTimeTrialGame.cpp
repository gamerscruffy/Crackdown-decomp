// z:\rtw\depts\prog\libraries\shared\gamemanager\TimeTrial\cTimeTrialGame.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cTimeTrialGame.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cTimeTrialGame::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 30) Fun_Runtime::cClass(258, "cTimeTrialGame", 0x2E0);
    return s_pClass;
}

// retail 82B208E0: static initialiser caching the class descriptor in 83071100 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cTimeTrialGame = cTimeTrialGame::StaticCreateClass();

// retail 82B20970: static initialiser registering the class with the RWS class factory (object 83071104).
RWS_REGISTERCLASS_FN(cTimeTrialGame, cTimeTrialGame::MakePrototype, 0x2E0);

// retail 82B209C0: static initialiser registering the class's spawn function with the GOM (object 83071105).
GOM_REGISTER_SPAWNABLE(cTimeTrialGame);

// retail 82B20908: cTimeTrialGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cTimeTrialGame_cGameManager(*cTimeTrialGame::StaticCreateClass(), *cGameManager::StaticCreateClass());

cTimeTrialGame::~cTimeTrialGame() // retail 8238FCC8
{
}

// retail 8238FA00 (no .pdata)
const Fun_Runtime::cClass& cTimeTrialGame::RetClass() const
{
    return *g_pClass_cTimeTrialGame;
}

// retail 8238FA10 (no .pdata)
bool cTimeTrialGame::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cTimeTrialGame->IsA(testClass);
}

// retail 8238FB00 (no .pdata)
const char* cTimeTrialGame::RetName() const
{
    return "cTimeTrialGame";
}

// retail 8238FB10
cNonGameBase* cTimeTrialGame::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    return new (pMem) cTimeTrialGame(*reinterpret_cast<const RWS::CAttributePacket*>(pProto));
}

extern char* g_pUnknown82DE3F3C;                                        // retail 82DE3F3C (local player)
extern unsigned __int64 sub_823900A8(cTimeTrialGame* pGame);            // retail 823900A8 (the clamped elapsed time, see +0x2C4/+0x2C8)
extern void* HUD_SingletonInstance_823FAE40();                          // retail 823FAE40
extern void sub_823FAC28(void* pHud, double fA, double fB, int n4);     // retail 823FAC28 (PROVISIONAL arity: see cRooftopRaceMission.cpp)

// retail 8238FC00
void cTimeTrialGame::Unknown8238FC00()
{
    if (m_nUnknown2C4 == 0)
        m_nUnknown2C4 = *reinterpret_cast<int*>(reinterpret_cast<char*>(m_pGameTimer) + 0x20);
}

// retail 8238FD70 (vtable +0x134): after the base, shows the elapsed time and the player's target time for the current track.
void cTimeTrialGame::Virtual_134()
{
    cGameManager::Virtual_134();
    if (g_pUnknown82DE3F3C != 0)
    {
        unsigned int nTarget = *(unsigned int*)(*(int*)(g_pUnknown82DE3F3C + 0x1318) + *(int*)(m_nUnknown2C0 + 0x20) * 4);
        float fElapsed = (float)(double)sub_823900A8(this);
        sub_823FAC28(HUD_SingletonInstance_823FAE40(), fElapsed, (float)nTarget, 0);
    }
}

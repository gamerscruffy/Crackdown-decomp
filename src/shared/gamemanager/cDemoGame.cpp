// z:\rtw\depts\prog\libraries\shared\gamemanager\cDemoGame.cpp (part: the header's prototype factory and Virtual_124 so far)
#include "rws/classfactory.h"
#include "cDemoGame.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cDemoGame::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 32) Fun_Runtime::cClass(260, "cDemoGame", 0x2D0);
    return s_pClass;
}

// retail 8238C2D0 (vtable +0x10C)
void cDemoGame::Virtual_10C()
{
    cGameManager::Virtual_10C();
}

// retail 8238C350 (vtable +0x124)
void cDemoGame::Virtual_124(int)
{
    m_pGameTimer->m_nState = 2;
    m_nEndTimer = m_pGameTimer->m_nUnknown20;
    m_pGameTimer->m_nUnknown20 = 0;
    RWS::CMsg msg(iMsgEndMatch, 0);
    RWS::SendMsg(msg);
}

// retail 8238C3D0 (vtable +0x128)
void cDemoGame::Virtual_128()
{
    m_pGameTimer->m_nState = 0;
    m_pGameTimer->m_nUnknown20 = 0;
}

extern int sub_82387280(); // retail 82387280

// retail 8238C2E0 (vtable +0x11C)
void cDemoGame::Virtual_11C(int nUnknown1, int nUnknown2)
{
    if (m_pGameTimer->m_nState == 1 && nUnknown1 == sub_82387280() && nUnknown2 != sub_82387280())
    {
        if (--m_nUnknown2C0 == 0)
        {
            Virtual_124(0);
        }
    }
}

// retail 82B1FEA8: static initialiser caching the class descriptor in 830710B0 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cDemoGame = cDemoGame::StaticCreateClass();

// retail 82B1FF38: static initialiser registering the class with the RWS class factory (object 830710AF).
RWS_REGISTERCLASS_FN(cDemoGame, cDemoGame::MakePrototype, 0x2D0);

// retail 82B1FF88: static initialiser registering the class's spawn function with the GOM (object 830710B4).
GOM_REGISTER_SPAWNABLE(cDemoGame);

// retail 82B1FED0: cDemoGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cDemoGame_cGameManager(*cDemoGame::StaticCreateClass(), *cGameManager::StaticCreateClass());

// retail 82387920 (no .pdata)
const Fun_Runtime::cClass& cDemoGame::RetClass() const
{
    return *g_pClass_cDemoGame;
}

// retail 82387930 (no .pdata)
bool cDemoGame::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cDemoGame->IsA(testClass);
}

// retail 82387A20 (no .pdata)
const char* cDemoGame::RetName() const
{
    return "cDemoGame";
}

// retail 82387A30
cNonGameBase* cDemoGame::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    return new (pMem) cDemoGame(*reinterpret_cast<const RWS::CAttributePacket*>(pProto));
}

cDemoGame::~cDemoGame() // retail 8238C120
{
}

void cDemoGame::InitGameTimer() // retail 8238C1C8
{
    m_pGameTimer = new(eMem_Game, __FILE__, 74) cGameTimer;
    m_nGameTimerSize = sizeof(cGameTimer);
    wcscpy(m_szPageName, L"Milestone Demo Game");
    const int* pSettings = g_pUnknown82DE27E4->m_pUnknown408;
    if (pSettings == 0)
    {
        m_pGameTimer->m_nUnknown14 = 0;
        m_pGameTimer->m_nUnknown18 = 0;
        m_pGameTimer->m_nUnknown1C = 10000;
    }
    else
    {
        m_pGameTimer->m_nUnknown14 = pSettings[0];
        m_pGameTimer->m_nUnknown18 = pSettings[2];
        m_pGameTimer->m_nUnknown1C = pSettings[1];
    }
    m_pGameTimer->m_nState = 1;
}

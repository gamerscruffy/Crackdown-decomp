// z:\rtw\depts\prog\libraries\shared\gamemanager\JammerGame\cJammerGame.cpp
#include "rws/classfactory.h"
#include "cJammerGame.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cJammerGame::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 44) Fun_Runtime::cClass(264, "cJammerGame", 0x2D0);
    return s_pClass;
}

// retail 8238D9B8 (vtable +0x18). The base Term already deleted the game timer; this repeats it.
Fun_Runtime::RetVal cJammerGame::Term()
{
    cGameManager::Term();
    if (m_pObject2C4)
    {
        m_pObject2C4->Term();
        delete m_pObject2C4;
    }
    if (m_pObject2C0)
    {
        m_pObject2C0->Term();
        delete m_pObject2C0;
    }
    if (m_pGameTimer)
    {
        delete m_pGameTimer;
        m_pGameTimer = 0;
    }
    return Fun_Runtime::Ret_OK;
}

// retail 82B20498: static initialiser caching the class descriptor in 830710E8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cJammerGame = cJammerGame::StaticCreateClass();

// retail 82B20528: static initialiser registering the class with the RWS class factory (object 830710ED).
RWS_REGISTERCLASS_FN(cJammerGame, cJammerGame::MakePrototype, 0x2D0);

// retail 82B20578: static initialiser registering the class's spawn function with the GOM (object 830710EE).
GOM_REGISTER_SPAWNABLE(cJammerGame);

// retail 82B204C0: cJammerGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cJammerGame_cGameManager(*cJammerGame::StaticCreateClass(), *cGameManager::StaticCreateClass());

// retail 82387E48
cNonGameBase* cJammerGame::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    return new (pMem) cJammerGame(*reinterpret_cast<const RWS::CAttributePacket*>(pProto));
}

void cJammerGame::InitGameTimer() // retail 8238DA90
{
    m_pGameTimer = new(eMem_Game, __FILE__, 140) cJammerGameTimer;
    m_nGameTimerSize = sizeof(cJammerGameTimer);
    wcscpy(m_szPageName, L"JammerGame");
    const int* pSettings = g_pUnknown82DE27E4->m_pUnknown408;
    if (pSettings == 0)
    {
        m_pGameTimer->m_nUnknown14 = 10000;
        m_pGameTimer->m_nUnknown18 = 1200000;
        m_pGameTimer->m_nUnknown1C = 7000;
    }
    else
    {
        m_pGameTimer->m_nUnknown14 = pSettings[0];
        m_pGameTimer->m_nUnknown18 = pSettings[2];
        m_pGameTimer->m_nUnknown1C = pSettings[1];
    }
    m_pGameTimer->m_nState = 0;
    m_bFlag1DB = true;
}

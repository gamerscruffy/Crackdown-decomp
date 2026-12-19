// z:\rtw\depts\prog\libraries\shared\gamemanager\cDeathMatch.cpp (only the header's prototype factory so far)
#include "character/characterconsts.h" // header statics: this TU's initialiser run includes them
#include "rws/classfactory.h"
#include "cDeathMatch.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cDeathMatch::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 34) Fun_Runtime::cClass(259, "cDeathMatch", 0x2C0);
    return s_pClass;
}

// retail 82B1FD70: static initialiser caching the class descriptor in 830710A8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cDeathMatch = cDeathMatch::StaticCreateClass();

// retail 82B1FE00: static initialiser registering the class with the RWS class factory (object 830710AC).
RWS_REGISTERCLASS_FN(cDeathMatch, cDeathMatch::MakePrototype, 0x2C0);

// retail 82B1FE50: static initialiser registering the class's spawn function with the GOM (object 830710AD).
GOM_REGISTER_SPAWNABLE(cDeathMatch);

// retail 82B1FD98: cDeathMatch inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cDeathMatch_cGameManager(*cDeathMatch::StaticCreateClass(), *cGameManager::StaticCreateClass());

// retail 823876D0
cNonGameBase* cDeathMatch::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    return new (pMem) cDeathMatch(*reinterpret_cast<const RWS::CAttributePacket*>(pProto));
}

cDeathMatch::~cDeathMatch() // retail 8238BCD0
{
}

void cDeathMatch::InitGameTimer() // retail 8238BD80
{
    cDeathMatchTimer* pTimer = new(eMem_Game, __FILE__, 72) cDeathMatchTimer;
    m_pGameTimer = pTimer;
    m_nGameTimerSize = sizeof(cDeathMatchTimer);
    wcscpy(m_szPageName, L"Deathmatch");
    static_cast<cDeathMatchTimer*>(m_pGameTimer)->m_nUnknown28 = 0x20;
    static_cast<cDeathMatchTimer*>(m_pGameTimer)->m_nUnknown2A = 0;
    const int* pSettings = g_pUnknown82DE27E4->m_pUnknown408;
    if (pSettings == 0)
    {
        static_cast<cDeathMatchTimer*>(m_pGameTimer)->m_nUnknown24 = 10;
        m_pGameTimer->m_nUnknown14 = 20000;
        m_pGameTimer->m_nUnknown18 = 600000;
        m_pGameTimer->m_nUnknown1C = 20000;
    }
    else
    {
        static_cast<cDeathMatchTimer*>(m_pGameTimer)->m_nUnknown24 = pSettings[3];
        m_pGameTimer->m_nUnknown14 = pSettings[0];
        m_pGameTimer->m_nUnknown18 = pSettings[2];
        m_pGameTimer->m_nUnknown1C = pSettings[1];
    }
    m_pGameTimer->m_nState = 0;
}

// z:\rtw\depts\prog\libraries\shared\gamemanager\cPlayerStart.cpp
#include "rws/classfactory.h"
#include "cPlayerStart.h"
#include "cGameManager.h"

Fun_Runtime::cClass* cPlayerStart::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 25) Fun_Runtime::cClass(1593, "cPlayerStart", 0x90);
    return s_pClass;
}

// retail 82B1FFE0: static initialiser caching the class descriptor in 830710B8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cPlayerStart = cPlayerStart::StaticCreateClass();

// retail 82B20070: static initialiser registering the class with the RWS class factory (object 830710B6).
RWS_REGISTERCLASS(cPlayerStart, 0x90);

class cGameBase
{
public:
    static Fun_Runtime::cClass* StaticCreateClass(); // retail 82394B70
};

// retail 82B20008: cPlayerStart inherits cGameBase (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cPlayerStart_cGameBase(*cPlayerStart::StaticCreateClass(), *cGameBase::StaticCreateClass());

cPlayerStart::cPlayerStart(const RWS::CAttributePacket& attr)
{
    m_fUnknown24 = 0.0f;
    m_nStartType = 0;
    m_bUnknown8E = false;
    m_nUnknown28 = 0;
    m_bUnknown8C = false;
    m_nTeam = 0;
    LinkMsg(iMsgBeginPlay, 0x8000);
}

void cPlayerStart::HandleEvents(RWS::CMsg& msg)
{
    if (msg.Id == iMsgBeginPlay.pEventId && cGameManager::ms_pInstance)
    {
        if (cGameManager::ms_pInstance->Virtual_170() != -1)
        {
            if (cGameManager::ms_pInstance->Virtual_170() == m_nTeam && m_nStartType == 2)
            {
                cGameManager::ms_pInstance->AddPlayerStart(this);
            }
        }
        else if ((m_nStartType == 1 && g_bNewStartPoints) || (!g_bNewStartPoints && m_nStartType == 0))
        {
            cGameManager::ms_pInstance->AddPlayerStart(this);
        }
    }
}

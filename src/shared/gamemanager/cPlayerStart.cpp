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

// Local mirror of the matrix returned by sub_8213BB60.
struct sStartMtx
{
    Fun_Runtime::Vec3 r[4];
};
extern sStartMtx sub_8213BB60(const RWS::CAttributePacket& entry); // retail 8213BB60 (the entry's payload as a matrix)

// retail 8238C728 (vtable 8209FE04, slot 1)
void cPlayerStart::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "CSystemCommands";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 1:
            *(sStartMtx*)&m_Transform = sub_8213BB60(*cursor.m_pEntry);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cPlayerStart";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0: *(unsigned char*)&m_bUnknown8C = (unsigned char)SwapU32(&cursor.m_pEntry->m_Data); break;
        case 1: m_sString = Fun_Runtime::cString((const char*)&cursor.m_pEntry->m_Data); break;
        case 2: *(unsigned char*)&m_bUnknown8E = (unsigned char)SwapU32(&cursor.m_pEntry->m_Data); break;
        case 3: m_nStartType = (char)SwapU32(&cursor.m_pEntry->m_Data); break;
        case 4: m_nTeam = (char)SwapU32(&cursor.m_pEntry->m_Data); break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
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

// z:\rtw\depts\prog\libraries\shared\player\cGameMessage.cpp (raw-offset pass)
#include "rws/message.h"
#include "fundamental/Memory.h"

extern RWS::CEventId Glob_830A3470; // retail 830A3470, event id (name not yet known)
extern RWS::CEventId Glob_830A3478; // retail 830A3478, event id (name not yet known)
extern RWS::CEventId Glob_830A3480; // retail 830A3480, event id (name not yet known)

// retail 82506860: send the 0x1c-byte event payload (this) to the id from pOther's +0x18 member's vslot 1
void cGameMessage_SendToOther_82506860(void* pThis, char* pOther)
{
    void** pMember = (void**)(pOther + 0x18);
    int nToId = ((int (*)(void*))(*(void***)pMember)[1])(pMember);
    RWS::CMsg msg(Glob_830A3470, nToId);
    msg.pData = pThis;
    msg.nDataSize = 0x1c;
    RWS::SendMsg(msg);
}

class cGameMessagePayload // PROVISIONAL name: the 0x1c-byte event payload, vtable 820BC688
{
public:
    virtual void SendToOther(void* pOther); // slot 0: retail 82506860
    void SendByFlags();                    // retail 825068E8 (PROVISIONAL name)
    cGameMessagePayload* Clone_825069C8();

    int m_nType;
    int m_aParams[5];
};

// retail 825068E8 - PROVISIONAL name: flag bit 0 of the first parameter sends this payload as event 830A3478, else bit 1 sends it as 830A3480
void cGameMessagePayload::SendByFlags()
{
    if ((m_aParams[0] & 1) != 0)
    {
        RWS::CMsg msg(Glob_830A3478, 0);
        msg.pData = this;
        RWS::SendMsg(msg);
        return;
    }
    if ((m_aParams[0] & 2) != 0)
    {
        RWS::CMsg msg(Glob_830A3480, 0);
        msg.pData = this;
        RWS::SendMsg(msg);
    }
}

// retail 825069C8 (both branches copy the same way; only the recorded source line differs)
cGameMessagePayload* cGameMessagePayload::Clone_825069C8()
{
    if (m_nType != 0)
        return new((eMemType)3, "z:\\rtw\\depts\\prog\\libraries\\shared\\player\\cGameMessage.cpp", 0x44)
            cGameMessagePayload(*this);
    return new((eMemType)3, "z:\\rtw\\depts\\prog\\libraries\\shared\\player\\cGameMessage.cpp", 0x3f)
        cGameMessagePayload(*this);
}

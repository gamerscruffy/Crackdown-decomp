// z:\rtw\depts\prog\libraries\shared\player\cGameMessage.cpp (raw-offset pass)
#include "rws/message.h"

extern RWS::CEventId Glob_830A3470; // retail 830A3470, event id (name not yet known)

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

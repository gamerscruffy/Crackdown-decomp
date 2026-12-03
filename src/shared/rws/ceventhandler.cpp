// p:\rtw\depts\prog\libraries\shared\rwstudio\game_framework\source\framework\core\eventhandler\ceventhandler.cpp
// (part: only CEventHandler::LinkMsg so far). Retail inlines LinkMsg into every caller.
#include "rws/eventhandler.h"
#include "rws/message.h"

namespace RWS
{

// Burn's file-static id that unregistered messages point at.
static CEventId ERROR_NOT_A_VALID_MESSAGE_ID; // retail 831A4BD8

void CEventHandler::LinkMsg(CEventId& Id, unsigned short priority)
{
    if (Id.pEventId != ERROR_NOT_A_VALID_MESSAGE_ID.pEventId)
    {
        LinkMsgToEventHandler(this, Id, priority);
    }
}

} // namespace RWS

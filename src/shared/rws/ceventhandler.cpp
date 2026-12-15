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

// retail 82710430 (PROVISIONAL name): the profile handlers' "link this event to the handler" attribute step. Drops the
// previous link, destroys and re-registers the id under the given name/format, then links it at priority 0x8000.
void RegisterAndLinkMsg(void* pLinks, void* pEvent, const char* pName, const char* pType)
{
    RWS::CEventHandler* pHandler = (RWS::CEventHandler*)pLinks;
    RWS::CEventId* pId = (RWS::CEventId*)pEvent;
    pHandler->UnLinkMsg(*pId);
    pId->~CEventId();
    pId->Register(pName, pType);
    if (pId->pEventId != RWS::g_pNotAValidMessage)
        RWS::CEventHandler::LinkMsgToEventHandler(pHandler, *pId, 0x8000);
}

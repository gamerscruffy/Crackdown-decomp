#include "rws/message.h"
#include "rws/eventhandler.h"

namespace RWS
{

// retail 82710498
bool _SendMsg(CMsg& message)
{
    CLinkedMsg* pLink = message.Id->m_pLinkedMessages;
    if (!pLink)
    {
        return false;
    }

    message.Id->m_bSending = 1;
    do
    {
        CEventHandler* pHandler = pLink->m_pHandler;
        if (pHandler && pHandler->m_Unknown04)
        {
            if (!message.nToId || message.nToId == pLink->m_pHandler->RetUniqueID())
            {
                pLink->m_pHandler->HandleEvents(message);
            }
        }
        pLink = pLink->m_pNext;
    } while (pLink);

    message.Id->m_bSending = 0;
    if (message.Id->m_bHasUnlinked)
    {
        PurgeUnlinkedMessages(message.Id->m_pLinkedMessages);
        message.Id->m_bHasUnlinked = 0;
    }
    return true;
}

} // namespace RWS

#include "rws/message.h"
#include "rws/eventhandler.h"
#include "fundamental/Memory.h"

namespace RWS
{

// retail 82710498
// retail 82710028
CEventId::~CEventId()
{
    CRegisteredMsgs* pMsgs = pEventId;
    if (pMsgs == g_pNotAValidMessage)
    {
        return;
    }
    if (m_registered_count == 0)
    {
        pEventId = g_pNotAValidMessage;
        return;
    }
    if (static_cast<unsigned int>(pMsgs->m_bHasUnlinked) != 0)
    {
        PurgeUnlinkedMessages(pMsgs->m_pLinkedMessages);
    }
    --pEventId->m_nRegisteredCount;
    if (--m_registered_count == 0)
    {
        pEventId = 0;
    }
    if (pMsgs->m_nRegisteredCount == 0 && reinterpret_cast<int>(pMsgs->m_pLinkedMessages) == 0)
    {
        g_RegisteredMsgTable.Remove(pMsgs->m_sName);
        if (pEventId != g_pNotAValidMessage)
        {
            pEventId = g_pNotAValidMessage;
        }
        delete pMsgs;
    }
}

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

extern char* g_pUnknown82DE2330; // retail 82DE2330, event-list node pool

struct sEventNode // PROVISIONAL name
{
    sEventNode* m_pNext;
    sEventNode* m_pPrev;
    int m_nRefs;
};

// retail 82710580: PROVISIONAL name; returns every unreferenced node in the chain to the pool.
void RWS_ReleaseEventNodes_82710580(sEventNode* pNode)
{
    char* pPool = g_pUnknown82DE2330;
    while (pNode != 0)
    {
        sEventNode* pNext = pNode->m_pNext;
        if (pNode->m_nRefs == 0)
        {
            sEventNode* pPrev = pNode->m_pPrev;
            if (pPrev != 0)
                pPrev->m_pNext = pNext;
            if (pNext != 0)
                pNext->m_pPrev = pPrev;
            (*(sEventNode***)(pPool + 0x14))[*(unsigned*)(pPool + 0x10)] = pNode;
            unsigned uIndex = *(unsigned*)(pPool + 0x10) + 1;
            *(unsigned*)(pPool + 0x10) = uIndex;
            --*(int*)(pPool + 8);
            if (uIndex >= *(unsigned*)(pPool + 4))
                *(unsigned*)(pPool + 0x10) = 0;
        }
        pNode = pNext;
    }
}

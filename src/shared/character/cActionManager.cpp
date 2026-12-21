// cActionManager (character/cActionManager.cpp). Class not modeled; raw offsets.
#include "character/cActionMsg.h"

extern char Glob_82089DA8[];

struct sActionHandlerSlot
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void OnMessage(); // +0x34
};

// retail 822D67C0 - PROVISIONAL name: notify the handler in slot (nKind + 7); a flagged message is then repeated as kind 2.
void cActionManager_SendMessage_822D67C0(char* pThis, sActionMsg* pMsg, int nKind)
{
    sActionHandlerSlot* pHandler = ((sActionHandlerSlot**)pThis)[nKind + 7];
    if (pHandler)
        pHandler->OnMessage();
    if (pMsg->m_bStatus == 0 || (pMsg->m_b0B & 0x80) || pMsg->m_b08 == 2)
        return;
    sActionMsg msg;
    msg.m_pType = Glob_82089DA8;
    msg.m_f14 = 0.0f;
    msg.m_b0B &= 0x1f;
    msg.m_b08 = 2;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_n0C = 1;
    msg.m_b10 = 1;
    cActionManager_SendMessage_822D67C0(pThis, &msg, 2);
}

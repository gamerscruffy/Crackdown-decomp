// PROVISIONAL: RWS::CEventHandler (Burn: size 8, vtable { ~CEventHandler, HandleEvents(CMsg&) = 0 }; CD1's second slot differs, see below). Retail's
// base constructor stores its vtable (82080E3C) and the word 1 at +4 (cNonGameBase ctor 823988F0).
#ifndef RWS_EVENTHANDLER_H
#define RWS_EVENTHANDLER_H

namespace RWS
{

class CMsg;
class CEventId;

class CEventHandler
{
public:
    CEventHandler() : m_Unknown04(1) {}
    virtual ~CEventHandler() {}
    // Retail's slot 1 (cNonGameBase table 820A15C4) is 8213ACE8, which returns the word at this+0xA8: not Burn's
    // HandleEvents(CMsg&). Name: cNonGameBase's script registration 82398350 exposes it as "RetUniqueID" (thunk
    // 8239D6F8 calls slot +0x04 with a this adjustment of 0x18).
    virtual unsigned int RetUniqueID() { return 0; }
    // Retail's base vtable 82080E3C has six slots: dtor, 827B76E8 (returns 0), 82A25DD0, 827B76E8, 82299000 and a
    // pure virtual (82AB6388) at +0x14, which cGameObjectManager overrides with its message handler 823928F8.
    virtual void Virtual_08() {}                    // +0x08 PROVISIONAL name (retail base body 82A25DD0)
    virtual unsigned int Virtual_0C() { return 0; } // +0x0C PROVISIONAL name
    virtual void Virtual_10() {}                    // +0x10 PROVISIONAL name (retail base body 82299000)
    virtual void HandleEvents(CMsg& msg) = 0;       // +0x14 Burn's name

    // Burn's names. Final drops Burn's format-string argument: retail passes only (handler, &Id, priority).
    // LinkMsg is inlined everywhere in retail: it skips ids equal to ERROR_NOT_A_VALID_MESSAGE_ID (831A4BD8).
    void LinkMsg(CEventId& Id, unsigned short priority);
    void UnLinkMsg(CEventId& Id); // retail 827101E0
    static bool LinkMsgToEventHandler(CEventHandler* pEventHandler, CEventId& Id, unsigned short priority); // retail 827102D0

    unsigned int m_Unknown04; // +0x04, starts as 1
};

} // namespace RWS

#endif // RWS_EVENTHANDLER_H

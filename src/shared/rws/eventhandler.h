// PROVISIONAL: RWS::CEventHandler (Burn: size 8, vtable { ~CEventHandler, HandleEvents(CMsg&) = 0 }; CD1's second slot differs, see below). Retail's
// base constructor stores its vtable (82080E3C) and the word 1 at +4 (cNonGameBase ctor 823988F0).
#ifndef RWS_EVENTHANDLER_H
#define RWS_EVENTHANDLER_H

namespace RWS
{

class CMsg;

class CEventHandler
{
public:
    CEventHandler() : m_Unknown04(1) {}
    virtual ~CEventHandler() {}
    // Retail's slot 1 (cNonGameBase table 820A15C4) is 8213ACE8, which returns the word at this+0xA8: not Burn's
    // HandleEvents(CMsg&). Name unknown.
    virtual unsigned int Virtual_04() { return 0; } // PROVISIONAL name
    // Retail's base vtable 82080E3C has six slots: dtor, 827B76E8 (returns 0), 82A25DD0, 827B76E8, 82299000 and a
    // pure virtual (82AB6388) at +0x14, which cGameObjectManager overrides with its message handler 823928F8.
    virtual void Virtual_08() {}                    // +0x08 PROVISIONAL name (retail base body 82A25DD0)
    virtual unsigned int Virtual_0C() { return 0; } // +0x0C PROVISIONAL name
    virtual void Virtual_10() {}                    // +0x10 PROVISIONAL name (retail base body 82299000)
    virtual void HandleEvents(CMsg& msg) = 0;       // +0x14 Burn's name

    unsigned int m_Unknown04; // +0x04, starts as 1
};

} // namespace RWS

#endif // RWS_EVENTHANDLER_H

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

    unsigned int m_Unknown04; // +0x04, starts as 1
};

} // namespace RWS

#endif // RWS_EVENTHANDLER_H

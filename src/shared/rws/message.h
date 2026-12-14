// PROVISIONAL: RWS::CMsg / CEventId (Burn: size 0x18 / 8) and the few event ids the decompiled code compares messages
// against. Layouts from Burn's PDB; the event ids are statics registered by retail 826A6C68 under the name strings
// shown, so their names are the strings.
#ifndef RWS_MESSAGE_H
#define RWS_MESSAGE_H

namespace RWS
{

class CLinkedMsg;

class CEventHandler;

// One handler linked to a message. PROVISIONAL member names (retail 82710498).
class CLinkedMsg
{
public:
    CLinkedMsg* m_pNext;       // +0x00
    int m_Unknown04;           // +0x04
    CEventHandler* m_pHandler; // +0x08
};

// The record behind a message id. m_pLinkedMessages is CD2's (descriptive) name; the two flags are from retail 82710498.
class CRegisteredMsgs
{
public:
    CLinkedMsg* m_pLinkedMessages; // +0x00
    unsigned char m_Unknown04[0x14 - 4];
    char m_sName[0x58 - 0x14];      // +0x14 PROVISIONAL: the key ~CEventId removes from the message table
    int m_nRegisteredCount;         // +0x58 PROVISIONAL name
    int m_bHasUnlinked;            // +0x5C PROVISIONAL name: set while a send needs a purge afterwards
    int m_bSending;                // +0x60 PROVISIONAL name
};

// retail 82710580 PROVISIONAL name: drops the links removed during a send.
void PurgeUnlinkedMessages(CLinkedMsg* pMessages);

// PROVISIONAL name: the table of registered messages (retail 831A4BE0).
class cRegisteredMsgTable
{
public:
    void Remove(const char* pName); // retail 82710828 PROVISIONAL name
};

extern cRegisteredMsgTable g_RegisteredMsgTable;  // retail 831A4BE0
extern CRegisteredMsgs* g_pNotAValidMessage;      // retail 831A4BD8 (ERROR_NOT_A_VALID_MESSAGE_ID)

class CEventId
{
public:
    bool operator==(const CRegisteredMsgs* pOther) const { return pEventId == pOther; }
    void Register(const char* pName, const char* pFormat); // retail 8270FD48, PROVISIONAL name
    ~CEventId();                   // retail 82710028 (called for CEventId members by owners' destructors)

    CRegisteredMsgs* pEventId;     // +0x00
    short m_linked_count;          // +0x04
    short m_registered_count;      // +0x06
};

class CMsg
{
public:
    // Inlined in retail (CD2 keeps it out of line); the reference signature has the target id as an int.
    CMsg(const CEventId& tId, int toID)
        : Id(tId.pEventId), pData(0), nDataSize(-1), nToId(toID), bSendNetworked(0)
    {
    }

    CRegisteredMsgs* Id;           // +0x00 the event the message was sent for
    void* pData;                   // +0x04
    int nDataSize;                 // +0x08
    unsigned int nToId;            // +0x0C
    int bSendNetworked;            // +0x10 a word in retail (every CMsg constructor stores it with stw), not Burn's bool
    unsigned int nNetCommID;       // +0x14
};

extern CEventId iMsgRunningPreTick;  // retail 831A4678
extern CEventId iMsgRunningTick;     // retail 831A4680
extern CEventId iMsgRunningPostTick; // retail 831A4688
extern CEventId iMsgPreRenderTick;   // retail 831A4690
extern CEventId iMsgPausedPreTick;   // retail 831A46A0 (registered by 826A6C68, name string 8206F004)
extern CEventId iMsgSpawnGameObject; // retail 830747A8 (name string at 82071340)

// The sentinel every retail send compares the message id with before testing its handler list (retail 82E08EB4).
// Descriptive name, from CD2's decomp.
extern CRegisteredMsgs* g_pNullMessage;

// An event id whose record is this one is never linked to (retail 831A4BD8). PROVISIONAL name, from the retail
// identifier ERROR_NOT_A_VALID_MESSAGE_ID recorded for the same address.
extern CRegisteredMsgs* g_pNotAValidMessage;

bool _SendMsg(CMsg& message); // retail 82710498 (reference name, from CD2's decomp)

// Inlined everywhere in retail: only messages someone has linked to are sent.
inline bool SendMsg(CMsg& message)
{
    if (message.Id != g_pNullMessage && message.Id->m_pLinkedMessages != 0)
    {
        return _SendMsg(message);
    }
    return false;
}

} // namespace RWS

#endif // RWS_MESSAGE_H

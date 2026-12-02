// PROVISIONAL: RWS::CMsg / CEventId (Burn: size 0x18 / 8) and the few event ids the decompiled code compares messages
// against. Layouts from Burn's PDB; the event ids are statics registered by retail 826A6C68 under the name strings
// shown, so their names are the strings.
#ifndef RWS_MESSAGE_H
#define RWS_MESSAGE_H

namespace RWS
{

class CRegisteredMsgs;

class CEventId
{
public:
    bool operator==(const CRegisteredMsgs* pOther) const { return pEventId == pOther; }

    CRegisteredMsgs* pEventId;     // +0x00
    short m_linked_count;          // +0x04
    short m_registered_count;      // +0x06
};

class CMsg
{
public:
    CRegisteredMsgs* Id;           // +0x00 the event the message was sent for
    void* pData;                   // +0x04
    int nDataSize;                 // +0x08
    unsigned int nToId;            // +0x0C
    bool bSendNetworked;           // +0x10
    unsigned int nNetCommID;       // +0x14
};

extern CEventId iMsgRunningPreTick;  // retail 831A4678
extern CEventId iMsgRunningTick;     // retail 831A4680
extern CEventId iMsgRunningPostTick; // retail 831A4688
extern CEventId iMsgPreRenderTick;   // retail 831A4690
extern CEventId iMsgSpawnGameObject; // retail 830747A8 (name string at 82071340)

} // namespace RWS

#endif // RWS_MESSAGE_H

// networkcore\cNetCommManager (class declaration).
#pragma once
#include <xtl.h>
#include "fundamental/cClass.h"
#include "fundamental/result.h"
#include "fundamental/cQList.h"

class cNetComm;

// PROVISIONAL names: payloads of the two 100-entry lists built by 82469818 (called from the cNetCommManager setup 8245FB70).
// Sizes from the retail pool allocations (0xDC70 and 0xB10 bytes).
struct sNetCommQueueItem { char m_Unknown0[0x228]; };
struct sNetCommQueueRef { char m_Unknown0[0x10]; };

QLIST_WITH_POOL_DECLARE(sNetCommQueueItem, 100)
QLIST_WITH_POOL_DECLARE(sNetCommQueueRef, 100)

struct sNetCommNode
{
    DWORD m_Unknown00;
    sNetCommNode* m_pNext; // +0x04
    DWORD m_Unknown08;
    cNetComm* m_pComm; // +0x0C
};

extern int g_nNetState82DE3F90; // retail 82DE3F90 PROVISIONAL name

class cNetCommManager
{
public:
    // retail 824663C0. Builds the class descriptor on first use: class ID 1306, size 0x350.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 82462F98 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 82462FA8 (non-virtual here)
    Fun_Runtime::RetVal SendMsgTo(BYTE nMsgId, BYTE nType, int nNetID, void* pMessage, int nSize); // retail 82467BF0
    static Fun_Runtime::RetVal cbProcessSendMessages(cNetCommManager* pManager);                        // retail 82467F28
    static Fun_Runtime::RetVal ProcessMessageFromNetComm(cNetCommManager* pManager, BYTE* pMessage);    // retail 82468260

    BYTE m_Unknown00[0x94];
    DWORD m_nBytesSent;       // +0x94 total
    DWORD m_nSendRate;        // +0x98 bytes of the previous one-second window
    BYTE m_Unknown9C[0xA4 - 0x9C];
    DWORD m_nWindowBytes;     // +0xA4
    BYTE m_UnknownA8[0xBC - 0xA8];
    DWORD m_nRateTime;        // +0xBC
    BYTE m_UnknownC0[0x2BC - 0xC0];
    sNetCommNode* m_pComms; // +0x2BC
    BYTE m_Unknown2C0[0x2E4 - 0x2C0];
    CRITICAL_SECTION m_SendSection; // +0x2E4
    BYTE m_Unknown300[0x325 - 0x300];
    bool m_bSendDisabled;           // +0x325
    BYTE m_Unknown326[0x338 - 0x326];
    Fun_Runtime::RetVal m_LastError; // +0x338
    DWORD m_Unknown33C;
    DWORD m_Unknown340; // copied into each new received-message buffer
    DWORD m_Unknown344; // as above
    DWORD m_Unknown348[2];

private:
    // retail 82460F00 PROVISIONAL name; a negative code is a failure
    Fun_Runtime::RetVal SendPacket(int nUnreliable, int nNetID, void* pMessage, int nSize);
};

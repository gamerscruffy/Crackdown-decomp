// networkcore\cNetComm (partial class). Member, global and callee names are PROVISIONAL, taken from how they are used.
#pragma once
#include "cNetCommManager.h"
#include "fundamental/cQList.h"

extern Fun_Runtime::RetVal g_NetCommFailed; // retail 82C624B8
extern Fun_Runtime::RetVal g_NetCommOk;     // retail 8308DEBC

class cNetworkLog;
extern cNetworkLog* g_pNetworkLog; // retail 82D98EF8
extern void NetworkCoreLog(cNetworkLog* pLog, const wchar_t* szFormat, ...); // retail 82468DE8

class cNetComm;

// Queue element types: only their sizes are known (from the pool allocations); names PROVISIONAL.
struct sSendItem
{
    Fun_Runtime::RetVal Unknown8246CD00(int nLastNetID); // retail 8246CD00, sends the item; declared only
    BYTE m_Data[0x410];
};
struct sReceiveItem { BYTE m_Data[0x118]; };
struct sReceivedItem { BYTE m_Data[0xA01C]; };

QLIST_WITH_POOL_DECLARE(sSendItem, 50)
QLIST_WITH_POOL_DECLARE(sSendItem, 100)
QLIST_WITH_POOL_DECLARE(sReceiveItem, 1000)
QLIST_WITH_POOL_DECLARE(sReceivedItem, 100)

typedef Fun_Runtime::cQList<sSendItem, 50, 0> cSendQueue;           // ctor retail 8246E318
typedef Fun_Runtime::cQList<sSendItem, 100, 0> cSendList;           // ctor retail 8246E3F0
typedef Fun_Runtime::cQList<sReceiveItem, 1000, 0> cReceiveQueue;   // ctor retail 8246DFC0
typedef Fun_Runtime::cQList<sReceivedItem, 100, 0> cReceivedList;  // ctor retail 8246E568

class cSendMessageManager
{
public:
    cSendMessageManager(cNetComm* pNetComm)
    {
        m_pNetComm = pNetComm;
        m_bEnabled = 0;
    }
    Fun_Runtime::RetVal Initialize(); // retail 8246CDD0
    Fun_Runtime::RetVal SendMessage(BYTE nType, BYTE nMsgId, int nNetID, void* pMessage, int nSize); // retail 8246CFC8
    Fun_Runtime::RetVal ProcessSendMessages();                                                          // retail 8246D760
    BYTE m_bEnabled;
    BYTE m_bProcessNow; // +0x01 set when more than 50ms have passed
    BYTE m_Unknown02[0x04 - 0x02];
    int m_nLastNetID; // +0x04
    DWORD m_nProcessTime; // +0x08
    cNetComm* m_pNetComm; // +0x0C
    cSendQueue m_Queue;   // +0x10
    cSendList m_ListA;    // +0x24
    cSendList m_ListB;    // +0x38
    CRITICAL_SECTION m_aQueueLocks[3]; // +0x4C: one per queue (m_Queue, m_ListA, m_ListB)
    DWORD m_nRateTime;              // +0xA0 start of the current one-second window
    unsigned short m_nSendCount;    // +0xA4 queue type 0 sends in the window
    unsigned short m_nLastSendRate; // +0xA6 count of the previous window
    BYTE m_UnknownA8[0xEC - 0xA8];

private:
    // PROVISIONAL names: the three steps ProcessSendMessages runs.
    Fun_Runtime::RetVal ProcessSendQueue(); // retail 8246D1B0
    Fun_Runtime::RetVal ProcessSendListA(); // retail 8246D2E0
    Fun_Runtime::RetVal ProcessSendListB(); // retail 8246D530
    BYTE* AllocateSendItem(int nQueue, int nSize); // retail 8246CEA8 PROVISIONAL name
};

extern cNetCommManager* g_pNetCommManager; // retail 82DE3EA0
extern DWORD g_bNetworkMaster;              // retail 82DE3EA8

class cReceiveMessageManager
{
public:
    DWORD m_Unknown00;
    cReceiveQueue m_Queue; // +0x04
    cNetComm* m_pNetComm;  // +0x18
    DWORD m_Unknown1C;
};

// Stand-in for the two cRandGen members: retail calls cRandGen::cRandGen (823782A8) out of line here, while the
// header's inline constructor gets expanded in this build.
class cBufferRandGen
{
public:
    cBufferRandGen(); // retail 823782A8
    DWORD m_Data[2];
};

// The 0x68-byte object at cNetComm +0x6C (class name PROVISIONAL).
class cReceivedMessageBuffer
{
public:
    __forceinline cReceivedMessageBuffer() : m_Unknown04(0) {}
    virtual void Unknown00();

    __forceinline Fun_Runtime::RetVal Initialize()
    {
        InitializeCriticalSection(&m_Section);
        m_pNetComm = 0;
        m_Unknown4C = 0;
        m_Unknown50 = 0;
        m_Unknown54 = 0;
        m_fUnknown64 = 0.1f;
        m_bUnknown58 = 1;
        m_Unknown5C = g_pNetCommManager->m_Unknown340;
        m_Unknown60 = g_pNetCommManager->m_Unknown344;
        return g_NetCommOk;
    }

    DWORD m_Unknown04;
    cBufferRandGen m_RandGen08;
    cBufferRandGen m_RandGen10;
    cReceivedList m_List;       // +0x18
    cNetComm* m_pNetComm;       // +0x2C
    CRITICAL_SECTION m_Section; // +0x30
    DWORD m_Unknown4C;
    DWORD m_Unknown50;
    DWORD m_Unknown54;
    BYTE m_bUnknown58;
    DWORD m_Unknown5C;
    DWORD m_Unknown60;
    float m_fUnknown64;
};

class cNetComm
{
public:
    // PROVISIONAL name: creates the buffer at +0x6C.
    Fun_Runtime::RetVal CreateReceivedMessageBuffer(); // retail 82464E98
    // PROVISIONAL name: creates the manager at +0x68.
    Fun_Runtime::RetVal CreateReceiveMessageManager(); // retail 82465018
    // PROVISIONAL name: creates and initialises m_pSendMessageManager.
    Fun_Runtime::RetVal CreateSendMessageManager(); // retail 82464F80
    Fun_Runtime::RetVal SendMessageTo(BYTE nType, BYTE nMsgId, void* pMessage, int nSize); // retail 82465478

    // Inlined into cbProcessSendMessages.
    __forceinline Fun_Runtime::RetVal ProcessSendMessages()
    {
        EnterCriticalSection(&m_Section);
        if (m_nState != 6 && m_nState != 7 && m_pSendMessageManager && m_pSendMessageManager->m_bEnabled)
        {
            Fun_Runtime::RetVal result = m_pSendMessageManager->ProcessSendMessages();
            if (result.m_nCode != g_NetCommOk.m_nCode)
            {
                m_nState = 6;
                LeaveCriticalSection(&m_Section);
                return result;
            }
        }
        LeaveCriticalSection(&m_Section);
        return g_NetCommOk;
    }

    virtual void Unknown00(); virtual void Unknown01(); virtual void Unknown02(); virtual void Unknown03();
    virtual void Unknown04(); virtual void Unknown05(); virtual void Unknown06(); virtual void Unknown07();
    virtual void Unknown08(); virtual void Unknown09(); virtual void Unknown10();
    virtual Fun_Runtime::RetVal ProcessMessage(void* pMessage); // slot 11

    BYTE m_Unknown04[0x24];
    int m_nState; // +0x28; 6 after a send failure
    CRITICAL_SECTION m_Section; // +0x2C
    DWORD m_Unknown48[2];
    BYTE m_nMasterID; // +0x50
    BYTE m_Unknown51;
    BYTE m_bIsMaster; // +0x52
    BYTE m_Unknown53[0x58 - 0x53];
    DWORD m_nNetID;   // +0x58
    DWORD m_Unknown5C[3];
    cReceiveMessageManager* m_pReceiveMessageManager; // +0x68
    cReceivedMessageBuffer* m_pReceivedMessageBuffer; // +0x6C
    cSendMessageManager* m_pSendMessageManager; // +0x70
};

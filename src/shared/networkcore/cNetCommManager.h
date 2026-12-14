// networkcore\cNetCommManager (class declaration).
#pragma once
#include <xtl.h>
#include "fundamental/cClass.h"
#include "fundamental/result.h"

class cNetComm;

struct sNetCommNode
{
    DWORD m_Unknown00;
    sNetCommNode* m_pNext; // +0x04
    DWORD m_Unknown08;
    cNetComm* m_pComm; // +0x0C
};

class cNetCommManager
{
public:
    // retail 824663C0. Builds the class descriptor on first use: class ID 1306, size 0x350.
    static Fun_Runtime::cClass* StaticCreateClass();
    Fun_Runtime::RetVal SendMsgTo(BYTE nMsgId, BYTE nType, int nNetID, void* pMessage, int nSize); // retail 82467BF0
    static Fun_Runtime::RetVal cbProcessSendMessages(cNetCommManager* pManager);                        // retail 82467F28
    static Fun_Runtime::RetVal ProcessMessageFromNetComm(cNetCommManager* pManager, BYTE* pMessage);    // retail 82468260

    BYTE m_Unknown00[0x2BC];
    sNetCommNode* m_pComms; // +0x2BC
    BYTE m_Unknown2C0[0x338 - 0x2C0];
    Fun_Runtime::RetVal m_LastError; // +0x338
    DWORD m_Unknown33C;
    DWORD m_Unknown340; // copied into each new received-message buffer
    DWORD m_Unknown344; // as above
    DWORD m_Unknown348[2];
};

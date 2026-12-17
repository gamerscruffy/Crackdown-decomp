// networkcore\cSyncManager.cpp (path from the assert strings). Only ReceiveControlData is written; the callee and
// global names are PROVISIONAL.
#include "cNetCommManager.h"

// PROVISIONAL names: only the members DebugLogCategory touches.
class cDebugLog
{
public:
    unsigned char m_Unknown00[0x2F9];
    unsigned char m_bPending;   // +0x2F9
    unsigned char m_nCategory;  // +0x2FA
    unsigned char m_Unknown2FB[0x304 - 0x2FB];
    int m_nState;               // +0x304
};
extern unsigned char* g_pUnknown82DE3EA0;     // retail 82DE3EA0
extern void* XUIFE_SingletonInstance_823C6640(); // retail 823C6640
extern void sub_8266DDC0(void* pFrontEnd, int nCategory); // retail 8266DDC0
extern cDebugLog* g_pDebugLog; // retail 82DE27E4
void DebugLogCategory(cDebugLog* pLog, int nCategory);       // retail 823C49A0 PROVISIONAL name
extern DWORD g_bNetworkMaster;                                // retail 82DE3EA8

// retail 823C49A0
void DebugLogCategory(cDebugLog* pLog, int nCategory)
{
    pLog->m_nCategory = static_cast<unsigned char>(nCategory);
    if (g_pUnknown82DE3EA0)
        g_pUnknown82DE3EA0[0xD] = 1;
    int nState = pLog->m_nState;
    if (nState == 2 || nState == 4 || nState == 0xD || nState == 0xE || nState == 0xF)
        pLog->m_bPending = 1;
    sub_8266DDC0(XUIFE_SingletonInstance_823C6640(), nCategory);
}

class cSyncManager
{
public:
    BOOL ReceiveControlData(const BYTE* pData); // retail 8246BCC0

    // Per message type, each given the master flag; names are the type numbers.
    static void ReceiveType25(DWORD bMaster, const BYTE* pData); // retail 8246B5C0
    static void ReceiveType26(DWORD bMaster, const BYTE* pData); // retail 8246B738
    static void ReceiveType27(DWORD bMaster, const BYTE* pData); // retail 8246B890
    static void ReceiveType28(DWORD bMaster, const BYTE* pData); // retail 8246BB50
};

BOOL cSyncManager::ReceiveControlData(const BYTE* pData)
{
    DWORD bMaster = g_bNetworkMaster;
    if (pData[1] != pData[0])
    {
        DebugLogCategory(g_pDebugLog, 5);
        return FALSE;
    }
    switch (pData[1])
    {
    case 25:
        ReceiveType25(bMaster, pData);
        return TRUE;
    case 26:
        ReceiveType26(bMaster, pData);
        return TRUE;
    case 27:
        ReceiveType27(bMaster, pData);
        return TRUE;
    case 28:
        ReceiveType28(bMaster, pData);
        return TRUE;
    }
    DebugLogCategory(g_pDebugLog, 5);
    return TRUE;
}

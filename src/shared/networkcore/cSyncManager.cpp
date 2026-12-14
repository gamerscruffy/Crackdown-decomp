// networkcore\cSyncManager.cpp (path from the assert strings). Only ReceiveControlData is written; the callee and
// global names are PROVISIONAL.
#include "cNetCommManager.h"

class cDebugLog;
extern cDebugLog* g_pDebugLog; // retail 82DE27E4
extern void DebugLogCategory(cDebugLog* pLog, int nCategory); // retail 823C49A0 PROVISIONAL name
extern DWORD g_bNetworkMaster;                                // retail 82DE3EA8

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

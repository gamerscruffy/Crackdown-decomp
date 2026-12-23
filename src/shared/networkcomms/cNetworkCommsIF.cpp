// z:\rtw\depts\prog\libraries\shared\networkcomms\cNetworkCommsIF.cpp (raw-offset pass; classes not modelled)
#include "fundamental/Memory.h"
#include "fundamental/result.h"
#include <xtl.h>
#include "fundamental/cThread.h"

// stand-in for the 0x128-byte comms object held in 82DE3E98 (PROVISIONAL)
class cStandInComms
{
public:
    cStandInComms() : m_n80(0), m_n84(0), m_n88(0), m_nF4(0), m_nF8(0), m_nFC(0), m_n100(0) {}
    Fun_Runtime::RetVal Init(int nUnknown, void* pUnknown, int nUnknown2); // retail 824613C8

    char m_Unknown00[0x80];
    int m_n80;
    int m_n84;
    int m_n88;
    char m_Unknown8C[0xF4 - 0x8C];
    int m_nF4;
    int m_nF8;
    int m_nFC;
    int m_n100;
    char m_Unknown104[0x128 - 0x104];
};

struct sStandInSession
{
    char m_Unknown00[4];
    bool m_bUnknown04;
    char m_Unknown05[0xB - 0x05];
    bool m_bCommsOk;
    bool m_bComms;
    char m_Unknown0D[0x14 - 0x0D];
    int m_nState;
};

extern sStandInSession* g_p82DE3EA0;
extern cStandInComms* g_p82DE3E98;

extern unsigned int g_uCommsDefault_82DE25DC;  // retail 82DE25DC
extern unsigned int g_uCommsAlt_82DE25E0;      // retail 82DE25E0
extern void sub_82B672E4(void* pLock);         // retail 82B672E4 (lock init)
extern int sub_82929518(void* pArg);           // retail 82929518
extern int sub_829297B0();                     // retail 829297B0
extern int* CWNet_CreateBroadcastSocket_82462AD0(int* pResult, char* pThis);
extern int CWNet_WorkerLoop_82461340();        // retail 82461340
extern int g_CWNetSockets_82D98EE8[2];         // retail 82D98EE8
extern unsigned char g_bThreaded_82BAA3A1;     // retail 82BAA3A1
extern char* g_pCWNetGlobal_82D98EF4;          // retail 82D98EF4
extern Fun_Runtime::RetVal g_CommsOk_8308DE8C; // retail 8308DE8C
extern Fun_Runtime::RetVal g_CommsFailed_82C62484; // retail 82C62484

// retail 824613C8: sets up the comms object (the global one is used rather than this) and, when threaded, starts the "Sockets" worker.
// ORIGINAL QUIRK: the object is re-read from g_p82DE3E98 instead of using this.
Fun_Runtime::RetVal cStandInComms::Init(int nUnknown, void* pUnknown, int nUnknown2)
{
    char* p = reinterpret_cast<char*>(g_p82DE3E98);
    bool bFlag = (nUnknown2 & 0xFF) != 0; // retail r6; only its low byte is used
    p[0x10] = 1;
    *reinterpret_cast<unsigned int*>(p) = g_uCommsDefault_82DE25DC;
    if (!bFlag)
        *reinterpret_cast<unsigned int*>(p) = g_uCommsAlt_82DE25E0;
    sub_82B672E4(p + 0x108);
    p[4] = 1;
    p[0xB] = 1;
    p[5] = static_cast<char>(nUnknown2);
    p[6] = 0;
    *reinterpret_cast<int*>(p + 0x104) = -1;
    p[7] = 0;
    p[8] = 0;
    p[0xA] = 0;
    *reinterpret_cast<int*>(p + 0x7C) = -1;
    *reinterpret_cast<int*>(p + 0x78) = -1;
    p[0xC] = 0;
    p[0xD] = 0;
    p[0xE] = 0;
    p[0xF] = 0;
    *reinterpret_cast<int*>(p + 0xF4) = 0;
    *reinterpret_cast<int*>(p + 0xF8) = 0;
    *reinterpret_cast<int*>(p + 0x88) = 0;
    *reinterpret_cast<int*>(p + 0x100) = 0;
    *reinterpret_cast<int*>(p + 0x80) = 0;
    p[9] = 0;
    bool bFound = false;
    int nRes;
    do
    {
        nRes = sub_82929518(p + 0xC4);
        if (nRes != 0)
            bFound = true;
        if (nRes == 1)
            return g_CommsFailed_82C62484;
    } while (!bFound);
    if (p[0x10] != 0 && p[5] == 0)
    {
        int aTemp[1];
        CWNet_CreateBroadcastSocket_82462AD0(aTemp, p);
    }
    g_CWNetSockets_82D98EE8[0] = sub_829297B0();
    g_CWNetSockets_82D98EE8[1] = sub_829297B0();
    if (g_bThreaded_82BAA3A1 == 0)
        return g_CommsOk_8308DE8C;
    Fun_Runtime::cThread* pThread = Fun_Runtime::cThreadManager::CreateThread(L"Sockets", reinterpret_cast<LPTHREAD_START_ROUTINE>(CWNet_WorkerLoop_82461340), 0, true);
    *reinterpret_cast<Fun_Runtime::cThread**>(p + 0x80) = pThread;
    g_pCWNetGlobal_82D98EF4[0xE] = 1;
    void* hThread = *reinterpret_cast<void**>(reinterpret_cast<char*>(*reinterpret_cast<Fun_Runtime::cThread**>(p + 0x80)) + 4);
    XSetThreadProcessor(hThread, 1);
    ResumeThread(*reinterpret_cast<void**>(reinterpret_cast<char*>(*reinterpret_cast<Fun_Runtime::cThread**>(p + 0x80)) + 4));
    if (*reinterpret_cast<int*>(p + 0x80) == 0)
        return g_CommsFailed_82C62484;
    p[9] = 1;
    g_pCWNetGlobal_82D98EF4[6] = 1;
    return g_CommsOk_8308DE8C;
}

// retail 82460C88: PROVISIONAL name
void cNetworkCommsIF_StartComms_82460C88(Fun_Runtime::RetVal* pResult, int nState, bool bComms, void* pUnknown)
{
    sStandInSession* pSession = g_p82DE3EA0;
    pSession->m_nState = nState;
    pSession->m_bUnknown04 = true;
    pSession->m_bComms = bComms;
    if (bComms)
    {
        cStandInComms* pComms = new((eMemType)0x3d, __FILE__, 0x50) cStandInComms;
        g_p82DE3E98 = pComms;
        *pResult = pComms->Init(1, pUnknown, 1);
    }
    pSession->m_bCommsOk = pResult->IsOK();
}

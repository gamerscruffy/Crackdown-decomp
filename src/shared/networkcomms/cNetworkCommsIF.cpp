// z:\rtw\depts\prog\libraries\shared\networkcomms\cNetworkCommsIF.cpp (raw-offset pass; classes not modelled)
#include "fundamental/Memory.h"
#include "fundamental/result.h"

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

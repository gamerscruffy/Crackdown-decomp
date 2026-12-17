// Display device start-up. Only Device::Start is written; the name is from its failure message, the file name and
// every callee and type name are PROVISIONAL.
#include <xtl.h>

extern void DevicePrint(const char* szMessage); // retail 82299000

// PROVISIONAL names: the display settings, only the dimensions being identified (by the video modes chosen).
struct sDeviceParams
{
    int m_nWidth;        // +0x00
    int m_nHeight;       // +0x04
    DWORD m_nFormat;     // +0x08
    int m_nFrontWidth;   // +0x0C
    int m_nFrontHeight;  // +0x10
    DWORD m_nFormat14;   // +0x14
    DWORD m_nUnknown18;  // +0x18
    DWORD m_nUnknown1C;  // +0x1C
    DWORD m_nUnknown20;  // +0x20
    DWORD m_nFormat24;   // +0x24
    DWORD m_nUnknown28;  // +0x28
    DWORD m_nRefreshRate; // +0x2C
    DWORD m_nUnknown30;  // +0x30
    DWORD m_aUnknown34[4]; // +0x34
    DWORD m_aUnknown44[7]; // +0x44
};

extern DWORD SKCoreStart(void* pMemoryFuncs);             // retail 82AA9BA8
DWORD GraphicsInitialize();                              // retail 829306B8
void GraphicsParamsInit(sDeviceParams* pParams, int nMode);    // retail 8292FCD0
DWORD SKGraphicsPreStart(sDeviceParams* pParams);        // retail 8294D998
DWORD SKGraphicsStart(sDeviceParams* pParams);           // retail 8294D7C0

extern void SKGraphicsStop();    // retail 829301A0
extern void* SKGraphicsPostStop();
extern void GraphicsShutdown();  // retail 82930840
extern DWORD SKCoreStop();       // retail 82AA9C48

struct sDeviceGlobals
{
    int m_nUnknown00;  // +0x00
    D3DDevice* m_pDevice; // +0x04
    BYTE m_Unknown08[0xA4 - 8];
    int m_nUnknownA4;  // +0xA4
    int m_nUnknownA8;  // +0xA8
    BYTE m_UnknownAC[4];
    LARGE_INTEGER m_liStartTime; // +0xB0 PROVISIONAL name
    sDeviceParams m_Params; // +0xB8
};
extern sDeviceGlobals g_Device; // retail 82D07F98

extern DWORD GraphicsAttach();                            // retail 8292FFF0
extern void GraphicsSetParams(sDeviceParams* pParams);    // retail 82930158
DWORD GraphicsOpenWithParams(sDeviceParams* pParams);       // retail 82930930

extern DWORD g_nUnknown82D07F84; // retail 82D07F84 PROVISIONAL name: picks the second surface format
extern int g_i_82D07F88;         // retail 82D07F88: set once the display settings are filled in

// PROVISIONAL names: two 64-byte blocks the device globals point at, and the initialisation steps of the open.
extern unsigned char g_Unknown82D07F00[0x40]; // retail 82D07F00
extern unsigned char g_Unknown82D07F40[0x40]; // retail 82D07F40
extern void* g_pUnknown82D07F8C;              // retail 82D07F8C
extern void* g_pUnknown82D07F90;              // retail 82D07F90
extern int Linear_8292FEE0(int pPresent, int pParams); // retail 8292FEE0: fills the present parameters
extern void sub_82930338();                   // retail 82930338
extern int Wrapper_8293F938();                // retail 8293F938
extern void sub_8293F728();                   // retail 8293F728
extern void sub_82933240();                   // retail 82933240

// retail 82930930 (PROVISIONAL name): creates the device from the settings.
DWORD GraphicsOpenWithParams(sDeviceParams* pParams)
{
    D3DPRESENT_PARAMETERS present;
    g_pUnknown82D07F8C = g_Unknown82D07F40;
    g_pUnknown82D07F90 = g_Unknown82D07F00;
    Linear_8292FEE0(reinterpret_cast<int>(&present), reinterpret_cast<int>(pParams));
    if (Direct3D_CreateDevice(0, D3DDEVTYPE_HAL, 0, pParams->m_nUnknown18, &present, &g_Device.m_pDevice) != 0)
        return 0;
    sub_82930338();
    Wrapper_8293F938();
    sub_8293F728();
    sub_82933240();
    g_i_82D07F88 = 2;
    g_Device.m_nUnknownA4 = 0;
    g_Device.m_nUnknownA8 = 0;
    QueryPerformanceCounter(&g_Device.m_liStartTime);
    return 1;
}

// retail 8292FCD0 (PROVISIONAL name): the display settings for a chosen video mode; 6 follows the console's.
__declspec(noinline) void GraphicsParamsInit(sDeviceParams* pParams, int nMode)
{
    pParams->m_nFormat = 0x18280186;
    pParams->m_nUnknown1C = 0;
    pParams->m_nFormat14 = 0x28280106;
    pParams->m_nUnknown18 = 1;
    pParams->m_nUnknown20 = 1;
    pParams->m_nFormat24 = g_nUnknown82D07F84 ? 0x1A220197 : 0x2D200196;
    pParams->m_nUnknown30 = 1;
    pParams->m_nUnknown28 = 0;
    memset(pParams->m_aUnknown34, 0, sizeof(pParams->m_aUnknown34));

    switch (nMode)
    {
    case 6:
    {
        XVIDEO_MODE mode;
        XGetVideoMode(&mode);
        if (mode.dwDisplayHeight == 1080 && mode.fIsInterlaced)
        {
            pParams->m_nHeight = 1080;
            pParams->m_nFrontHeight = 1080;
            pParams->m_nWidth = 1920;
            pParams->m_nFrontWidth = 1920;
            pParams->m_nRefreshRate = 60;
        }
        else if (mode.dwDisplayHeight == 720 && !mode.fIsInterlaced)
        {
            pParams->m_nHeight = 720;
            pParams->m_nFrontHeight = 720;
            pParams->m_nWidth = 1280;
            pParams->m_nFrontWidth = 1280;
            pParams->m_nRefreshRate = 60;
        }
        else
        {
            pParams->m_nWidth = 640;
            pParams->m_nFrontWidth = 640;
            pParams->m_nHeight = 480;
            pParams->m_nFrontHeight = 480;
            pParams->m_nRefreshRate = 60;
        }
        break;
    }
    case 3:
        pParams->m_nWidth = 720;
        pParams->m_nHeight = 480;
        pParams->m_nFrontWidth = 720;
        pParams->m_nFrontHeight = 480;
        pParams->m_nRefreshRate = 60;
        break;
    case 0:
    case 2:
        pParams->m_nWidth = 640;
        pParams->m_nHeight = 480;
        pParams->m_nFrontWidth = 640;
        pParams->m_nFrontHeight = 480;
        pParams->m_nRefreshRate = 60;
        break;
    case 1:
        pParams->m_nWidth = 640;
        pParams->m_nHeight = 576;
        pParams->m_nFrontWidth = 640;
        pParams->m_nFrontHeight = 576;
        pParams->m_nRefreshRate = 50;
        break;
    case 4:
    case 5:
        pParams->m_nFrontHeight = 720;
        pParams->m_nFrontWidth = 1280;
        pParams->m_nHeight = 720;
        pParams->m_nWidth = 1280;
        pParams->m_nRefreshRate = 60;
        break;
    }
    memset(pParams->m_aUnknown44, 0, sizeof(pParams->m_aUnknown44));
}

// retail 829306B8 (PROVISIONAL name): fills in the default display settings for the console's video mode.
DWORD GraphicsInitialize()
{
    memset(&g_Device, 0, sizeof(g_Device));

    sDeviceParams& params = g_Device.m_Params;
    g_Device.m_nUnknown00 = 1;
    params.m_nFormat = 0x18280186;
    params.m_nFormat14 = 0x28280106;
    params.m_nUnknown18 = 1;
    params.m_nUnknown1C = 0;
    params.m_nUnknown20 = 1;
    params.m_nFormat24 = g_nUnknown82D07F84 ? 0x1A220197 : 0x2D200196;
    params.m_nUnknown30 = 1;
    params.m_nUnknown28 = 0;
    memset(params.m_aUnknown34, 0, sizeof(params.m_aUnknown34));

    XVIDEO_MODE mode;
    XGetVideoMode(&mode);
    if (mode.dwDisplayHeight == 1080 && mode.fIsInterlaced)
    {
        params.m_nWidth = 1920;
        params.m_nHeight = 1080;
        params.m_nFrontWidth = 1920;
        params.m_nFrontHeight = 1080;
    }
    else if (mode.dwDisplayHeight == 720 && !mode.fIsInterlaced)
    {
        params.m_nWidth = 1280;
        params.m_nHeight = 720;
        params.m_nFrontWidth = 1280;
        params.m_nFrontHeight = 720;
    }
    else
    {
        params.m_nWidth = 640;
        params.m_nHeight = 480;
        params.m_nFrontWidth = 640;
        params.m_nFrontHeight = 480;
    }
    params.m_nRefreshRate = 60;
    memset(params.m_aUnknown44, 0, sizeof(params.m_aUnknown44));
    g_i_82D07F88 = 1;
    return TRUE;
}

namespace Device
{

BOOL Start(void* pMemoryFuncs) // retail 8294D828
{
    // ORIGINAL BUG: a failed core start is reported but start-up carries on.
    if (!SKCoreStart(pMemoryFuncs))
        DevicePrint("SKCoreStart Failed.");
    if (!GraphicsInitialize())
    {
        DevicePrint("GraphicsInitialize Failed.");
        return FALSE;
    }
    sDeviceParams params;
    GraphicsParamsInit(&params, 4);
    if (!SKGraphicsPreStart(&params))
    {
        DevicePrint("SKGraphicsPreStart Failed.");
        return FALSE;
    }
    if (!SKGraphicsStart(&params))
    {
        DevicePrint("Device::Start Failed.");
        return FALSE;
    }
    DevicePrint("RwgCore modules started successfully.");
    return TRUE;
}

BOOL Stop() // retail 8294D908; PROVISIONAL name, the counterpart of Start
{
    SKGraphicsStop();
    if (!SKGraphicsPostStop())
    {
        DevicePrint("SKGraphicsPostStop Failed.");
        return FALSE;
    }
    GraphicsShutdown();
    DevicePrint("RwgCore modules stopped successfully.");
    if (!SKCoreStop())
    {
        DevicePrint("SKCoreStop Failed.");
        return FALSE;
    }
    return TRUE;
}

} // namespace Device

DWORD SKGraphicsStart(sDeviceParams* pParams) // retail 8294D7C0
{
    DWORD bResult = GraphicsAttach();
    if (bResult)
    {
        memcpy(&g_Device.m_Params, pParams, sizeof(sDeviceParams));
        GraphicsSetParams(&g_Device.m_Params);
        bResult = GraphicsOpenWithParams(&g_Device.m_Params);
    }
    return bResult;
}

__declspec(noinline) DWORD SKGraphicsPreStart(sDeviceParams* pParams) // retail 8294D998
{
    pParams->m_nUnknown30 = 0x80000000;
    pParams->m_nUnknown28 = 0;
    return TRUE;
}

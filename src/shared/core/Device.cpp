// Display device start-up. Only Device::Start is written; the name is from its failure message, the file name and
// every callee and type name are PROVISIONAL.
#include <xtl.h>

extern void DevicePrint(const char* szMessage); // retail 82299000

struct sDeviceParams
{
    BYTE m_Unknown00[0x60];
};

extern DWORD SKCoreStart(void* pMemoryFuncs);             // retail 82AA9BA8
extern void* GraphicsInitialize();                       // retail 829306B8
extern void GraphicsParamsInit(sDeviceParams* pParams, int nMode); // retail 8292FCD0
DWORD SKGraphicsPreStart(sDeviceParams* pParams);        // retail 8294D998
DWORD SKGraphicsStart(sDeviceParams* pParams);           // retail 8294D7C0

extern void SKGraphicsStop();    // retail 829301A0
extern void* SKGraphicsPostStop();
extern void GraphicsShutdown();  // retail 82930840
extern DWORD SKCoreStop();       // retail 82AA9C48

struct sDeviceGlobals
{
    BYTE m_Unknown00[0xB8];
    sDeviceParams m_Params; // +0xB8
};
extern sDeviceGlobals g_Device; // retail 82D07F98

extern DWORD GraphicsAttach();                            // retail 8292FFF0
extern void GraphicsSetParams(sDeviceParams* pParams);    // retail 82930158
extern DWORD GraphicsOpenWithParams(sDeviceParams* pParams); // retail 82930930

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
    *(int*)&pParams->m_Unknown00[0x30] = 0x80000000;
    *(int*)&pParams->m_Unknown00[0x28] = 0;
    return TRUE;
}

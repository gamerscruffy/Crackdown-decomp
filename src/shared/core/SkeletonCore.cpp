// RenderWare core start-up and shut-down, the other TU behind Device::Start/Stop. The SK names come from the
// failure messages; the file name, callee and type names are PROVISIONAL.
#include <xtl.h>

extern void DevicePrint(const char* szMessage); // retail 82299000

struct sCoreEngine
{
    void* m_pUnknown00;
};
extern sCoreEngine g_CoreEngine; // retail 82D2BCE0

struct sSkeletonPair
{
    DWORD m_First;
    DWORD m_Second;
    void Clear() { m_First = 0; m_Second = 0; }
};

struct sSkeletonHardware
{
    BYTE m_Unknown00[0x40];
    sSkeletonPair m_Unknown40;
    DWORD m_Unknown48;
    LARGE_INTEGER m_TicksPerMillisecond; // +0x50
};
extern sSkeletonHardware g_SkeletonHardware; // retail 82D1AE68

DWORD SKHWInit(); // retail 8294D6A0
// PROVISIONAL names: the default pool of 0x800 two-word blocks and the descriptor CoreOpen is given.
struct sCoreBlock
{
    DWORD m_Unknown00;
    DWORD m_Unknown04;
    sCoreBlock() : m_Unknown00(0), m_Unknown04(0) {}
};
struct sCoreBlockRange
{
    DWORD m_Unknown00;
    DWORD m_Unknown04;
};
extern sCoreBlockRange CoreMakeBlockRange(sCoreBlock* pBlocks, int nCount); // retail 8292E068
struct sCoreMemoryFuncs
{
    sCoreBlockRange m_Range;
    void* m_Unknown08;
    sCoreMemoryFuncs(sCoreBlock* pBlocks, int nCount) : m_Range(CoreMakeBlockRange(pBlocks, nCount)), m_Unknown08(0) {}
};

// retail 8292E2C8
void* CoreDefaultMemoryFuncs()
{
    static sCoreBlock s_aBlocks[0x800];
    static sCoreMemoryFuncs s_Funcs(s_aBlocks, 0x800);
    return &s_Funcs;
}
extern void CoreOpen(sCoreEngine* pEngine, int nArenaSize, void* pMemoryFuncs); // retail 8292F228
extern void CoreClose();                 // retail 8292F420
DWORD SKHWTerm(); // retail 8294D738

DWORD SKCoreStart(void* pMemoryFuncs) // retail 82AA9BA8
{
    if (!SKHWInit())
    {
        DevicePrint("SKHWInit Failed.");
        return 0;
    }
    if (!pMemoryFuncs)
        CoreOpen(&g_CoreEngine, 0x4000, CoreDefaultMemoryFuncs());
    else
        CoreOpen(&g_CoreEngine, 0x4000, pMemoryFuncs);
    DevicePrint("RwCore modules started successfully.");
    return 1;
}

DWORD SKCoreStop() // retail 82AA9C48
{
    CoreClose();
    if (!SKHWTerm())
    {
        DevicePrint("SKHWTerm Failed.");
        return 0;
    }
    DevicePrint("RwCore modules stopped successfully.");
    return 1;
}

#pragma function(memset)

__declspec(noinline) DWORD SKHWInit() // retail 8294D6A0
{
    QueryPerformanceFrequency(&g_SkeletonHardware.m_TicksPerMillisecond);
    LARGE_INTEGER nMillisecondsPerSecond;
    nMillisecondsPerSecond.HighPart = 0;
    nMillisecondsPerSecond.LowPart = 1000;
    g_SkeletonHardware.m_Unknown48 = 0;
    g_SkeletonHardware.m_TicksPerMillisecond.QuadPart /= nMillisecondsPerSecond.QuadPart;
    memset(&g_SkeletonHardware, 0, 0x40);
    g_SkeletonHardware.m_Unknown40.Clear();
    return 1;
}

__declspec(noinline) DWORD SKHWTerm() // retail 8294D738
{
    g_SkeletonHardware.m_Unknown48 = 0;
    memset(&g_SkeletonHardware, 0, 0x40);
    return 1;
}

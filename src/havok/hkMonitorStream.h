#pragma once
#include <ppcintrinsics.h>

// hkMonitorStream timer commands (Havok 4.x).
struct hkMonitorStreamTls
{
    char* m_pStart;
    unsigned int* m_pCursor;
    unsigned int* m_pEnd;
};

extern __declspec(thread) hkMonitorStreamTls t_monitorStream; // hkMonitorStream thread-local
extern unsigned long long* g_pUnknown82BA1BE8;          // retail 82BA1BE8 (pointer to the 64-bit value stamped into timer commands)

static __forceinline bool hkMonitorStream_HasRoom()
{
    return t_monitorStream.m_pCursor < t_monitorStream.m_pEnd;
}

static __forceinline void hkMonitorStream_AddTimerCommand(const char* pName)
{
    if (hkMonitorStream_HasRoom())
    {
        unsigned int* pCmd = t_monitorStream.m_pCursor;
        pCmd[0] = (unsigned int)pName;
        pCmd[1] = (unsigned int)__mftb();
        pCmd[2] = (unsigned int)(*g_pUnknown82BA1BE8 >> 32);
        t_monitorStream.m_pCursor = pCmd + 3;
    }
}

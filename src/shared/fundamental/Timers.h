// z:\rtw\depts\prog\libraries\shared\fundamental\Timers.h (Timers.cpp is a real source file in the
// 2006/2007 Release builds). Performance-counter timer (Burn: Fun_Runtime::cTimer). Only Init is
// decompiled (inlined into FundamentalInit); the statics' definitions belong to Timers.cpp.
#ifndef TIMERS_H
#define TIMERS_H

#include <xtl.h>

namespace Fun_Runtime
{

class cTimer
{
public:
    // Burn's name. Inlined into FundamentalInit (retail 82377278). The unsigned 64-bit to float conversion
    // goes through the CRT helper 82AC2BB0 (to double), then frsp.
    static void Init()
    {
        LARGE_INTEGER freq;
        QueryPerformanceFrequency(&freq); // retail 827438C0
        m_TimerFreq = freq.QuadPart;
        m_fInvTimerFreq = 1.0f / (float)m_TimerFreq;
    }

    // Burn's names (Fun_Runtime::cTimer). Inlined in retail: GetTicks is a bare QueryPerformanceCounter
    // (retail 827438A0), Ticks2Secs converts through the CRT helper 82AC2BB0 and multiplies by m_fInvTimerFreq.
    static unsigned __int64 GetTicks()
    {
        LARGE_INTEGER ticks;
        QueryPerformanceCounter(&ticks);
        return ticks.QuadPart;
    }
    static float Ticks2Secs(unsigned __int64 nTicks)
    {
        return (float)nTicks * m_fInvTimerFreq;
    }
    static unsigned __int64 GetTimerFreq() { return m_TimerFreq; } // PROVISIONAL name

private:
    static unsigned __int64 m_TimerFreq;         // retail 82DE2668
    static float m_fInvTimerFreq;                // retail 82DE2670 (stfs: float in retail, double in Burn)
};

} // namespace Fun_Runtime

#endif // TIMERS_H

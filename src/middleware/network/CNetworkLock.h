// Network middleware: the logging critical section shared by the managers.
#pragma once
#include <xtl.h>

// retail 8294EF18: level, category, printf format. PROVISIONAL name.
extern void NetworkLog(int nLevel, const char* szCategory, const char* szFormat, ...);

// PROVISIONAL name: a logging critical section (82AA33B8..82AA3490).
class CNetworkLock
{
public:
    void Enter(const char* szCaller);    // retail 82AA33B8
    __declspec(noinline) BOOL TryEnter(const char* szCaller); // retail 82AA3410
    __declspec(noinline) void Leave(const char* szCaller); // retail 82AA3490

    DWORD m_Unknown00[3];
    const char* m_szCategory; // +0x0C
    DWORD m_Unknown10;
    CRITICAL_SECTION m_Section; // +0x14
    const char* m_szName;       // +0x30
};

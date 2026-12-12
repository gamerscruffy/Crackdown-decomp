// XDK static library code: the lock every XAudio API wrapper takes.
#pragma once

typedef unsigned long DWORD;

extern "C"
{
void RtlEnterCriticalSection(void* pCriticalSection); // retail 82B672C4 (xboxkrnl import)
void RtlLeaveCriticalSection(void* pCriticalSection); // retail 82B672D4 (xboxkrnl import)
}

struct XAUDIO_LOCK
{
    DWORD dwUnknown;
    unsigned char CriticalSection[0x1C];
};

extern XAUDIO_LOCK g_XAudioLock;

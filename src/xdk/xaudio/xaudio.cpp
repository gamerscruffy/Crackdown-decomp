// XDK static library code: XAudio engine wrappers.
#include "xaudiolock.h"

// PROVISIONAL layout: only the parts of the engine object these wrappers use.
struct IXAudioMasteringVoice;

struct CXAudioEngine
{
    virtual void Function0();
    virtual void Function1();
    virtual long ShutDown(); // slot 2, PROVISIONAL name
    unsigned char m_Unknown04[0x40 - 0x4];
    IXAudioMasteringVoice* m_pMasteringVoice;
};

extern CXAudioEngine* g_pXAudioEngine; // retail 82D2AF50

namespace XAUDIO
{
struct CSourceVoice
{
    static long CreateObject(const void* pSourceVoiceInit, void* pAllocator, CSourceVoice** ppVoice);
};

struct CSubmixVoice
{
    static long CreateObject(const void* pSubmixVoiceInit, void* pAllocator, CSubmixVoice** ppVoice);
};
}

// retail 82A49F28
extern "C" long XAudioShutDown()
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    if (g_pXAudioEngine == 0)
    {
        RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
        return 0;
    }
    long result = g_pXAudioEngine->ShutDown();
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49FA8
extern "C" long XAudioGetMasteringVoice(IXAudioMasteringVoice** ppVoice)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    if (g_pXAudioEngine == 0 || g_pXAudioEngine->m_pMasteringVoice == 0)
    {
        RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
        return 0x80004005;
    }
    *ppVoice = g_pXAudioEngine->m_pMasteringVoice;
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return 0;
}

// retail 82A4A030
extern "C" long XAudioCreateSourceVoice(const void* pSourceVoiceInit, XAUDIO::CSourceVoice** ppVoice)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    XAUDIO::CSourceVoice* pVoice;
    long result = XAUDIO::CSourceVoice::CreateObject(pSourceVoiceInit, 0, &pVoice);
    if (result >= 0)
        *ppVoice = pVoice;
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A4A090
extern "C" long XAudioCreateSubmixVoice(const void* pSubmixVoiceInit, XAUDIO::CSubmixVoice** ppVoice)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    XAUDIO::CSubmixVoice* pVoice;
    long result = XAUDIO::CSubmixVoice::CreateObject(pSubmixVoiceInit, 0, &pVoice);
    if (result >= 0)
        *ppVoice = pVoice;
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

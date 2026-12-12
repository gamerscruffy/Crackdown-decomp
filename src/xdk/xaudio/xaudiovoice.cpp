// XDK static library code: XAudio voice calls, serialised by the library's critical section. The XDK supplied with the
// project has no Xbox headers. PROVISIONAL names for the interfaces' layout, the lock and UpdateVolume.
typedef unsigned long DWORD;

#include "xaudiolock.h"

XAUDIO_LOCK g_XAudioLock; // retail 82BA2FCC

struct IXAudioVoice
{
    virtual long Unknown00() = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long Unknown0C() = 0;
    virtual long Unknown10() = 0;
    virtual long Unknown14() = 0;
    virtual long SetEffectState(DWORD dwEffect, DWORD dwState) = 0;
    virtual long GetEffectParam(DWORD dwEffect, DWORD dwParam, void* pValue, DWORD cbValue) = 0;
    virtual long SetEffectParam(DWORD dwEffect, DWORD dwParam, const void* pValue, DWORD cbValue) = 0;
    virtual long SetVoiceOutput(const void* pOutput) = 0;
    virtual long SetVoiceOutputVolume(const void* pVolume) = 0;
    virtual long Unknown2C() = 0;
    virtual long GetVoiceState(void* pState) = 0;
};

struct IXAudioSourceStream
{
    virtual long Unknown00() = 0;
    virtual long Unknown04() = 0;
    virtual long Unknown08() = 0;
    virtual long Unknown0C() = 0;
    virtual long Unknown10() = 0;
    virtual long Unknown14() = 0;
    virtual long Unknown18() = 0;
    virtual long SubmitPacket(const void* pPacket, void* pContext) = 0;
    virtual long Unknown20() = 0;
    virtual long SubmitSourceBuffer(const void* pBuffer, void* pContext) = 0;
    virtual long Unknown28() = 0;
    virtual long Unknown2C() = 0;
    virtual long Unknown30() = 0;
    virtual long Unknown34() = 0;
    virtual long Unknown38() = 0;
    virtual long Unknown3C() = 0;
    virtual long SetPacketPosition(DWORD dwPosition) = 0;
    virtual long Unknown44() = 0;
    virtual long SetPacketLoopCount(DWORD dwCount) = 0;
    virtual long Unknown4C() = 0;
    virtual long Unknown50() = 0;
    virtual long Unknown54() = 0;
    virtual long Unknown58() = 0;
    virtual long Unknown5C() = 0;
    virtual long SetPitch(float fPitch) = 0;
    virtual long Unknown64() = 0;
    virtual long SetFrequencyScale(float fScale) = 0;
};

struct IXAudioSourceVoice
{
    virtual long Unknown00() = 0;
    virtual long Unknown04() = 0;
    virtual long Unknown08() = 0;
    virtual long Unknown0C() = 0;
    virtual long Unknown10() = 0;
    virtual long Unknown14() = 0;
    virtual long Unknown18() = 0;
    virtual long Unknown1C() = 0;
    virtual long Unknown20() = 0;
    virtual long Unknown24() = 0;
    virtual long Unknown28() = 0;
    virtual long Unknown2C() = 0;
    virtual long Unknown30() = 0;
    virtual long Unknown34() = 0;
    virtual long Unknown38() = 0;
    virtual long Stop(DWORD dwFlags) = 0;
    virtual long Unknown40() = 0;
    virtual long Unknown44() = 0;
    virtual long Unknown48() = 0;
    virtual long Unknown4C() = 0;
    virtual long Unknown50() = 0;
    virtual long Unknown54() = 0;
    virtual long Unknown58() = 0;
    virtual long UpdateVolume() = 0;

    unsigned char m_Unknown04[0x4C - 0x4];
    IXAudioSourceStream* m_pStream;
    unsigned char m_Unknown50[0x8C - 0x50];
    float m_fVolume;
};

struct IXAudioSubmixVoice
{
    virtual long Unknown00() = 0;
    virtual long Unknown04() = 0;
    virtual long Unknown08() = 0;
    virtual long Unknown0C() = 0;
    virtual long Unknown10() = 0;
    virtual long Unknown14() = 0;
    virtual long Unknown18() = 0;
    virtual long Unknown1C() = 0;
    virtual long Unknown20() = 0;
    virtual long Unknown24() = 0;
    virtual long Unknown28() = 0;
    virtual long Unknown2C() = 0;
    virtual long Unknown30() = 0;
    virtual long Unknown34() = 0;
    virtual long Unknown38() = 0;
    virtual long Unknown3C() = 0;
    virtual long Unknown40() = 0;
    virtual long Unknown44() = 0;
    virtual long Unknown48() = 0;
    virtual long Unknown4C() = 0;
    virtual long Unknown50() = 0;
    virtual long Unknown54() = 0;
    virtual long SetVoiceFormat(const void* pFormat, DWORD dwFlags) = 0;
};

// retail 82A49648
extern "C" unsigned long XAudioVoice_AddRef(IXAudioVoice* pVoice)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    unsigned long result = pVoice->AddRef();
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A496B0
extern "C" unsigned long XAudioVoice_Release(IXAudioVoice* pVoice)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    unsigned long result = pVoice->Release();
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49718
extern "C" long XAudioVoice_SetEffectState(IXAudioVoice* pVoice, DWORD dwEffect, DWORD dwState)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->SetEffectState(dwEffect, dwState);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49778
extern "C" long XAudioVoice_GetEffectParam(IXAudioVoice* pVoice, DWORD dwEffect, DWORD dwParam, void* pValue, DWORD cbValue)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->GetEffectParam(dwEffect, dwParam, pValue, cbValue);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A497E8
extern "C" long XAudioVoice_SetEffectParam(IXAudioVoice* pVoice, DWORD dwEffect, DWORD dwParam, const void* pValue, DWORD cbValue)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->SetEffectParam(dwEffect, dwParam, pValue, cbValue);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49858
extern "C" long XAudioVoice_SetVoiceOutput(IXAudioVoice* pVoice, const void* pOutput)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->SetVoiceOutput(pOutput);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A498B0
extern "C" long XAudioVoice_SetVoiceOutputVolume(IXAudioVoice* pVoice, const void* pVolume)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->SetVoiceOutputVolume(pVolume);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49908
extern "C" long XAudioVoice_GetVoiceState(IXAudioVoice* pVoice, void* pState)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->GetVoiceState(pState);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49960
extern "C" long XAudioSourceVoice_SubmitPacket(IXAudioSourceVoice* pVoice, const void* pPacket, void* pContext)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->m_pStream->SubmitPacket(pPacket, pContext);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49A18
extern "C" long XAudioSourceVoice_SubmitSourceBuffer(IXAudioSourceVoice* pVoice, const void* pBuffer, void* pContext)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->m_pStream->SubmitSourceBuffer(pBuffer, pContext);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49AC0
extern "C" long XAudioSourceVoice_Stop(IXAudioSourceVoice* pVoice, DWORD dwFlags)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->Stop(dwFlags);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49BD8
extern "C" long XAudioSourceVoice_SetPacketPosition(IXAudioSourceVoice* pVoice, DWORD dwPosition)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->m_pStream->SetPacketPosition(dwPosition);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49C30
extern "C" long XAudioSourceVoice_SetPacketLoopCount(IXAudioSourceVoice* pVoice, DWORD dwCount)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->m_pStream->SetPacketLoopCount(dwCount);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49C88
extern "C" long XAudioSourceVoice_SetVolume(IXAudioSourceVoice* pVoice, float fVolume)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    pVoice->m_fVolume = fVolume;
    long result = pVoice->UpdateVolume();
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49D00
extern "C" long XAudioSourceVoice_SetPitch(IXAudioSourceVoice* pVoice, float fPitch)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->m_pStream->SetPitch(fPitch);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49D78
extern "C" long XAudioSourceVoice_SetFrequencyScale(IXAudioSourceVoice* pVoice, float fScale)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->m_pStream->SetFrequencyScale(fScale);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

// retail 82A49DF0
extern "C" long XAudioSubmixVoice_SetVoiceFormat(IXAudioSubmixVoice* pVoice, const void* pFormat, DWORD dwFlags)
{
    RtlEnterCriticalSection(g_XAudioLock.CriticalSection);
    long result = pVoice->SetVoiceFormat(pFormat, dwFlags);
    RtlLeaveCriticalSection(g_XAudioLock.CriticalSection);
    return result;
}

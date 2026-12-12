// XDK static library code: XHV voice engine calls, serialised by the engine's critical section. The XDK supplied with
// the project has no Xbox headers. PROVISIONAL names for the engine layout and the unnamed talker helpers.
typedef unsigned long DWORD;
typedef long HRESULT;
typedef unsigned __int64 XUID;

extern "C"
{
long _InterlockedDecrement(volatile long* plValue);
#pragma intrinsic(_InterlockedDecrement)

void RtlEnterCriticalSection(void* pCriticalSection);         // retail 82B672C4 (xboxkrnl import)
void RtlLeaveCriticalSection(void* pCriticalSection);         // retail 82B672D4 (xboxkrnl import)
DWORD RtlTryEnterCriticalSection(void* pCriticalSection);     // retail 82B672F4 (xboxkrnl import)
}

struct CXHVLocalTalker;
struct CXHVRemoteTalker;

struct CXHVEngine
{
    DWORD m_Unknown00;
    volatile long m_lRefCount;
    DWORD m_Unknown08;
    DWORD m_dwMaxLocalTalkers;
    unsigned char m_Unknown10[0x448 - 0x10];
    CXHVLocalTalker* m_pFreeLocalTalkers[4];
    CXHVLocalTalker* m_pLocalTalkers[4];
    unsigned char m_Unknown468[0x4F8 - 0x468];
    unsigned char m_CriticalSection[0x1C];
};

extern "C"
{
HRESULT LocalTalkerStartModes(CXHVLocalTalker* pTalker, const void* pModes, DWORD dwCount);
HRESULT LocalTalkerStopModes(CXHVLocalTalker* pTalker, const void* pModes, DWORD dwCount);
int LocalTalkerIsHeadsetPresent(CXHVLocalTalker* pTalker);                       // retail 82A8ED10
CXHVRemoteTalker* XHVEngineFindRemoteTalker(CXHVEngine* pEngine, XUID xuid);     // retail 82A8BE38
HRESULT RemoteTalkerStartModes(CXHVRemoteTalker* pTalker, const void* pModes, DWORD dwCount);
HRESULT RemoteTalkerStopModes(CXHVRemoteTalker* pTalker, const void* pModes, DWORD dwCount);
int RemoteTalkerIsTalking(CXHVRemoteTalker* pTalker);
HRESULT RemoteTalkerSetPlaybackPriority(CXHVRemoteTalker* pTalker, DWORD dwUserIndex, DWORD dwPriority); // 82A8AA58
HRESULT RemoteTalkerSubmitChatData(CXHVRemoteTalker* pTalker, const void* pData, DWORD* pcbData);
HRESULT RemoteTalkerUnregister(CXHVRemoteTalker* pTalker);
void XHVEngineDestroy(CXHVEngine* pEngine);
void LocalTalkerShutdown(CXHVLocalTalker* pTalker);                              // retail 82A8F370
HRESULT LocalTalkerGetNotificationData(CXHVLocalTalker* pTalker, DWORD dwMode, void* pData, DWORD* pcbData,
                                       DWORD* pdwPackets);
HRESULT RemoteTalkerSetEffectParam(CXHVRemoteTalker* pTalker, DWORD dwParam1, DWORD dwParam2, DWORD dwParam3,
                                   DWORD dwParam4, DWORD dwParam5);              // retail 82A8A1B0

extern const DWORD XHV_VOICECHAT_MODE;                                           // retail 8205AD18

// retail 82A8BAE0
HRESULT XHVEngineStartLocalProcessingModes(CXHVEngine* pEngine, DWORD dwUserIndex, const void* pModes, DWORD dwCount)
{
    RtlEnterCriticalSection(pEngine->m_CriticalSection);
    HRESULT hr;
    if (pEngine->m_pLocalTalkers[dwUserIndex] == 0)
        hr = 0x80070057;
    else
        hr = LocalTalkerStartModes(pEngine->m_pLocalTalkers[dwUserIndex], pModes, dwCount);
    RtlLeaveCriticalSection(pEngine->m_CriticalSection);
    return hr;
}

// retail 82A8BB50
HRESULT XHVEngineStopLocalProcessingModes(CXHVEngine* pEngine, DWORD dwUserIndex, const void* pModes, DWORD dwCount)
{
    RtlEnterCriticalSection(pEngine->m_CriticalSection);
    HRESULT hr;
    if (pEngine->m_pLocalTalkers[dwUserIndex] == 0)
        hr = 0x80070057;
    else
        hr = LocalTalkerStopModes(pEngine->m_pLocalTalkers[dwUserIndex], pModes, dwCount);
    RtlLeaveCriticalSection(pEngine->m_CriticalSection);
    return hr;
}

// retail 82A8BA58
HRESULT XHVEngineLock(CXHVEngine* pEngine, DWORD dwLockType)
{
    HRESULT hr = 0;
    switch (dwLockType)
    {
    case 2:
        RtlLeaveCriticalSection(pEngine->m_CriticalSection);
        break;
    case 1:
        if (RtlTryEnterCriticalSection(pEngine->m_CriticalSection) == 1)
            hr = 0;
        else
            hr = 0x80004004;
        break;
    case 0:
        RtlEnterCriticalSection(pEngine->m_CriticalSection);
        break;
    default:
        hr = 0x80070057;
        break;
    }
    return hr;
}

// retail 82A8BD28
int XHVEngineIsHeadsetPresent(CXHVEngine* pEngine, DWORD dwUserIndex)
{
    int bResult = 0;
    RtlEnterCriticalSection(pEngine->m_CriticalSection);
    if (pEngine->m_pLocalTalkers[dwUserIndex] != 0)
        bResult = LocalTalkerIsHeadsetPresent(pEngine->m_pLocalTalkers[dwUserIndex]);
    RtlLeaveCriticalSection(pEngine->m_CriticalSection);
    return bResult;
}

// retail 82A8C470
DWORD XHVEngineRelease(CXHVEngine* pEngine)
{
    DWORD lRefCount = _InterlockedDecrement(&pEngine->m_lRefCount);
    if (lRefCount == 0)
        XHVEngineDestroy(pEngine);
    return lRefCount;
}

// retail 82A8C640
HRESULT XHVEngineStartRemoteProcessingModes(CXHVEngine* pEngine, XUID xuid, const void* pModes, DWORD dwCount)
{
    RtlEnterCriticalSection(pEngine->m_CriticalSection);
    HRESULT hr;
    CXHVRemoteTalker* pTalker = XHVEngineFindRemoteTalker(pEngine, xuid);
    if (pTalker == 0)
        hr = 0x80070057;
    else
        hr = RemoteTalkerStartModes(pTalker, pModes, dwCount);
    RtlLeaveCriticalSection(pEngine->m_CriticalSection);
    return hr;
}

// retail 82A8C6B0
HRESULT XHVEngineStopRemoteProcessingModes(CXHVEngine* pEngine, XUID xuid, const void* pModes, DWORD dwCount)
{
    RtlEnterCriticalSection(pEngine->m_CriticalSection);
    HRESULT hr;
    CXHVRemoteTalker* pTalker = XHVEngineFindRemoteTalker(pEngine, xuid);
    if (pTalker == 0)
        hr = 0x80070057;
    else
        hr = RemoteTalkerStopModes(pTalker, pModes, dwCount);
    RtlLeaveCriticalSection(pEngine->m_CriticalSection);
    return hr;
}

// retail 82A8C828
HRESULT XHVEngineUnregisterRemoteTalker(CXHVEngine* pEngine, XUID xuid)
{
    RtlEnterCriticalSection(pEngine->m_CriticalSection);
    HRESULT hr;
    CXHVRemoteTalker* pTalker = XHVEngineFindRemoteTalker(pEngine, xuid);
    if (pTalker == 0)
        hr = 0x80070057;
    else
        hr = RemoteTalkerUnregister(pTalker);
    RtlLeaveCriticalSection(pEngine->m_CriticalSection);
    return hr;
}

// retail 82A8C948
int XHVEngineIsRemoteTalking(CXHVEngine* pEngine, XUID xuid)
{
    int bResult = 0;
    RtlEnterCriticalSection(pEngine->m_CriticalSection);
    CXHVRemoteTalker* pTalker = XHVEngineFindRemoteTalker(pEngine, xuid);
    if (pTalker != 0)
        bResult = RemoteTalkerIsTalking(pTalker);
    RtlLeaveCriticalSection(pEngine->m_CriticalSection);
    return bResult;
}

// retail 82A8CA90
HRESULT XHVEngineSetPlaybackPriority(CXHVEngine* pEngine, XUID xuid, DWORD dwUserIndex, DWORD dwPriority)
{
    RtlEnterCriticalSection(pEngine->m_CriticalSection);
    HRESULT hr;
    CXHVRemoteTalker* pTalker = XHVEngineFindRemoteTalker(pEngine, xuid);
    if (pTalker == 0)
        hr = 0x80070057;
    else
        hr = RemoteTalkerSetPlaybackPriority(pTalker, dwUserIndex, dwPriority);
    RtlLeaveCriticalSection(pEngine->m_CriticalSection);
    return hr;
}

// retail 82A8CB00
HRESULT XHVEngineSubmitIncomingChatData(CXHVEngine* pEngine, XUID xuid, const void* pData, DWORD* pcbData)
{
    RtlEnterCriticalSection(pEngine->m_CriticalSection);
    HRESULT hr;
    CXHVRemoteTalker* pTalker = XHVEngineFindRemoteTalker(pEngine, xuid);
    if (pTalker == 0)
        hr = 0x80070057;
    else
        hr = RemoteTalkerSubmitChatData(pTalker, pData, pcbData);
    RtlLeaveCriticalSection(pEngine->m_CriticalSection);
    return hr;
}

// retail 82A8BDB8
HRESULT XHVEngineGetLocalChatData(CXHVEngine* pEngine, DWORD dwUserIndex, void* pData, DWORD* pcbData,
                                  DWORD* pdwPackets)
{
    RtlEnterCriticalSection(pEngine->m_CriticalSection);
    HRESULT hr;
    if (pEngine->m_pLocalTalkers[dwUserIndex] == 0)
        hr = 0x80070057;
    else
        hr = LocalTalkerGetNotificationData(pEngine->m_pLocalTalkers[dwUserIndex], XHV_VOICECHAT_MODE, pData,
                                            pcbData, pdwPackets);
    RtlLeaveCriticalSection(pEngine->m_CriticalSection);
    return hr;
}

// retail 82A8BCA0
HRESULT XHVEngineUnregisterLocalTalker(CXHVEngine* pEngine, DWORD dwUserIndex)
{
    RtlEnterCriticalSection(pEngine->m_CriticalSection);
    CXHVLocalTalker* pTalker = pEngine->m_pLocalTalkers[dwUserIndex];
    pEngine->m_pLocalTalkers[dwUserIndex] = 0;
    for (DWORD i = 0; i < pEngine->m_dwMaxLocalTalkers; ++i)
    {
        if (pEngine->m_pFreeLocalTalkers[i] == 0)
        {
            pEngine->m_pFreeLocalTalkers[i] = pTalker;
            break;
        }
    }
    LocalTalkerShutdown(pTalker);
    RtlLeaveCriticalSection(pEngine->m_CriticalSection);
    return 0;
}

// retail 82A8CA08
HRESULT XHVEngineSetRemoteTalkerEffectParam(CXHVEngine* pEngine, XUID xuid, DWORD dwParam1, DWORD dwParam2,
                                            DWORD dwParam3, DWORD dwParam4, DWORD dwParam5)
{
    RtlEnterCriticalSection(pEngine->m_CriticalSection);
    HRESULT hr;
    CXHVRemoteTalker* pTalker = XHVEngineFindRemoteTalker(pEngine, xuid);
    if (pTalker == 0)
        hr = 0x80070057;
    else
        hr = RemoteTalkerSetEffectParam(pTalker, dwParam1, dwParam2, dwParam3, dwParam4, dwParam5);
    RtlLeaveCriticalSection(pEngine->m_CriticalSection);
    return hr;
}
}

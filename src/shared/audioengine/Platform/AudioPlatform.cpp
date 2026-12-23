// z:\rtw\depts\prog\libraries\shared\audioengine\Platform/AudioPlatform.cpp - raw-offset functional pass.
#include "fundamental/Memory.h"
#include <string.h>
#include <xtl.h>

extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine);
extern char Glob_820854F8[];   // retail 820854F8 (source file path string)

// retail 82259378 - PROVISIONAL name: (re)allocate the platform sound-info holder (*ppHolder -> {pInfo(0x40 bytes), 2}) and copy 4 words from pSrc
void AI_AudioPlatform_SetSoundInfo_82259378(int* ppHolder, int nUnused, unsigned* pSrc)
{
    if ((int*)*ppHolder != 0)
    {
        int pInfo = *(int*)*ppHolder;
        if (pInfo != 0)
        {
            if (pInfo != 0)
            {
                Fun_Runtime::cMemoryBlock block((void*)pInfo, Fun_Runtime::eMemCtorType_ArrayNew);
                block.Deallocate();
            }
            *(int*)*ppHolder = 0;
        }
        if (*ppHolder != 0)
        {
            Fun_Runtime::cMemoryBlock block((void*)*ppHolder, Fun_Runtime::eMemCtorType_New);
            block.Deallocate();
            *ppHolder = 0;
        }
        *ppHolder = 0;
    }
    *ppHolder = (int)sub_82381650(8, 0x3B, Glob_820854F8, 0x302);
    *(void**)*ppHolder = sub_82381650(0x40, 0x3B, Glob_820854F8, 0x303);
    *(int*)(*ppHolder + 4) = 2;
    **(unsigned**)*ppHolder = pSrc[0];
    *(unsigned*)(*(int*)*ppHolder + 4) = pSrc[1];
    *(unsigned*)(*(int*)*ppHolder + 8) = pSrc[4];
    *(unsigned*)(*(int*)*ppHolder + 0xC) = pSrc[5];
}

// retail 8225B430 (PROVISIONAL name): stops the source voice of a playing (state 2) voice object, then advances its state byte (2 -> 3, 1 -> 4).
extern "C" int XAudioSourceVoice_Stop(void* pVoice, int nFlags);

void AudioPlatform_StopVoice_8225B430(char* pThis)
{
    unsigned char bState = *(unsigned char*)(pThis + 0x10);
    if (bState == 2) {
        XAudioSourceVoice_Stop(*(void**)pThis, 0);
        *(unsigned char*)(pThis + 0x10) = 3;
    } else if (bState == 1) {
        *(unsigned char*)(pThis + 0x10) = 4;
    }
}

// retail 8225B4F0 (PROVISIONAL name): opens the ".xwb" wave bank for pHdr and, when bSetup is set, caches its section pointers.
extern void sub_82AB6918(void* pBuf, int nA, int nLen); // retail 82AB6918, declared only
void AudioPlatform_AppendExt_8225F308(char* pBuf, const char* pExt);
extern int sub_8225DFF8(void* pBuf, int pHdr, int nA, int nB, int* pOut, int bSetup); // retail 8225DFF8, declared only

int AudioPlatform_OpenWaveBank_8225B4F0(int* p, int nUnused, int pHdr, int nB, char bSetup)
{
    char aBuf[0x80];
    int nOut;
    *p = pHdr;
    sub_82AB6918(aBuf, 0, 0x7F);
    aBuf[0x7F] = 0;
    AudioPlatform_AppendExt_8225F308(aBuf, ".xwb");
    nOut = 0;
    p[5] = sub_8225DFF8(aBuf, *p, 0, nB, &nOut, bSetup);
    if (bSetup)
    {
        int nBase = *p;
        p[1] = nBase;
        p[2] = *reinterpret_cast<int*>(nBase + 8) + nBase;
        p[3] = *reinterpret_cast<int*>(nBase + 0x10) + nBase;
        p[4] = *reinterpret_cast<int*>(nBase + 0x28) + nBase;
    }
    return 0;
}

// retail 8225F308 (PROVISIONAL name): appends pExt to the 0x80-byte path buffer pBuf (strncat bounded by the remaining space) and forces the last byte to NUL.
void AudioPlatform_AppendExt_8225F308(char* pBuf, const char* pExt)
{
    strncat(pBuf, pExt, 0x7F - strlen(pBuf));
    pBuf[0x7F] = 0;
}

// retail 8225BC40 (PROVISIONAL name): returns the ratio of two integer values queried from the voice (first from 8225BBD8, second at +8 of the 8225B958 info block).
extern void sub_8225BBD8(char* pThis, int* pOut); // retail 8225BBD8, declared only
extern void sub_8225B958(char* pThis, int* pOut); // retail 8225B958, declared only

float AudioPlatform_GetRatio_8225BC40(char* pThis)
{
    int nVal = 0;
    int aInfo[6];
    sub_8225BBD8(pThis, &nVal);
    sub_8225B958(pThis, aInfo);
    return (float)nVal / (float)aInfo[2];
}

// retail 8225BCB0 (PROVISIONAL name): claims a free slot (0x58 bytes each, 8 slots) in the voice table for a voice of priority nPri. When the table is full it flags the lowest-priority unflagged slot for eviction if nPri beats it. *pbFree is 1 unless nothing could be evicted.
extern char Glob_82D33C58[]; // retail 82D33C58, voice slot table

char* AudioPlatform_AllocVoiceSlot_8225BCB0(unsigned nPri, char* pbFree)
{
    int nBest = -1;
    unsigned nBestPri = (unsigned)-1;
    if (pbFree)
        *pbFree = 1;
    for (int i = 0; i < 8; i++)
    {
        char* pSlot = Glob_82D33C58 + i * 0x58;
        if (pSlot[0x4C] == 0)
        {
            *(unsigned*)pSlot = nPri;
            pSlot[0x4C] = 1;
            return pSlot;
        }
        if (pSlot[0x4D] == 0 && *(unsigned*)pSlot < nBestPri)
        {
            nBestPri = *(unsigned*)pSlot;
            nBest = i;
        }
    }
    if (nBest != -1 && nPri > *(unsigned*)(Glob_82D33C58 + nBest * 0x58))
    {
        Glob_82D33C58[nBest * 0x58 + 0x4D] = 1;
        return 0;
    }
    if (pbFree)
        *pbFree = 0;
    return 0;
}

// retail 8225DEF0 (PROVISIONAL name): picks the music volume set depending on whether the title has XMP playback control, writes it into four slots of the music volume table, and returns true when the title does NOT have playback control.
extern "C" int XMPTitleHasPlaybackControl(int* pbOut);
extern float g_f82BAE044[]; // retail 82BAE044
extern float g_f8207047C;   // retail 8207047C
extern float Glob_82CFEA28[]; // retail 82CFEA28

bool AudioPlatform_UpdateMusicVolumes_8225DEF0()
{
    int bHasControl;
    float fVol;
    XMPTitleHasPlaybackControl(&bHasControl);
    if (bHasControl != 0)
    {
        fVol = g_f82BAE044[5];
        Glob_82CFEA28[1] = fVol;
        Glob_82CFEA28[7] = fVol;
        fVol = g_f8207047C;
    }
    else
    {
        fVol = g_f82BAE044[4];
        Glob_82CFEA28[1] = fVol;
        Glob_82CFEA28[7] = fVol;
    }
    Glob_82CFEA28[0x11] = fVol;
    Glob_82CFEA28[0x17] = fVol;
    return bHasControl == 0;
}

// retail 8225DF70 (PROVISIONAL name): synchronously performs an overlapped ReadFile for a streaming request (offset +0x14, dest +0x48, size +0x18) using the global stream state, then copies the slot entry in the request-slot table.
extern char Glob_82BAE150[]; // retail 82BAE150, stream state (+0x30C file, +0x314 event, +0x318 OVERLAPPED)
extern int Glob_82D33710[];  // retail 82D33710, slot table (copy is 0x190 bytes further)

void AudioPlatform_ReadStreamRequest_8225DF70(char* pReq)
{
    char* pState = Glob_82BAE150;
    unsigned nOffset = *(unsigned*)(pReq + 0x14);
    void* pDest = *(void**)(pReq + 0x48);
    unsigned nSize = *(unsigned*)(pReq + 0x18);
    DWORD nRead[4];
    *(unsigned*)(pState + 0x320) = nOffset;
    *(unsigned*)(pState + 0x324) = 0;
    ResetEvent(*(HANDLE*)(pState + 0x314));
    ReadFile(*(HANDLE*)(pState + 0x30C), pDest, nSize, nRead, (LPOVERLAPPED)(pState + 0x318));
    WaitForSingleObject(*(HANDLE*)(pState + 0x314), (DWORD)-1);
    int nSlot = *(int*)(pReq + 0x1C);
    Glob_82D33710[nSlot + 0x190 / 4] = Glob_82D33710[nSlot];
}

// retail 8225A908 (PROVISIONAL name): if the voice's effect is active (+0x29C), restores the output volume for its bus, turns the effect off, and clears the five 0x70-stride effect slots at +0x5C.
extern "C" int XAudioVoice_SetVoiceOutputVolume(void* pVoice, const void* pVolume);
extern "C" int XAudioVoice_SetEffectState(void* pVoice, int nStage, int nState);
extern "C" int XAudioVoice_SetEffectParam(void* pVoice, int nStage, int nEffect, int nType, const void* pValue);
extern int Glob_82D336BC[]; // retail 82D336BC, per-bus volume table (8 bytes per entry)

void AudioPlatform_ResetVoiceEffect_8225A908(char* pThis)
{
    if (*(int*)(pThis + 0x29C) == 0)
        return;
    int nBus = *(int*)(*(char**)(pThis + 0x230) + 0x34);
    XAudioVoice_SetVoiceOutputVolume(*(void**)(pThis + 0x2A4), (char*)Glob_82D336BC + nBus * 8 - 8);
    XAudioVoice_SetEffectState(*(void**)(pThis + 0x2AC), 0, 0);
    *(int*)(pThis + 0x29C) = 0;
    XAudioVoice_SetEffectParam(*(void**)(pThis + 0x2AC), 0, 2, 0, 0);
    int* pSlot = (int*)(pThis + 0x5C);
    for (int n = 5; n != 0; n--)
    {
        *pSlot = 0;
        pSlot = (int*)((char*)pSlot + 0x70);
    }
}

// retail 8225B800 (PROVISIONAL name): frees the three buffers at +4/+8/+0xC and closes the file handle at +0x1C.
void AudioPlatform_FreeBuffers_8225B800(char* pThis)
{
    if (*(void**)(pThis + 4) != 0)
    {
        Fun_Runtime::cMemoryBlock block(*(void**)(pThis + 4), (Fun_Runtime::eMemCtorType)0);
        block.Deallocate();
        *(void**)(pThis + 4) = 0;
    }
    if (*(void**)(pThis + 8) != 0)
    {
        Fun_Runtime::cMemoryBlock block(*(void**)(pThis + 8), (Fun_Runtime::eMemCtorType)0);
        block.Deallocate();
        *(void**)(pThis + 8) = 0;
    }
    if (*(void**)(pThis + 0xC) != 0)
    {
        Fun_Runtime::cMemoryBlock block(*(void**)(pThis + 0xC), (Fun_Runtime::eMemCtorType)0);
        block.Deallocate();
        *(void**)(pThis + 0xC) = 0;
    }
    if (*(int*)(pThis + 0x1C) != -1)
    {
        if (*(int*)(pThis + 0x1C) != -1)
        {
            CloseHandle(*(HANDLE*)(pThis + 0x1C));
            *(int*)(pThis + 0x1C) = -1;
        }
    }
}

// retail 82255ED0 (PROVISIONAL name): audio worker thread body. Signals the start events, then while the run flag is set waits on the work event, runs one update (822579E0) and re-signals.
extern char Glob_82BAE0C0[]; // retail 82BAE0C0 (+4 wait handle)
extern char Glob_82BAE0C8[]; // retail 82BAE0C8 (+4 event)
extern char Glob_82BAE0D0[]; // retail 82BAE0D0 (+4 event)
extern char Glob_82DE239F;   // retail 82DE239F, run flag
void AudioPlatform_UpdateFrame_822579E0();

int AudioPlatform_ThreadProc_82255ED0()
{
    SetEvent(*(HANDLE*)(Glob_82BAE0C8 + 4));
    SetEvent(*(HANDLE*)(Glob_82BAE0D0 + 4));
    if (Glob_82DE239F != 0)
    {
        do
        {
            char bRun;
            if (*(int*)(Glob_82BAE0C0 + 4) != -1)
            {
                WaitForSingleObject(*(HANDLE*)(Glob_82BAE0C0 + 4), (DWORD)-1);
                bRun = Glob_82DE239F;
            }
            else
                bRun = Glob_82DE239F;
            if (bRun != 0)
                AudioPlatform_UpdateFrame_822579E0();
            SetEvent(*(HANDLE*)(Glob_82BAE0C8 + 4));
        } while (Glob_82DE239F != 0);
    }
    return 0;
}

// retail 822579E0 (PROVISIONAL name): one audio-thread update. When the system is active (82DE239E) it resets the first two channel entries (0x48 stride) and the 100 voice flags (0x68 stride), runs the per-frame audio update stages, and bumps the frame counter; otherwise it only signals the 82BAE0D0 event.
extern void sub_82252068();
extern void sub_82251DF0();
extern void sub_82251F28();
extern void sub_8224F810();
extern void sub_82255D80();
extern void sub_82250080();
extern void sub_82250708();
extern void sub_82250CD0();
extern void sub_82250DE0();
extern void sub_82250F90();
extern void sub_8224FEB0();
extern float sub_8254C568();
extern void sub_8225D508();
extern char Glob_82DE239E;   // retail 82DE239E, system active flag
extern char Glob_82D3D8A8[]; // retail 82D3D8A8, channel table
extern char Glob_82E34430[]; // retail 82E34430, voice flag table
extern int Glob_82DE2474;    // retail 82DE2474, frame counter

void AudioPlatform_UpdateFrame_822579E0()
{
    if (Glob_82DE239E == 0)
    {
        SetEvent(*(HANDLE*)(Glob_82BAE0D0 + 4));
        return;
    }
    char* p = Glob_82D3D8A8 + 8;
    do
    {
        *(int*)p = 0;
        p += 0x48;
    } while (p < Glob_82D3D8A8 + 0x98);
    sub_82252068();
    sub_82251DF0();
    sub_82251F28();
    sub_8224F810();
    sub_82255D80();
    sub_82250080();
    SetEvent(*(HANDLE*)(Glob_82BAE0D0 + 4));
    sub_82250708();
    sub_82250CD0();
    sub_82250DE0();
    sub_82250F90();
    sub_8224FEB0();
    char* q = Glob_82E34430 + 0x64;
    do
    {
        *q = 0;
        q += 0x68;
    } while (q < Glob_82E34430 + 0x2904);
    sub_8254C568();
    sub_8225D508();
    Glob_82DE2474++;
}

// retail 82250CD0 (PROVISIONAL name): updates the listener falloff values and attaches any pending effect buffer to its voice for each of the 16 effect-slot entries (0x3C bytes each).
extern void sub_82252150();
extern float Glob_82DE2488;     // retail 82DE2488
extern float Glob_82BAA624[];   // retail 82BAA624 (+1 = 82BAA628)
extern char Glob_82D3C548[];    // retail 82D3C548, effect slot table
extern int Glob_82D336CC[];     // retail 82D336CC, per-bus volume table
extern int Glob_82E08ED8;       // retail 82E08ED8, effect buffer size

void AudioPlatform_UpdateEffectSlots_82250CD0()
{
    sub_82252150();
    float fVal = Glob_82DE2488;
    Glob_82BAA624[0] = fVal;
    Glob_82BAA624[1] = sqrtf(g_f82BAE044[5] - fVal * fVal);
    for (char* pEntry = Glob_82D3C548 + 4; pEntry < Glob_82D3C548 + 0x3C4; pEntry += 0x3C)
    {
        if (*(int*)(pEntry + 4) == 0)
            continue;
        if (*(char**)pEntry != 0)
        {
            *(int*)(pEntry + 0x30) = 0;
            AudioPlatform_ResetVoiceEffect_8225A908(*(char**)pEntry);
        }
        char* pSlot = pEntry - 4;
        char* pNewVoice = *(char**)(pEntry + 4);
        int nSize = Glob_82E08ED8;
        void* pBuf = *(void**)pSlot;
        *(int*)(pEntry + 4) = 0;
        *(char**)pEntry = pNewVoice;
        *(char**)(pNewVoice + 0x29C) = pSlot;
        memset(pBuf, 0, nSize);
        int aParam[2];
        aParam[0] = (int)pBuf;
        aParam[1] = nSize;
        XAudioVoice_SetEffectParam(*(void**)(pNewVoice + 0x2AC), 0, 1, 3, aParam);
        XAudioVoice_SetEffectState(*(void**)(pNewVoice + 0x2AC), 0, 1);
        XAudioVoice_SetVoiceOutputVolume(*(void**)(pNewVoice + 0x2A4), (char*)Glob_82D336CC + *(int*)(*(char**)(pNewVoice + 0x230) + 0x34) * 8 - 8);
    }
}

// retail 82251BA0 (PROVISIONAL name): starts loading a wave bank request. With bSetup it opens immediately (state 2); otherwise the first pending request becomes the active one (state 1) and later ones are chained after it via +0x80 (state 1, queued). State -1 means the open failed.
extern int Glob_82DE2468; // retail 82DE2468
extern char* Glob_82DE2460; // retail 82DE2460, active request

void AudioPlatform_StartWaveBankLoad_82251BA0(char* pThis, char bSetup)
{
    if (bSetup)
    {
        int nRet = AudioPlatform_OpenWaveBank_8225B4F0(*(int**)(pThis + 0x98), (int)pThis, *(int*)(pThis + 0x94) + Glob_82DE2468, *(int*)(pThis + 0x90), bSetup);
        *(char*)(pThis + 0xA4) = (nRet < 0) ? -1 : 2;
        return;
    }
    if (Glob_82DE2460 == 0)
    {
        Glob_82DE2460 = pThis;
        int nRet = AudioPlatform_OpenWaveBank_8225B4F0(*(int**)(pThis + 0x98), (int)pThis, *(int*)(pThis + 0x94) + Glob_82DE2468, *(int*)(pThis + 0x90), 0);
        *(char*)(pThis + 0xA4) = (nRet < 0) ? -1 : 1;
        return;
    }
    char* pCur = Glob_82DE2460;
    while (*(char**)(pCur + 0x80) != 0 && *(char**)(pCur + 0x80) != pThis)
        pCur = *(char**)(pCur + 0x80);
    *(char**)(pCur + 0x80) = pThis;
    *(char*)(pThis + 0xA4) = 1;
}

// retail 82258138 (PROVISIONAL name): finds the first free entry (name equals the empty-entry string 8207CAA8) in the 20-entry 0x8C-byte stream table, stores the name, the flag and the scaled volume pair, and returns its index (-1 when full).
extern char Glob_82D3CDB8[]; // retail 82D3CDB8, stream table
extern char Glob_8207CAA8[]; // retail 8207CAA8, empty-entry string
extern float g_f82BAA610;    // retail 82BAA610

int AudioPlatform_AllocStreamEntry_82258138(const char* pName, char bFlag)
{
    int nIdx = 0;
    char* pEntry = Glob_82D3CDB8;
    for (;;)
    {
        if (strcmp(pEntry, Glob_8207CAA8) == 0)
            break;
        pEntry += 0x8C;
        nIdx++;
        if (pEntry >= Glob_82D3CDB8 + 0xAF0)
            return -1;
    }
    char* pSlot = Glob_82D3CDB8 + nIdx * 0x8C;
    sub_82AB6918(pSlot, (int)pName, 0x7F);
    pSlot[0x7F] = 0;
    pSlot[0x88] = bFlag;
    float fVol = *(float*)(pSlot + 0x80);
    if (bFlag)
        fVol = fVol * g_f82BAA610;
    *(float*)(pSlot + 0x84) = fVol;
    fVol = g_f82BAE044[5];
    *(float*)(pSlot + 0x80) = fVol;
    if (bFlag)
        fVol = g_f82BAA610 * fVol;
    *(float*)(pSlot + 0x84) = fVol;
    return nIdx;
}

// retail 82258440 (PROVISIONAL name): looks up pName (case-insensitive compare, 70 entries of 0xA8 bytes at 82D72268) and returns its index through both outputs; both are -6 when not found. Returns true when found.
extern char Glob_82D72268[]; // retail 82D72268, sound name table

bool AudioPlatform_FindSoundByName_82258440(const char* pName, int* pnOutA, int* pnOutB)
{
    *pnOutA = -6;
    *pnOutB = -6;
    int nIdx = 0;
    for (unsigned nOff = 0; nOff < 0x2DF0; nOff += 0xA8)
    {
        if (_stricmp(pName, Glob_82D72268 + nOff) == 0)
        {
            *pnOutA = nIdx;
            *pnOutB = nIdx;
            break;
        }
        nIdx++;
    }
    if (*pnOutA != -6 && *pnOutB != -6)
        return true;
    return false;
}

// retail 822584D0 (PROVISIONAL name): finds the sub-entry named pName (case-insensitive) in sound table entry nEntry (count at +0x8C, 0x30-byte items at *(+0x88)); returns its index or -7.
int AudioPlatform_FindSubEntryByName_822584D0(int nEntry, const char* pName)
{
    char* pEntry = Glob_82D72268 + nEntry * 0xA8;
    int nIdx = 0;
    if (*(int*)(pEntry + 0x8C) > 0)
    {
        int nOff = 0;
        do
        {
            if (_stricmp(pName, *(char**)(pEntry + 0x88) + nOff) == 0)
                return nIdx;
            nIdx++;
            nOff += 0x30;
        } while (nIdx < *(int*)(pEntry + 0x8C));
    }
    return -7;
}

// retail 8225EE00 (PROVISIONAL name): insertion sort of 0x68-byte records in [pBegin, pEnd) into descending order of the unsigned key at +0x10.
void AudioPlatform_SortByKeyDesc_8225EE00(char* pBegin, char* pEnd)
{
    char* pCur = pBegin + 0x68;
    if (pCur == pEnd)
        return;
    do
    {
        char aTmp[0x68];
        memcpy(aTmp, pCur, 0x68);
        unsigned nKey = *(unsigned*)(aTmp + 0x10);
        char* pDest;
        if (*(unsigned*)(pBegin + 0x10) < nKey)
        {
            char* p = pCur;
            if (pBegin != pCur)
            {
                do
                {
                    p -= 0x68;
                    memcpy(p + 0x68, p, 0x68);
                } while (p != pBegin);
            }
            pDest = pBegin;
        }
        else
        {
            pDest = pCur;
            char* p = pCur - 0x68;
            while (*(unsigned*)(p + 0x10) < nKey)
            {
                memcpy(pDest, p, 0x68);
                pDest = p;
                p -= 0x68;
            }
        }
        memcpy(pDest, aTmp, 0x68);
        pCur += 0x68;
    } while (pCur != pEnd);
}

// retail 8225EEF0 (PROVISIONAL name): sorts three 0x68-byte records (a, b, c) into descending order of the unsigned key at +0x10.
static void SwapRecord_8225EEF0(char* pA, char* pB)
{
    char aTmp[0x68];
    memcpy(aTmp, pB, 0x68);
    memcpy(pB, pA, 0x68);
    memcpy(pA, aTmp, 0x68);
}

void AudioPlatform_Sort3ByKeyDesc_8225EEF0(char* pA, char* pB, char* pC)
{
    if (*(unsigned*)(pA + 0x10) < *(unsigned*)(pB + 0x10))
        SwapRecord_8225EEF0(pA, pB);
    if (*(unsigned*)(pB + 0x10) < *(unsigned*)(pC + 0x10))
        SwapRecord_8225EEF0(pB, pC);
    if (*(unsigned*)(pA + 0x10) < *(unsigned*)(pB + 0x10))
        SwapRecord_8225EEF0(pA, pB);
}

// retail 8225F1C8 (PROVISIONAL name): std::__adjust_heap for 8-byte {key, value} pairs ordered by the unsigned key (max-heap).
struct sKeyPair_8225F1C8 { unsigned nKey; unsigned nVal; };

void AudioPlatform_AdjustHeap_8225F1C8(sKeyPair_8225F1C8* pFirst, int nHole, int nLen, sKeyPair_8225F1C8 value)
{
    int nTop = nHole;
    int nChild = (nHole + 1) * 2;
    while (nChild < nLen)
    {
        if (pFirst[nChild].nKey < pFirst[nChild - 1].nKey)
            nChild--;
        pFirst[nHole] = pFirst[nChild];
        nHole = nChild;
        nChild = (nHole + 1) * 2;
    }
    if (nChild == nLen)
    {
        pFirst[nHole] = pFirst[nLen - 1];
        nHole = nLen - 1;
    }
    int nParent = (nHole - 1) / 2;
    while (nTop < nHole && pFirst[nParent].nKey < value.nKey)
    {
        pFirst[nHole] = pFirst[nParent];
        nHole = nParent;
        nParent = (nHole - 1) / 2;
    }
    pFirst[nHole] = value;
}

// retail 8225DCA0 (PROVISIONAL name): programs the reverb effect parameters of the master voice (82D33688).
extern void* Glob_82D33688;  // retail 82D33688, master voice
extern char Glob_82D3C518[]; // retail 82D3C518, effect table

void AudioPlatform_SetupMasterEffect_8225DCA0()
{
    int aParam[2];
    aParam[0] = 5;
    XAudioVoice_SetEffectParam(Glob_82D33688, 0, 0, 2, aParam);
    aParam[0] = (int)Glob_82D3C518;
    aParam[1] = 0x24;
    XAudioVoice_SetEffectParam(Glob_82D33688, 0, 6, 3, aParam);
    float fParam = g_f82BAE044[5];
    XAudioVoice_SetEffectParam(Glob_82D33688, 0, 3, 1, &fParam);
    fParam = g_f82BAE044[4];
    XAudioVoice_SetEffectParam(Glob_82D33688, 0, 4, 1, &fParam);
}

// retail 8224F7B8 (PROVISIONAL name): converts a level to a linear gain, pow(base, fLevel * scale) * fMul, after refreshing the global audio state (8224F110).
extern void sub_8224F110(int nState);
extern int Glob_82DE2404;  // retail 82DE2404
extern double g_d820ED628; // retail 820ED628
extern double g_d820ED620; // retail 820ED620

float AudioPlatform_LevelToGain_8224F7B8(float fLevel, float fMul)
{
    sub_8224F110(Glob_82DE2404);
    return (float)pow(g_d820ED628, fLevel * g_d820ED620) * fMul;
}

// retail 8224F738 (PROVISIONAL name): squared gain ratio of two levels, or the default level (82BAE044[5]) when fB is not below fA minus the threshold.
extern float g_f82070428; // retail 82070428

float AudioPlatform_GainRatioSq_8224F738(float fA, float fB)
{
    if (fB < fA - g_f82070428)
    {
        float fGainA = AudioPlatform_LevelToGain_8224F7B8(fA, g_f82BAE044[5]);
        float fRatio = AudioPlatform_LevelToGain_8224F7B8(fB, g_f82BAE044[5]) / fGainA;
        return fRatio * fRatio;
    }
    return g_f82BAE044[5];
}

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

extern float g_f82BAE054;   // retail 82BAE054
extern float g_f82BAE058;   // retail 82BAE058
extern float g_f820722DC;   // retail 820722DC (0.0f; +0x3D8 holds pi)

// retail 82258948 (PROVISIONAL name): constructor of the unnamed 0xD4-byte audio parameter object. Sets its default float fields, the sound-info holder (+0x40) and allocates nCount 0x40-byte identity matrices (+0xCC) at AudioPlatform.cpp line 0x23B.
void* AudioPlatform_ParamsCtor_82258948(void* pMem, int nCount)
{
    char* p = (char*)pMem;
    float f54 = g_f82BAE054;
    float f58 = g_f82BAE058;
    *(int*)(p + 0xC4) = 0;
    p[0xD0] = 0;
    p[0xD1] = 9;
    p[0xD2] = 9;
    *(float*)(p + 0x04) = f54;
    *(float*)(p + 0x08) = f54;
    *(float*)(p + 0x0C) = f58;
    *(float*)(p + 0x10) = f54;
    *(float*)(p + 0x14) = f58;
    *(float*)(p + 0x1C) = f54;
    *(float*)(p + 0x18) = f54;
    *(float*)(p + 0x20) = f54;
    *(float*)(p + 0x24) = f54;
    *(float*)(p + 0x28) = f54;
    *(float*)(p + 0x2C) = f54;
    *(float*)(p + 0x30) = f54;
    *(int*)(p + 0x00) = 0;
    *(int*)(p + 0x34) = 1;
    *(float*)(p + 0x38) = f54;
    *(int*)(p + 0x44) = 0;
    *(float*)(p + 0x54) = 50.0f;
    *(int*)(p + 0x48) = 0;
    *(int*)(p + 0x4C) = 0;
    *(int*)(p + 0x50) = 0;
    *(int*)(p + 0x40) = 0;
    *(float*)(p + 0x58) = f58;
    *(int*)(p + 0x3C) = 0;
    unsigned aSrc[6];
    ((float*)aSrc)[0] = f54;
    ((float*)aSrc)[1] = f58;
    ((float*)aSrc)[4] = f58;
    ((float*)aSrc)[5] = f58;
    AI_AudioPlatform_SetSoundInfo_82259378((int*)(p + 0x40), 2, aSrc);
    *(float*)(p + 0x5C) = f54 * (&g_f820722DC)[0x3D8 / 4];
    *(unsigned*)(p + 0x60) = 0x40C90FDB;
    *(float*)(p + 0x64) = f58;
    *(float*)(p + 0x68) = f54;
    *(float*)(p + 0x6C) = f54;
    *(float*)(p + 0x70) = f58;
    *(float*)(p + 0x74) = f54;
    *(float*)(p + 0x78) = f58;
    *(int*)(p + 0x88) = 0;
    *(float*)(p + 0x7C) = f54;
    *(float*)(p + 0x80) = f54;
    *(int*)(p + 0xC8) = nCount;
    unsigned nBytes = (unsigned)nCount > 0x3FFFFFFu ? (unsigned)-1 : ((unsigned)nCount << 6);
    float* pMat = (float*)sub_82381650((int)nBytes, 0x3B, Glob_820854F8, 0x23B);
    float* pFirst = 0;
    if (pMat != 0)
    {
        pFirst = pMat;
        for (int i = nCount - 1; i >= 0; i--)
        {
            pMat[0] = 1.0f;
            pMat[1] = 0;
            pMat[2] = 0;
            pMat[4] = 0;
            pMat[5] = 1.0f;
            pMat[6] = 0;
            pMat[8] = 0;
            pMat[9] = 0;
            pMat[10] = 1.0f;
            pMat[12] = 0;
            pMat[13] = 0;
            pMat[14] = 0;
            pMat += 16;
        }
    }
    *(float**)(p + 0xCC) = pFirst;
    return pMem;
}

// retail 82258C38 (PROVISIONAL name): builds the routing table of an audio platform object. Sets +0x84 = 1, allocates the
// 8-byte root {pad, pNode} at +0x88, clears +0xC8 and stores the mode at +0xD0. Mode 2: node {type 6, 6 entries of
// {0, index 0..5, float 82BAE054}}; modes 3 / 4: node {type 1, one entry {0, index 2 / 3, float 82BAE058}}; other modes leave the node empty.
void AudioPlatform_InitRouting_82258C38(char* pThis, int nMode)
{
    *(unsigned char*)(pThis + 0x84) = 1;
    char* pRoot = (char*)sub_82381650(8, 0x3B, Glob_820854F8, 0x274);
    *(char**)(pThis + 0x88) = pRoot;
    *(int*)pRoot = 0;
    *(int*)(*(char**)(pThis + 0x88) + 4) = 0;
    *(int*)(pThis + 0xC8) = 0;
    *(unsigned char*)(pThis + 0xD0) = (unsigned char)nMode;
    if (nMode == 2)
    {
        char* pNode = (char*)sub_82381650(8, 0x3B, Glob_820854F8, 0x27C);
        *(char**)(*(char**)(pThis + 0x88) + 4) = pNode;
        *pNode = 6;
        char* pEntries = (char*)sub_82381650(0x30, 0x3B, Glob_820854F8, 0x27E);
        *(char**)(pNode + 4) = pEntries;
        for (int i = 0; i < 6; i++)
        {
            pEntries[i * 8] = 0;
            pEntries[i * 8 + 1] = (char)i;
            *(float*)(pEntries + i * 8 + 4) = g_f82BAE054;
        }
        return;
    }
    char* pNode;
    char* pEntry;
    int nIndex;
    if (nMode == 3)
    {
        pNode = (char*)sub_82381650(8, 0x3B, Glob_820854F8, 0x288);
        *(char**)(*(char**)(pThis + 0x88) + 4) = pNode;
        *pNode = 1;
        pEntry = (char*)sub_82381650(8, 0x3B, Glob_820854F8, 0x28A);
        nIndex = 2;
    }
    else
    {
        if (nMode != 4)
            return;
        pNode = (char*)sub_82381650(8, 0x3B, Glob_820854F8, 0x291);
        *(char**)(*(char**)(pThis + 0x88) + 4) = pNode;
        *pNode = 1;
        pEntry = (char*)sub_82381650(8, 0x3B, Glob_820854F8, 0x293);
        nIndex = 3;
    }
    *(char**)(pNode + 4) = pEntry;
    pEntry[0] = 0;
    pEntry[1] = (char)nIndex;
    *(float*)(pEntry + 4) = g_f82BAE058;
}

// retail 82258F28 (PROVISIONAL name): builds the per-slot channel maps of the 0xD4-byte audio parameter object (+0xC8 slots);
// each slot gets nChannels 8-byte entries {pos, channel, float}, pos advancing across slots modulo nModulus.
void AudioPlatform_BuildChannelMap_82258F28(char* pThis, int nModulus, int nChannels)
{
    *(int*)(pThis + 0x34) = nChannels;
    unsigned nSlots = *(unsigned*)(pThis + 0xC8);
    pThis[0x84] = (char)nSlots;
    int nBytes = nSlots > 0x1FFFFFFFu ? -1 : (int)(nSlots << 3);
    *(void**)(pThis + 0x88) = sub_82381650(nBytes, 0x3B, Glob_820854F8, 0x2A7);
    nBytes = *(unsigned*)(pThis + 0xC8) > 0x1FFFFFFFu ? -1 : (int)(*(unsigned*)(pThis + 0xC8) << 3);
    char* pBlocks = (char*)sub_82381650(nBytes, 0x3B, Glob_820854F8, 0x2A8);
    int nPos = 0;
    for (int i = 0; i < *(int*)(pThis + 0xC8); i++)
    {
        char* pSlot = *(char**)(pThis + 0x88) + i * 8;
        *(int*)pSlot = 0;
        *(char**)(pSlot + 4) = pBlocks + i * 8;
        **(char**)(pSlot + 4) = (char)nChannels;
        int nEntBytes = (unsigned)nChannels > 0x1FFFFFFFu ? -1 : (nChannels << 3);
        *(void**)(*(char**)(pSlot + 4) + 4) = sub_82381650(nEntBytes, 0x3B, Glob_820854F8, 0x2B1);
        for (int j = 0; j < nChannels; j++)
        {
            char* pEntry = *(char**)(*(char**)(pSlot + 4) + 4) + j * 8;
            pEntry[0] = (char)nPos;
            pEntry[1] = (char)j;
            *(float*)(pEntry + 4) = g_f82BAE058;
            nPos++;
        }
        nPos = nPos % nModulus;
    }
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
extern void sub_8225B958(char* pThis, int* pOut); // retail 8225B958, declared only

// retail 8225BB70 (PROVISIONAL name): sibling of 8225BBD8 reading the nIndex-th table entry of the voice object pThis: the
// first word of an 8-byte entry (rotated left 24, masked 0x00FFF800) when the 0x20000 flag is set in the header (+8 -> word 0),
// otherwise word 3 of a 0x18-byte entry. Returns 1 when nIndex is out of range (header word 1), else 0.
int sub_8225BB70(int nThis, int nIndex, void* pOut)
{
    char* pThis = (char*)nThis;
    unsigned* pHdr = *(unsigned**)(pThis + 8);
    if ((unsigned)nIndex >= pHdr[1])
        return 1;
    if ((pHdr[0] & 0x20000) == 0)
    {
        *(unsigned*)pOut = *(unsigned*)(nIndex * 0x18 + *(int*)(pThis + 0xC) + 0xC);
        return 0;
    }
    unsigned nWord = *(unsigned*)(nIndex * 8 + *(int*)(pThis + 0xC));
    *(unsigned*)pOut = ((nWord << 24) | (nWord >> 8)) & 0x00FFF800;
    return 0;
}

// retail 8225BBD8 (PROVISIONAL name): reads the nIndex-th entry of the voice's table (+0xC) into *pOut: the word at +4 of an 8-byte entry when the 0x20000 flag is set in the header (+8 -> word 0), otherwise word 0 of a 0x18-byte entry >> 4. Returns 1 when nIndex is out of range (header word 1), else 0.
int sub_8225BBD8(char* pThis, unsigned nIndex, unsigned* pOut)
{
    unsigned* pHdr = *(unsigned**)(pThis + 8);
    if (nIndex >= pHdr[1])
        return 1;
    if ((pHdr[0] & 0x20000) == 0)
    {
        *pOut = *(unsigned*)(nIndex * 0x18 + *(int*)(pThis + 0xC)) >> 4;
        return 0;
    }
    *pOut = *(unsigned*)(nIndex * 8 + *(int*)(pThis + 0xC) + 4);
    return 0;
}

float AudioPlatform_GetRatio_8225BC40(char* pThis)
{
    int nVal = 0;
    int aInfo[6];
    sub_8225BBD8(pThis, 0, (unsigned*)&nVal);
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
    if (*(unsigned int*)(pThis + 0x29C) == 0)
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
            unsigned char bRun;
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

extern char* Glob_82DE2464;   // retail 82DE2464, head of the singly linked active-voice list (next at +0x80)
extern char Glob_82D3D8B8[];  // retail 82D3D8B8, per-channel voice flag table (0x48 per channel, 0x14 per voice)

// Unlinks one finished voice's bookkeeping (no refs at +0x84): clears +0xA4, releases its channel flag, resets +0xA3/+0x94.
static __forceinline void AudioPlatform_ReleaseVoice(char* p)
{
    p[0xA4] = 0;
    if (p[0xA2] != (char)-1)
    {
        Glob_82D3D8B8[p[0xA3] * 0x14 + p[0xA2] * 0x48] = 0;
        p[0xA3] = (char)-1;
        *(int*)(p + 0x94) = -1;
    }
}

// retail 82251DF0 (PROVISIONAL name): prunes voices with no references (+0x84 == 0) from the active-voice list (82DE2464), releasing their channel flags; the head is handled last.
void AudioPlatform_PruneVoices_82251DF0()
{
    char* pHead = Glob_82DE2464;
    if (pHead != 0)
    {
        char* pPrev = pHead;
        while (*(char**)(pPrev + 0x80) != 0)
        {
            char* pNext = *(char**)(pPrev + 0x80);
            if (*(int*)(pNext + 0x84) == 0)
            {
                AudioPlatform_ReleaseVoice(pNext);
                char* pRemoved = *(char**)(pPrev + 0x80);
                *(char**)(pPrev + 0x80) = *(char**)(pRemoved + 0x80);
                *(char**)(pRemoved + 0x80) = 0;
            }
            else
                pPrev = pNext;
        }
        if (*(int*)(pHead + 0x84) == 0)
        {
            AudioPlatform_ReleaseVoice(pHead);
            Glob_82DE2464 = *(char**)(pHead + 0x80);
            *(char**)(pHead + 0x80) = 0;
        }
    }
}

extern char* Glob_82DE2460;   // retail 82DE2460, head of the singly linked wave-bank load queue (next at +0x80)
extern int Glob_82DE2468;     // retail 82DE2468, base offset added to a voice's stream offset (+0x94)
// retail 82251CC8 (PROVISIONAL name): advances a voice's queue state (+0xA4): state 1 (queued for wave-bank load) unlinks it from the load queue (82DE2460; becomes 4 when it is the head, else 0); state 2 becomes 3 and appends it to the active-voice list (82DE2464) when it holds references (+0x84), else 0. A voice left in state 0 releases its channel flag.
void AudioPlatform_AdvanceVoiceState_82251CC8(char* pThis)
{
    int nState = static_cast<signed char>(pThis[0xA4]);
    if (nState == 1)
    {
        char* pCur = Glob_82DE2460;
        if (pCur == pThis)
        {
            pThis[0xA4] = 4;
        }
        else
        {
            while (pCur != 0)
            {
                char* pNext = *(char**)(pCur + 0x80);
                if (pNext == pThis)
                    break;
                pCur = pNext;
            }
            // ORIGINAL BUG: pCur is null when the voice is not on the queue, and the store below faults
            *(char**)(pCur + 0x80) = *(char**)(pThis + 0x80);
            *(char**)(pThis + 0x80) = 0;
            pThis[0xA4] = 0;
        }
    }
    else if (nState == 2)
    {
        if (*(int*)(pThis + 0x84) != 0)
        {
            pThis[0xA4] = 3;
            char* pCur = Glob_82DE2464;
            if (pCur == 0)
            {
                Glob_82DE2464 = pThis;
            }
            else
            {
                while (*(char**)(pCur + 0x80) != 0 && *(char**)(pCur + 0x80) != pThis)
                    pCur = *(char**)(pCur + 0x80);
                *(char**)(pCur + 0x80) = pThis;
            }
        }
        else
            pThis[0xA4] = 0;
    }
    if (pThis[0xA4] != 0)
        return;
    int nChan = static_cast<signed char>(pThis[0xA2]);
    if (nChan == -1)
        return;
    int nVoice = static_cast<signed char>(pThis[0xA3]);
    Glob_82D3D8B8[nVoice * 0x14 + nChan * 0x48] = 0;
    pThis[0xA3] = static_cast<char>(-1);
    *(int*)(pThis + 0x94) = -1;
}

// 82D33710 (Glob_82D33710) holds three parallel 100-entry tables indexed by load channel: +0 requested, +0x190 completed, +0x320 owner slot.

// retail 8225B8E0 (PROVISIONAL name): load state of a stream header: 1 = still pending, 2 = done. When the channel (+0x14) has completed as many requests as were issued, releases the channel (owner = -1, +0x14 = -1) and resolves the header's section pointers (+4 base, +8/+0xC/+0x10 = base + offsets at +8/+0x10/+0x28).
int sub_8225B8E0(int nHandle)
{
    int* p = (int*)nHandle;
    int nCh = p[5];
    if ((unsigned)Glob_82D33710[100 + nCh] == (unsigned)Glob_82D33710[nCh])
    {
        Glob_82D33710[200 + nCh] = -1;
        int nBase = p[0];
        p[5] = -1;
        p[1] = nBase;
        p[2] = *(int*)(nBase + 8) + nBase;
        p[3] = *(int*)(nBase + 0x10) + nBase;
        p[4] = *(int*)(nBase + 0x28) + nBase;
        return 2;
    }
    return 1;
}

// retail 82251F28 (PROVISIONAL name): services the wave-bank load queue (82DE2460). Pops the head when its load failed (state 0xFF) or finished (state reset to 0 or 2, channel flag released), then starts the next queued entry that has a valid stream offset.
void AudioPlatform_ServiceLoadQueue_82251F28()
{
    char* pHead = Glob_82DE2460;
    if (pHead == 0)
        return;
    int nState = sub_8225B8E0(*(int*)(pHead + 0x98));
    if (nState == 1)
        return;
    if (nState != 2)
    {
        pHead[0xA4] = (char)0xFF;
        Glob_82DE2460 = *(char**)(pHead + 0x80);
        *(char**)(pHead + 0x80) = 0;
        return;
    }
    if (pHead[0xA4] == 4)
        AudioPlatform_ReleaseVoice(pHead);
    else
        pHead[0xA4] = 2;
    char* pNext = *(char**)(pHead + 0x80);
    *(char**)(pHead + 0x80) = 0;
    while (Glob_82DE2460 = pNext, pNext != 0)
    {
        if (*(unsigned*)(pNext + 0x94) != 0xFFFFFFFF
            && AudioPlatform_OpenWaveBank_8225B4F0(*(int**)(pNext + 0x98), (int)pNext,
                   (int)(*(unsigned*)(pNext + 0x94) + Glob_82DE2468), *(int*)(pNext + 0x90), 0) >= 0)
            return;
        pNext[0xA4] = (char)0xFF;
        char* pAfter = *(char**)(Glob_82DE2460 + 0x80);
        *(char**)(pNext + 0x80) = 0;
        pNext = pAfter;
    }
}

extern char Glob_82D57968[];  // retail 82D57968, 800 audio command slots (0x88 bytes each): +1 = pending flag, +2 = command type
extern int Glob_82D7ADC4[];   // retail 82D7ADC4, 6 pending listener pointers (+4 -> object with float at +0x1218)
extern int Glob_82BAA514;     // retail 82BAA514
extern void sub_82268750(char* pCmd);  // retail 82268750, declared only
extern void sub_82268B38(char* pCmd);  // retail 82268B38, declared only
extern void sub_82265C70(char* pCmd);  // retail 82265C70, declared only
extern void sub_82267BE0(char* pCmd);  // retail 82267BE0, declared only
extern void sub_8226E970(float fValue); // retail 8226E970, declared only

// retail 82255D80 (PROVISIONAL name): drains the 800 pending audio command slots by type (0-5, 6, 8, 10 via helpers; 0xB calls vtable slot 0x34 of the object at +4 when 82BAA514 < 10), resets eight 12-byte-stride entries to 0xFFFF, then flushes the six pending listener updates.
void AudioPlatform_ProcessCommands_82255D80()
{
    char* pCmd = Glob_82D57968;
    for (int i = 800; i != 0; i--, pCmd += 0x88)
    {
        if (pCmd[1] != 0)
        {
            switch (pCmd[2])
            {
            case 0: case 1: case 2: case 3: case 4: case 5:
                sub_82268750(pCmd);
                break;
            case 6:
                sub_82268B38(pCmd);
                break;
            case 8:
                sub_82265C70(pCmd);
                break;
            case 10:
                sub_82267BE0(pCmd);
                break;
            case 0xB:
                if (Glob_82BAA514 < 10)
                {
                    int* pObj = *(int**)(pCmd + 4);
                    ((void (*)(int*, char*))(*(int**)pObj)[0x34 / 4])(pObj, pCmd);
                }
            }
            unsigned short* pEntry = (unsigned short*)pCmd;
            for (int j = 8; j != 0; j--)
            {
                pEntry += 6;
                *pEntry = 0xFFFF;
            }
        }
    }
    for (int k = 0; k < 6; k++)
    {
        if (Glob_82D7ADC4[k] != 0)
        {
            int pObj = *(int*)(Glob_82D7ADC4[k] + 4);
            if (pObj != 0)
                sub_8226E970(*(float*)(pObj + 0x1218));
            Glob_82D7ADC4[k] = 0;
        }
    }
}

extern "C" int XAudioVoice_GetVoiceState(void* pVoice, unsigned char* pState);
extern "C" int XAudioVoice_Release(void* pVoice);
extern int sub_82A49A78(void* pVoice, int nFlags);   // retail 82A49A78, declared only (voice resume)
extern int sub_82A49AC0(void* pVoice, int nFlags);   // retail 82A49AC0, declared only (voice pause)
extern float Glob_82BAA630;   // retail 82BAA630, reciprocal of the frame time
extern char Glob_82DE248D;    // retail 82DE248D

// retail 8225D508 (PROVISIONAL name): per-frame update of the 8 voice slots (82D33C58, 0x58 stride): stores 1/fFrameTime, pauses/resumes voices whose flags (+0x52/+0x53 vs +0x54) changed, and releases finished voices (+0x18 == 2, +0x34 == 0, not playing), marking the slot freed (+0x55).
void AudioPlatform_UpdateVoices_8225D508(float fFrameTime)
{
    Glob_82BAA630 = g_f82BAE058 / fFrameTime;
    for (int i = 0; i < 8; i++)
    {
        char* pSlot = Glob_82D33C58 + i * 0x58;
        void*& pVoice = *(void**)(pSlot + 0xC);
        pSlot[0x4D] = 0;
        pSlot[0x55] = 0;
        if ((pSlot[0x52] == 0 && pSlot[0x53] == 0) || pSlot[0x54] != 0)
        {
            if (pSlot[0x52] == 0 && pSlot[0x53] == 0 && pSlot[0x54] != 0)
            {
                pSlot[0x54] = 0;
                if (*(int*)(pSlot + 0x18) == 1)
                    sub_82A49A78(pVoice, 0);
            }
        }
        else
        {
            pSlot[0x54] = 1;
            if (*(int*)(pSlot + 0x18) == 1)
                sub_82A49AC0(pVoice, 0);
        }
        if (*(int*)(pSlot + 0x18) == 2 && *(int*)(pSlot + 0x34) == 0)
        {
            unsigned char aState[16];
            XAudioVoice_GetVoiceState(pVoice, aState);
            if ((aState[0] & 1) == 0)
            {
                XAudioVoice_Release(pVoice);
                pVoice = 0;
                pSlot[0x4C] = 0;
                pSlot[0x52] = 0;
                pSlot[0x53] = 0;
                pSlot[0x54] = 0;
                *(int*)(pSlot + 0x18) = 0;
                pSlot[0x55] = 1;
            }
        }
    }
    if (Glob_82DE248D != 0)
        Glob_82DE248D = 0;
}

extern unsigned GetStat2574();
extern unsigned sub_82284B00(unsigned a);
extern void sub_8213C980(void* pOut, const void* pIn);
extern void sub_8225DD68(void* pMtx, void* pVec);
extern void sub_82265A58();
extern char Glob_82BAA60A; // retail 82BAA60A (adjusted -0x59F6 off 82BB0000)
extern unsigned Glob_82DE2574;
extern char Glob_82DE2580;
extern char Glob_82DE25B3;
extern float Glob_820722DC;
// retail 82252068 (PROVISIONAL name): resolves the active audio object (via GetStat2574 / 82DE2574 when the flags allow), and when found passes its transform (+0x110) and the two 16-byte vectors at +0x18C0/+0x18F0 to 8225DD68; always ends with 82265A58.
void sub_82252068()
{
    unsigned r = GetStat2574();
    if (Glob_82BAA60A != 0 && Glob_82DE2574 != 0 && (Glob_82DE2580 != 0 || Glob_82DE25B3 != 0))
    {
        if (sub_82284B00(Glob_82DE2574) != 0)
            r = sub_82284B00(Glob_82DE2574);
    }
    if (r != 0)
    {
        char* pObj = (char*)r;
        if (pObj + 0x110 != 0)
        {
            __declspec(align(16)) char aMtx[0x40];
            __declspec(align(16)) float aVec[4];
            __declspec(align(16)) float aVec2[4];
            sub_8213C980(aMtx, pObj + 0x110);
            aVec[0] = aVec[1] = aVec[2] = Glob_820722DC;
            memcpy(aVec2, pObj + 0x18F0, 16);
            memcpy(aVec, pObj + 0x18C0, 16);
            sub_8225DD68(aMtx, aVec);
        }
    }
    sub_82265A58();
}

// retail 822579E0 (PROVISIONAL name): one audio-thread update. When the system is active (82DE239E) it resets the first two channel entries (0x48 stride) and the 100 voice flags (0x68 stride), runs the per-frame audio update stages, and bumps the frame counter; otherwise it only signals the 82BAE0D0 event.
extern void sub_8224F810();
extern void sub_82250080();
extern void sub_82250708();
extern void sub_82250CD0();
extern void sub_82250DE0();
extern void sub_82250F90();
extern void sub_8224FEB0();
extern float sub_8254C568();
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
    AudioPlatform_PruneVoices_82251DF0();
    AudioPlatform_ServiceLoadQueue_82251F28();
    sub_8224F810();
    AudioPlatform_ProcessCommands_82255D80();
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
    AudioPlatform_UpdateVoices_8225D508(sub_8254C568());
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

// ---- audio debug console commands (retail 82258628, called by the console registration 8232C668) ----
extern void sub_82321728(void* pMgr, const void* pName, void* pCallback, int a, const void* pHelp, const void* pArgs, int b, int c); // Cmd::cConsoleCommand::Add
extern char Glob_82E4A230[], Glob_82E4A250[], Glob_82E4A270[], Glob_82E4A290[], Glob_82E4A2B0[], Glob_82E4A2D0[], Glob_82E4A2F0[], Glob_82E4A310[];
extern char Glob_820852D4[], Glob_82085298[], Glob_8208528C[], Glob_8208531C[], Glob_820852F0[], Glob_82085354[], Glob_8208532C[];
extern char Glob_820853B4[], Glob_82085368[], Glob_82085404[], Glob_820853CC[], Glob_82085470[], Glob_82085420[];
extern char Glob_820854B8[], Glob_8208547C[], Glob_820854C4[];
extern unsigned char g_bAudioReflections_82BAA609;  // retail 82BAA609 PROVISIONAL name (console A_Reflections toggle)
extern int g_nAudio_82DE247C;              // retail 82DE247C
extern unsigned char g_bAudioDebug_82DE239D;        // retail 82DE239D (console A_Debug toggle)
extern unsigned char g_bAudioTags_82DE2446;         // retail 82DE2446 (console A_Tags toggle)
extern unsigned char g_bAudioReflTags_82DE2447;     // retail 82DE2447 (console A_ReflTags toggle)
extern unsigned char g_bAudioBankTags_82DE2448;     // retail 82DE2448 (console A_BankTags toggle)
extern unsigned char g_bAudioFly_82BAA60A;          // retail 82BAA60A (console A_Fly toggle)
extern unsigned char g_bAudioObs_82DE244B;          // retail 82DE244B (console A_Obs toggle)
extern "C" int swscanf(const wchar_t* pStr, const wchar_t* pFmt, ...);
extern int g_nAudioConsoleInt_82BAA62C; // retail 82BAA62C (integer parsed by the 82258610 console command)

// retail 82258610 (PROVISIONAL name): console command handler (registered by 82258628) that parses its argument string as a decimal integer into 82BAA62C.
int sub_82258610(void* pCmd, const wchar_t* pArg)
{
    return swscanf(pArg, L"%d", &g_nAudioConsoleInt_82BAA62C);
}

// PROVISIONAL names: console command handlers, in registration order of 82258628 (A_Reflections, A_Debug, A_Tags, A_ReflTags, A_BankTags, A_Fly, A_Obs).
void AudioPlatform_CmdReflections_82258550()
{
    bool b = !g_bAudioReflections_82BAA609;
    g_bAudioReflections_82BAA609 = b;
    if (b)
        return;
    g_nAudio_82DE247C = b;
}

void AudioPlatform_CmdDebug_82258580() { g_bAudioDebug_82DE239D = !g_bAudioDebug_82DE239D; }
void AudioPlatform_CmdTags_82258598() { g_bAudioTags_82DE2446 = !g_bAudioTags_82DE2446; }
void AudioPlatform_CmdReflTags_822585B0() { g_bAudioReflTags_82DE2447 = !g_bAudioReflTags_82DE2447; }
void AudioPlatform_CmdBankTags_822585C8() { g_bAudioBankTags_82DE2448 = !g_bAudioBankTags_82DE2448; }
void AudioPlatform_CmdFly_822585E0() { g_bAudioFly_82BAA60A = !g_bAudioFly_82BAA60A; }
void AudioPlatform_CmdObs_822585F8() { g_bAudioObs_82DE244B = !g_bAudioObs_82DE244B; }

// PROVISIONAL name: registers the audio debug console commands (A_Reflections, A_Debug, A_Tags, A_ReflTags, A_BankTags, A_Fly, A_Obs, A_ObsLev)
void AudioPlatform_RegisterConsoleCommands_82258628()
{
    sub_82321728(Glob_82E4A230, Glob_820852D4, (void*)AudioPlatform_CmdReflections_82258550, 0, Glob_82085298, Glob_8208528C, 0, 0);
    sub_82321728(Glob_82E4A250, Glob_8208531C, (void*)AudioPlatform_CmdDebug_82258580, 0, Glob_820852F0, Glob_8208528C, 0, 0);
    sub_82321728(Glob_82E4A270, Glob_82085354, (void*)AudioPlatform_CmdTags_82258598, 0, Glob_8208532C, Glob_8208528C, 0, 0);
    sub_82321728(Glob_82E4A290, Glob_820853B4, (void*)AudioPlatform_CmdReflTags_822585B0, 0, Glob_82085368, Glob_8208528C, 0, 0);
    sub_82321728(Glob_82E4A2B0, Glob_82085404, (void*)AudioPlatform_CmdBankTags_822585C8, 0, Glob_820853CC, Glob_8208528C, 0, 0);
    sub_82321728(Glob_82E4A2D0, Glob_82085470, (void*)AudioPlatform_CmdFly_822585E0, 0, Glob_82085420, Glob_8208528C, 0, 0);
    sub_82321728(Glob_82E4A2F0, Glob_820854B8, (void*)AudioPlatform_CmdObs_822585F8, 0, Glob_8208547C, Glob_8208528C, 0, 0);
    sub_82321728(Glob_82E4A310, Glob_820854C4, (void*)sub_82258610, 0, Glob_8208547C, Glob_8208528C, 0, 0);
}

// ---- voice object initialisation (retail 82259B08; called from 82250708) ----
extern "C" int XAudioSubmixVoice_SetVoiceFormat(void* pVoice, const void* pFormat, void* pOut);
void AudioPlatform_ApplyVoiceEffect_8225A9B8(char* p, unsigned nStageRaw, int* pEffect, int bSkipFull); // retail 8225A9B8, defined below
extern char Glob_82D336AC[];
extern char Glob_82D336DC[];

struct AudioVoiceFormat_82259B08
{
    char  nType;
    char  nChannels;
    short pad;
    int   nSampleRate;
};

// PROVISIONAL name: initialises the 0x2C0-byte voice object p (parent bank at +0x230, submix voices at +0x2A4/+0x2A8)
void AudioPlatform_InitVoice_82259B08(char* p, int pParent, int* pSource, int* pOutput, unsigned nIndex)
{
    *(int*)(p + 0x230) = pParent;
    *(char*)(p + 0x2BD) = *(char*)(pParent + (nIndex & 0xFF) + 0xD1);
    *(float*)(p + 0x290) = g_f82BAE054;
    *(float*)(p + 0x294) = g_f82BAE054;
    *(int*)(p + 0x29C) = 0;
    *(float*)(p + 0x298) = g_f82BAE058;
    *(float*)(p + 0x2B0) = g_f82BAE058;
    *(float*)(p + 0x2B4) = g_f82BAE058;
    *(float*)(p + 0x2B8) = g_f82BAE058;
    int* pSlot = (int*)(p + 0x5C);
    for (int i = 5; i != 0; i--)
    {
        *pSlot = 0;
        pSlot += 0x1C;
    }
    int nCh = *(int*)(*(int*)(p + 0x230) + 0x34);
    *(int*)(p + 0x29C) = 0;
    int nIdx = (nCh - 1) * 8;
    AudioVoiceFormat_82259B08 fmt;
    fmt.nType = 0;
    fmt.nChannels = (char)nCh;
    fmt.nSampleRate = 48000;
    XAudioSubmixVoice_SetVoiceFormat(*(void**)(p + 0x2A8), &fmt, Glob_82D336AC + nIdx);
    char* pTab = Glob_82D336DC + nIdx;
    **(int**)(pTab + 4) = *(int*)(p + 0x2A8);
    *(int*)(*(int*)(pTab + 4) + 8) = *(int*)(p + 0x2AC);
    XAudioSubmixVoice_SetVoiceFormat(*(void**)(p + 0x2A4), &fmt, pTab);
    *(int*)(p + 0x2A0) = *pOutput;
    if (*pSource == 0)
        XAudioVoice_SetEffectState(*(void**)(p + 0x2A4), 0, 0);
    else
        AudioPlatform_ApplyVoiceEffect_8225A9B8(p, 0, pSource, 0);
}

// PROVISIONAL name: applies one reverb/effect slot description to the voice effect chain (retail 8225A9B8; called by InitVoice and 8224F4A8)
void AudioPlatform_ApplyVoiceEffect_8225A9B8(char* p, unsigned nStageRaw, int* pEffect, int bSkipFull)
{
    unsigned nStage = nStageRaw & 0xFF;
    void* pVoice = *(void**)(p + 0x2A4);
    int nEffect = pEffect[0];
    int aParam[2];
    float fParam;
    if (nEffect == 0)
    {
        aParam[0] = 0;
        XAudioVoice_SetEffectParam(pVoice, nStage, 0, 2, aParam);
        XAudioVoice_SetEffectState(*(void**)(p + 0x2A4), nStage, 0);
        return;
    }
    XAudioVoice_SetEffectState(pVoice, nStage, 1);
    if (bSkipFull == 0)
    {
        int nMode = nEffect;
        bool bCustom = false;
        if (pEffect[0] == 5)
        {
            int nCustom = *(int*)(p + ((nStageRaw + 0xA8) << 2));
            if (nCustom != 0)
            {
                aParam[0] = 5;
                XAudioVoice_SetEffectParam(*(void**)(p + 0x2A4), nStage, 0, 2, aParam);
                aParam[0] = nCustom;
                aParam[1] = 0x24;
                XAudioVoice_SetEffectParam(*(void**)(p + 0x2A4), nStage, 6, 3, aParam);
                bCustom = true;
            }
            else
                nMode = 1;
        }
        if (!bCustom)
        {
            aParam[0] = nMode;
            XAudioVoice_SetEffectParam(*(void**)(p + 0x2A4), nStage, 0, 2, aParam);
            fParam = *(float*)(pEffect + 1);
            XAudioVoice_SetEffectParam(*(void**)(p + 0x2A4), nStage, 2, 1, &fParam);
            fParam = *(float*)(pEffect + 2);
            XAudioVoice_SetEffectParam(*(void**)(p + 0x2A4), nStage, 1, 1, &fParam);
        }
    }
    fParam = *(float*)(pEffect + 3);
    XAudioVoice_SetEffectParam(*(void**)(p + 0x2A4), nStage, 3, 1, &fParam);
    fParam = *(float*)(pEffect + 4);
    XAudioVoice_SetEffectParam(*(void**)(p + 0x2A4), nStage, 4, 1, &fParam);
}

extern int Glob_82DE2484;      // retail 82DE2484, count of active audio command slots

// retail 82257D50 (PROVISIONAL name): when the system is active, resets the 8 channel objects (pointers at slot +0x68) of command slot nSlot to defaults and frees the slot (flags +0/+1 cleared, active count decremented); returns 0 without freeing when a channel is still referenced (+0x7C).
int AudioPlatform_ResetCommandSlot_82257D50(int nSlot)
{
    if (Glob_82DE239E != 0)
    {
        char* pSlot = Glob_82D57968 + nSlot * 0x88;
        char** pChan = (char**)(pSlot + 0x68);
        for (int i = 0; i < 8; i++)
        {
            char* p = pChan[i];
            if (*(int*)(p + 0x7C) != 0)
                return 0;
            p[0x50] = 0;
            *(int*)(p + 0x54) = 0;
            *(int*)(p + 0x58) = 0;
            *(float*)(p + 0x5C) = g_f82BAE044[4];
            *(float*)(p + 0x64) = g_f82BAE044[5];
            *(float*)(p + 0x68) = g_f82BAE044[5];
            *(float*)(p + 0x6C) = g_f82BAE044[5];
            *(float*)(p + 0x70) = g_f82BAE044[5];
            *(float*)(p + 0x74) = g_f82BAE044[5];
            p[0x78] = 1;
            *(float*)(p + 0x80) = g_f82BAE044[4];
            *(int*)(p + 0x60) = 0;
        }
        pSlot[0] = 0;
        pSlot[1] = 0;
        Glob_82DE2484 -= 1;
    }
    return 1;
}

// ---- audio command slot release (retail 82257BE0; called by cEquipment::Term, cGameBase::~cGameBase and others) ----
extern char Glob_82DE239E;
extern int* Glob_8309E218;     // pointer to the current owner key
extern int Glob_82C3E470;      // default owner key used when the object has none
extern int Glob_82BAA4F8;      // count of 12-byte owner entries at Glob_82D7ADDC
extern int Glob_82D7ADDC[];
extern int Glob_82D3B898[];    // 800 entries, -8 marks a free slot

// PROVISIONAL name: releases audio command slot nSlot (clears the owner pointer, resets the 8 channel entries and queues the slot id)
void AudioPlatform_ReleaseCommandSlot_82257BE0(unsigned nSlot)
{
    if (Glob_82DE239E == 0 || (int)nSlot < 0 || nSlot >= 800)
        return;
    char* pSlot = Glob_82D57968 + nSlot * 0x88;
    if (pSlot[0] == 0)
        return;
    if (pSlot[2] == 2)
    {
        int nOwner = *(int*)(pSlot + 4);
        int* pKey = *(int**)(nOwner + 0xBC);
        if (pKey == 0)
            pKey = &Glob_82C3E470;
        if (*pKey == *Glob_8309E218 && *(int*)(nOwner + 0x1224) != -2 && *(int*)(nOwner + 0x1224) != -4)
        {
            for (int i = 0; i < Glob_82BAA4F8; i++)
            {
                if (Glob_82D7ADDC[i * 3] == nOwner)
                {
                    Glob_82D7ADDC[i * 3] = 0;
                    break;
                }
            }
        }
    }
    unsigned short* pChan = (unsigned short*)(pSlot + 0xC);
    for (int i = 8; i != 0; i--)
    {
        *pChan = 0xFFFF;
        pChan += 6;
    }
    *(int*)(pSlot + 4) = 0;
    pSlot[2] = 0xC;
    for (int i = 0; i < 800; i++)
    {
        if (Glob_82D3B898[i] == -8)
        {
            Glob_82D3B898[i] = nSlot;
            return;
        }
    }
}

// ---- streaming ring buffer: fetch next block (retail 8225BD98; called by 8225C158 and 8225C3A8) ----

// PROVISIONAL name: hands out the next 0x8000-byte block (5-block ring at +0x1C) of the stream object p; *pOffset is the offset adjustment, *pBlock the block address, *pFlags optionally receives 0x180 at group boundaries
int AudioPlatform_NextStreamBlock_8225BD98(char* p, int* pOffset, int* pBlock, int* pFlags)
{
    unsigned nRead = *(unsigned*)(p + 0x24);
    if (*(unsigned*)(p + 0x28) == nRead)
    {
        *pOffset = 0;
        return 0;
    }
    unsigned nGroup = *(unsigned*)(p + 0x20);
    int nAdjust;
    if (nRead % nGroup == nGroup - 1)
    {
        char aTemp[16];
        sub_8225BB70(*(int*)(p + 4), *(int*)(p + 8), aTemp);
        nAdjust = -(int)((nGroup - 1) << 15);
    }
    else
        nAdjust = 0x8000;
    *pOffset = nAdjust;
    if (*(unsigned*)(p + 0x24) % *(unsigned*)(p + 0x20) == 0 && pFlags != 0)
        *pFlags = 0x180;
    unsigned nIndex = *(unsigned*)(p + 0x30) + *(unsigned*)(p + 0x24);
    if (*(unsigned*)(p + 0x28) == *(unsigned*)(p + 0x24) + 1)
        *(char*)(p + 0x51) = *(char*)(p + 0x4F);
    *pBlock = (int)((nIndex % 5) << 15) + *(int*)(p + 0x1C);
    *(int*)(p + 0x24) = *(int*)(p + 0x24) + 1;
    *(unsigned*)(p + 0x3C) = (*(int*)(p + 0x3C) + 1U) & 3;
    if (*(char*)(p + 0x51) != 0 && *(char*)(p + 0x4E) != 0)
    {
        *(int*)(p + 0x24) = 0;
        *(char*)(p + 0x51) = 0;
    }
    return 0;
}

// ---- streaming: kick off a stream (retail 8225C158; reads the first chunk and submits the first buffers) ----
extern "C" int XAudioSourceVoice_SubmitSourceBuffer(void* pVoice, const void* pBuffer, int nFlags);

// PROVISIONAL name: p is the start request (+4 file object, +8 dest, +0x10 64-bit offset, +0x18 size, +0x48 stream object)
void AudioPlatform_StartStream_8225C158(char* p)
{
    char* pStream = *(char**)(p + 0x48);
    char* pFile = *(char**)(p + 4);
    if (*(int*)(pStream + 0x18) == 2)
    {
        *(int*)(pStream + 0x34) = 0;
        return;
    }
    *(int*)(pFile + 0x18) = *(int*)(p + 0x14);
    *(int*)(pFile + 0x1C) = *(int*)(p + 0x10);
    void* pDest = *(void**)(p + 8);
    unsigned nSize = *(unsigned*)(p + 0x18);
    DWORD nRead[4];
    ResetEvent(*(HANDLE*)(pFile + 0xC));
    ReadFile(*(HANDLE*)(pFile + 4), pDest, nSize, nRead, (LPOVERLAPPED)(pFile + 0x10));
    WaitForSingleObject(*(HANDLE*)(pFile + 0xC), (DWORD)-1);
    int nTotal = *(int*)(pStream + 0x28) + *(int*)(pStream + 0x34);
    *(int*)(pStream + 0x28) = nTotal;
    if (*(unsigned*)(pStream + 0x2C) > 0x70000000)
    {
        *(unsigned*)(pStream + 0x2C) = *(unsigned*)(pStream + 0x2C) + 0x90000000;
        *(int*)(pStream + 0x28) = nTotal - 0x70000000;
        *(int*)(pStream + 0x24) = *(int*)(pStream + 0x24) - 0x70000000;
    }
    if (*(int*)(pStream + 0x18) == 0)
    {
        unsigned aOffset[1];
        int aBlock[1];
        sub_8225BB70(*(int*)(pStream + 4), *(int*)(pStream + 8), aOffset);
        if (aOffset[0] < 0x28001)
        {
            XAudioSourceVoice_SubmitSourceBuffer(*(void**)(pStream + 0xC), aBlock, 1);
            *(int*)(pStream + 0x34) = 0;
            *(int*)(pStream + 0x10) = *(int*)(pStream + 0x10) + 1;
            *(int*)(pStream + 0x18) = 1;
        }
        else
        {
            for (int i = 3; i != 0; i--)
            {
                AudioPlatform_NextStreamBlock_8225BD98(pStream, (int*)aOffset, aBlock, 0);
                XAudioSourceVoice_SubmitSourceBuffer(*(void**)(pStream + 0xC), aBlock, *(char*)(pStream + 0x51) != 0);
                *(int*)(pStream + 0x10) = *(int*)(pStream + 0x10) + 1;
            }
            *(int*)(pStream + 0x34) = 0;
            *(int*)(pStream + 0x18) = 1;
        }
    }
    else
    {
        *(char*)(pStream + 0x4F) = (*(char*)(pStream + 0x50) != 0 && *(char*)(pStream + 0x4E) == 0) ? 1 : 0;
        *(int*)(pStream + 0x34) = 0;
    }
}

// ---- streaming worker thread (retail 8225C3A8) ----
extern "C" int XAudioWaitForMultipleObjects(unsigned nCount, void* pHandles, int bWaitAll, unsigned nTimeout, int bAlertable);
extern "C" int XAudioEventSet_82A4FA60(void* pEvent);
extern int LockedVirt38(int p); // retail 82A49B18
extern char Glob_82D33BEC[];    // retail 82D33BEC, 9 wait handles (8 slot events + quit event)
extern CRITICAL_SECTION Glob_82D336F4; // retail 82D336F4

// PROVISIONAL name: wakes per slot event, advances the slot's read index and queues up to 3 stream blocks on the voice.
int AudioPlatform_StreamThread_8225C3A8()
{
    int nSlot = XAudioWaitForMultipleObjects(9, Glob_82D33BEC, 0, (unsigned)-1, 0);
    for (;;)
    {
        if (nSlot == 8)
            return 0;
        EnterCriticalSection(&Glob_82D336F4);
        char* pSlot = Glob_82D33C58 + nSlot * 0x58;
        if (*(int*)(pSlot + 0x38) != *(int*)(pSlot + 0x3C))
        {
            *(unsigned*)(pSlot + 0x38) = (*(int*)(pSlot + 0x38) + 1U) & 3;
            *(int*)(pSlot + 0x2C) = *(int*)(pSlot + 0x2C) + 1;
            if (1 < (unsigned)(*(int*)(pSlot + 0x28) - *(int*)(pSlot + 0x24)) && pSlot[0x4F] == 0)
                XAudioEventSet_82A4FA60(**(void***)(pSlot + 0x44));
            if (pSlot[0x51] == 0)
            {
                unsigned nQueued = *(unsigned*)(pSlot + 0x10);
                while (nQueued < 3)
                {
                    int nBlockSize[1];
                    int aBuffer[8];
                    AudioPlatform_NextStreamBlock_8225BD98(pSlot, nBlockSize, aBuffer, 0);
                    if (nBlockSize[0] == 0)
                    {
                        if (*(int*)(pSlot + 0x10) < 2)
                        {
                            Glob_82DE248D = 1;
                            LockedVirt38(*(int*)(pSlot + 0xC));
                        }
                        break;
                    }
                    XAudioSourceVoice_SubmitSourceBuffer(*(void**)(pSlot + 0xC), aBuffer, pSlot[0x51] != 0);
                    nQueued = *(int*)(pSlot + 0x10) + 1;
                    *(unsigned*)(pSlot + 0x10) = nQueued;
                }
            }
        }
        LeaveCriticalSection(&Glob_82D336F4);
        nSlot = XAudioWaitForMultipleObjects(9, Glob_82D33BEC, 0, (unsigned)-1, 0);
    }
}

// retail 8225A828 - PROVISIONAL name: store the listener/emitter matrix at +0x240..0x270 and its velocity at +0x280 (explicit pVelocity, else (newPos - oldPos) * reciprocal frame time once primed)
void AudioPlatform_SetTransform_8225A828(char* pThis, const XMVECTOR* pMatrix, const XMVECTOR* pVelocity)
{
    if (pVelocity == 0)
    {
        if (pThis[0x2BC] == 0)
        {
            pThis[0x2BC] = 1;
        }
        else
        {
            XMVECTOR vDelta = XMVectorSubtract(pMatrix[3], *(XMVECTOR*)(pThis + 0x270));
            *(XMVECTOR*)(pThis + 0x280) = XMVectorMultiply(vDelta, XMVectorReplicate(Glob_82BAA630));
        }
    }
    else
    {
        *(XMVECTOR*)(pThis + 0x280) = *pVelocity;
        pThis[0x2BC] = 1;
    }
    *(XMVECTOR*)(pThis + 0x240) = pMatrix[0];
    *(XMVECTOR*)(pThis + 0x250) = pMatrix[1];
    *(XMVECTOR*)(pThis + 0x260) = pMatrix[2];
    *(XMVECTOR*)(pThis + 0x270) = pMatrix[3];
}

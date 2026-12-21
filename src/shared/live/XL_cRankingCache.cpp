// PROVISIONAL file and class names: periodic upload of the two statistics ranking cache blocks.
#include <xtl.h>
#include "XL_cLive.h"

extern void* XL_SingletonInstance_821FA3D8();
float g_fStandInSecondsPerTick = 0.0f; // retail 82DE2670

class cStandInRankingBlock
{
public:
    virtual void Upload();
};

class cStandInRankingCache
{
public:
    void Update();
    char m_Unknown00[0x10];
    bool m_abPending[2];               // +0x10
    unsigned __int64 m_anStartTick[2]; // +0x14
};

// retail 824345F0: a pending block is uploaded 30 seconds after it was queued
void cStandInRankingCache::Update()
{
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    for (unsigned int i = 0; i < 2; ++i)
    {
        if (!m_abPending[i])
            continue;
        float fElapsed = (float)(unsigned __int64)(now.QuadPart - m_anStartTick[i]) * g_fStandInSecondsPerTick;
        if (fElapsed < 30.0f)
            continue;
        Live::Log(L"Uploading statistics ranking cache - block %d", i);
        cStandInRankingBlock** ppBlock;
        if (i == 0)
            ppBlock = (cStandInRankingBlock**)((char*)XL_SingletonInstance_821FA3D8() + 0xC9C);
        else
            ppBlock = (cStandInRankingBlock**)((char*)XL_SingletonInstance_821FA3D8() + 0x1128);
        (*ppBlock)->Upload();
    }
}

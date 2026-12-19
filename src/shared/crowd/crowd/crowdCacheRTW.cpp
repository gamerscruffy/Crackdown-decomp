#include "fundamental/Memory.h"
#include "gameobjectmanager/cGameBase.h"

// Crowd cache (Crowd/Crowd/crowdCacheRTW.cpp). The class is not modeled yet; the cache objects are 0x700 bytes each.
extern int g_nCrowdObj_82D7C620;                              // retail 82D7C620
extern int g_nCrowdObj_82D7C624;                              // retail 82D7C624
extern float g_fCrowdCache_82D7C634;                          // retail 82D7C634
extern int g_nCrowdCache_82D7FFA0;                            // retail 82D7FFA0
extern int g_nCrowdCache_82D7FFB0;                            // retail 82D7FFB0
extern char g_aCrowdCacheRecs_82D7C650[];                     // retail 82D7C650, 0x132 records of 0x30 bytes (vector at +0, zero words at -0x10 and +0x10)
extern int g_nCrowdObj_82D7C628;                              // retail 82D7C628
extern int g_nCrowdObj_82D7C630;                              // retail 82D7C630
extern float g_fCrowdCacheCfg_82BAA140;                       // retail 82BAA140 (writable data, copied into the config)

struct sCrowdCacheConfig
{
    int m_nType;           // 2
    int m_nCount;          // 1000
    float m_fEpsilon;      // retail 8206F4AC (about 9.2465e-12)
    float m_fData;         // 82BAA140
    float m_f100;          // 100.0f
    float m_f400;          // 400.0f
    float m_f04;           // 0.4f
};

extern int sub_823337E8(void* pMem, int nKind, sCrowdCacheConfig* pConfig); // retail 823337E8, constructor of the cache object, declared only

// retail 823355F8 - PROVISIONAL name: creates the two crowd cache objects 82D7C620 (kind 1) and 82D7C624 (kind 2) from one default configuration, then resets the flag 82D7C630, the counters 82D7FFA0/82D7FFB0 and the 0x132 cache records (vector 1,1,1,1 each).
void CrowdCache_Create_823355F8()
{
    sCrowdCacheConfig cfg;
    cfg.m_fEpsilon = 2.0f;
    cfg.m_fData = 580.0f;
    cfg.m_f100 = 50.0f;
    cfg.m_f400 = 150.0f;
    cfg.m_f04 = 1.0f;
    cfg.m_nType = 1;
    g_fCrowdCache_82D7C634 = 1.0f;
    cfg.m_nCount = 1500;
    void* pMem = Fun_Runtime::FunMalloc(0x700, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0x128B);
    if (pMem == 0)
        g_nCrowdObj_82D7C620 = 0;
    else
        g_nCrowdObj_82D7C620 = sub_823337E8(pMem, 1, &cfg);
    pMem = Fun_Runtime::FunMalloc(0x700, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0x128C);
    if (pMem == 0)
        g_nCrowdObj_82D7C624 = 0;
    else
        g_nCrowdObj_82D7C624 = sub_823337E8(pMem, 2, &cfg);
    g_nCrowdObj_82D7C630 = 1;
    g_nCrowdCache_82D7FFB0 = 0;
    g_nCrowdCache_82D7FFA0 = 0;
    char* pRec = g_aCrowdCacheRecs_82D7C650;
    for (int i = 0x132; i != 0; --i)
    {
        float* pVec = reinterpret_cast<float*>(pRec);
        pVec[0] = 1.0f;
        pVec[1] = 1.0f;
        pVec[2] = 1.0f;
        pVec[3] = 1.0f;
        *reinterpret_cast<int*>(pRec - 0x10) = 0;
        *reinterpret_cast<int*>(pRec + 0x10) = 0;
        pRec += 0x30;
    }
}

// retail 82335750 - PROVISIONAL name: creates the crowd cache object 82D7C628 (kind 1) with its default configuration, after raising the 82D7C630 flag.
void CrowdCache_CreateKind1_82335750()
{
    sCrowdCacheConfig cfg;
    cfg.m_fEpsilon = 9.246519348804494e-12f;
    cfg.m_fData = g_fCrowdCacheCfg_82BAA140;
    cfg.m_f100 = 100.0f;
    cfg.m_f400 = 400.0f;
    cfg.m_f04 = 0.4f;
    g_nCrowdObj_82D7C630 = 1;
    cfg.m_nType = 2;
    cfg.m_nCount = 1000;
    void* pMem = Fun_Runtime::FunMalloc(0x700, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0x12F2);
    if (pMem == 0)
        g_nCrowdObj_82D7C628 = 0;
    else
        g_nCrowdObj_82D7C628 = sub_823337E8(pMem, 1, &cfg);
}

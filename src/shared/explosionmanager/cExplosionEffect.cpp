// z:\rtw\depts\prog\libraries\shared\explosionmanager\cExplosionEffect.cpp
// Retail 82371C00..82372070 (constructor, deleting destructor, Initialise, destructor). The rest of the
// class (823724C0, 82372830 done, 82372958, 82372B88, 82372130) is not decompiled yet.
#include "cExplosionEffect.h"
#include "cExplosionLevelInfo.h"
#include <string.h>
#include <math.h>

// PROVISIONAL stand-ins until gameobjectmanager / character are decompiled. Only the one fact this file
// relies on is modelled: retail's cGameBase has its Fun_Runtime::cSafeDeletable base at +0x20 (Burn's
// cNonGameBase: +0x1c), so a pointer to it is target+0x20 with a null check, and CHARACTER::cCharacter
// derives from cGameBase at +0 (Initialise converts both the same way).
class cGameBase_ProvisionalBases
{
public:
    virtual ~cGameBase_ProvisionalBases();
    unsigned char m_Unknown04[0x1c];
};
class cGameBase : public cGameBase_ProvisionalBases, public Fun_Runtime::cSafeDeletable
{
};
namespace CHARACTER
{
class cCharacter : public cGameBase
{
};
} // namespace CHARACTER

// This file's copy of the shared constant block (int 0, 1, 2, 100, float 0, 1, 2, 100, ...; every
// explosionmanager function reads the copy at 82C3E364). Retail reloads it after every store, so it is
// not a compile-time constant here; see cClass.cpp's g_nZero (82C3E3F0) for the cClass copy. Names
// provisional.
extern int g_nZero;   // retail 82C3E364
extern float g_fZero; // retail 82C3E374

// PROVISIONAL stand-in: retail's physics cBody has its cSafeDeletable base at +0x20 (82372830 tests/stores body+0x20).
namespace PHYSICS
{
class cBody_ProvisionalBases
{
public:
    virtual ~cBody_ProvisionalBases();
    unsigned char m_Unknown04[0x1c];
};
class cBody : public cBody_ProvisionalBases, public Fun_Runtime::cSafeDeletable
{
};
} // namespace PHYSICS

namespace ExplosionManager
{

// retail 82371C00
cExplosionEffect::cExplosionEffect()
    : m_pNextEffect(0),
      m_pPrevEffect(0),
      m_vDirectionOffset(g_fZero, g_fZero, g_fZero),
      m_fAccumulationRadius(g_fZero),
      m_fVFXScale(g_fZero),
      m_fMaxDamage(g_fZero),
      m_fMinDamage(g_fZero),
      m_fMaxForce(g_fZero),
      m_fDamageRadius(g_fZero),
      m_fDecalRadius(g_fZero),
      m_fExplosionSoundVolume(g_fZero),
      m_nExplosionTime(g_nZero),
      m_nEndTime_msec(0),
      m_nExplosionEffectLevel(-1),
      m_nWaterExplosionVFXID(-1),
      m_nMaterialId((unsigned short)g_nZero),
      m_bVisible(false),
      m_bApplyDecal(false),
      m_bDetonating(false),
      m_bForCrowd(false),
      m_nLevel(0),
      m_eDetType(eDT_Unknown2)
{
    // m_mtxTransform: Mtx's default constructor writes the identity (retail stores 1.0/0.0 literals).
}

// retail 82372070 (the members and cExplosionBodyCollector's vectors are destroyed implicitly)
cExplosionEffect::~cExplosionEffect()
{
}

// retail 82371DE0
void cExplosionEffect::Initialise(cGameBase* pInstigator, CHARACTER::cCharacter* pAttacker, bool bForCrowd,
                                  const cExplosionLevelInfo& info, const Fun_Runtime::Mtx& mtxTransform,
                                  eDetonationType eDetType, unsigned short nMaterialId, bool bVisible,
                                  bool bApplyDecal)
{
    m_pInstigator = pInstigator;
    m_pAttacker = pAttacker;
    m_bForCrowd = bForCrowd;
    m_mtxTransform = mtxTransform;
    m_eDetType = eDetType;
    m_nMaterialId = nMaterialId;
    m_bVisible = bVisible;
    m_vDirectionOffset = info.m_vDirectionOffset;
    m_fAccumulationRadius = info.m_fAccumulationRadius;
    m_fDamageRadius = info.m_fDamageRadius;
    m_fExplosionSoundVolume = info.m_fExplosionSoundVolume;
    m_fDecalRadius = info.m_fDecalRadius;
    m_fMaxDamage = info.m_fMaxDamage;
    m_fMinDamage = info.m_fMinDamage;
    // ORIGINAL BUG: the time is truncated to whole seconds before the scale to msec (fctiwz, then
    // mulli 1000), so 0.5 s gives 0 ms and 1.5 s gives 1000 ms.
    m_nExplosionTime = (int)info.m_fExplosionTime * 1000;
    m_fMaxForce = info.m_fMaxForce;
    m_nExplosionEffectLevel = info.m_nExplosionEffectLevel;
    m_fVFXScale = info.m_fVFXScale;
    m_nWaterExplosionVFXID = info.m_nWaterExplosionVFXID;
    m_bDetonating = false;
    m_nEndTime_msec = 0;
    m_bApplyDecal = bApplyDecal;
}

extern char* CrowdThreatManager_Create_82335F28();                                                  // retail 82335F28
extern void CrowdPhysicsManager_AddSample_82336020(char* pThis, __vector4 vPos, int nValue, unsigned char bQueue, float fValue); // retail 82336020
extern void sub_823724C0(cExplosionEffect* pThis);                                                  // retail 823724C0
typedef Fun_Runtime::cSafeDeletablePointer<PHYSICS::cBody> BodyPtr;
void ExplosionBodyList_Erase_823764D0(BodyPtr** ppEnd, BodyPtr* pFirst, int nCount); // retail 823764D0
extern void* sub_82140960(void* pPool, int nSize);                                                  // retail 82140960 (cSmallBlockAllocator::Allocate)
extern void sub_82140718(float fVolume, void* pEvent, int nType, int pSource);                      // retail 82140718 (cSoundEvent::cSoundEvent)
extern void sub_82140A40(void* pMgr, void* pEvent);                                                 // retail 82140A40 (cAIEventManager::Post)
extern char* sub_829887F8(void* pMem, float* pAabb, int nFlags);                                    // retail 829887F8
extern void sub_82981E40(void* pObj, char* pPhantom);                                               // retail 82981E40
extern char* sub_82284BE0(void* pCameras);                                                          // retail 82284BE0 (Ret1stPlayerCamera)
extern char* sub_82284C40(void* pCameras);                                                          // retail 82284C40 (Ret2ndPlayerCamera)
extern void sub_82296978(char* pCamera, float f1, float f2);                                        // retail 82296978
extern char g_bUnknown82BAA3C9;                                                                     // retail 82BAA3C9
extern char g_aSoundPool_82BACF90[];                                                                // retail 82BACF90
extern char Vtbl_8209E024[];                                                                        // retail 8209E024
extern char Vtbl_8207C2F0[];                                                                        // retail 8207C2F0
extern char Vtbl_820C49A0[];                                                                        // retail 820C49A0
extern char g_aConsts_820709A8[];                                                                   // retail 820709A8 (float table)
extern char** g_pAllocator_82D1AEE8;                                                                // retail 82D1AEE8
extern void* g_pUnknown82DE3EEC;                                                                    // retail 82DE3EEC
extern void* g_pCameras_82DE2574;                                                                   // retail 82DE2574
extern char* g_pAIEventMgr_82DE23A4;                                                                // retail 82DE23A4
extern char* g_pUnknown82DE2674;                                                                    // retail 82DE2674

// retail 823764D0 - PROVISIONAL name: erase(first, first + nCount) of a BodyList (called with the whole list from 82372130 / 82372958):
// the tail after the range is assigned down onto first (weak-pointer assignment), the end pointer is set, then the leftover elements
// are destroyed through virtual slot 0.
void ExplosionBodyList_Erase_823764D0(BodyPtr** ppEnd, BodyPtr* pFirst, int nCount)
{
    BodyPtr* pEnd = *ppEnd;
    BodyPtr* pSrc = pFirst + nCount;
    for (; pSrc != pEnd; ++pSrc)
    {
        *pFirst = *pSrc;
        ++pFirst;
    }
    BodyPtr* pOldEnd = pFirst + nCount;
    *ppEnd = pFirst;
    for (; pFirst != pOldEnd; ++pFirst)
        (*reinterpret_cast<void (**)(BodyPtr*, int)>(*reinterpret_cast<char**>(pFirst)))(pFirst, 0);
}

// retail 82372130 - PROVISIONAL name (declared as Unknown82372130): starts the explosion once. Sets m_bDetonating, queues the crowd
// threat/physics sample (82BAA3C9 set), computes the end time from the clock, runs 823724C0 when visible, sorts both body lists
// (823764D0), posts the sound event (type 0x15) to the AI event manager, creates the damage phantom from the box
// (position -/+ m_fDamageRadius) and tells both player cameras the squared distance to the explosion.
void cExplosionEffect::Unknown82372130()
{
    char* pThis = reinterpret_cast<char*>(this);
    if (m_bDetonating)
        return;
    __declspec(align(16)) float vPos[4];
    memcpy(vPos, pThis + 0x2050, 16);
    m_bDetonating = true;
    if (g_bUnknown82BAA3C9 != 0)
    {
        float fRadius = m_fAccumulationRadius;
        CrowdPhysicsManager_AddSample_82336020(CrowdThreatManager_Create_82335F28(), *reinterpret_cast<__vector4*>(vPos), 0x7D0, 1, fRadius);
    }
    m_nEndTime_msec = m_nExplosionTime + *reinterpret_cast<int*>(*reinterpret_cast<char**>(g_pUnknown82DE2674 + 0x274) + 0x20);
    if (m_bVisible)
        sub_823724C0(this);
    ExplosionBodyList_Erase_823764D0(reinterpret_cast<BodyPtr**>(pThis + 0x10), reinterpret_cast<BodyPtr*>(pThis + 0x20), (*reinterpret_cast<int*>(pThis + 0x10) - (reinterpret_cast<int>(pThis) + 0x20)) >> 4);
    ExplosionBodyList_Erase_823764D0(reinterpret_cast<BodyPtr**>(pThis + 0x1010), reinterpret_cast<BodyPtr*>(pThis + 0x1020), (*reinterpret_cast<int*>(pThis + 0x1010) - (reinterpret_cast<int>(pThis) + 0x1020)) >> 4);

    int nAttacker = *reinterpret_cast<int*>(pThis + 0x208C);
    if (nAttacker != 0 && nAttacker - 0x20 != 0)
    {
        char* pAiMgr = g_pAIEventMgr_82DE23A4;
        if (*reinterpret_cast<unsigned*>(pAiMgr + 0xA8) < 0x5DC)
        {
            char* pEv = reinterpret_cast<char*>(sub_82140960(g_aSoundPool_82BACF90, 0x60));
            if (pEv != 0)
            {
                int nSource = (nAttacker == 0 || nAttacker - 0x20 == 0) ? 0 : nAttacker;
                sub_82140718(m_fExplosionSoundVolume, pEv, 0x15, nSource);
                *reinterpret_cast<char**>(pEv) = Vtbl_8209E024;
                *reinterpret_cast<char**>(pEv + 0x14) = Vtbl_8207C2F0;
                *reinterpret_cast<char**>(pEv + 0x1C) = Vtbl_820C49A0;
                *reinterpret_cast<float*>(pEv + 0x50) = vPos[0];
                *reinterpret_cast<float*>(pEv + 0x54) = vPos[1];
                *reinterpret_cast<float*>(pEv + 0x58) = vPos[2];
                *reinterpret_cast<float*>(pEv + 0x5C) = *reinterpret_cast<float*>(g_aConsts_820709A8 + 0x1924);
            }
            // ORIGINAL BUG: the event is posted even when the allocation failed (pEv == 0)
            sub_82140A40(pAiMgr, pEv);
        }
    }

    float fR = m_fDamageRadius;
    float fW = *reinterpret_cast<float*>(g_aConsts_820709A8 + 0x1934);
    __declspec(align(16)) float aAabb[8];
    aAabb[0] = vPos[0] - fR; aAabb[1] = vPos[1] - fR; aAabb[2] = vPos[2] - fR; aAabb[3] = fW;
    aAabb[4] = fR + vPos[0]; aAabb[5] = vPos[1] + fR; aAabb[6] = vPos[2] + fR; aAabb[7] = fW;
    char* pMem = (*reinterpret_cast<char* (**)(char**, int, int)>(*g_pAllocator_82D1AEE8 + 0x10))(g_pAllocator_82D1AEE8, 0xA0, 0x2E);
    *reinterpret_cast<unsigned short*>(pMem + 4) = 0xA0;
    char* pPhantom = sub_829887F8(pMem, aAabb, 0x19);
    *reinterpret_cast<char**>(pThis + 0x2090) = pPhantom;
    sub_82981E40(g_pUnknown82DE3EEC, pPhantom);

    float fF1 = *reinterpret_cast<float*>(g_aConsts_820709A8);
    char* pCam = sub_82284BE0(g_pCameras_82DE2574);
    for (int n = 0; n < 2; ++n)
    {
        if (n == 1)
        {
            pCam = sub_82284C40(g_pCameras_82DE2574);
            if (pCam == 0)
                break;
        }
        float aTmp[4];
        float* pP = (*reinterpret_cast<float* (**)(float*, char*)>(**reinterpret_cast<char***>(pCam + 0x20) + 0xC))(aTmp, pCam + 0x20);
        float dx = pP[0] - vPos[0], dy = pP[1] - vPos[1], dz = pP[2] - vPos[2];
        sub_82296978(pCam, fF1, dx * dx + dy * dy + dz * dz);
    }
}

extern void sub_8213C980(float* pOut, void* pSrc);                                       // retail 8213C980
extern void sub_821858C0(float* pMat, float* pDir);                                       // retail 821858C0
extern void sub_82185FF0(float* pMat);                                                    // retail 82185FF0
extern void sub_825E3AD8(float fScale, void* pMgr, int nEffect, float* pMat, int a, int b, int c, int d); // retail 825E3AD8 (VFX::cParticleEffectManager::SpawnParticleEffect)
extern void sub_825D90A8(float fSize, void* pMgr, int nA, int nTex, float* pMat, float* pVec, int nB, int nC, int nD, float* pS54, float* pS5C); // retail 825D90A8
extern char g_aConsts_820722DC[];                                                         // retail 820722DC (float table; entries at -0xDC, -0x10, 0)
extern char g_aConsts_83198300[];                                                         // retail 83198300 (float at +0x118)
extern char g_aMaterialTable_83194EF0[];                                                  // retail 83194EF0 (0x68-byte entries)
extern void* g_pParticleMgr_82D9D8F0;                                                     // retail 82D9D8F0
extern void* g_pDecalMgr_82DE4344;                                                        // retail 82DE4344

// retail 823724C0 - PROVISIONAL name: spawns the explosion particle effect (and, with m_bApplyDecal, the decal) at the explosion matrix.
// The matrix rows are scaled by 1.5 * m_fDamageRadius * m_fVFXScale; detonation type 1 uses an axis-aligned scaled matrix with the
// water effect id, the others the transform's own rotation and the effect id picked from the material table (83194EF0).
void sub_823724C0(cExplosionEffect* pEffect)
{
    char* pThis = reinterpret_cast<char*>(pEffect);
    float vPos[4];
    memcpy(vPos, pThis + 0x2050, 16);
    float fScale = *reinterpret_cast<float*>(pThis + 0x20A8) * *reinterpret_cast<float*>(g_aConsts_820722DC - 0xDC) * *reinterpret_cast<float*>(pThis + 0x2098);
    float fZero = *reinterpret_cast<float*>(g_aConsts_820722DC);
    float fOne = *reinterpret_cast<float*>(g_aConsts_820722DC - 0x10);
    float fSpawnScale = *reinterpret_cast<float*>(g_aConsts_83198300 + 0x118);
    if (*reinterpret_cast<int*>(pThis + 0x20D0) == 1)
    {
        float aMat[16];
        aMat[0] = fOne * fScale;  aMat[1] = fZero * fScale; aMat[2] = fZero * fScale; aMat[3] = 0.0f;
        aMat[4] = fZero * fScale; aMat[5] = fOne * fScale;  aMat[6] = fZero * fScale; aMat[7] = 0.0f;
        aMat[8] = fZero * fScale; aMat[9] = fZero * fScale; aMat[10] = fOne * fScale; aMat[11] = 0.0f;
        aMat[12] = vPos[0]; aMat[13] = vPos[1]; aMat[14] = vPos[2]; aMat[15] = 0.0f;
        sub_825E3AD8(fSpawnScale, g_pParticleMgr_82D9D8F0, *reinterpret_cast<int*>(pThis + 0x20C0), aMat, 0, 0, 0, 1);
        return;
    }

    __declspec(align(16)) float aMat[16];
    sub_8213C980(aMat, pThis + 0x2020);
    for (int i = 0; i < 12; ++i)
        aMat[i] *= fScale;
    char* pEntry = g_aMaterialTable_83194EF0 + *reinterpret_cast<unsigned short*>(pThis + 0x20C4) * 0x68;
    if (*pEntry == 0)
        pEntry = g_aMaterialTable_83194EF0;
    int nTex = *reinterpret_cast<int*>(pEntry + 0x50);
    char* pEntry2 = g_aMaterialTable_83194EF0;
    if (g_aMaterialTable_83194EF0[*reinterpret_cast<unsigned short*>(pThis + 0x20C4) * 0x68] != 0)
        pEntry2 = g_aMaterialTable_83194EF0 + *reinterpret_cast<unsigned short*>(pThis + 0x20C4) * 0x68;
    int nIdx = ((*reinterpret_cast<int*>(pThis + 0x20BC) + 0xFFFF) & 0xFFFF) + 1;
    sub_825E3AD8(fSpawnScale, g_pParticleMgr_82D9D8F0, *reinterpret_cast<int*>(pEntry2 + nIdx * 4), aMat, 0, 0, nIdx, 1);

    void* pDecalMgr = g_pDecalMgr_82DE4344;
    if (pDecalMgr != 0 && *reinterpret_cast<char*>(pThis + 0x20C7) != 0)
    {
        float vDir[4];
        vDir[0] = -aMat[4]; vDir[1] = -aMat[5]; vDir[2] = -aMat[6]; vDir[3] = fZero;
        float aDecal[16];
        aDecal[0] = fOne;  aDecal[1] = fZero; aDecal[2] = fZero;
        aDecal[4] = fZero; aDecal[5] = fOne;  aDecal[6] = fZero;
        aDecal[8] = fZero; aDecal[9] = fZero; aDecal[10] = fOne;
        aDecal[12] = fZero; aDecal[13] = fZero; aDecal[14] = fZero;
        sub_821858C0(aDecal, vDir);
        sub_82185FF0(aDecal);
        aDecal[12] = vPos[0]; aDecal[13] = vPos[1]; aDecal[14] = vPos[2];
        float vOne[2];
        vOne[0] = fOne; vOne[1] = fOne;
        float vZero[4];
        vZero[0] = fZero; vZero[1] = fZero; vZero[2] = vPos[2];
        sub_825D90A8(*reinterpret_cast<float*>(pThis + 0x20AC), pDecalMgr, 1, nTex, aDecal, vZero, 6, 7, 0, vZero, vOne);
    }
}

extern void sub_82317E18(void* pOut, int r4, int a, int b, void* g1, void* g2, void* g3, int r10, int s9, int s10, int s11, int s12, int s13, int s14, int s15, float f1, float f2); // retail 82317E18
extern char g_aUnknown_8306F480[];                                                        // retail 8306F480
char ExplosionEffect_ApplyToBody_82372B88(cExplosionEffect* pThis, PHYSICS::cBody* pBody, void* pBuf); // retail 82372B88

// retail 82372958 - PROVISIONAL name: for every body collected by the phantom query that is not yet in the damaged list, runs 82372B88
// on it; when that accepts the body it is moved to the damaged list (a weak pointer copy) and gets virtual 0x2B0 with the query result
// (+0x64), then virtual 0x114 when that returns non-zero, and virtual 0x2F8 (1). Finally sorts the damaged list (823764D0).
void cExplosionEffect::UpdateExplosion()
{
    char* pThis = reinterpret_cast<char*>(this);
    char aBuf[0xD0];
    sub_82317E18(aBuf, 0, 0, 0, g_aUnknown_8306F480, g_aUnknown_8306F480, g_aUnknown_8306F480, 0, 0, 0, -1, 0, 0, 1, -1,
                 *reinterpret_cast<float*>(g_aConsts_820722DC), *reinterpret_cast<float*>(g_aConsts_820722DC));
    BodyList::iterator it = m_vpBodiesCollected.begin();
    while (it != m_vpBodiesCollected.end())
    {
        PHYSICS::cBody* pBody = *it;
        if (pBody != 0)
        {
            BodyList::iterator jt = m_vpBodiesDamaged.begin();
            while (jt != m_vpBodiesDamaged.end() && static_cast<PHYSICS::cBody*>(*jt) != pBody)
                ++jt;
            if (jt == m_vpBodiesDamaged.end() && ExplosionEffect_ApplyToBody_82372B88(this, pBody, aBuf) != 0)
            {
                m_vpBodiesDamaged.push_back(Fun_Runtime::cSafeDeletablePointer<PHYSICS::cBody>(pBody));
                char* pB = reinterpret_cast<char*>(pBody);
                if ((*reinterpret_cast<char (**)(char*, int)>(*reinterpret_cast<char**>(pB) + 0x2B0))(pB, *reinterpret_cast<int*>(aBuf + 0x64)) != 0)
                    (*reinterpret_cast<void (**)(char*, char*)>(*reinterpret_cast<char**>(pB) + 0x114))(pB, aBuf);
                (*reinterpret_cast<void (**)(char*, int)>(*reinterpret_cast<char**>(pB) + 0x2F8))(pB, 1);
            }
        }
        ++it;
    }
    ExplosionBodyList_Erase_823764D0(reinterpret_cast<BodyPtr**>(pThis + 0x1010), reinterpret_cast<BodyPtr*>(pThis + 0x1020), (*reinterpret_cast<int*>(pThis + 0x1010) - (reinterpret_cast<int>(pThis) + 0x1020)) >> 4);
}

extern char g_aUnknown_82072F40[];                                                        // retail 82072F40 (float table: -0xC74, -0xC64, 0)
extern float g_f820EDD98;                                                                 // retail 820EDD98
extern int g_nUnknown82E523F0;                                                            // retail 82E523F0
extern char* sub_822A30D8(char* pBody);                                                   // retail 822A30D8
extern char* sub_822A31B8(char* pBody);                                                   // retail 822A31B8
extern char sub_82494600(float* pPos, float* pTo, int nMask, float* pOut, int a, char* pBody, int b); // retail 82494600
extern void sub_82317920(void* pBuf, int nType, char* pAttacker, char* pInstigator, float* pPos, float* pDir, float* pNormal,
                         int s9, int s10, int s11, int s12, int s13, float fDamage, float fForce); // retail 82317920
extern char g_aUnknown_82C3E364[];                                                        // retail 82C3E364 (float table: +0x10, +0x14)

// retail 82372B88 - PROVISIONAL name: decides whether the explosion hurts pBody and fills the damage record pBuf. The body must accept
// virtual 0x2B0 with the record's +0x64, sit within m_fDamageRadius of the explosion centre and (when it has the 82E523F0 interface
// and a driver/rider link) not be shielded: a probe (82494600, mask 0x68701) that hits blocks it. Damage and force fall off
// quadratically from max to min over the radius, the direction is the normalised offset (+ m_vDirectionOffset). 82317920 fills the
// record, whose +0x40 receives the explosion centre.
char ExplosionEffect_ApplyToBody_82372B88(cExplosionEffect* pEffect, PHYSICS::cBody* pBodyArg, void* pBufArg)
{
    char* pThis = reinterpret_cast<char*>(pEffect);
    char* pBody = reinterpret_cast<char*>(pBodyArg);
    char* pBuf = reinterpret_cast<char*>(pBufArg);
    if ((*reinterpret_cast<char (**)(char*, int)>(*reinterpret_cast<char**>(pBody) + 0x2B0))(pBody, *reinterpret_cast<int*>(pBuf + 0x64)) == 0)
        return 0;

    float fZero = *reinterpret_cast<float*>(g_aUnknown_82072F40 - 0xC64);
    __declspec(align(16)) float vCentre[4];
    memcpy(vCentre, pThis + 0x2050, 16);
    __declspec(align(16)) float vBody[4];
    vBody[0] = fZero; vBody[1] = fZero; vBody[2] = fZero;
    (*reinterpret_cast<void (**)(char*, float*)>(*reinterpret_cast<char**>(pBody) + 0x154))(pBody, vBody);
    float fRadius = *reinterpret_cast<float*>(pThis + 0x20A8);
    float dx = vBody[0] - vCentre[0], dy = vBody[1] - vCentre[1], dz = vBody[2] - vCentre[2];
    float fDistSq = dx * dx + dy * dy + dz * dz;
    if (fDistSq > fRadius * fRadius)
        return 0;

    __declspec(align(16)) float vBodyW[4];
    vBodyW[0] = vBody[0]; vBodyW[1] = vBody[1]; vBodyW[2] = vBody[2];
    float fOne = *reinterpret_cast<float*>(g_aUnknown_82072F40 - 0xC74);
    vBodyW[3] = fOne;
    __declspec(align(16)) float vNormal[4];
    vNormal[0] = fZero; vNormal[1] = fZero; vNormal[2] = fZero;
    bool bFree = true;
    char* pIface = pBody + 0x34;
    if ((*reinterpret_cast<char (**)(char*, int)>(*reinterpret_cast<char**>(pIface) + 4))(pIface, g_nUnknown82E523F0) != 0
        && *reinterpret_cast<int*>(pBody + 0x141C) != 0 && *reinterpret_cast<int*>(pBody + 0x141C) - 0x20 != 0
        && (sub_822A30D8(pBody) != 0 || (sub_822A31B8(pBody) != 0 && *reinterpret_cast<int*>(sub_822A31B8(pBody) + 0xC68) != 0)))
    {
        __declspec(align(16)) float vProbe[4];
        memcpy(vProbe, vCentre, 16);
        __declspec(align(16)) float aRec[12]; // probe result at 0xD0: +0x10 normal, +0x20 fraction
        aRec[4] = fZero; aRec[5] = fZero; aRec[6] = fZero;
        if (sub_82494600(vProbe, vBody, 0x68701, aRec, 0, pBody, 0) != 0)
        {
            vProbe[0] = vCentre[0] + dx * aRec[8];
            vProbe[1] = vCentre[1] + dy * aRec[8];
            vProbe[2] = vCentre[2] + dz * aRec[8];
            memcpy(vNormal, aRec + 4, 16);
            bFree = false;
        }
    }
    if (!bFree)
        return 0;

    float fDist = static_cast<float>(sqrt(static_cast<double>(fDistSq)));
    float fT = fDist / fRadius;
    float fMax = *reinterpret_cast<float*>(pThis + 0x209C);
    float fMin = *reinterpret_cast<float*>(pThis + 0x20A0);
    float fDamage = (fMin - fMax) * fT * fT + fMax;
    float fC10 = *reinterpret_cast<float*>(g_aUnknown_82C3E364 + 0x10);
    float vDir[4];
    if (fDist > g_f820EDD98)
    {
        float vv[3];
        vv[0] = dx + *reinterpret_cast<float*>(pThis + 0x2060);
        vv[1] = dy + *reinterpret_cast<float*>(pThis + 0x2064);
        vv[2] = dz + *reinterpret_cast<float*>(pThis + 0x2068);
        float fLenSq = vv[0] * vv[0] + vv[1] * vv[1] + vv[2] * vv[2];
        float fInv = (fLenSq == 0.0f) ? 0.0f : 1.0f / static_cast<float>(sqrt(static_cast<double>(fLenSq)));
        vDir[0] = vv[0] * fInv; vDir[1] = vv[1] * fInv; vDir[2] = vv[2] * fInv;
    }
    else
    {
        vDir[0] = *reinterpret_cast<float*>(g_aUnknown_82C3E364 + 0x14);
        vDir[1] = fC10;
        vDir[2] = fC10;
    }
    vDir[3] = fOne;
    float fMaxForce = *reinterpret_cast<float*>(pThis + 0x20A4);
    float fForce = (fC10 - fMaxForce) * fT * fT + fMaxForce;
    int nForceFlag = 2;
    if (fForce < *reinterpret_cast<float*>(g_aUnknown_82072F40))
        nForceFlag = 0;
    int nAttacker = *reinterpret_cast<int*>(pThis + 0x208C);
    int nInstigator = *reinterpret_cast<int*>(pThis + 0x207C);
    char* pInstigator = nInstigator != 0 ? reinterpret_cast<char*>(nInstigator - 0x20) : 0;
    char* pAttackerBody = nAttacker != 0 ? reinterpret_cast<char*>(nAttacker - 0x20) : 0;
    sub_82317920(pBuf, 7, pAttackerBody, pInstigator, vBodyW, vDir, vNormal, 7, nForceFlag, -1, 0, *reinterpret_cast<unsigned char*>(pThis + 0x20C9), fDamage, fForce);
    memcpy(pBuf + 0x40, vCentre, 16);
    return 1;
}

// retail 82372830 (no .pdata): remembers each body once, up to 255.
void cExplosionEffect::BodyFoundCallback(PHYSICS::cBody* pBody)
{
    BodyList::iterator it = m_vpBodiesCollected.begin();
    for (; it != m_vpBodiesCollected.end(); ++it)
    {
        if (it->m_pPtr == (pBody ? static_cast<Fun_Runtime::cSafeDeletable*>(pBody) : 0))
        {
            break;
        }
    }
    if (it != m_vpBodiesCollected.end())
    {
        return;
    }
    if (m_vpBodiesCollected.size() >= 255)
    {
        return;
    }
    m_vpBodiesCollected.push_back(Fun_Runtime::cSafeDeletablePointer<PHYSICS::cBody>(pBody));
}

} // namespace ExplosionManager

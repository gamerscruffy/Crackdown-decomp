#include "animation/cAnimActions.h"
#include <math.h>

static inline const float& AnimClamp(const float& fValue, const float& fMin, const float& fMax)
{
    return fValue > fMax ? fMax : (fValue < fMin ? fMin : fValue);
}

float g_fAnimFrameTime = 0.01f;
float g_fAnimMinRate = 0.0f;

static inline bool GetStateAnimId(unsigned char nState, int& nId)
{
    switch (nState)
    {
    case 0:
        nId = 0xBBC;
        return true;
    case 1:
        nId = 0xBBC;
        return true;
    case 2:
        nId = 0xBBD;
        return true;
    case 3:
        nId = 0xBBD;
        return true;
    case 4:
        nId = 0xBBD;
        return true;
    case 5:
        nId = 0xBBD;
        return true;
    case 6:
        nId = 0xBBD;
        return true;
    case 7:
        nId = 0xBBD;
        return true;
    case 8:
        nId = 0xBBD;
        return true;
    }
    return false;
}

// retail 822144A0 (PROVISIONAL name): whether the animation's clip is loaded in this table or a fallback
bool sAnimEntryTable::HasLoadedClip(int nUnknownA, int nId)
{
    typedef std::map<int, void*>::iterator tClip;
    sAnimEntryTable* pTable = this;
    if (nId >= 0)
    {
        do
        {
            sAnimRateEntry entry = pTable->m_aEntries[nUnknownA][nId];
            if (entry.m_nClip < 0)
                break;
            std::map<int, void*>& clips = pTable->m_aClips[nUnknownA];
            tClip clip = clips.find(entry.m_nClip);
            if (clip != clips.end() && clip->second)
                return true;
            pTable = pTable->m_pFallback;
        } while (pTable);
    }
    return false;
}

// retail 82214568 (PROVISIONAL name): FindScale for a clip id, searching the fallback tables
float** sAnimEntryTable::FindClip(int nUnknownA, int nClip)
{
    typedef std::map<int, void*>::iterator tClip;
    sAnimEntryTable* pTable = this;
    std::map<int, void*>* pClips;
    float** pScale;
    for (;;)
    {
        pClips = &pTable->m_aClips[nUnknownA];
        pScale = NULL;
        tClip clip = pClips->find(nClip);
        if (clip != pClips->end())
        {
            pScale = (float**)&clip->second;
            if (pScale && *pScale)
                return pScale;
        }
        pTable = pTable->m_pFallback;
        if (!pTable)
            break;
    }
    for (tClip clip = pClips->begin(); clip != pClips->end(); ++clip)
    {
        if (clip->second)
            return (float**)&clip->second;
    }
    return pScale;
}

// retail 82214778: the entry for an animation id whose clip is loaded, searching the fallback tables. With no
// fallback left, the first entry with a loaded clip is used instead.
// ORIGINAL BUG: an empty table returns a pointer into its map's head node.
sAnimRateEntry* sAnimEntryTable::Find(int nUnknownA, int nId)
{
    typedef std::map<int, sAnimRateEntry>::iterator tEntry;
    typedef std::map<int, void*>::iterator tClip;
    sAnimEntryTable* pTable = this;
    for (;;)
    {
        std::map<int, sAnimRateEntry>& entries = pTable->m_aEntries[nUnknownA];
        std::map<int, void*>& clips = pTable->m_aClips[nUnknownA];
        tEntry it = entries.find(nId);
        if (it != entries.end())
        {
            tClip clip = clips.find(it->second.m_nClip);
            if (clip != clips.end() && clip->second)
                return &it->second;
        }
        if (!pTable->m_pFallback)
            break;
        pTable = pTable->m_pFallback;
    }
    std::map<int, sAnimRateEntry>& entries = pTable->m_aEntries[nUnknownA];
    std::map<int, void*>& clips = pTable->m_aClips[nUnknownA];
    tEntry it = entries.begin();
    while (it != entries.end())
    {
        tClip clip = clips.find(it->second.m_nClip);
        if (clip != clips.end() && clip->second)
            break;
        ++it;
    }
    return &it->second;
}

// retail 82214660: the loaded clip of an animation, searching the fallback tables; failing that, the last
// table's first loaded clip
float** sAnimEntryTable::FindScale(int nUnknownA, int nId)
{
    typedef std::map<int, void*>::iterator tClip;
    sAnimEntryTable* pTable = this;
    std::map<int, void*>* pClips;
    float** pScale;
    for (;;)
    {
        int nClip = pTable->Find(nUnknownA, nId)->m_nClip;
        pClips = &pTable->m_aClips[nUnknownA];
        pScale = NULL;
        tClip clip = pClips->find(nClip);
        if (clip != pClips->end())
        {
            pScale = (float**)&clip->second;
            if (pScale && *pScale)
                return pScale;
        }
        pTable = pTable->m_pFallback;
        if (!pTable)
            break;
    }
    for (tClip clip = pClips->begin(); clip != pClips->end(); ++clip)
    {
        if (clip->second)
            return (float**)&clip->second;
    }
    return pScale;
}

// retail 82214990: playback rate of an animation, at most 10
float sAnimEntryTable::Rate(int nUnknownA, int nId)
{
    float fMax = 10.0f;
    float fRate = (float)Find(nUnknownA, nId)->m_nRate * g_fAnimFrameTime;
    if (fRate > fMax)
        return fMax;
    if (fRate < g_fAnimMinRate)
        return g_fAnimMinRate;
    return fRate;
}

// retail 822154E8 (PROVISIONAL name): applies an animation id's clip length over fDuration as its rate
void cAnimRequestTrackActions::ApplyRate(cCharacterAnimation* pAnim, int nId, float fDuration)
{
    float fRate = 0.0f;
    if (fDuration > 0.0001f)
        fRate = **((sAnimEntryTable*)pAnim->m_pRates)->FindScale(0, nId) / fDuration;
    pAnim->Apply8221AE18(nId, fRate);
}

// retail 82215568
void cAnimRequestTrackActions::SetTrackRate(cCharacterAnimation* pAnim, int nId, float fDuration)
{
    float fRate = 0.0f;
    if (fDuration > 0.0001f)
        fRate = **((sAnimEntryTable*)pAnim->m_pRates)->FindScale(1, nId) / fDuration;
    int nTrack;
    if ((short)pAnim->m_nUnknown418 == nId)
        nTrack = 4;
    else if ((short)pAnim->m_nUnknown4C8 == nId)
        nTrack = 5;
    else
        return;
    *(float*)((char*)pAnim + 0x100 + nTrack * 0xB0) = fRate;
}

// retail 822251E0
void cAnimRequest7AActions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    if (args.m_nVariant == 0x7A && PlayRequest7A(pAnim, args))
        args.m_nVariant = -1;
}

// retail 82225238
bool cAnimRequest7AActions::PlayRequest7A(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    sAnimPlaySource* pSource = pAnim->m_pUnknown20;
    if (!pSource)
        return false;
    if (m_nUnknown0A != pSource->m_nUnknown1C)
    {
        m_nUnknown0A = (unsigned short)pSource->m_nUnknown1C;
        m_nUnknown08++;
        if (m_nUnknown08 > 1)
            m_nUnknown08 = 0;
    }
    sAnimPlayInfo info;
    int nId = 0xF3D + m_nUnknown08;
    info.m_nUnknown00 = pAnim->m_pUnknown20->m_nUnknown1C;
    info.m_nUnknown04 = (unsigned short)(__int64)(pAnim->m_pUnknown20->m_fUnknown20 * 100.0f);
    info.m_nUnknown06 = (unsigned char)(__int64)(pAnim->m_pUnknown20->m_fUnknown24 * 100.0f);
    info.m_bUnknown07 = pAnim->m_pUnknown20->m_nUnknown2C == 0;
    pAnim->Play82219838(nId, (unsigned char)args.m_nVariant, &info, args.m_pTarget, pAnim->m_nUnknown28,
                        g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 822254B8
void cAnimRequest1DActions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nVariant)
    {
    case 0x1D:
        if (!PlayAnim5DE(pAnim, args))
            return;
        break;
    case 0x1E:
        if (!PlayAnim5E3(pAnim, args))
            return;
        break;
    case 0x1F:
        if (!PlayAnim5E8(pAnim, args))
            return;
        break;
    default:
        return;
    }
    args.m_nVariant = -1;
}

// retail 82225540
bool cStanceAnimActions::PlayAnim5DE(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    if (pAnim->m_pOwner->m_nFlags18C8 & 1)
        pAnim->Play(0x5DE, (unsigned char)args.m_nVariant, args.m_pTarget1C, 0, 0, g_ProfileDefaults.m_fBlend, true,
                    false);
    else
        pAnim->Play4Ids(args.m_nUnknown0C, args.m_nUnknown08, args.m_pTarget, 0x5DE, 0x5DF, 0x5E0, 0x5E1,
                        (unsigned char)args.m_nVariant);
    return true;
}

// retail 822255E8
bool cStanceAnimActions::PlayAnim5E3(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    if (pAnim->m_pOwner->m_nFlags18C8 & 1)
        pAnim->Play(0x5E3, (unsigned char)args.m_nVariant, args.m_pTarget1C, 0, 0, g_ProfileDefaults.m_fBlend, true,
                    false);
    else
        pAnim->Play4Ids(args.m_nUnknown0C, args.m_nUnknown08, args.m_pTarget, 0x5E3, 0x5E4, 0x5E5, 0x5E6,
                        (unsigned char)args.m_nVariant);
    return true;
}

// retail 82225690
bool cStanceAnimActions::PlayAnim5E8(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    if (pAnim->m_pOwner->m_nFlags18C8 & 1)
        pAnim->Play(0x5E8, (unsigned char)args.m_nVariant, args.m_pTarget1C, 0, 0, g_ProfileDefaults.m_fBlend, true,
                    false);
    else
        pAnim->Play4Ids(args.m_nUnknown0C, args.m_nUnknown08, args.m_pTarget, 0x5E8, 0x5E9, 0x5EA, 0x5EB,
                        (unsigned char)args.m_nVariant);
    return true;
}

// retail 82225EE8
void cAnimRequest20Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nVariant)
    {
    case 0x20:
        if (!PlayAnim641(pAnim, args))
            return;
        break;
    case 0x21:
        if (!PlayRequest21(pAnim, args))
            return;
        break;
    case 0x22:
        if (!PlayAnim643(pAnim, args))
            return;
        break;
    case 0x23:
        if (!PlayRequest23(pAnim, args))
            return;
        break;
    case 0x24:
        if (!PlayRequest24(pAnim, args))
            return;
        break;
    case 0x25:
        if (!PlayRequest25(pAnim, args))
            return;
        break;
    case 0x26:
        if (!PlayAnim656(pAnim, args))
            return;
        break;
    case 0x27:
        if (!PlayAnim657(pAnim, args))
            return;
        break;
    default:
        return;
    }
    args.m_nVariant = -1;
}

// retail 82225FD8
bool cRunWalkAnimActions::PlayAnim641(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    pAnim->Play(0x641, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, 0.0f, true, true);
    return true;
}

// retail 82226088
bool cRunWalkAnimActions::PlayAnim643(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    pAnim->Play(0x643, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, 0.0f, true, true);
    return true;
}

// retail 822260E0
bool cAnimRequest20Actions::PlayRequest23(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    float fTime = GetAnimationTime();
    if (pAnim->m_pOwner->m_nFlags18C8 & 1)
    {
        pAnim->Play(0x644, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, 0.0f, true, true);
        pAnim->Apply8221AE18(0x644, fTime);
    }
    else
    {
        float fRate = ((sAnimEntryTable*)pAnim->m_pRates)->Rate(0, 0x644);
        pAnim->Play6Ids(args.m_nUnknown0C, args.m_nUnknown08, args.m_pTarget, fTime, fRate,
                        g_pAnimRateGlobals->m_fUnknown144, g_pAnimRateGlobals->m_fUnknown140, 0x644, 0x647, 0x649,
                        0x648, 0x645, 0x646, (unsigned char)args.m_nVariant);
    }
    return true;
}

// retail 822261F8
bool cAnimRequest20Actions::PlayRequest24(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    float fTime = GetAnimationTime();
    if (pAnim->m_pOwner->m_nFlags18C8 & 1)
    {
        pAnim->Play(0x64A, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, 0.0f, true, true);
        pAnim->Apply8221AE18(0x64A, fTime);
    }
    else
    {
        float fRate = ((sAnimEntryTable*)pAnim->m_pRates)->Rate(0, 0x64A);
        pAnim->Play6Ids(args.m_nUnknown0C, args.m_nUnknown08, args.m_pTarget, fTime, fRate,
                        g_pAnimRateGlobals->m_fUnknown144, g_pAnimRateGlobals->m_fUnknown140, 0x64A, 0x64D, 0x64F,
                        0x64E, 0x64B, 0x64C, (unsigned char)args.m_nVariant);
    }
    return true;
}

// retail 82226310
bool cAnimRequest20Actions::PlayRequest25(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    float fTime = GetAnimationTime();
    if (pAnim->m_pOwner->m_nFlags18C8 & 1)
    {
        pAnim->Play(0x650, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, 0.0f, true, true);
        pAnim->Apply8221AE18(0x650, fTime);
    }
    else
    {
        float fRate = ((sAnimEntryTable*)pAnim->m_pRates)->Rate(0, 0x650);
        pAnim->Play6Ids(args.m_nUnknown0C, args.m_nUnknown08, args.m_pTarget, fTime, fRate,
                        g_pAnimRateGlobals->m_fUnknown144, g_pAnimRateGlobals->m_fUnknown140, 0x650, 0x653, 0x655,
                        0x654, 0x651, 0x652, (unsigned char)args.m_nVariant);
    }
    return true;
}

// retail 82226428
bool cPropAnimActions::PlayAnim656(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    float fTime = GetAnimationTime();
    pAnim->Play(0x656, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, 0.0f, true, true);
    pAnim->Apply8221AE18(0x656, fTime);
    return true;
}

// retail 822264C0
bool cPropAnimActions::PlayAnim657(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    float fTime = GetAnimationTime();
    pAnim->Play(0x657, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, 0.0f, true, true);
    pAnim->Apply8221AE18(0x657, fTime);
    return true;
}

// retail 82226E88
void cAnimRequest28Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nVariant)
    {
    case 0x28:
        if (!PlayAnim6A5(pAnim, args))
            return;
        break;
    case 0x29:
        if (!PlayAnim6A6(pAnim, args))
            return;
        break;
    case 0x2A:
        if (!PlayAnim6A7(pAnim, args))
            return;
        break;
    case 0x2B:
        if (!PlayAnim6A8(pAnim, args))
            return;
        break;
    case 0x2C:
        if (!PlayAnim6A9(pAnim, args))
            return;
        break;
    default:
        return;
    }
    args.m_nVariant = -1;
}

// retail 82226F48
bool cPropAnimActions::PlayAnim6A5(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    pAnim->Play(0x6A5, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 82226FA0
bool cPropAnimActions::PlayAnim6A6(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    pAnim->Play(0x6A6, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 82226FF8
bool cRateAnimActions::PlayAnim6A7(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    pAnim->Play(0x6A7, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    const sAnimRates* pRates = pAnim->m_pRates;
    pAnim->Apply8221AE18(0x6A7, Unknown07(pAnim, args, pRates->m_fUnknown04, pRates->m_fUnknown08));
    return true;
}

// retail 82227098
bool cRunWalkAnimActions::PlayAnim6A8(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    pAnim->Play(0x6A8, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 822270F0
bool cRateAnimActions::PlayAnim6A9(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    pAnim->Play(0x6A9, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    const sAnimRates* pRates = pAnim->m_pRates;
    pAnim->Apply8221AE18(0x6A9, Unknown07(pAnim, args, pRates->m_fUnknown0C, pRates->m_fUnknown10));
    return true;
}

// retail 82227190
float cAnimRequest28Actions::Query82227190(cCharacterAnimation* pAnim, float fFrom, float fTo)
{
    cAnimationOwner* pOwner = pAnim->m_pOwner;
    float fLow = pOwner->m_pSpeedRange->m_fValue110;
    float fHigh = pOwner->m_pSpeedRange->m_fValue118;
    float fRatio = (pOwner->Query2A4() - fLow) / (fHigh - fLow);
    if (fRatio > g_ProfileDefaults.m_fScale)
        fRatio = g_ProfileDefaults.m_fScale;
    else if (fRatio < g_ProfileDefaults.m_fBlend)
        fRatio = g_ProfileDefaults.m_fBlend;
    return (fTo - fFrom) * fRatio + fFrom;
}

// retail 82227728
void cAnimRequest1CActions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    if (args.m_nVariant == 0x1C && PlayAnim57A(pAnim, args))
        args.m_nVariant = -1;
}

// retail 82227780
bool cStanceAnimActions::PlayAnim57A(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    if (pAnim->m_pOwner->m_nFlags18C8 & 1)
        pAnim->Play(0x57A, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    else
    {
        float fRate = (float)pAnim->FindEntry(0, 0x57A)->m_nFrames * g_fAnimFrameTime;
        pAnim->Play4IdsScaled(args.m_nUnknown08, args.m_pTarget, fRate, 0x57A, 0x57B, 0x57C, 0x57D,
                              (unsigned char)args.m_nVariant);
    }
    return true;
}

// retail 82228C18
void cRequestAnimActions::PlayAnim0(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    if (args.m_nVariant != -1)
    {
        pAnim->Play(0, 0, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        args.m_nVariant = -1;
    }
    if (args.m_nUnknown04 != -1)
    {
        if (args.m_nUnknown04 != 1)
            pAnim->Play82219C80(0, 0, 0, g_ProfileDefaults.m_fBlend, 0);
        else
            pAnim->Play82219C80(-1, 0, 0, g_ProfileDefaults.m_fBlend, 0);
        args.m_nUnknown04 = -1;
    }
}

// retail 82228EC8
void cAnimRequest5CActions::PlayRequest5C(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nId = -1;
    bool bPlay = true;
    switch (pAnim->m_nUnknown2A)
    {
    case 1:
        nId = 0x12F;
        break;
    case 2:
        nId = 0x130;
        break;
    case 3:
        nId = 0x12E;
        break;
    case 4:
        nId = 0x12D;
        break;
    default:
        bPlay = false;
        break;
    }
    if (bPlay)
    {
        pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
        ApplyRate(pAnim, nId, pAnim->m_fUnknown30);
        return;
    }
    pAnim->Play(0, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
}

// retail 82228FC0
void cAnimRequest5CActions::PlayRequest5D(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nId = -1;
    bool bPlay = true;
    switch (pAnim->m_nUnknown2A)
    {
    case 1:
        nId = 0x133;
        break;
    case 2:
        nId = 0x134;
        break;
    case 3:
        nId = 0x132;
        break;
    case 4:
        nId = 0x131;
        break;
    default:
        bPlay = false;
        break;
    }
    if (bPlay)
    {
        pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
        return;
    }
    pAnim->Play(0, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
}

// retail 822290B8
void cAnimRequest5CActions::PlayRequest5E(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nId = -1;
    bool bPlay = true;
    switch (pAnim->m_nUnknown2A)
    {
    case 1:
        nId = 0x137;
        break;
    case 2:
        nId = 0x138;
        break;
    case 3:
        nId = 0x136;
        break;
    case 4:
        nId = 0x135;
        break;
    default:
        bPlay = false;
        break;
    }
    if (bPlay)
    {
        pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
        ApplyRate(pAnim, nId, pAnim->m_fUnknown30);
        return;
    }
    pAnim->Play(0, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
}

// retail 822291B0
void cAnimRequest5CActions::PlayRequest5F(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nId = -1;
    bool bPlay = true;
    switch (pAnim->m_nUnknown2A)
    {
    case 1:
        nId = 0x13B;
        break;
    case 2:
        nId = 0x13C;
        break;
    case 3:
        nId = 0x13A;
        break;
    case 4:
        nId = 0x139;
        break;
    default:
        bPlay = false;
        break;
    }
    if (bPlay)
    {
        pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
        return;
    }
    pAnim->Play(0, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
}

// retail 822292A8
void cAnimRequest5CActions::PlayRequest60(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nId = -1;
    bool bPlay = true;
    switch (pAnim->m_nUnknown2A)
    {
    case 1:
        nId = 0x13F;
        break;
    case 2:
        nId = 0x140;
        break;
    case 3:
        nId = 0x13E;
        break;
    case 4:
        nId = 0x13D;
        break;
    default:
        bPlay = false;
        break;
    }
    if (bPlay)
    {
        pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
        ApplyRate(pAnim, nId, pAnim->m_fUnknown30);
        return;
    }
    pAnim->Play(0, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
}

// retail 822293A0
void cAnimRequest5CActions::PlayRequest61(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nId = -1;
    bool bPlay = true;
    switch (pAnim->m_nUnknown2A)
    {
    case 1:
        nId = 0x143;
        break;
    case 2:
        nId = 0x144;
        break;
    case 3:
        nId = 0x142;
        break;
    case 4:
        nId = 0x141;
        break;
    default:
        bPlay = false;
        break;
    }
    if (bPlay)
    {
        pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
        return;
    }
    pAnim->Play(0, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
}

// retail 82229498
void cAnimRequest5CActions::PlayRequest62(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nId = -1;
    bool bPlay = true;
    switch (pAnim->m_nUnknown2A)
    {
    case 1:
        nId = 0x148;
        break;
    case 2:
        nId = 0x147;
        break;
    case 3:
        nId = 0x146;
        break;
    case 4:
        nId = 0x145;
        break;
    default:
        bPlay = false;
        break;
    }
    if (bPlay)
    {
        pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
        return;
    }
    pAnim->Play(0, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, false, true);
}

// retail 8222B230
void cAnimRequest72Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nVariant)
    {
    case 0x72:
        PlayAnim211(pAnim, args);
        break;
    case 0x73:
        PlayRequest73(pAnim, args);
        break;
    case 0x74:
        PlayAnim205(pAnim, args);
        break;
    case 0x75:
        PlayAnim20D(pAnim, args);
        break;
    case 0x76:
        PlayAnim209(pAnim, args);
        break;
    case 0x77:
        PlayAnim1F5(pAnim, args);
        break;
    case 0x78:
        PlayRequest78(pAnim, args);
        break;
    case 0x79:
        PlayAnim1FE(pAnim, args);
        break;
    default:
        return;
    }
    args.m_nVariant = -1;
}

// retail 8222B310
void cAnimRequest72Actions::PlayRequest73(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nId = -1;
    if (pAnim->m_nUnknown2C != 9)
        return;
    unsigned char nType = pAnim->m_nUnknown2B;
    if (nType == 4)
    {
        unsigned short nPick = pAnim->m_nUnknown34 % 3;
        if (nPick == 2)
            nId = 0x224;
        else
            nId = 0x225 + (nPick != 1);
    }
    else if (nType == 3 || nType == 8 || nType == 12)
        nId = 0x232;
    else if (nType == 2 || nType == 7 || nType == 11)
        nId = 0x231;
    else if (nType == 9 || nType == 5)
        nId = 0x22D + (pAnim->m_nUnknown2A == 3);
    else if (nType == 10 || nType == 6)
        nId = 0x22F + (pAnim->m_nUnknown2A == 3);
    else
    {
        unsigned short nPick = pAnim->m_nUnknown34 % 3;
        int nIdA, nIdB;
        if (nPick == 2)
        {
            nIdB = 0x227;
            nIdA = 0x22A;
        }
        else if (nPick == 1)
        {
            nIdB = 0x228;
            nIdA = 0x22B;
        }
        else
        {
            nIdB = 0x229;
            nIdA = 0x22C;
        }
        SelectAnimation(pAnim, args, nId, nIdA, nIdB, 0x22F, 0x22D);
        if (nId == -1)
            return;
    }
    pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222B578
void cSelectAnimActionsA::PlayAnim211(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    if (SelectAnimation(pAnim, args, nId, 0x211, 0x212, 0x214, 0x213))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222B620
void cSelectAnimActionsA::PlayAnim20D(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    if (SelectAnimation(pAnim, args, nId, 0x20D, 0x20E, 0x210, 0x20F))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222B6C8
void cSelectAnimActionsA::PlayAnim209(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    if (SelectAnimation(pAnim, args, nId, 0x209, 0x20A, 0x20B, 0x20C))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222B770
void cSelectAnimActionsA::PlayAnim205(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    if (SelectAnimation(pAnim, args, nId, 0x205, 0x206, 0x208, 0x207))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222B818
void cAnimRequest72Actions::PlayRequest78(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nId = -1;
    if (pAnim->m_nUnknown2C != 9)
        return;
    unsigned char nType = pAnim->m_nUnknown2B;
    if (nType == 4)
    {
        unsigned short nPick = pAnim->m_nUnknown34 % 3;
        if (nPick == 2)
            nId = 0x215;
        else
            nId = 0x216 + (nPick != 1);
    }
    else if (nType == 3 || nType == 8 || nType == 12)
        nId = 0x223;
    else if (nType == 2 || nType == 7 || nType == 11)
        nId = 0x222;
    else if (nType == 9 || nType == 5)
        nId = 0x21E + (pAnim->m_nUnknown2A == 3);
    else if (nType == 10 || nType == 6)
        nId = 0x220 + (pAnim->m_nUnknown2A == 3);
    else
    {
        unsigned short nPick = pAnim->m_nUnknown34 % 3;
        int nIdA, nIdB;
        if (nPick == 2)
        {
            nIdB = 0x218;
            nIdA = 0x21B;
        }
        else if (nPick == 1)
        {
            nIdB = 0x219;
            nIdA = 0x21C;
        }
        else
        {
            nIdB = 0x21A;
            nIdA = 0x21D;
        }
        SelectAnimation(pAnim, args, nId, nIdA, nIdB, 0x220, 0x21E);
        if (nId == -1)
            return;
    }
    pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222BA80
void cSelectAnimActionsA::PlayAnim1F5(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    int nIdA, nIdB, nIdC, nIdD;
    if (pAnim->m_nUnknown2B == 4)
    {
        nIdA = 0x1F5;
        nIdB = 0x1F6;
        nIdD = 0x1F8;
        nIdC = 0x1F7;
    }
    else
    {
        nIdA = 0x211;
        nIdB = 0x212;
        nIdD = 0x214;
        nIdC = 0x213;
    }
    if (SelectAnimation(pAnim, args, nId, nIdA, nIdB, nIdC, nIdD))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222BB50
void cSelectAnimActionsA::PlayAnim1FE(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    if (pAnim->m_nUnknown2B == 4 ? SelectAnimation(pAnim, args, nId, 0x1FE, 0x1FD, 0x1FF, 0x200)
                                 : SelectAnimation(pAnim, args, nId, 0x202, 0x201, 0x204, 0x203))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222BC18: slot 10 shared by cAnimRequest72Actions (vtable 8208CB88) and cSelectAnimActionsA. Picks nId by
// pAnim->+0x2A (1..4 -> D, C, B, A); returns false for any other value. Lowers to a jump table.
bool cAnimRequest72Actions::SelectAnimation(cCharacterAnimation* pAnim, const sAnimActionArgs& args, int& nId,
                                            int nIdA, int nIdB, int nIdC, int nIdD)
{
    switch (pAnim->m_nUnknown2A)
    {
    case 1:
        nId = nIdD;
        return true;
    case 2:
        nId = nIdC;
        return true;
    case 3:
        nId = nIdB;
        return true;
    case 4:
        nId = nIdA;
        return true;
    default:
        return false;
    }
}

// identical-body fold of 8222BC18 (same slot 10 in the cSelectAnimActionsA vtable).
bool cSelectAnimActionsA::SelectAnimation(cCharacterAnimation* pAnim, const sAnimActionArgs& args, int& nId,
                                          int nIdA, int nIdB, int nIdC, int nIdD)
{
    switch (pAnim->m_nUnknown2A)
    {
    case 1:
        nId = nIdD;
        return true;
    case 2:
        nId = nIdC;
        return true;
    case 3:
        nId = nIdB;
        return true;
    case 4:
        nId = nIdA;
        return true;
    default:
        return false;
    }
}

// retail 8222EC40
void cAnimRequest68Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nVariant)
    {
    case 0x68:
        PlayAnim32D(pAnim, args);
        break;
    case 0x69:
        PlayRequest69(pAnim, args);
        break;
    case 0x6A:
        PlayAnim321(pAnim, args);
        break;
    case 0x6B:
        PlayAnim329(pAnim, args);
        break;
    case 0x6C:
        PlayRequest6C(pAnim, args);
        break;
    case 0x6D:
        PlayAnim325(pAnim, args);
        break;
    case 0x6E:
        PlayRequest6E(pAnim, args);
        break;
    case 0x6F:
        PlayRequest6F(pAnim, args);
        break;
    case 0x70:
        PlayAnim34E(pAnim, args);
        break;
    case 0x71:
        PlayAnim34F(pAnim, args);
        break;
    default:
        return;
    }
    args.m_nVariant = -1;
}

// retail 8222ED40
void cSelectAnimActionsB::PlayAnim32D(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    if (SelectAnimation(pAnim, args, nId, 0x32D, 0x32E, 0x330, 0x32F))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222EDE8
void cAnimRequest68Actions::PlayRequest69(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nId = -1;
    bool bState9 = pAnim->m_nUnknown2C == 9;
    unsigned char nType = pAnim->m_nUnknown2B;
    int nPick;
    if (pAnim->m_bUnknown58 && pAnim->m_nUnknown2A == 4)
        nPick = 0x340;
    else if (pAnim->m_bUnknown58 && pAnim->m_nUnknown2A == 3)
        nPick = 0x33E;
    else if (pAnim->HasTrackId(0x341) || pAnim->Query8221ADC8(0x342) ||
             (!pAnim->Query8221ADC8(0x343) && !pAnim->Query8221ADC8(0x344) && bState9 &&
              (nType == 2 || nType == 7 || nType == 11)))
        nPick = pAnim->m_nUnknown34 % 2 == 1 ? 0x341 : 0x342;
    else if (pAnim->Query8221ADC8(0x343) || pAnim->Query8221ADC8(0x344) ||
             (!pAnim->Query8221ADC8(0x341) && !pAnim->Query8221ADC8(0x342) && bState9 &&
              (nType == 3 || nType == 8 || nType == 12)))
        nPick = pAnim->m_nUnknown34 % 2 == 1 ? 0x343 : 0x344;
    else
        nPick = pAnim->m_nUnknown2A == 3 ? 0x33D : 0x33F;

    if (SelectAnimation(pAnim, args, nId, nPick, nPick, nPick, nPick))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222F100
void cSelectAnimActionsB::PlayAnim329(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    if (SelectAnimation(pAnim, args, nId, 0x329, 0x32A, 0x32C, 0x32B))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, pAnim->m_nUnknown28, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222F1A8
void cAnimRequest68Actions::PlayRequest6C(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nId = -1;
    bool bState9 = pAnim->m_nUnknown2C == 9;
    unsigned char nType = pAnim->m_nUnknown2B;
    int nPick;
    if (pAnim->m_bUnknown58 && pAnim->m_nUnknown2A == 4)
        nPick = 0x338;
    else if (pAnim->m_bUnknown58 && pAnim->m_nUnknown2A == 3)
        nPick = 0x336;
    else if (pAnim->HasTrackId(0x339) || pAnim->Query8221ADC8(0x33A) ||
             (!pAnim->Query8221ADC8(0x33B) && !pAnim->Query8221ADC8(0x33C) && bState9 &&
              (nType == 2 || nType == 7 || nType == 11)))
        nPick = pAnim->m_nUnknown34 % 2 == 1 ? 0x339 : 0x33A;
    else if (pAnim->Query8221ADC8(0x33B) || pAnim->Query8221ADC8(0x33C) ||
             (!pAnim->Query8221ADC8(0x339) && !pAnim->Query8221ADC8(0x33A) && bState9 &&
              (nType == 3 || nType == 8 || nType == 12)))
        nPick = pAnim->m_nUnknown34 % 2 == 1 ? 0x33B : 0x33C;
    else
        nPick = pAnim->m_nUnknown2A == 3 ? 0x335 : 0x337;

    if (SelectAnimation(pAnim, args, nId, nPick, nPick, nPick, nPick))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222F4C0
void cSelectAnimActionsB::PlayAnim325(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    if (SelectAnimation(pAnim, args, nId, 0x325, 0x326, 0x327, 0x328))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222F568
void cSelectAnimActionsB::PlayAnim321(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    if (SelectAnimation(pAnim, args, nId, 0x321, 0x322, 0x323, 0x324))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222F610
void cAnimRequest68Actions::PlayRequest6E(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    if (pAnim->m_bUnknown59)
        pAnim->Play(0x34D, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    else
    {
        int nId = -1;
        if (SelectAnimation(pAnim, args, nId, 0x331, 0x332, 0x334, 0x333))
            pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    }
}

// retail 8222F708
bool cVariantAnimActions::PlayAnim34E(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    if (pAnim->m_bUnknown59)
        return pAnim->Play(0x34D, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return pAnim->Play(0x34E, (unsigned char)args.m_nVariant, args.m_pTarget14, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222F790
bool cVariantAnimActions::PlayAnim34F(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    if (pAnim->m_bUnknown59)
        return pAnim->Play(0x34D, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return pAnim->Play(0x34F, (unsigned char)args.m_nVariant, args.m_pTarget14, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222F818
void cAnimRequest68Actions::PlayRequest6F(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    if (pAnim->m_bUnknown59)
    {
        pAnim->Play(0x34D, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        return;
    }
    int nId = -1;
    bool bState9 = pAnim->m_nUnknown2C == 9;
    unsigned char nType = pAnim->m_nUnknown2B;
    int nPick;
    if (pAnim->m_bUnknown58 && pAnim->m_nUnknown2A == 4)
        nPick = 0x348;
    else if (pAnim->m_bUnknown58 && pAnim->m_nUnknown2A == 3)
        nPick = 0x346;
    else if (pAnim->Query8221ADC8(0x349) || pAnim->Query8221ADC8(0x34A) ||
             (!pAnim->Query8221ADC8(0x34C) && !pAnim->Query8221ADC8(0x34B) && bState9 &&
              (nType == 2 || nType == 7 || nType == 11)))
        nPick = pAnim->m_nUnknown34 % 2 == 1 ? 0x349 : 0x34A;
    else if (pAnim->Query8221ADC8(0x34B) || pAnim->Query8221ADC8(0x34C) ||
             (!pAnim->Query8221ADC8(0x34A) && !pAnim->Query8221ADC8(0x349) && bState9 &&
              (nType == 3 || nType == 8 || nType == 12)))
        nPick = pAnim->m_nUnknown34 % 2 == 1 ? 0x34B : 0x34C;
    else
        nPick = pAnim->m_nUnknown2A == 3 ? 0x345 : 0x347;

    if (SelectAnimation(pAnim, args, nId, nPick, nPick, nPick, nPick))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 82232010
void cAnimRequest35Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nVariant)
    {
    case 0x35:
        if (!PlayAnim515(pAnim, args))
            return;
        break;
    case 0x36:
        if (!PlayAnim517(pAnim, args))
            return;
        break;
    default:
        return;
    }
    args.m_nVariant = -1;
}

// retail 82232080
bool cPropAnimActions::PlayAnim515(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    if (pAnim->m_bUnknown61)
        pAnim->Play(0x515, (unsigned char)args.m_nVariant, args.m_pTarget14, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    else
        pAnim->Play(0x516, (unsigned char)args.m_nVariant, args.m_pTarget14, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 82232108
bool cPropAnimActions::PlayAnim517(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    if (pAnim->m_bUnknown61)
        pAnim->Play(0x517, (unsigned char)args.m_nVariant, args.m_pTarget14, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    else
        pAnim->Play(0x518, (unsigned char)args.m_nVariant, args.m_pTarget14, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 822331A0
bool cSequenceAnimActions::PlayAnim38FQueued(cCharacterAnimation* pAnim, const int& nVariant)
{
    bool bPlaying;
    if (pAnim->m_bUnknown61)
    {
        bPlaying = pAnim->Query8221ADC8(0x38F);
        pAnim->Play(0x38F, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        pAnim->Apply8221AD48(0x38F, g_ProfileDefaults.m_fBlend);
    }
    else
    {
        bPlaying = pAnim->Query8221ADC8(0x385);
        pAnim->Play(0x385, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        pAnim->Apply8221AD48(0x385, g_ProfileDefaults.m_fBlend);
    }
    if (!bPlaying)
        pAnim->m_fUnknown4D8 = 0.132f;
    return true;
}

// retail 82233288
bool cSequenceAnimActions::PlayAnim38F(cCharacterAnimation* pAnim, const int& nVariant)
{
    bool bPlaying;
    if (pAnim->m_bUnknown61)
    {
        bPlaying = pAnim->Query8221ADC8(0x38F);
        pAnim->Play(0x38F, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    }
    else
    {
        bPlaying = pAnim->Query8221ADC8(0x385);
        pAnim->Play(0x385, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    }
    if (!bPlaying)
        pAnim->m_fUnknown4D8 = g_ProfileDefaults.m_fBlend;
    return true;
}

// retail 82233358
bool cSequenceAnimActions::PlayAnim390(cCharacterAnimation* pAnim, const int& nVariant)
{
    bool bPlaying;
    if (pAnim->m_bUnknown61)
    {
        bPlaying = pAnim->Query8221ADC8(0x390);
        pAnim->Play(0x390, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    }
    else
    {
        bPlaying = pAnim->Query8221ADC8(0x386);
        pAnim->Play(0x386, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    }
    if (!bPlaying)
        pAnim->m_fUnknown4D8 = g_ProfileDefaults.m_fBlend;
    return true;
}

// retail 82233428
bool cSequenceAnimActions::PlayAnim391(cCharacterAnimation* pAnim, const int& nVariant)
{
    if (pAnim->m_bUnknown61)
        pAnim->Play(0x391, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    else
        pAnim->Play(0x387, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 822334B0
bool cSequenceAnimActions::PlayAnim392(cCharacterAnimation* pAnim, const int& nVariant)
{
    if (pAnim->m_bUnknown61)
        pAnim->Play(0x392, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    else
        pAnim->Play(0x388, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 82233538
bool cSequenceAnimActions::PlayAnim393(cCharacterAnimation* pAnim, const int& nVariant)
{
    if (pAnim->m_bUnknown61)
        pAnim->Play(0x393, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    else
        pAnim->Play(0x389, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    pAnim->m_fUnknown4D8 = g_ProfileDefaults.m_fBlend;
    return true;
}

// retail 822335C8
bool cSequenceAnimActions::PlayAnim394(cCharacterAnimation* pAnim, const int& nVariant)
{
    if (pAnim->m_bUnknown61)
        pAnim->Play(0x394, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    else
        pAnim->Play(0x38A, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    return true;
}

// retail 82233650
bool cSequenceAnimActions::PlayAnim395(cCharacterAnimation* pAnim, const int& nVariant)
{
    if (pAnim->m_bUnknown61)
        pAnim->Play(0x395, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    else
        pAnim->Play(0x38B, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    return true;
}

// retail 822336D8
bool cSequenceAnimActions::PlayAnim396(cCharacterAnimation* pAnim, const int& nVariant)
{
    if (pAnim->m_bUnknown61)
        pAnim->Play(0x396, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    else
        pAnim->Play(0x38C, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    return true;
}

// retail 82233760
bool cSequenceAnimActions::PlayAnim397(cCharacterAnimation* pAnim, const int& nVariant)
{
    if (pAnim->m_bUnknown61)
        pAnim->Play(0x397, (unsigned char)nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    else
        pAnim->Play(0x38D, (unsigned char)nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    pAnim->m_fUnknown4D8 = 0.2f;
    return true;
}

// retail 822337F0
bool cSequenceAnimActions::PlayAnim398(cCharacterAnimation* pAnim, const int& nVariant)
{
    if (pAnim->m_bUnknown61)
        pAnim->Play(0x398, (unsigned char)nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    else
        pAnim->Play(0x38E, (unsigned char)nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 82233878
bool cSequenceAnimActions::PlayAnim399(cCharacterAnimation* pAnim, const int& nVariant)
{
    pAnim->Play(0x399, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    return true;
}

// retail 822338D0
bool cSequenceAnimActions::PlayAnim39A(cCharacterAnimation* pAnim, const int& nVariant)
{
    pAnim->Play(0x39A, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    return true;
}

// retail 82233928
bool cSequenceAnimActions::PlayAnim39B(cCharacterAnimation* pAnim, const int& nVariant)
{
    pAnim->Play(0x39B, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    return true;
}

// retail 82233980
bool cSequenceAnimActions::PlayAnim39C(cCharacterAnimation* pAnim, const int& nVariant)
{
    pAnim->Play(0x39C, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    return true;
}

// retail 822339D8
bool cSequenceAnimActions::PlayAnim39D(cCharacterAnimation* pAnim, const int& nVariant)
{
    pAnim->Play(0x39D, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    return true;
}

// retail 82233A30
bool cSequenceAnimActions::PlayAnim39E(cCharacterAnimation* pAnim, const int& nVariant)
{
    pAnim->Play(0x39E, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    return true;
}

// retail 82233A88
bool cSequenceAnimActions::PlayAnim39F(cCharacterAnimation* pAnim, const int& nVariant)
{
    pAnim->Play(0x39F, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    return true;
}

// retail 82233AE0
bool cSequenceAnimActions::PlayAnim3A0(cCharacterAnimation* pAnim, const int& nVariant)
{
    pAnim->Play(0x3A0, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, false, false);
    return true;
}

// retail 82233B38
bool cSequenceAnimActions::PlayAnim3A1(cCharacterAnimation* pAnim, const int& nVariant)
{
    pAnim->Play(0x3A1, (unsigned char)nVariant, pAnim->m_Unknown70, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 82236AE8
bool cModeAnimActions::PlayAnim4D1(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    switch (pAnim->m_pOwner->GetMode())
    {
    case 0:
        pAnim->Play(0x4C8, (unsigned char)args.m_nVariant, args.m_pTarget14, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        return true;
    case 1:
        pAnim->Play(0x4D1, (unsigned char)args.m_nVariant, args.m_pTarget14, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        return true;
    }
    return false;
}

// retail 82236BD0
bool cModeAnimActions::PlayAnim4D0(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    switch (pAnim->m_pOwner->GetMode())
    {
    case 0:
        pAnim->Play(0x4C7, (unsigned char)args.m_nVariant, args.m_pTarget14, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        return true;
    case 1:
        pAnim->Play(0x4D0, (unsigned char)args.m_nVariant, args.m_pTarget14, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        return true;
    }
    return false;
}

// retail 82236CB8
bool cGaitAnimActions::PlayAnim4C9(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    switch (pAnim->m_pOwner->GetMode())
    {
    case 0:
        pAnim->Play(0x4C9, (unsigned char)args.m_nVariant, args.m_pTarget14, (int)pAnim->m_Unknown70, 0, 0.0f, false, true);
        return true;
    case 1:
        pAnim->Play(0x4D2, (unsigned char)args.m_nVariant, args.m_pTarget14, (int)pAnim->m_Unknown70, 0, 0.0f, false, true);
        return true;
    }
    return false;
}

// retail 82236D98
bool cModeAnimActions::PlayAnim4D3(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    switch (pAnim->m_pOwner->GetMode())
    {
    case 0:
        pAnim->Play(0x4CA, (unsigned char)args.m_nVariant, args.m_pTarget14, (int)pAnim->m_Unknown70, 0, g_ProfileDefaults.m_fBlend, false, true);
        return true;
    case 1:
        pAnim->Play(0x4D3, (unsigned char)args.m_nVariant, args.m_pTarget14, (int)pAnim->m_Unknown70, 0, g_ProfileDefaults.m_fBlend, false, true);
        return true;
    }
    return false;
}

// retail 82236E80
bool cGaitAnimActions::PlayAnim4B8(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId;
    switch (pAnim->m_pOwner->GetMode())
    {
    case 0:
        nId = pAnim->m_nUnknown53 != 0 ? 0x4B9 : 0x4B8;
        break;
    case 1:
        nId = pAnim->m_nUnknown53 != 0 ? 0x4C4 : 0x4C3;
        break;
    default:
        return false;
    }
    pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget14, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 82236F58
bool cGaitAnimActions::PlayAnim4BA(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId;
    switch (pAnim->m_pOwner->GetMode())
    {
    case 0:
        nId = pAnim->m_nUnknown53 != 0 ? 0x4BB : 0x4BA;
        break;
    case 1:
        nId = pAnim->m_nUnknown53 != 0 ? 0x4C6 : 0x4C5;
        break;
    default:
        return false;
    }
    pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget14, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 82237030
bool cGaitAnimActions::PlayAnim4CB(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId;
    switch (pAnim->m_pOwner->GetMode())
    {
    case 0:
        nId = pAnim->m_nUnknown54 != 0 ? 0x4CC : 0x4CB;
        break;
    case 1:
        nId = pAnim->m_nUnknown54 != 0 ? 0x4D5 : 0x4D4;
        break;
    default:
        return false;
    }
    pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget14, (int)pAnim->m_Unknown70, 0, g_ProfileDefaults.m_fBlend, false, true);
    return true;
}

// retail 82237108
bool cModeAnimActions::PlayAnim4D6(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    switch (pAnim->m_pOwner->GetMode())
    {
    case 0:
        pAnim->Play(0x4CD, (unsigned char)args.m_nVariant, args.m_pTarget14, (int)pAnim->m_Unknown70, 0, g_ProfileDefaults.m_fBlend, false, true);
        return true;
    case 1:
        pAnim->Play(0x4D6, (unsigned char)args.m_nVariant, args.m_pTarget14, (int)pAnim->m_Unknown70, 0, g_ProfileDefaults.m_fBlend, false, true);
        return true;
    }
    return false;
}

// retail 822371F0
bool cGaitAnimActions::PlayAnim4CE(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId;
    switch (pAnim->m_pOwner->GetMode())
    {
    case 0:
        nId = pAnim->m_nUnknown53 != 0 ? 0x4CF : 0x4CE;
        break;
    case 1:
        nId = pAnim->m_nUnknown53 != 0 ? 0x4D8 : 0x4D7;
        break;
    default:
        return false;
    }
    pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget14, (int)pAnim->m_Unknown70, 0, g_ProfileDefaults.m_fBlend, true, true);
    return true;
}

float g_fAnimMinSpeedSq = 0.26f * 0.26f;

static inline float LengthSq3(const float* p)
{
    return p[0] * p[0] + p[1] * p[1] + p[2] * p[2];
}

static inline float Dot3(const float* p, const sAnimAxis& axis)
{
    return p[0] * axis.x + p[1] * axis.y + p[2] * axis.z;
}

// retail 822393B8
void cAnimRequest12Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nUnknown04)
    {
    case 0x12:
        if (pAnim->m_nUnknown38 == 2)
        {
            pAnim->Play82219C80(0x76D, 0, pAnim->m_nUnknown960, g_ProfileDefaults.m_fBlend, 0);
        }
        else if (pAnim->m_nUnknown38 == 3)
        {
            if (!PlayRequest12Grounded(pAnim, args))
                return;
        }
        else if (!PlayRequest12(pAnim, args))
            return;
        break;
    case 0x13:
    {
        pAnim->Play82219C80(0x793, 0, 0, g_ProfileDefaults.m_fBlend, 0);
        int nTrack;
        if (pAnim->m_nUnknown418 == 0x793)
            nTrack = 4;
        else if (pAnim->m_nUnknown4C8 == 0x793)
            nTrack = 5;
        else
            break;
        *(float*)((char*)pAnim + nTrack * 0xB0 + 0x100) = 2.0f;
        break;
    }
    case 0x14:
        pAnim->Play82219C80(0x794, 0, 0, g_ProfileDefaults.m_fBlend, 0);
        break;
    case 0x15:
        pAnim->Play82219C80(0x795, 0, 0, g_ProfileDefaults.m_fBlend, 0);
        break;
    default:
        return;
    }
    args.m_nUnknown04 = -1;
}

// retail 82239508
bool cAnimRequest12Actions::PlayRequest12Grounded(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    const sAnimAxis axis = *(const sAnimAxis*)((const char*)pAnim->m_pOwner->GetAnimationTarget() + 0x20);
    const float* pVector = pAnim->m_pOwner->GetUnknownVector47();
    bool bPlay = true;
    int nId = -1;
    switch (pAnim->m_nUnknown960)
    {
    case 1:
        nId = 0x76E;
        break;
    case 2:
        nId = 0x76F;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        nId = 0x770;
        break;
    case 15:
    case 16:
    case 17:
    case 148:
    case 149:
    case 150:
    case 151:
    case 152:
    case 153:
    case 154:
        nId = -1;
        break;
    case 18:
        nId = (LengthSq3(pVector) > g_fAnimMinSpeedSq && Dot3(pVector, axis) <= g_ProfileDefaults.m_fBlend) ? 0x772 : 0x771;
        break;
    case 19:
        nId = (LengthSq3(pVector) > g_fAnimMinSpeedSq && Dot3(pVector, axis) <= g_ProfileDefaults.m_fBlend) ? 0x775 : 0x774;
        break;
    case 20:
        nId = (LengthSq3(pVector) > g_fAnimMinSpeedSq && Dot3(pVector, axis) < 0.0f) ? 0x778 : 0x777;
        break;
    case 21:
        nId = 0x773;
        break;
    case 22:
        nId = 0x776;
        break;
    case 23:
        nId = 0x779;
        break;
    case 24:
        nId = 0x77B;
        break;
    case 25:
        nId = 0x77C;
        break;
    case 26:
        nId = 0x77D;
        break;
    case 27:
        nId = (LengthSq3(pVector) > g_fAnimMinSpeedSq && Dot3(pVector, axis) < 0.0f) ? 0x77F : 0x77E;
        break;
    case 28:
        nId = 0x780;
        break;
    case 29:
        nId = 0x781;
        break;
    case 30:
        nId = 0x782;
        break;
    case 31:
        nId = 0x783;
        break;
    case 32:
        nId = 0x784;
        break;
    case 33:
        nId = 0x785;
        break;
    case 34:
        nId = 0x786;
        break;
    case 35:
        nId = 0x787;
        break;
    case 36:
        nId = 0x789;
        break;
    case 37:
        nId = 0x78B;
        break;
    case 38:
        nId = 0x78D;
        break;
    case 39:
        nId = 0x78E;
        break;
    case 100:
        nId = 0x78F;
        break;
    case 101:
        nId = 0x790;
        break;
    case 102:
        nId = 0x791;
        break;
    case 103:
        nId = 0x792;
        break;
    default:
        bPlay = false;
        break;
    }
    if (!bPlay)
    {
        pAnim->Play82219C80(-1, 0, pAnim->m_nUnknown960, g_ProfileDefaults.m_fBlend, 0);
        return false;
    }
    if (pAnim->m_nUnknown418 == 0xFFFF)
    {
        pAnim->Play82219C80(nId, 0, pAnim->m_nUnknown960, g_ProfileDefaults.m_fBlend, 0);
        pAnim->m_fUnknown4DC = g_ProfileDefaults.m_fBlend;
        return true;
    }
    pAnim->Play82219C80(nId, 0, pAnim->m_nUnknown960, g_ProfileDefaults.m_fBlend, 0);
    return true;
}

// retail 82239BC0
bool cAnimRequest12Actions::PlayRequest12(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    const sAnimAxis axis = *(const sAnimAxis*)((const char*)pAnim->m_pOwner->GetAnimationTarget() + 0x20);
    const float* pVector = pAnim->m_pOwner->GetUnknownVector47();
    bool bPlay = true;
    int nId = -1;
    switch (pAnim->m_nUnknown960)
    {
    case 1:
        nId = 0x796;
        break;
    case 2:
        nId = 0x797;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        nId = 0x798;
        break;
    case 15:
    case 16:
    case 17:
    case 148:
    case 149:
    case 150:
    case 151:
    case 152:
    case 153:
    case 154:
        nId = -1;
        break;
    case 18:
        nId = (LengthSq3(pVector) > g_fAnimMinSpeedSq && Dot3(pVector, axis) <= g_ProfileDefaults.m_fBlend) ? 0x79A : 0x799;
        break;
    case 19:
        nId = (LengthSq3(pVector) > g_fAnimMinSpeedSq && Dot3(pVector, axis) <= g_ProfileDefaults.m_fBlend) ? 0x79D : 0x79C;
        break;
    case 20:
        nId = (LengthSq3(pVector) > g_fAnimMinSpeedSq && Dot3(pVector, axis) < 0.0f) ? 0x7A0 : 0x79F;
        break;
    case 21:
        nId = 0x79B;
        break;
    case 22:
        nId = 0x79E;
        break;
    case 23:
        nId = 0x7A1;
        break;
    case 24:
        nId = 0x7A3;
        break;
    case 25:
        nId = 0x7A4;
        break;
    case 26:
        nId = 0x7A5;
        break;
    case 27:
        nId = (LengthSq3(pVector) > g_fAnimMinSpeedSq && Dot3(pVector, axis) < 0.0f) ? 0x7A7 : 0x7A6;
        break;
    case 28:
        nId = 0x7A8;
        break;
    case 29:
        nId = 0x7A9;
        break;
    case 30:
        nId = 0x7AA;
        break;
    case 31:
        nId = 0x7AB;
        break;
    case 32:
        nId = 0x7AC;
        break;
    case 33:
        nId = 0x7AD;
        break;
    case 34:
        nId = 0x7AE;
        break;
    case 35:
        nId = 0x7AF;
        break;
    case 36:
        nId = 0x7B1;
        break;
    case 37:
        nId = 0x7B3;
        break;
    case 38:
        nId = 0x7B5;
        break;
    case 39:
        nId = 0x7B6;
        break;
    case 100:
        nId = 0x7B7;
        break;
    case 101:
        nId = 0x7B8;
        break;
    case 102:
        nId = 0x7B9;
        break;
    case 103:
        nId = 0x7BA;
        break;
    default:
        bPlay = false;
        break;
    }
    if (!bPlay)
    {
        pAnim->Play82219C80(-1, 0, pAnim->m_nUnknown960, g_ProfileDefaults.m_fBlend, 0);
        return false;
    }
    if (pAnim->m_nUnknown418 == 0xFFFF)
    {
        pAnim->Play82219C80(nId, 0, pAnim->m_nUnknown960, g_ProfileDefaults.m_fBlend, 0);
        pAnim->m_fUnknown4DC = g_ProfileDefaults.m_fBlend;
        return true;
    }
    pAnim->Play82219C80(nId, 0, pAnim->m_nUnknown960, g_ProfileDefaults.m_fBlend, 0);
    return true;
}

// retail 8223B540
void cAnimRequest19Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    if (args.m_nUnknown04 == 0x19)
    {
        int nAnim;
        if (pAnim->m_nUnknown38 == 2)
            nAnim = 0x7D1;
        else if (pAnim->m_nUnknown38 == 3)
            nAnim = 0x7D2;
        else
            nAnim = 0x7D3;
        pAnim->Play82219C80(nAnim, 0, 0, g_ProfileDefaults.m_fBlend, 0);
        args.m_nUnknown04 = -1;
    }
}

// retail 8223B890
void cAnimRequest11Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    if (args.m_nUnknown04 == 0x11)
    {
        int nAnim;
        if (pAnim->m_nUnknown38 == 2)
            nAnim = 0x709;
        else if (pAnim->m_nUnknown38 == 3)
            nAnim = 0x70A;
        else
            nAnim = 0x70B;
        pAnim->Play82219C80(nAnim, 0, 0, g_ProfileDefaults.m_fBlend, 0);
        args.m_nUnknown04 = -1;
    }
}

// retail 8223C210
void cAnimRequest16Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nAnim;
    switch (args.m_nUnknown04)
    {
    case 0x16:
        if (pAnim->m_nUnknown38 == 2)
            nAnim = 0x835;
        else if (pAnim->m_nUnknown38 == 3)
            nAnim = pAnim->m_nUnknown5B ? 0x837 : 0x836;
        else
            nAnim = 0x838;
        break;
    case 0x17:
        if (pAnim->m_nUnknown38 == 2)
            nAnim = 0x839;
        else if (pAnim->m_nUnknown38 == 3)
            nAnim = 0x83A;
        else
            nAnim = 0x83B;
        break;
    case 0x18:
        if (pAnim->m_nUnknown38 == 2)
            nAnim = 0x83C;
        else if (pAnim->m_nUnknown38 == 3)
            nAnim = 0x83D;
        else
            nAnim = 0x83E;
        break;
    default:
        return;
    }
    pAnim->Play82219C80(nAnim, 0, 0, g_ProfileDefaults.m_fBlend, 0);
    args.m_nUnknown04 = -1;
}

// retail 8223CA88
void cAnimRequest5Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nUnknown04)
    {
    case 5:
        if (!PlayRequest5(pAnim, args))
            return;
        break;
    case 9:
        if (!PlayRequest9(pAnim, args))
            return;
        break;
    case 0xA:
        if (!PlayRequestA(pAnim, args))
            return;
        break;
    case 0xB:
        if (!PlayRequestB(pAnim, args))
            return;
        break;
    default:
        return;
    }
    args.m_nUnknown04 = -1;
}

// retail 8223CB38
bool cAnimRequest5Actions::PlayRequest5(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (pAnim->m_nUnknown5C)
    {
    case 0:
        PlayPair(pAnim, 0x9C5, 0x9CE, 0);
        return true;
    case 1:
        PlayPair(pAnim, 0x9C6, 0x9CF, 0);
        return true;
    case 2:
        PlayPair(pAnim, 0x9C7, 0x9D0, 0);
        return true;
    case 3:
        PlayPair(pAnim, 0x9C8, 0x9D1, 0);
        return true;
    case 4:
        PlayPair(pAnim, 0x9C9, 0x9D2, 0);
        return true;
    case 5:
        PlayPair(pAnim, 0x9CA, 0x9D3, 0);
        return true;
    case 6:
        PlayPair(pAnim, 0x9CB, 0x9D4, 0);
        return true;
    case 7:
        PlayPair(pAnim, 0x9CC, 0x9D5, 0);
        return true;
    case 8:
        PlayPair(pAnim, 0x9CD, 0x9D6, 0);
        return true;
    }
    return false;
}

// retail 8223CCE8
bool cAnimRequest5Actions::PlayRequest9(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nIdA, nIdB;
    switch (pAnim->m_nUnknown5E)
    {
    case 0:
        nIdA = 0x9D7;
        nIdB = 0x9E1;
        break;
    case 1:
        nIdA = 0x9D8;
        nIdB = 0x9E2;
        break;
    case 2:
        nIdA = 0x9D9;
        nIdB = 0x9E3;
        break;
    case 3:
        nIdA = 0x9DA;
        nIdB = 0x9E4;
        break;
    case 4:
        nIdA = 0x9DB;
        nIdB = 0x9E5;
        break;
    case 5:
        nIdA = 0x9DC;
        nIdB = 0x9E6;
        break;
    case 6:
        nIdA = 0x9DD;
        nIdB = 0x9E7;
        break;
    case 7:
        nIdA = 0x9DE;
        nIdB = 0x9E8;
        break;
    case 8:
        nIdA = 0x9DF;
        nIdB = 0x9E9;
        break;
    case 9:
        nIdA = 0x9E0;
        nIdB = 0x9EA;
        break;
    default:
        return false;
    }
    float fBlend = 0.0f;
    int nId = nIdA;
    int nOther = nIdB;
    if (pAnim->m_bUnknown58)
    {
        nId = nIdB;
        nOther = nIdA;
    }
    if ((short)pAnim->m_nUnknown418 == nOther || (short)pAnim->m_nUnknown4C8 == nOther)
    {
        float* pScale = *((sAnimEntryTable*)pAnim->m_pRates)->FindScale(1, nOther);
        fBlend = pAnim->Query8221AEA8(nOther) * *pScale;
    }
    float fStep = pAnim->m_fUnknown44;
    if (!((short)pAnim->m_nUnknown418 == nId || (short)pAnim->m_nUnknown4C8 == nId))
    {
        sAnimClipEntry* pEntry = (sAnimClipEntry*)((sAnimEntryTable*)pAnim->m_pRates)->FindScale(1, nId);
        float fLength = **((sAnimEntryTable*)pAnim->m_pRates)->FindScale(1, nId);
        m_nEvents = 0;
        for (int i = 0; i < pEntry->m_nEvents; i++)
        {
            if (pEntry->m_pEvents[i].m_nType == 4 && pEntry->m_pEvents[i].m_fTime < fLength)
                m_nEvents++;
        }
    }
    pAnim->Play82219C80(nId, pAnim->m_nUnknown60, 0, fBlend, 1);
    pAnim->m_fUnknown4DC = 0.0f;
    SetTrackRate(pAnim, nId, (float)m_nEvents * fStep);
    return true;
}

// retail 8223CFF0
bool cAnimRequest5Actions::PlayRequestB(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nIdA, nIdB;
    switch (pAnim->m_nUnknown5E)
    {
    case 0:
        nIdA = 0x9EB;
        nIdB = 0x9F5;
        break;
    case 1:
        nIdA = 0x9EC;
        nIdB = 0x9F6;
        break;
    case 2:
        nIdA = 0x9ED;
        nIdB = 0x9F7;
        break;
    case 3:
        nIdA = 0x9EE;
        nIdB = 0x9F8;
        break;
    case 4:
        nIdA = 0x9EF;
        nIdB = 0x9F9;
        break;
    case 5:
        nIdA = 0x9F0;
        nIdB = 0x9FA;
        break;
    case 6:
        nIdA = 0x9F1;
        nIdB = 0x9FB;
        break;
    case 7:
        nIdA = 0x9F2;
        nIdB = 0x9FC;
        break;
    case 8:
        nIdA = 0x9F3;
        nIdB = 0x9FD;
        break;
    case 9:
        nIdA = 0x9F4;
        nIdB = 0x9FE;
        break;
    default:
        return false;
    }
    PlayPair(pAnim, nIdA, nIdB, 0);
    pAnim->m_fUnknown4DC = 0.0f;
    return true;
}

// retail 8223D1E0
bool cAnimRequest5Actions::PlayRequestA(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (pAnim->m_nUnknown5E)
    {
    case 0:
        PlayPair(pAnim, 0x9FF, 0xA09, 0);
        return true;
    case 1:
        PlayPair(pAnim, 0xA00, 0xA0A, 0);
        return true;
    case 2:
        PlayPair(pAnim, 0xA01, 0xA0B, 0);
        return true;
    case 3:
        PlayPair(pAnim, 0xA02, 0xA0C, 0);
        return true;
    case 4:
        PlayPair(pAnim, 0xA03, 0xA0D, 0);
        return true;
    case 5:
        PlayPair(pAnim, 0xA04, 0xA0E, 0);
        return true;
    case 6:
        PlayPair(pAnim, 0xA05, 0xA0F, 0);
        return true;
    case 7:
        PlayPair(pAnim, 0xA06, 0xA10, 0);
        return true;
    case 8:
        PlayPair(pAnim, 0xA07, 0xA11, 0);
        return true;
    case 9:
        PlayPair(pAnim, 0xA08, 0xA12, 0);
        return true;
    }
    return false;
}

// retail 822429F0 PROVISIONAL name
void cAnimRequest5Actions::Unknown822429F0(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    bool bHandled;
    int nBase;
    if (args.m_nUnknown04 == 6)
        nBase = 0x961;
    else if (args.m_nUnknown04 == 7)
        nBase = 0x965;
    else if (args.m_nUnknown04 == 8)
        nBase = 0x969;
    else
        return;
    if (pAnim->m_nUnknown3C == 1)
    {
        PlayPair(pAnim, nBase, nBase + 2, 0);
        bHandled = true;
    }
    else if (pAnim->m_nUnknown3C == 2)
    {
        PlayPair(pAnim, nBase + 1, nBase + 3, 0);
        bHandled = true;
    }
    else
        bHandled = false;
    if (bHandled)
        args.m_nUnknown04 = -1;
}

// retail 8223F6B0
void cAnimRequest3Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    if (args.m_nUnknown04 == 3)
    {
        if (PlayRequest3(pAnim, args))
            args.m_nUnknown04 = -1;
    }
    else if (args.m_nUnknown04 == 4)
    {
        int nAnim;
        switch (pAnim->m_nUnknown3C)
        {
        case 0: nAnim = 0x8FD; break;
        case 1: nAnim = 0x8FE; break;
        case 2: nAnim = 0x8FF; break;
        default: nAnim = -1; break;
        }
        pAnim->Play82219C80(nAnim, 0, 0, g_ProfileDefaults.m_fBlend, 0);
        args.m_nUnknown04 = -1;
    }
}

// retail 82241C68
void cAnimRequest2Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    if (args.m_nUnknown04 == 0x2 && PlayRequest2(pAnim, args))
        args.m_nUnknown04 = -1;
}

// retail 82241CC0
bool cAnimRequest2Actions::PlayRequest2(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nAnim;
    if (pAnim->m_nUnknown3C == 1)
        nAnim = 0x899;
    else if (pAnim->m_nUnknown3C == 2)
        nAnim = 0x89A;
    else
        return false;
    pAnim->Play82219C80(nAnim, 0, 0, g_ProfileDefaults.m_fBlend, 0);
    return true;
}

// retail 82241EE0
void cAnimRequestCActions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    bool bDone;
    if (args.m_nUnknown04 == 0xC)
        bDone = PlayRequestC(pAnim, args);
    else if (args.m_nUnknown04 == 0xD)
    {
        int nAnim;
        if (pAnim->m_nUnknown3C == 1)
            nAnim = 0xA3B;
        else if (pAnim->m_nUnknown3C == 2)
            nAnim = 0xA3C;
        else
            return;
        pAnim->Play82219C80(nAnim, 0, 0, 0.0f, 0);
        SetTrackRate(pAnim, nAnim, pAnim->m_fUnknown40);
        bDone = true;
    }
    else
        return;
    if (bDone)
        args.m_nUnknown04 = -1;
}

// retail 82241FA8
bool cAnimRequestCActions::PlayRequestC(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nIdA, nIdB;
    switch (pAnim->m_nUnknown5D)
    {
    case 0:
        nIdA = 0xA29;
        nIdB = 0xA32;
        break;
    case 1:
        nIdA = 0xA2A;
        nIdB = 0xA33;
        break;
    case 2:
        nIdA = 0xA2B;
        nIdB = 0xA34;
        break;
    case 3:
        nIdA = 0xA2C;
        nIdB = 0xA35;
        break;
    case 4:
        nIdA = 0xA2D;
        nIdB = 0xA36;
        break;
    case 5:
        nIdA = 0xA2E;
        nIdB = 0xA37;
        break;
    case 6:
        nIdA = 0xA2F;
        nIdB = 0xA38;
        break;
    case 7:
        nIdA = 0xA30;
        nIdB = 0xA39;
        break;
    case 8:
        nIdA = 0xA31;
        nIdB = 0xA3A;
        break;
    default:
        return false;
    }
    float fBlend = 0.0f;
    int nId;
    if ((short)pAnim->m_nUnknown418 == nIdB || (short)pAnim->m_nUnknown4C8 == nIdB)
        nId = nIdB;
    else if ((short)pAnim->m_nUnknown418 == nIdA || (short)pAnim->m_nUnknown4C8 == nIdA)
        nId = nIdA;
    else
    {
        nId = pAnim->m_bUnknown58 ? nIdB : nIdA;
        int nOther = pAnim->m_bUnknown58 ? nIdA : nIdB;
        if ((short)pAnim->m_nUnknown418 == nOther || (short)pAnim->m_nUnknown4C8 == nOther)
        {
            float* pScale = *((sAnimEntryTable*)pAnim->m_pRates)->FindScale(1, nOther);
            fBlend = pAnim->Query8221AEA8(nOther) * *pScale;
        }
    }
    pAnim->Play82219C80(nId, 0, 0, fBlend, 0);
    SetTrackRate(pAnim, nId, pAnim->m_fUnknown40);
    return true;
}

// retail 82242B18
void cAnimRequest5Actions::PlayPair(cCharacterAnimation* pAnim, int nIdA, int nIdB, int nUnused)
{
    float fBlend = 0.0f;
    int nId;
    if (pAnim->m_bUnknown58)
    {
        nId = nIdB;
        if ((short)pAnim->m_nUnknown418 == nIdA || (short)pAnim->m_nUnknown4C8 == nIdA)
        {
            float* pScale = *((sAnimEntryTable*)pAnim->m_pRates)->FindScale(1, nIdA);
            fBlend = pAnim->Query8221AEA8(nIdA) * *pScale;
        }
    }
    else
    {
        nId = nIdA;
        if ((short)pAnim->m_nUnknown418 == nIdB || (short)pAnim->m_nUnknown4C8 == nIdB)
        {
            float* pScale = *((sAnimEntryTable*)pAnim->m_pRates)->FindScale(1, nIdB);
            fBlend = pAnim->Query8221AEA8(nIdB) * *pScale;
        }
    }
    pAnim->Play82219C80(nId, 0, 0, fBlend, 0);
}

// retail 82243198
void cAnimRequestEActions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nUnknown04)
    {
    case 0xE:
        if (!PlayRequestE(pAnim, args))
            return;
        break;
    case 0xF:
        if (!PlayRequestF(pAnim, args))
            return;
        break;
    case 0x10:
        if (!PlayRequest10(pAnim, args))
            return;
        break;
    default:
        return;
    }
    args.m_nUnknown04 = -1;
}

// retail 822435C0 PROVISIONAL name: dispatches the state animation requests 1..0x11 (the jump table has no entries for
// 0xB..0xE) and clears the request once played.
void cStateAnimActions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nVariant)
    {
    case 1:
        pAnim->Play(0xBB9, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    case 2:
        pAnim->Play(0xBBA, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    case 3:
        pAnim->Play(0xBBB, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    case 4:
        if (!PlayAnimBBE(pAnim, args))
            return;
        break;
    case 5:
        if (!PlayAnimBC8(pAnim, args))
            return;
        break;
    case 6:
        if (!PlayAnimBBC(pAnim, args))
            return;
        break;
    case 7:
        if (!PlayAnimBD2(pAnim, args))
            return;
        break;
    case 8:
        pAnim->Play(0xBDB, (unsigned char)args.m_nVariant, args.m_pTarget, 0, pAnim->m_nUnknown5A, g_ProfileDefaults.m_fBlend, true, false);
        break;
    case 9:
        if (!PlayAnimBDC(pAnim, args))
            return;
        break;
    case 10:
        if (!PlayAnimBDF(pAnim, args))
            return;
        break;
    case 0xF:
        pAnim->Play(0xBE2, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    case 0x10:
        pAnim->Play(0xBE3, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    case 0x11:
        pAnim->Play(0xBE4, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    default:
        return;
    }
    args.m_nVariant = -1;
}

// retail 82243898
bool cStateAnimActions::PlayAnimBBC(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    if (GetStateAnimId(pAnim->m_nUnknown5C, nId))
    {
        pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget, 0, pAnim->m_nUnknown55, g_ProfileDefaults.m_fBlend, true, false);
        pAnim->m_nUnknown55 = 0;
        return true;
    }
    return false;
}

// retail 82243978
bool cStateAnimActions::PlayAnimBBE(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    bool bPlay = false;
    switch (pAnim->m_nUnknown5E)
    {
    case 0:
        nId = 0xBBE;
        break;
    case 1:
        nId = 0xBBF;
        break;
    case 2:
        nId = 0xBC0;
        break;
    case 3:
        nId = 0xBC1;
        break;
    case 4:
        nId = 0xBC2;
        break;
    case 5:
        nId = 0xBC3;
        break;
    case 6:
        nId = 0xBC4;
        break;
    case 7:
        nId = 0xBC5;
        break;
    case 8:
        nId = 0xBC6;
        break;
    case 9:
        nId = 0xBC7;
        break;
    default:
        return false;
    }
    bPlay = true;
    if (bPlay)
    {
        pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget, 0, pAnim->m_nUnknown55, g_ProfileDefaults.m_fBlend, true, false);
        pAnim->m_nUnknown55 = 0;
        reinterpret_cast<cAnimRequestTrackActions*>(this)->ApplyRate(pAnim, nId, pAnim->m_fUnknown44);
    }
    return bPlay;
}

// retail 82243AA8
bool cStateAnimActions::PlayAnimBC8(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    bool bPlay = false;
    switch (pAnim->m_nUnknown5C)
    {
    case 0:
        nId = 0xBC8;
        break;
    case 1:
        nId = 0xBC9;
        break;
    case 2:
        nId = 0xBCA;
        break;
    case 3:
        nId = 0xBCB;
        break;
    case 4:
        nId = 0xBCC;
        break;
    case 5:
        nId = 0xBCD;
        break;
    case 6:
        nId = 0xBCE;
        break;
    case 7:
        nId = 0xBCF;
        break;
    case 8:
        nId = 0xBD0;
        break;
    case 9:
        nId = 0xBD1;
        break;
    default:
        return false;
    }
    bPlay = true;
    if (bPlay)
    {
        pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget, 0, pAnim->m_nUnknown55, g_ProfileDefaults.m_fBlend, true, false);
        pAnim->m_nUnknown55 = 0;
    }
    return bPlay;
}

// retail 82243BD0
bool cStateAnimActions::PlayAnimBD2(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    bool bPlay = false;
    switch (pAnim->m_nUnknown5C)
    {
    case 0:
        nId = 0xBD2;
        break;
    case 1:
        nId = 0xBD3;
        break;
    case 2:
        nId = 0xBD4;
        break;
    case 3:
        nId = 0xBD5;
        break;
    case 4:
        nId = 0xBCC; // ORIGINAL BUG: repeats 0xBCC where the sequence would give 0xBD6
        break;
    case 5:
        nId = 0xBD7;
        break;
    case 6:
        nId = 0xBD8;
        break;
    case 7:
        nId = 0xBD9;
        break;
    case 8:
        nId = 0xBDA;
        break;
    default:
        return false;
    }
    bPlay = true;
    if (bPlay)
    {
        pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget, 0, pAnim->m_nUnknown55, g_ProfileDefaults.m_fBlend, true, false);
        pAnim->m_nUnknown55 = 0;
    }
    return bPlay;
}

// retail 82243CE8
bool cStateAnimActions::PlayAnimBDC(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    switch (pAnim->m_nUnknown38)
    {
    default:
        pAnim->Play(0xBDE, (unsigned char)args.m_nVariant, args.m_pTarget, 0, pAnim->m_nUnknown5A, g_ProfileDefaults.m_fBlend, true, false);
        return true;
    case 3:
        pAnim->Play(0xBDD, (unsigned char)args.m_nVariant, args.m_pTarget, 0, pAnim->m_nUnknown5A, g_ProfileDefaults.m_fBlend, true, false);
        return true;
    case 2:
        pAnim->Play(0xBDC, (unsigned char)args.m_nVariant, args.m_pTarget, 0, pAnim->m_nUnknown5A, g_ProfileDefaults.m_fBlend, true, false);
        return true;
    }
}

// retail 82243DD0
extern float sub_822A25E8(cAnimationOwner* pOwner); // retail 822A25E8 (unmodelled; returns a signed speed)

bool cStateAnimActions::PlayAnimBDF(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = 0;
    if (pAnim->m_nUnknown56 != 0)
    {
        pAnim->Play(0xBE1, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        return true;
    }
    if (pAnim->m_nUnknown57 == 1)
    {
        nId = 0xBDF;
    }
    else if (pAnim->m_nUnknown57 == 2)
    {
        nId = 0xBE0;
    }
    pAnim->Play(nId, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    // The object at +0x6B0 holds the speed range at +0x6C (min, max, divisor).
    char* pRange = pAnim->m_pRates ? (char*)pAnim->m_pRates + 0x6C : 0;
    float fMin = *(float*)(pRange + 4);
    float fMax = *(float*)(pRange + 8);
    float fSpeed = fabsf(sub_822A25E8(pAnim->m_pOwner)) / *(float*)(pRange + 0xC);
    pAnim->Apply8221AE18(nId, AnimClamp(fSpeed, fMin, fMax));
    return true;
}

// retail 82246A70
void cAnimRequest18Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nVariant)
    {
    case 0x18:
        if (!PlayAnimD49(pAnim, args))
            return;
        break;
    case 0x19:
        if (!PlayAnimD4B(pAnim, args))
            return;
        break;
    case 0x1A:
        if (!PlayAnimD4A(pAnim, args))
            return;
        break;
    case 0x1B:
        if (!PlayRequest1B(pAnim, args))
            return;
        break;
    default:
        return;
    }
    args.m_nVariant = -1;
}

// retail 82246B20
bool cRunWalkAnimActions::PlayAnimD49(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    pAnim->Play(0xD49, (unsigned char)args.m_nVariant, pAnim->m_pOwner->GetAnimationTarget(), 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 82246BB0
bool cAnimRequest18Actions::PlayRequest1B(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    sAnimSpeedLimits* pLimits =
        pAnim->m_pRates ? (sAnimSpeedLimits*)((char*)pAnim->m_pRates + 0x80) : 0;
    float fSpeed = pAnim->m_pOwner->m_fUnknown530 / pLimits->m_fDivisor;
    if (fSpeed > pLimits->m_fMax)
        fSpeed = pLimits->m_fMax;
    else if (fSpeed < pLimits->m_fMin)
        fSpeed = pLimits->m_fMin;

    if (pAnim->m_pOwner->m_nFlags18C8 & 1)
    {
        float fBlend = g_ProfileDefaults.m_fBlend;
        if (pAnim->m_nUnknown961 == 0x12 || pAnim->m_nUnknown961 == 0x13)
        {
            float fTime = pAnim->Query8221A848(1);
            fBlend = fTime * **((sAnimEntryTable*)pAnim->m_pRates)->FindScale(0, 0xD4C);
        }
        else if (pAnim->m_fUnknown96C > 0.0001f)
        {
            fBlend = **((sAnimEntryTable*)pAnim->m_pRates)->FindScale(0, 0xD4C) * pAnim->m_fUnknown96C;
        }
        pAnim->Play(0xD4C, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, fBlend, true, false);
        pAnim->Apply8221AE18(0xD4C, fSpeed);
    }
    else
    {
        float fRate = ((sAnimEntryTable*)pAnim->m_pRates)->Rate(0, 0xD4C);
        pAnim->Play6Ids(args.m_nUnknown0C, args.m_nUnknown08, args.m_pTarget, fSpeed, fRate,
                        g_pAnimRateGlobals->m_fUnknown144, g_pAnimRateGlobals->m_fUnknown140, 0xD4C, 0xD4F, 0xD51,
                        0xD50, 0xD4D, 0xD4E, (unsigned char)args.m_nVariant);
    }
    return true;
}

// retail 82246D88
bool cRunWalkAnimActions::PlayAnimD4B(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    pAnim->Play(0xD4B, (unsigned char)args.m_nVariant, pAnim->m_pOwner->GetAnimationTarget(), 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 82246E18
bool cRunWalkAnimActions::PlayAnimD4A(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    pAnim->Play(0xD4A, (unsigned char)args.m_nVariant, pAnim->m_pOwner->GetAnimationTarget(), 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 82247488
void cAnimRequest14Actions::HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nVariant)
    {
    case 0x14:
        if (!PlayRequest14(pAnim, args))
            return;
        break;
    case 0x17:
        if (!PlayAnimE17(pAnim, args))
            return;
        break;
    default:
        return;
    }
    args.m_nVariant = -1;
}

// retail 822474F8
bool cAnimRequest14Actions::PlayRequest14(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    sAnimRateLerp* pLerp = pAnim->m_pRates ? (sAnimRateLerp*)((char*)pAnim->m_pRates + 0xB0) : 0;
    sAnimSpeedRange* pRange = pAnim->m_pOwner->m_pSpeedRange;
    float fRatio = (pAnim->m_pOwner->m_fUnknown530 - pRange->m_fLow) / (pRange->m_fHigh - pRange->m_fLow);
    if (fRatio > g_ProfileDefaults.m_fScale)
        fRatio = g_ProfileDefaults.m_fScale;
    else if (fRatio < g_ProfileDefaults.m_fBlend)
        fRatio = g_ProfileDefaults.m_fBlend;
    float fSpeed = (pLerp->m_fTo - pLerp->m_fFrom) * fRatio + pLerp->m_fFrom;

    if (pAnim->m_pOwner->m_nFlags18C8 & 1)
    {
        float fBlend = g_ProfileDefaults.m_fBlend;
        if (pAnim->m_nUnknown961 == 0x13)
        {
            float fTime = pAnim->Query8221A848(1);
            fBlend = **((sAnimEntryTable*)pAnim->m_pRates)->FindScale(0, 0xE11) * fTime;
        }
        pAnim->Play(0xE11, (unsigned char)args.m_nVariant, args.m_pTarget1C, 0, 0, fBlend, true, false);
        pAnim->Apply8221AE18(0xE11, fSpeed);
    }
    else
    {
        float fRate = ((sAnimEntryTable*)pAnim->m_pRates)->Rate(0, 0xE11);
        pAnim->Play6Ids(args.m_nUnknown0C, args.m_nUnknown08, args.m_pTarget, fSpeed, fRate,
                        g_pAnimRateGlobals->m_fUnknown144, g_pAnimRateGlobals->m_fUnknown140, 0xE11, 0xE14, 0xE16,
                        0xE15, 0xE12, 0xE13, (unsigned char)args.m_nVariant);
    }
    return true;
}

// retail 822476B8
bool cRunWalkAnimActions::PlayAnimE17(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    pAnim->Play(0xE17, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 82247710
bool cRunWalkAnimActions::PlayAnimE18(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    pAnim->Play(0xE18, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    return true;
}

// retail 82247BD0
void cRequestAnimActions::PlayAnimE75(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nVariant)
    {
    case 0x2F:
        if (!PlayAnimE77(pAnim, args))
            return;
        break;
    case 0x2E:
        pAnim->Play(0xE76, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    case 0x2D:
        pAnim->Play(0xE75, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    default:
        return;
    }
    args.m_nVariant = -1;
}

// retail 82247CA0
bool cRequestAnimActions::PlayAnimE77(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    const sAnimScaleLimits* pLimits = pAnim->m_pRates;
    float fTime = pAnim->m_pOwner->m_fUnknown530 / pLimits->m_fDivisor;
    float fScale = AnimClamp(fTime, pLimits->m_fMin, pLimits->m_fMax);
    pAnim->Play(0xE77, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
    pAnim->Apply8221AE18(0xE77, fScale);
    return true;
}

// retail 822480D0
void cRequestAnimActions::PlayAnimED9(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    switch (args.m_nVariant)
    {
    case 0x31:
        pAnim->Play(0xEDA, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    case 0x30:
        pAnim->Play(0xED9, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    default:
        return;
    }
    args.m_nVariant = -1;
}

// retail 82248318
void cRequestAnimActions::PlayAnim1005(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    if (args.m_nVariant == 0x9B)
    {
        pAnim->Play(0x1005, (unsigned char)args.m_nVariant, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        args.m_nVariant = -1;
    }
}

// retail 8221ADC8: true when one of the four animation channels (+0x158, stride 0xB0) holds nId.
// PROVISIONAL name.
__declspec(noinline) bool cCharacterAnimation::Query8221ADC8(int nId)
{
    const char* pChannel = reinterpret_cast<const char*>(this) + 0x158;
    return *reinterpret_cast<const short*>(pChannel) == nId ||
           *reinterpret_cast<const short*>(pChannel + 0xB0) == nId ||
           *reinterpret_cast<const short*>(pChannel + 0x160) == nId ||
           *reinterpret_cast<const short*>(pChannel + 0x210) == nId;
}

// retail 8221AD48 PROVISIONAL name: finds the channel (stride 0xB0, id at +0x158) holding nId and stores
// (*channel[i+1].pRate) * fValue at its +0x4C.
void cCharacterAnimation::Apply8221AD48(int nId, float fValue)
{
    for (int i = 0; i < 4; ++i)
    {
        if (*reinterpret_cast<const short*>(reinterpret_cast<const char*>(this) + 0x158 + i * 0xB0) == nId)
        {
            char* pSlot = reinterpret_cast<char*>(this) + (i + 1) * 0xB0;
            *reinterpret_cast<float*>(pSlot + 0x4C) = **reinterpret_cast<float**>(pSlot) * fValue;
            return;
        }
    }
}

// retail 8221AE18 PROVISIONAL name: stores fValue at +0x100 of the channel (stride 0xB0) holding nId.
void cCharacterAnimation::Apply8221AE18(int nId, float fValue)
{
    for (int i = 0; i < 4; ++i)
    {
        if (*reinterpret_cast<const short*>(reinterpret_cast<const char*>(this) + 0x158 + i * 0xB0) == nId)
        {
            *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + i * 0xB0 + 0x100) = fValue;
            return;
        }
    }
}

// retail 8221AEA8 PROVISIONAL name: for the fifth/sixth channel (ids at +0x418 / +0x4C8) holding nId, returns the stored value (+0x48 of
// the following slot) divided by the float its source pointer references, or -1.0 (table 82BADF4C float 1) when no source; 0.0 when nId is on neither.
extern float g_Table_82BADF4C[]; // retail 82BADF4C: {0,1,2,100} ints then floats 0,1,2,100
float cCharacterAnimation::Query8221AEA8(int nId)
{
    char* p = reinterpret_cast<char*>(this);
    int nSlot;
    if (*reinterpret_cast<short*>(p + 0x418) == nId)
        nSlot = 4;
    else if (*reinterpret_cast<short*>(p + 0x4C8) == nId)
        nSlot = 5;
    else
        return 0.0f;
    char* pSlot = p + (nSlot + 1) * 0xB0;
    float* pSource = *reinterpret_cast<float**>(pSlot);
    if (pSource == 0)
        return -g_Table_82BADF4C[5];
    return *reinterpret_cast<float*>(pSlot + 0x48) / *pSource;
}

// std::map<int, void*>::find as the retail non-inlined copy (callers: HasLoadedClip, FindClip, FindScale, Find)
typedef std::_Tree<std::_Tmap_traits<int, void*, std::less<int>, std::allocator<std::pair<const int, void*> >, false> > tAnimClipTree;
template tAnimClipTree::iterator tAnimClipTree::find(const int&); // retail 82248E08

// retail 82228CB8 (PROVISIONAL name): requests 0x5C-0x62 go to PlayRequest5C-62; 0x63-0x67 play ids 0x149-0x14D directly
void cAnimRequest5CActions::Dispatch(cCharacterAnimation* pAnim, sAnimActionArgs& args)
{
    int nRequest = args.m_nVariant;
    switch (nRequest)
    {
    case 0x5C: PlayRequest5C(pAnim, args); break;
    case 0x5D: PlayRequest5D(pAnim, args); break;
    case 0x5E: PlayRequest5E(pAnim, args); break;
    case 0x5F: PlayRequest5F(pAnim, args); break;
    case 0x60: PlayRequest60(pAnim, args); break;
    case 0x61: PlayRequest61(pAnim, args); break;
    case 0x62: PlayRequest62(pAnim, args); break;
    case 0x63:
        pAnim->Play(0x149, (unsigned char)nRequest, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    case 0x64:
        pAnim->Play(0x14A, (unsigned char)nRequest, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    case 0x65:
        pAnim->Play(0x14B, (unsigned char)nRequest, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    case 0x66:
        pAnim->Play(0x14C, (unsigned char)nRequest, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    case 0x67:
        pAnim->Play(0x14D, (unsigned char)nRequest, args.m_pTarget, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
        break;
    default:
        return;
    }
    args.m_nVariant = -1;
}

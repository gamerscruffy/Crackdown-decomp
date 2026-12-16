#include "animation/cAnimActions.h"

static inline const float& AnimClamp(const float& fValue, const float& fMin, const float& fMax)
{
    return fValue > fMax ? fMax : (fValue < fMin ? fMin : fValue);
}

float g_fAnimFrameTime = 0.01f;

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

// retail 8222ED40
void cSelectAnimActionsB::PlayAnim32D(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    if (SelectAnimation(pAnim, args, nId, 0x32D, 0x32E, 0x330, 0x32F))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, 0, g_ProfileDefaults.m_fBlend, true, false);
}

// retail 8222F100
void cSelectAnimActionsB::PlayAnim329(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    int nId = -1;
    if (SelectAnimation(pAnim, args, nId, 0x329, 0x32A, 0x32C, 0x32B))
        pAnim->Play(nId, (unsigned char)args.m_nVariant, 0, 0, pAnim->m_nUnknown28, g_ProfileDefaults.m_fBlend, true, false);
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

// retail 82246B20
bool cRunWalkAnimActions::PlayAnimD49(cCharacterAnimation* pAnim, const sAnimActionArgs& args)
{
    pAnim->Play(0xD49, (unsigned char)args.m_nVariant, pAnim->m_pOwner->GetAnimationTarget(), 0, 0, g_ProfileDefaults.m_fBlend, true, false);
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

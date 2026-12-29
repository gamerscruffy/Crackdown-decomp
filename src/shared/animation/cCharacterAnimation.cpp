// z:\rtw\depts\prog\libraries\shared\animation\cCharacterAnimation.cpp (path from the retail assert string referenced by 82219370; part)
#include <xtl.h>
#include <xboxmath.h>
#include "animation/cAnimActions.h"

extern float g_f82070428;           // retail 82070428
extern float g_Table_82BADF4C[];    // retail 82BADF4C: {0,1,2,100} ints then floats 0,1,2,100
extern float sub_8221AC88(const float* pVec); // retail 8221AC88

// retail 8221AF20 PROVISIONAL name: plays whichever of the four stance ids 0x57A..0x57D is already active, else picks one by
// the angle to the target (use the second out id when the angle is within 45 or beyond 135 degrees), then scales its rate by fRate.
void cCharacterAnimation::Play4IdsScaled(int nUnknownA, void* pTarget, float fRate, int nIdA, int nIdB, int nIdC, int nIdD,
                                         unsigned char nVariant)
{
    int nId;
    if (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x158) == 0x57A ||
        *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x208) == 0x57A ||
        *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x2B8) == 0x57A ||
        *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x368) == 0x57A)
    {
        nId = 0x57A;
    }
    else if (Query8221ADC8(0x57B))
    {
        nId = 0x57B;
    }
    else if (Query8221ADC8(0x57C))
    {
        nId = 0x57C;
    }
    else if (Query8221ADC8(0x57D))
    {
        nId = 0x57D;
    }
    else
    {
        int nOutB = 0;
        nId = 0;
        float fAngle = Unknown8221B9C8((const float*)nUnknownA, g_f82070428, 0x57A, 0x57B, 0x57C, 0x57D, &nId, &nOutB);
        if (fAngle > 180.0f)
        {
            fAngle = 360.0f - fAngle;
        }
        if (fAngle <= 45.0f || fAngle >= 135.0f)
        {
            nId = nOutB;
        }
    }
    Play(nId, nVariant, pTarget, 0, 0, g_Table_82BADF4C[4], true, false); // order per retail asm (r10=1, stack=0)
    Apply8221AE18(nId, fRate);
}

extern float g_f820722DC;   // retail 820722DC
extern float g_f820ED630;   // retail 820ED630 (negative rate epsilon)
struct sAnimStackPair { void* m_pA; int m_nB; };
extern void sub_82222AC8(void* pChan, int nId, float fA, void* pAnim, void* pEntry, int nVariant, int nZero, float fB); // retail 82222AC8
extern void sub_82219008(void* pAnim, int nZero, void* pChan, int nId, void* pEntry, float fBlend, int nVariant, int nZero2); // retail 82219008
extern void sub_82219198(void* pAnim, int nFlag);                                  // retail 82219198
extern void sub_8221BE08(void* pAnim, int nFlag, void* pTarget, int nUnknownA, int bUnknownC); // retail 8221BE08
// retail 82215278 - PROVISIONAL name: sets or clears the channel's override transform (+0x60, flag +0xAD bit 7).
void cCharacterAnimation_SetChannelTransform_82215278(void* pChan, void* pTarget)
{
    char* p = (char*)pChan;
    if (pTarget)
    {
        *(XMMATRIX*)(p + 0x60) = *(const XMMATRIX*)pTarget;
        p[0xAD] |= 0x80;
    }
    else
        p[0xAD] &= 0x7F;
}
extern void sub_82249090(sAnimStackPair* pPair, int nFlag);                        // retail 82249090
extern void sub_8236AE88(void* pObj);                                              // retail 8236AE88

// retail 82219370: starts animation nId on the main channel (+0xB0), blending from whatever is playing (channels +0xB0/+0x160/+0x210/+0x2C0).
bool cCharacterAnimation::Play(int nId, unsigned char nVariant, void* pTarget, int nUnknownA, int nUnknownB, float fBlend,
                               bool bUnknownC, bool bUnknownD)
{
    char* p = reinterpret_cast<char*>(this);
    short nCur = *reinterpret_cast<short*>(p + 0x158);
    bool bReset = (nCur == -1 || nCur == 0);

    if (!bReset && *reinterpret_cast<int*>(p + 0x4D0) == 0 && nCur != nId)
    {
        float fRate;
        if (*reinterpret_cast<unsigned char*>(p + 0x98C) & 0x40)
            fRate = *reinterpret_cast<float*>(p + 0x970);
        else
            fRate = ((sAnimEntryTable*)m_pRates)->Rate(0, nId);
        *reinterpret_cast<unsigned char*>(p + 0x98C) |= 0x80;
        if (fRate <= g_f82070428 && fRate >= g_f820ED630)
            bReset = true;
    }

    if (bReset)
    {
        void* pEntry = ((sAnimEntryTable*)m_pRates)->Find(0, nId);
        sub_82222AC8(p + 0xB0, nId, fBlend, this, pEntry, nVariant, 0, g_f820722DC);
        cCharacterAnimation_SetChannelTransform_82215278(p + 0xB0, pTarget);
        *reinterpret_cast<short*>(p + 0x2B8) = -1;
        *reinterpret_cast<unsigned char*>(p + 0x2BD) &= 0xDF;
        *reinterpret_cast<short*>(p + 0x208) = -1;
        *reinterpret_cast<unsigned char*>(p + 0x20D) &= 0xDF;
        *reinterpret_cast<short*>(p + 0x368) = -1;
        *reinterpret_cast<unsigned char*>(p + 0x36D) &= 0xDF;
        sAnimStackPair pair;
        pair.m_pA = p + 0x988;
        pair.m_nB = 0;
        sub_82249090(&pair, 0);
        *reinterpret_cast<int*>(p + 0x4D0) = 0;
        *reinterpret_cast<float*>(p + 0x4E0) = g_fAnimMinRate;
        *reinterpret_cast<unsigned char*>(p + 0x98C) &= 0xE7;
        sub_8236AE88(p + 0x768);
        return false;
    }

    int nState = *reinterpret_cast<int*>(p + 0x4D0);
    bool bTail = false;   // true: run the shared channel-clear + 8221BE08 tail at 965C
    if (nState != 0 && *reinterpret_cast<short*>(p + 0x208) != nId)
    {
        if (nCur == nId)
        {
            sub_82219198(this, 0);
        }
        else if (bUnknownD || *reinterpret_cast<short*>(p + 0x2B8) >= 0)
        {
            sub_82219198(this, 0);
            void* pEntry = ((sAnimEntryTable*)m_pRates)->Find(0, nId);
            sub_82219008(this, 0, p + 0xB0, nId, pEntry, fBlend, nVariant, 0);
            *reinterpret_cast<short*>(p + 0x2B8) = -1;
            *reinterpret_cast<unsigned char*>(p + 0x2BD) &= 0xDF;
            *reinterpret_cast<short*>(p + 0x368) = -1;
            *reinterpret_cast<unsigned char*>(p + 0x36D) &= 0xDF;
        }
        else
        {
            sAnimStackPair pair;
            pair.m_pA = p + 0x988;
            pair.m_nB = 0;
            sub_82249090(&pair, 1);
            *reinterpret_cast<unsigned char*>(p + 0xB0 + 0xAD) &= 0xFB;
            *reinterpret_cast<unsigned char*>(p + 0x160 + 0xAD) &= 0xFB;
            *reinterpret_cast<unsigned char*>(p + 0x210 + 0xAD) &= 0xFB;
            *reinterpret_cast<unsigned char*>(p + 0x2C0 + 0xAD) &= 0xFB;
            sub_8236AE88(p + 0x768);
        }
        sub_8221BE08(this, 1, pTarget, nUnknownA, bUnknownC);
        return false;
    }

    if (nState == 0 || nState == 2)
    {
        if (nCur != nId)
        {
            void* pEntry = ((sAnimEntryTable*)m_pRates)->Find(0, nId);
            sub_82219008(this, 0, p + 0xB0, nId, pEntry, fBlend, nVariant, 0);
            sub_8221BE08(this, 1, pTarget, nUnknownA, bUnknownC);
            if (*reinterpret_cast<short*>(p + 0x2B8) >= 0)
            {
                *reinterpret_cast<short*>(p + 0x2B8) = -1;
                *reinterpret_cast<unsigned char*>(p + 0x2BD) &= 0xDF;
                *reinterpret_cast<short*>(p + 0x368) = -1;
                *reinterpret_cast<unsigned char*>(p + 0x36D) &= 0xDF;
            }
            return false;
        }
    }

    if (*reinterpret_cast<short*>(p + 0x2B8) > -1)
    {
        *reinterpret_cast<short*>(p + 0x2B8) = -1;
        *reinterpret_cast<unsigned char*>(p + 0x2BD) &= 0xDF;
        *reinterpret_cast<short*>(p + 0x368) = -1;
        *reinterpret_cast<unsigned char*>(p + 0x36D) &= 0xDF;
    }
    sub_8221BE08(this, nCur == nId ? 0 : 1, pTarget, nUnknownA, bUnknownC);
    if (nUnknownB & 0xFF)
    {
        short nNow = *reinterpret_cast<short*>(p + 0x158);
        void* pEntry = ((sAnimEntryTable*)m_pRates)->Find(0, nId);
        sub_82222AC8(nNow == nId ? (void*)(p + 0xB0) : (void*)(p + 0x160), nId, g_fAnimMinRate, this, pEntry, nVariant, 0, g_f820722DC);
    }
    return false;
}

// retail 8221B9C8
float cCharacterAnimation::Unknown8221B9C8(const float* pVec, float fMinLength, int nId0, int nId1, int nId2, int nId3, int* pId,
                                           int* pOutB)
{
    __declspec(align(16)) float vec[4];
    vec[0] = pVec[0];
    vec[1] = 0.0f;
    vec[2] = pVec[2];
    vec[3] = 1.0f;
    float fAngle = g_Table_82BADF4C[4];
    int nFirst = nId1;
    int nSecond = nId2;
    if (vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2] > fMinLength * fMinLength)
    {
        fAngle = sub_8221AC88(vec);
        if (fAngle < 90.0f || fAngle > 270.0f)
            nFirst = nId0;
        if ((fAngle > 180.0f || !(fAngle >= g_Table_82BADF4C[4])) && !(fAngle < 180.0f) && !(fAngle > 360.0f))
            nSecond = nId3;
    }
    else
        nSecond = nFirst;
    *pId = nFirst;
    *pOutB = nSecond;
    return fAngle;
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

// retail 8221A7A8 (PROVISIONAL name): the time of whichever of the four channels is playing nId, 0.0 when none is
float cCharacterAnimation_GetChannelTime_8221A7A8(const char* p, int nId)
{
    for (int i = 0; i < 4; ++i)
    {
        if (*(const short*)(p + 0x158 + i * 0xB0) == nId)
            return *(const float*)(p + 0xF8 + i * 0xB0);
    }
    return g_Table_82BADF4C[4];
}

// retail 8221A848 (PROVISIONAL name): the current channel's time (+0xFC when bAlternate, else +0xF8) as a fraction of its length,
// clamped to [0, 1]; 1.0 when the channel is empty, 0.0 when it has no length.
float cCharacterAnimation_GetNormalisedTime_8221A848(const char* p, bool bAlternate)
{
    int nChannel = (*(const short*)(p + 0x208) > -1 && *(const int*)(p + 0x4D0) != 2) ? 1 : 0;
    const char* pChannel = p + nChannel * 0xB0;
    if (*(const short*)(pChannel + 0x158) <= -1)
        return g_Table_82BADF4C[5];
    float fTime = bAlternate ? *(const float*)(pChannel + 0xFC) : *(const float*)(pChannel + 0xF8);
    const float* pLength = *(const float* const*)(pChannel + 0xB0);
    float fZero = g_Table_82BADF4C[4];
    float fLength = pLength == 0 ? fZero : *pLength;
    if (!(fLength > fZero))
        return fZero;
    float fFraction = fTime / fLength;
    if (fFraction > g_Table_82BADF4C[5])
        return g_Table_82BADF4C[5];
    return fFraction < fZero ? fZero : fFraction;
}

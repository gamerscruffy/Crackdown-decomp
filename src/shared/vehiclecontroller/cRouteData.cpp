// z:\rtw\depts\prog\libraries\shared\vehiclecontroller\cRouteData.cpp (PARTIAL)
#include <math.h>
#include <stdio.h>
#include "vehiclecontroller/cRouteData.h"

extern const float g_afConst_820722CC[];          // retail 820722CC (float constants; [0] = 1.0, [1] = length epsilon)
extern const double g_dDefault_820ED4C0;          // retail 820ED4C0 (slope returned when the segment is shorter than the epsilon)
extern const float g_afDefaultDir_8306F480[];     // retail 8306F480 (x, y, z of the default direction)
extern const float g_afConst_82C63D4C[];          // retail 82C63D4C ([5] = 82C63D60, scale applied to the turn terms)

extern const float g_f820ED7F4;                   // retail 820ED7F4

namespace VehicleController
{

// retail 82598EE8 - PROVISIONAL name: point nIndex wrapped into the point list (signed modulo of m_nNumPoints; an empty list yields point 0), with w = 1.0.
Fun_Runtime::Vec3 cRouteData::RetPoint(int nIndex) const
{
    const Fun_Runtime::Vec3* pPoint = m_aPoints;
    if (m_nNumPoints != 0)
    {
        int nWrapped = nIndex % m_nNumPoints;
        if (nWrapped < 0)
            nWrapped += m_nNumPoints;
        pPoint = &m_aPoints[nWrapped];
    }
    Fun_Runtime::Vec3 vResult;
    vResult.m_Vector.x = pPoint->m_Vector.x;
    vResult.m_Vector.y = pPoint->m_Vector.y;
    vResult.m_Vector.z = pPoint->m_Vector.z;
    vResult.m_Vector.w = g_afConst_820722CC[0];
    return vResult;
}

// retail 82598F58 - PROVISIONAL name: linear blend of point nIndex + 1 (weight fT) and point nIndex (weight 1 - fT); the constant at
// 82C63D60 (g_afConst_82C63D4C[5]) supplies the 1.0.
Fun_Runtime::Vec3 cRouteData::RetInterpolatedPoint(float fT, int nIndex) const
{
    Fun_Runtime::Vec3 vNext = RetPoint(nIndex + 1);
    XMVECTOR vWeighted = XMVectorScale(vNext.m_Vector, fT);
    Fun_Runtime::Vec3 vCur = RetPoint(nIndex);
    float fInv = g_afConst_82C63D4C[5] - fT;
    Fun_Runtime::Vec3 vResult;
    vResult.m_Vector = XMVectorAdd(XMVectorScale(vCur.m_Vector, fInv), vWeighted);
    return vResult;
}

// retail 82599120 - PROVISIONAL name: unit direction from point nIndex to point nIndex + nOffset (82598EE8 fetches a point); when the length is below the epsilon returns the default direction at 8306F480 with w = 1.0.
Fun_Runtime::Vec3 cRouteData::RetDirection(int nIndex, int nOffset) const
{
    Fun_Runtime::Vec3 vFrom = RetPoint(nIndex);
    Fun_Runtime::Vec3 vTo = RetPoint(nIndex + nOffset);
    XMVECTOR vDelta = XMVectorSubtract(vTo.m_Vector, vFrom.m_Vector);
    XMVECTOR vLenSq = XMVector3Dot(vDelta, vDelta);
    float fLength = sqrtf(vLenSq.x);
    Fun_Runtime::Vec3 vResult;
    if (fLength < g_afConst_820722CC[1])
    {
        vResult.m_Vector.x = g_afDefaultDir_8306F480[0];
        vResult.m_Vector.y = g_afDefaultDir_8306F480[1];
        vResult.m_Vector.z = g_afDefaultDir_8306F480[2];
        vResult.m_Vector.w = g_afConst_820722CC[0];
        return vResult;
    }
    vResult.m_Vector = XMVectorScale(vDelta, g_afConst_820722CC[0] / fLength);
    return vResult;
}

// retail 82599218 - PROVISIONAL name: vertical slope (delta y / length) of the segment from point nIndex to nIndex + 1; the constant at 820ED4C0 when the segment is shorter than the epsilon.
float cRouteData::RetSlope(int nIndex) const
{
    Fun_Runtime::Vec3 vFrom = RetPoint(nIndex);
    Fun_Runtime::Vec3 vTo = RetPoint(nIndex + 1);
    XMVECTOR vDelta = XMVectorSubtract(vTo.m_Vector, vFrom.m_Vector);
    XMVECTOR vLenSq = XMVector3Dot(vDelta, vDelta);
    float fLength = sqrtf(vLenSq.x);
    double dResult = (fLength - g_afConst_820722CC[1] >= 0.0f) ? (double)(vDelta.y / fLength) : g_dDefault_820ED4C0;
    return (float)dResult;
}

// retail 825992A8 - PROVISIONAL name: like RetSlope but on the cross product of the world up vector (820722DC, 820722CC, 820722DC) with the segment direction (RetDirection(nIndex, 1)).
// ORIGINAL BUG: the up vector is (0, 1, 0), so the y lane of that cross product is always 0 and the result is 0 (or the constant at 820ED4C0 for a zero-length cross).
float cRouteData::RetLateralSlope(int nIndex) const
{
    Fun_Runtime::Vec3 vDir = RetDirection(nIndex, 1);
    Fun_Runtime::Vec3 vUp(g_afConst_820722CC[4], g_afConst_820722CC[0], g_afConst_820722CC[4]);
    XMVECTOR vCross = XMVector3Cross(vUp.m_Vector, vDir.m_Vector);
    XMVECTOR vLenSq = XMVector3Dot(vCross, vCross);
    float fLength = sqrtf(vLenSq.x);
    double dResult = (fLength - g_afConst_820722CC[1] >= 0.0f) ? (double)(vCross.y / fLength) : g_dDefault_820ED4C0;
    return (float)dResult;
}

// retail 82599370 - PROVISIONAL name: turn terms at point nIndex from the segments (nIndex-1 -> nIndex) and (nIndex -> nIndex+1). Both outputs are 0 when either segment has no horizontal length.
// *pfOutA = K*Xs * (2*Zs-ish term) - K*Zs * (2*Xs-ish term) built from the blended horizontal directions; *pfOutB = 2 * (slope difference) / (len1 + len2).
void cRouteData::RetTurnTerms(int nIndex, float* pfOutA, float* pfOutB) const
{
    Fun_Runtime::Vec3 vPrev = RetPoint(nIndex - 1);
    Fun_Runtime::Vec3 vCur = RetPoint(nIndex);
    Fun_Runtime::Vec3 vNext = RetPoint(nIndex + 1);
    XMVECTOR d1 = XMVectorSubtract(vCur.m_Vector, vPrev.m_Vector);
    XMVECTOR d2 = XMVectorSubtract(vNext.m_Vector, vCur.m_Vector);
    float fLen1 = sqrtf(d1.z * d1.z + d1.x * d1.x);
    float fLen2 = sqrtf(d2.z * d2.z + d2.x * d2.x);
    if (fLen2 * fLen1 > g_afConst_820722CC[4])
    {
        float fOne = g_afConst_820722CC[0];
        float fInv2 = fOne / fLen2;
        float fInv1 = fOne / fLen1;
        float fInvSum = fOne / (fLen2 + fLen1);
        float fDx = fInv2 * d2.x - fInv1 * d1.x;
        float fDz = fInv2 * d2.z - fInv1 * d1.z;
        float fDy = fInv2 * d2.y - fInv1 * d1.y;
        float fBlendZ = (fInv1 * d1.z) * fLen2 + (fInv2 * d2.z) * fLen1;
        float fBlendX = (fInv1 * d1.x) * fLen2 + (fInv2 * d2.x) * fLen1;
        float fTwo = 2.0f;
        float fScale = g_afConst_82C63D4C[5];
        *pfOutB = (fDy * fInvSum) * fTwo;
        *pfOutA = (fBlendX * fInvSum) * fScale * ((fDz * fInvSum) * fTwo) - (fBlendZ * fInvSum) * fScale * ((fDx * fInvSum) * fTwo);
        return;
    }
    *pfOutA = g_afConst_820722CC[4];
    *pfOutB = g_afConst_820722CC[4];
}

// retail 825994D8 - PROVISIONAL name: left-over debug loop: for every point formats its index with "%d" (820A4010) into a 16-byte local and discards both that and RetDirection(i, 1).
void cRouteData::DebugFormatPointIndices() const
{
    int i = 0;
    while (m_nNumPoints != 0)
    {
        char szBuffer[16];
        RetDirection(i, 1);
        sprintf(szBuffer, "%d", i);
        i++;
        if (!(i < m_nNumPoints))
            break;
    }
}

// retail 82599010 - PROVISIONAL name: index of the point closest to vPos; with nHint >= 0 only points less than 20 indices
// from nHint qualify. -1 when none does.
int cRouteData::RetNearestPoint(const Fun_Runtime::Vec3& vPos, int nHint) const
{
    int nResult = -1;
    int nAway = 0;
    float fBest = g_f820ED7F4;
    for (int i = 0; i < m_nNumPoints; ++i)
    {
        if (nHint >= 0)
        {
            nAway = i - nHint;
            if (nHint - i >= 0)
                nAway = nHint - i;
        }
        Fun_Runtime::Vec3 vPoint = RetPoint(i);
        XMVECTOR vDiff = XMVectorSubtract(vPos.m_Vector, vPoint.m_Vector);
        float fDistSq;
        XMStoreScalar(&fDistSq, XMVector3Dot(vDiff, vDiff));
        if (fDistSq < fBest && nAway < 0x14)
        {
            fBest = fDistSq;
            nResult = i;
        }
    }
    return nResult;
}

} // namespace VehicleController

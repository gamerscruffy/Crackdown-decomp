// z:\rtw\depts\prog\libraries\shared\fundamental\Matrix.cpp
// Method names from Burn's PDB (Fun_Runtime::Mtx). Retail object order: TranslatePre, (TransformPre leaf),
// RotatePre, RotatePost, RotateSet, GetAxisAngle, (TransformPost and TransPoint/TransVector leaves).
#include "Matrix.h"
#include "Quat.h"
#include <math.h>

namespace Fun_Runtime
{

static const float kDegToRad = 0.017453292f; // retail 8206F070
static const float kRadToDeg = 57.295776f;   // retail 82072738

// Builds (x, y, z, 1) and normalises it with XMVector3Normalize (retail inlines the rsqrte + Newton step).
static inline XMVECTOR NormalisedAxis(const Vec3& v)
{
    return XMVector3Normalize(XMVectorSet(v.X(), v.Y(), v.Z(), 1.0f));
}

// retail 82378490: translate in local space, pos += v.x*right + v.y*up + v.z*at. Retail copies each row
// to the stack first (GetRight/GetUp/GetAt returning Vec3 by value).
Mtx& Mtx::TranslatePre(const Vec3 v)
{
    XMVECTOR r = m_Matrix.r[0];
    XMVECTOR u = m_Matrix.r[1];
    XMVECTOR a = m_Matrix.r[2];
    m_Matrix.r[3].x += v.X() * r.x + v.Y() * u.x + v.Z() * a.x;
    m_Matrix.r[3].y += v.X() * r.y + v.Y() * u.y + v.Z() * a.y;
    m_Matrix.r[3].z += v.X() * r.z + v.Y() * u.z + v.Z() * a.z;
    return *this;
}

} // namespace Fun_Runtime

// retail 82378698 (out-of-line leaf, PROVISIONAL name; callers declare it as sub_82378698): *pThis = *pThis * *pM.
void sub_82378698(void* pThis, void* pM)
{
    ((Fun_Runtime::Mtx*)pThis)->TransformPost(*(const Fun_Runtime::Mtx*)pM);
}

namespace Fun_Runtime
{

// retail 82378750: *this = rotation * *this.
Mtx& Mtx::RotatePre(const Vec3 vAxis, float fDegrees)
{
    Vec3 n;
    n.m_Vector = NormalisedAxis(vAxis);
    Mtx rot = MtxRotationAxis(n, fDegrees * kDegToRad);
    TransformPre(rot);
    return *this;
}

// retail 823788D8: *this = *this * rotation.
Mtx& Mtx::RotatePost(const Vec3 vAxis, float fDegrees)
{
    Vec3 n;
    n.m_Vector = NormalisedAxis(vAxis);
    Mtx rot = MtxRotationAxis(n, fDegrees * kDegToRad);
    TransformPost(rot);
    return *this;
}

// retail 82378A70: *this = rotation (position zeroed, w lanes from the rotation's uninitialised w).
Mtx& Mtx::RotateSet(const Vec3 vAxis, float fDegrees)
{
    Vec3 n;
    n.m_Vector = NormalisedAxis(vAxis);
    Mtx rot = MtxRotationAxis(n, fDegrees * kDegToRad);
    m_Matrix = rot.m_Matrix;
    return *this;
}

// retail 82378B80 (name provisional; not in Burn). Axis/angle (degrees) of the rotation part via a
// quaternion. acosf uses w as read before the vector (w included) is scaled. Zero rotation gives
// axis (1,0,0), angle 0.
const Mtx& Mtx::GetAxisAngle(Vec3& vAxis, float& fDegrees) const
{
    Quat q(*this);
    float fLenSq = q.X() * q.X() + q.Y() * q.Y() + q.Z() * q.Z();
    float fAngle;
    float x, y, z;
    if (fLenSq > 0.0f)
    {
        float fInv = 1.0f / sqrtf(fLenSq);
        float fW = q.W();
        q.m_Vector = XMVectorMultiply(q.m_Vector, XMVectorReplicate(fInv));
        fAngle = acosf(fW) * 2.0f;
        x = q.X();
        y = q.Y();
        z = q.Z();
    }
    else
    {
        x = 1.0f;
        y = 0.0f;
        z = 0.0f;
        fAngle = 0.0f;
    }
    vAxis.X() = x;
    vAxis.Y() = y;
    vAxis.Z() = z;
    fDegrees = fAngle * kRadToDeg;
    return *this;
}

// retail 82386EB8.
Mtx MtxRotationAxis(const Vec3 vAxis, float fRadians)
{
    XMVECTOR n = XMVector3Normalize(vAxis.m_Vector);
    float s = sinf(fRadians);
    float c = cosf(fRadians);
    float t = 1.0f - c;
    XMVECTOR sq = XMVectorMultiply(n, n);
    float zy = n.z * n.y * t;
    float zx = n.z * n.x * t;
    float yx = n.y * n.x * t;
    float xs = n.x * s;
    float ys = n.y * s;
    float zs = n.z * s;
    return Mtx(1.0f - (1.0f - sq.x) * t, zs + yx, zx - ys,
               yx - zs, 1.0f - (1.0f - sq.y) * t, xs + zy,
               ys + zx, zy - xs, 1.0f - (1.0f - sq.z) * t);
}

} // namespace Fun_Runtime

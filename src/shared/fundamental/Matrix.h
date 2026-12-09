// z:\rtw\depts\prog\libraries\shared\fundamental\Matrix.h (file name assumed from matrix.cpp)
// Fun_Runtime::Mtx (Burn: size 0x40, one _XMMATRIX). Only what the decompiled code uses is declared.
// The default constructor writes the 3x3 identity and a zero position as floats and leaves every w alone
// (retail 82371C00 stores 12 floats from the literal pool).
#ifndef MATRIX_H
#define MATRIX_H

#include "Vector.h"

namespace Fun_Runtime
{

class Mtx
{
public:
    Mtx() { Set(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f); }

    // 3x3 rotation, zero position, every w left alone (Burn: Mtx(float x9); retail 82386EB8 stores
    // 0.0f into +0x30/+0x34/+0x38 and never touches w).
    Mtx(float rx, float ry, float rz, float ux, float uy, float uz, float ax, float ay, float az)
    {
        Set(rx, ry, rz, ux, uy, uz, ax, ay, az, 0.0f, 0.0f, 0.0f);
    }

    void Set(float rx, float ry, float rz, float ux, float uy, float uz,
             float ax, float ay, float az, float px, float py, float pz)
    {
        m_Matrix.r[0].x = rx; m_Matrix.r[0].y = ry; m_Matrix.r[0].z = rz;
        m_Matrix.r[1].x = ux; m_Matrix.r[1].y = uy; m_Matrix.r[1].z = uz;
        m_Matrix.r[2].x = ax; m_Matrix.r[2].y = ay; m_Matrix.r[2].z = az;
        m_Matrix.r[3].x = px; m_Matrix.r[3].y = py; m_Matrix.r[3].z = pz;
    }

    // Affine 3x4 products on whole rows (the w lanes are computed too). Retail has both as out-of-line
    // leaves without .pdata (823785E0 / 82378C60, not tracked) and inlines them into Rotate*.
    // TransformPre: *this = m * *this. TransformPost: *this = *this * m.
    Mtx& TransformPre(const Mtx& m)
    {
        XMMATRIX a = m.m_Matrix;
        XMMATRIX b = m_Matrix;
        XMVECTOR zero = XMVectorZero();
        for (int i = 0; i < 4; i++)
        {
            XMVECTOR r = XMVectorMultiplyAdd(XMVectorSplatX(a.r[i]), b.r[0], i == 3 ? b.r[3] : zero);
            r = XMVectorMultiplyAdd(XMVectorSplatY(a.r[i]), b.r[1], r);
            m_Matrix.r[i] = XMVectorMultiplyAdd(XMVectorSplatZ(a.r[i]), b.r[2], r);
        }
        return *this;
    }
    Mtx& TransformPost(const Mtx& m)
    {
        XMMATRIX a = m_Matrix;
        XMMATRIX b = m.m_Matrix;
        XMVECTOR zero = XMVectorZero();
        for (int i = 0; i < 4; i++)
        {
            XMVECTOR r = XMVectorMultiplyAdd(XMVectorSplatX(a.r[i]), b.r[0], i == 3 ? b.r[3] : zero);
            r = XMVectorMultiplyAdd(XMVectorSplatY(a.r[i]), b.r[1], r);
            m_Matrix.r[i] = XMVectorMultiplyAdd(XMVectorSplatZ(a.r[i]), b.r[2], r);
        }
        return *this;
    }

    // Burn's accessor: the position row (+0x30) seen as a Vec3.
    Vec3& GetPos() { return *reinterpret_cast<Vec3*>(&m_Matrix.r[3]); }
    const Vec3& GetPos() const { return *reinterpret_cast<const Vec3*>(&m_Matrix.r[3]); }

    Mtx& TranslatePre(const Vec3 v);
    Mtx& RotatePre(const Vec3 vAxis, float fDegrees);
    Mtx& RotatePost(const Vec3 vAxis, float fDegrees);
    Mtx& RotateSet(const Vec3 vAxis, float fDegrees);
    const Mtx& GetAxisAngle(Vec3& vAxis, float& fDegrees) const;

    XMMATRIX m_Matrix; // +0x00
};

// retail 82386EB8 (name provisional; out of line between cString functions, so probably a header inline).
// Rodrigues rotation about the (re-normalised) axis, angle in radians.
Mtx MtxRotationAxis(const Vec3 vAxis, float fRadians);

// Full 4x4 identity (retail 82C3E430, 52 code references; name provisional). Copied with four vector
// loads/stores wherever a matrix is reset to identity.
extern const Mtx g_mtxIdentity;

} // namespace Fun_Runtime

#endif // MATRIX_H

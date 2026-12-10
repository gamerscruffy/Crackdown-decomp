// z:\rtw\depts\prog\libraries\shared\fundamental\Vector.h
// Fun_Runtime::Vec3 (Burn: size 0x10, one __vector4; w is never written by the float constructors).
// Only what the decompiled code uses is declared.
#ifndef VECTOR_H
#define VECTOR_H

#include <xtl.h>
#include <xboxmath.h>

namespace Fun_Runtime
{

class Vec3
{
public:
    Vec3() {}
    Vec3(float x, float y, float z)
    {
        m_Vector.x = x;
        m_Vector.y = y;
        m_Vector.z = z;
    }

    // Copies the __vector4 in one lvx/stvx (retail cExplosionEffect::Initialise); the implicit
    // assignment copies it as two doublewords.
    Vec3& operator=(const Vec3& v)
    {
        m_Vector = v.m_Vector;
        return *this;
    }
    float& X() { return m_Vector.x; }
    float& Y() { return m_Vector.y; }
    float& Z() { return m_Vector.z; }
    const float& X() const { return m_Vector.x; }
    const float& Y() const { return m_Vector.y; }
    const float& Z() const { return m_Vector.z; }

    Vec3 operator+(const Vec3& v) const
    {
        Vec3 r;
        r.m_Vector = XMVectorAdd(m_Vector, v.m_Vector);
        return r;
    }
    Vec3 operator-(const Vec3& v) const
    {
        Vec3 r;
        r.m_Vector = XMVectorSubtract(m_Vector, v.m_Vector);
        return r;
    }
    Vec3 operator*(float f) const
    {
        Vec3 r;
        r.m_Vector = XMVectorMultiply(m_Vector, XMVectorReplicate(f));
        return r;
    }

    __vector4 m_Vector; // +0x00
};

// retail 82186A18, PROVISIONAL name, declared only: the heading (sin, 0, cos) of an angle in radians.
Vec3 HeadingFromAngle(float fRadians);

} // namespace Fun_Runtime

extern const Fun_Runtime::Vec3 g_vZero8306F490; // retail 8306F490 PROVISIONAL name
extern const Fun_Runtime::Vec3 g_vZero8306F480; // retail 8306F480 PROVISIONAL name: an all-zero vector (w = 1)

#endif // VECTOR_H

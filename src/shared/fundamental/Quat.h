// z:\rtw\depts\prog\libraries\shared\fundamental\Quat.h (file name assumed)
// Fun_Runtime::Quat (Burn: size 0x10, one __vector4). Only what the decompiled code uses is declared.
#ifndef QUAT_H
#define QUAT_H

#include "Vector.h"

namespace Fun_Runtime
{

class Mtx;

class Quat
{
public:
    // Retail 82317530: leaf without .pdata (not tracked, not decompiled yet); called with the out
    // quaternion in r3 and the matrix in r4.
    Quat() {}
    Quat(const Mtx& m);

    float& X() { return m_Vector.x; }
    float& Y() { return m_Vector.y; }
    float& Z() { return m_Vector.z; }
    float& W() { return m_Vector.w; }

    __vector4 m_Vector; // +0x00
};

} // namespace Fun_Runtime

#endif // QUAT_H

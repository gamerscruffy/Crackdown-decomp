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

    void Set(float rx, float ry, float rz, float ux, float uy, float uz,
             float ax, float ay, float az, float px, float py, float pz)
    {
        m_Matrix.r[0].x = rx; m_Matrix.r[0].y = ry; m_Matrix.r[0].z = rz;
        m_Matrix.r[1].x = ux; m_Matrix.r[1].y = uy; m_Matrix.r[1].z = uz;
        m_Matrix.r[2].x = ax; m_Matrix.r[2].y = ay; m_Matrix.r[2].z = az;
        m_Matrix.r[3].x = px; m_Matrix.r[3].y = py; m_Matrix.r[3].z = pz;
    }

    XMMATRIX m_Matrix; // +0x00
};

// Full 4x4 identity (retail 82C3E430, 52 code references; name provisional). Copied with four vector
// loads/stores wherever a matrix is reset to identity.
extern const Mtx g_mtxIdentity;

} // namespace Fun_Runtime

#endif // MATRIX_H

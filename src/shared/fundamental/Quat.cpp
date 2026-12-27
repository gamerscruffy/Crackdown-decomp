// z:\rtw\depts\prog\libraries\shared\fundamental\Quat.cpp (file name assumed)
#include <math.h>
#include "Quat.h"

namespace Fun_Runtime
{

// retail 82317530: rotation matrix to quaternion (leaf without .pdata).
Quat::Quat(const Mtx& matrix)
{
    const float* m = reinterpret_cast<const float*>(&matrix);
    float* q = reinterpret_cast<float*>(&m_Vector);
    float fTrace = m[0] + m[5] + m[10];
    if (fTrace > 0.0f)
    {
        float s = sqrtf(fTrace + 1.0f);
        q[0] = m[6] - m[9];
        q[1] = m[8] - m[2];
        q[2] = m[1] - m[4];
        q[3] = 0.0f;
        __declspec(align(16)) float aScale[4];
        aScale[0] = aScale[1] = aScale[2] = aScale[3] = 0.5f / s;
        m_Vector = __vmulfp(m_Vector, *(__vector4*)aScale);
        q[3] = s * 0.5f;
        return;
    }
    unsigned int i;
    if (m[5] > m[0])
        i = m[10] > m[5] ? 2 : 1;
    else
        i = m[10] > m[0] ? 2 : 0;
    switch (i)
    {
    case 0:
    {
        float s = sqrtf(m[0] - (m[5] + m[10]) + 1.0f);
        float k = 0.5f / s;
        q[0] = s * 0.5f;
        q[3] = (m[6] - m[9]) * k;
        q[1] = (m[4] + m[1]) * k;
        q[2] = (m[8] + m[2]) * k;
        break;
    }
    case 1:
    {
        float s = sqrtf(m[5] - (m[0] + m[10]) + 1.0f);
        float k = 0.5f / s;
        q[1] = s * 0.5f;
        q[3] = (m[8] - m[2]) * k;
        q[2] = (m[9] + m[6]) * k;
        q[0] = (m[4] + m[1]) * k;
        break;
    }
    case 2:
    {
        float s = sqrtf(m[10] - (m[5] + m[0]) + 1.0f);
        float k = 0.5f / s;
        q[2] = s * 0.5f;
        q[3] = (m[1] - m[4]) * k;
        q[0] = (m[8] + m[2]) * k;
        q[1] = (m[9] + m[6]) * k;
        break;
    }
    }
}

} // namespace Fun_Runtime

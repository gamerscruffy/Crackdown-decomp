// z:\rtw\depts\prog\libraries\shared\vfx\cSkybox.cpp (part: retail 825B1D40.., only the scattering block's constructor
// so far).
#include "vfx/cSkybox.h"

namespace VFX
{

// retail 825B1EF8
sSkyScattering::sSkyScattering()
{
    m_Unknown00.x = 0.2f;
    m_Unknown00.y = 0.2f;
    m_Unknown00.z = 0.2f;
    m_Unknown0C.x = 0.98f;
    m_Unknown0C.y = 0.67f;
    m_Unknown0C.z = 0.26f;
    m_fUnknown18 = 1.5f;
    m_Unknown1C.x = 0.25f;
    m_Unknown1C.y = 0.25f;
    m_Unknown1C.z = 0.25f;
    m_fUnknown28 = 1.0f;
    m_Unknown2C = m_Unknown00;
    m_Unknown38 = m_Unknown0C;
    m_Unknown44 = m_Unknown00;
    m_Unknown50 = m_Unknown0C;
    m_Unknown5C = m_Unknown00;
    m_Unknown68 = m_Unknown0C;
    m_fUnknown74 = 16.0f;
}

} // namespace VFX

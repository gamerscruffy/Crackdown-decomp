// z:\rtw\depts\prog\libraries\shared\vfx\cSkybox.h (part). Path from the cSkybox.cpp assert string (retail 820D4A14,
// used by 825B4448/825B4718); the file's code starts at 825B1D40, right after cSkidMarks.cpp.
// Only the per-time-of-day parameter block that GameRenderer::cMovableLight keeps eight of (+0xC94) is modelled.
#ifndef VFX_CSKYBOX_H
#define VFX_CSKYBOX_H

#include <xtl.h>
#include <xboxmath.h>

namespace VFX
{

// PROVISIONAL name and namespace: 0x78 bytes. The defaults (0.2 grey, 0.98/0.67/0.26, a 0.98-style phase constant,
// 16.0) read like atmospheric scattering terms; no member names are known.
struct sSkyScattering
{
    sSkyScattering(); // retail 825B1EF8

    XMFLOAT3 m_Unknown00; // +0x00
    XMFLOAT3 m_Unknown0C; // +0x0C
    float m_fUnknown18;   // +0x18
    XMFLOAT3 m_Unknown1C; // +0x1C
    float m_fUnknown28;   // +0x28
    XMFLOAT3 m_Unknown2C; // +0x2C starts as a copy of +0x00
    XMFLOAT3 m_Unknown38; // +0x38 starts as a copy of +0x0C
    XMFLOAT3 m_Unknown44; // +0x44 starts as a copy of +0x00
    XMFLOAT3 m_Unknown50; // +0x50 starts as a copy of +0x0C
    XMFLOAT3 m_Unknown5C; // +0x5C starts as a copy of +0x00
    XMFLOAT3 m_Unknown68; // +0x68 starts as a copy of +0x0C
    float m_fUnknown74;   // +0x74
};

} // namespace VFX

#endif // VFX_CSKYBOX_H

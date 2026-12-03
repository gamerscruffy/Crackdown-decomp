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
// 16.0) read like atmospheric scattering terms. Members are named after the attribute keys their parser
// (cMovableLight.cpp, retail 823A86E8) reads: colours are RGB 0..1 from a packed ARGB word.
struct sSkyScattering
{
    sSkyScattering(); // retail 825B1EF8

    XMFLOAT3 m_AMB;  // +0x00 'AMB'
    XMFLOAT3 m_BC;   // +0x0C 'BC'
    float m_fBCB;    // +0x18 'BCB'
    XMFLOAT3 m_DC;   // +0x1C 'DC'
    float m_fDCB;    // +0x28 'DCB'
    XMFLOAT3 m_AMBF; // +0x2C 'AMBF' starts as a copy of +0x00
    XMFLOAT3 m_BCF;  // +0x38 'BCF' starts as a copy of +0x0C
    XMFLOAT3 m_AMBS; // +0x44 'AMBS' starts as a copy of +0x00
    XMFLOAT3 m_BCS;  // +0x50 'BCS' starts as a copy of +0x0C
    XMFLOAT3 m_AMBM; // +0x5C 'AMBM' starts as a copy of +0x00
    XMFLOAT3 m_BCM;  // +0x68 'BCM' starts as a copy of +0x0C
    float m_fSCB;    // +0x74 'SCB'
};

// PROVISIONAL names (the stems of the GameRenderer::cMovableLight members its Update copies into them each time of
// day update): tuned sky values read by retail 825B5728 (this file's code range). Defined in cSkybox.cpp.
extern float g_fUnknown1558[3][3]; // retail 82C64074 three RGB colours (0..1)
extern float g_fUnknown1548;       // retail 82C64098
extern float g_fUnknown154C;       // retail 82C6409C
extern float g_fUnknown1550;       // retail 82C640A0 (Update stores the constant 0.18, not its member)
extern float g_fUnknown1554;       // retail 82C640A4

} // namespace VFX

#endif // VFX_CSKYBOX_H

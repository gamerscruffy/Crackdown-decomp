// z:\rtw\depts\prog\libraries\shared\fundamental\Interpolators.cpp
#include "Interpolators.h"
#include "Memory.h" // ASSERT
#include <math.h>

namespace Fun_Runtime
{

// retail 823870E0 (out of line, emitted far away between cString::RemoveDirSlash and AppendDirSlash, so
// probably an inline from a header; name provisional). Damped oscillation used by eInterp_Pulse.
// Constants: 820ED7A8 = 6.25664, 82072D7C = 6.0, 82072D84 = -0.2, 82072200 = 1.5, 0.17.
__declspec(noinline) float PulseInterp(float fTime)
{
    float fT = fTime * 6.0f * 6.25664f;
    float fDecay = expf(fT * -0.2f);
    float fCos = cosf(fT - 1.5f);
    return (sinf(fT) * 5.0f + fCos * 3.0f) * fDecay * 0.17f;
}

// retail 82378368 (final07 823B7778). Release 2007 (82D1D660) calls one helper per type and asserts
// "Invalid Interpolation type - using linear" (Interpolators.cpp) in the default case; retail keeps only
// the switch. The float takes r3's slot (PPC64 positional parameter words), so eType arrives in r4.
float TimeInterp(float fTime, eInterpType eType)
{
    switch (eType)
    {
    case eInterp_Linear:
        return fTime;
    case eInterp_Squared:
        return fTime * fTime;
    case eInterp_Smooth:
        return (3.0f - fTime * 2.0f) * fTime * fTime;
    case eInterp_EaseIn:
        return 1.0f - expf(fTime * -5.1f);
    case eInterp_EaseOut:
        return expf((fTime - 1.0f) * 5.1f);
    case eInterp_Sin:
        return sinf(1.5707964f * fTime);
    case eInterp_Pulse:
        return PulseInterp(fTime);
    default:
        ASSERT(!"Invalid Interpolation type - using linear");
        return fTime;
    }
}

} // namespace Fun_Runtime

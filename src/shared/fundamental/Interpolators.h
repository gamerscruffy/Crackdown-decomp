// z:\rtw\depts\prog\libraries\shared\fundamental\Interpolators.h
// Enum names/values and TimeInterp's signature from Burn's PDB (Fun_Runtime::eInterpType,
// ?TimeInterp@Fun_Runtime@@YAMMW4eInterpType@1@@Z). The per-type Interpolate* helpers Burn also lists
// are not used by the code decompiled so far.
#ifndef INTERPOLATORS_H
#define INTERPOLATORS_H

namespace Fun_Runtime
{

enum eInterpType
{
    eInterp_Linear = 0,
    eInterp_Squared = 1,
    eInterp_Smooth = 2,
    eInterp_EaseIn = 3,
    eInterp_EaseOut = 4,
    eInterp_Sin = 5,
    eInterp_Pulse = 6,
    eInterp_Num = 7,
};

// Maps a time 0..1 through the given curve.
float TimeInterp(float fTime, eInterpType eType);

} // namespace Fun_Runtime

#endif // INTERPOLATORS_H

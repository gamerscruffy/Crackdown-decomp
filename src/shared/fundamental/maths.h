// Fundamental/maths.h (RuffKing's and the CD2 decomp's name; not among CD1's recorded source paths): Fun_Runtime maths
// helpers. Only what the decompiled code uses is declared.
#ifndef FUNDAMENTAL_MATHS_H
#define FUNDAMENTAL_MATHS_H

namespace Fun_Runtime
{

// Inlined in retail (e.g. cMovableLight.cpp 823A4E40): the arguments sit in memory and the maximum is tested first,
// returning the reference it selects.
template <class T>
inline const T& Clamp(const T& val, const T& min, const T& max)
{
    if (val > max)
        return max;
    if (val < min)
        return min;
    return val;
}

} // namespace Fun_Runtime

#endif

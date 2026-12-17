// z:\rtw\depts\prog\libraries\shared\fundamental\Vector.cpp (PROVISIONAL placement: helpers declared in Vector.h)
#include <math.h>
#include "Vector.h"

namespace Fun_Runtime
{

// retail 82186A18, PROVISIONAL name.
Vec3 HeadingFromAngle(float fRadians)
{
    Vec3 vHeading(0.0f, 0.0f, 0.0f);
    vHeading.X() = sinf(fRadians);
    vHeading.Y() = 0.0f;
    vHeading.Z() = cosf(fRadians);
    return vHeading;
}

} // namespace Fun_Runtime

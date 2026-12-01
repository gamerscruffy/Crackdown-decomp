// z:\rtw\depts\prog\libraries\shared\ai\aiconstants.h (name and contents from the Crackdown 2 decomp's RuffKing PDB
// notes; CD1 shows the same two cos() initialisers, cos(10 deg) then cos(90 deg), in the AI/weapon/vehicle/prop TUs).
// Static constants defined in the header: every TU that includes it gets its own copy and its own dynamic
// initialiser, mapped one by one through "<file>.obj:<mangled>" lines in tools/objdiff_map.txt.
#ifndef AI_AICONSTANTS_H
#define AI_AICONSTANTS_H

#include <math.h>

static const float fFACING_TARGET_MAX_ANGLE = 10.0f * 0.017453f;
static const float fFACING_TARGET_MIN_DOT_PRODUCT = (float)cos((double)fFACING_TARGET_MAX_ANGLE);

namespace AI
{
    static const float fTARGET_FACING_ME_MIN_DOT_PRODUCT = (float)cos(90.0 * 0.017453f);
}

#endif // AI_AICONSTANTS_H

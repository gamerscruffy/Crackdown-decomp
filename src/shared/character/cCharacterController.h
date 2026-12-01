// z:\rtw\depts\prog\libraries\shared\character\ccharactercontroller.h: only the header's static constants so far
// (names, namespace and order from the Crackdown 2 decomp's RuffKing PDB notes). Every including TU copies them
// and gets three dynamic initialisers (retail run 82B13F30 / 82B13F68 / 82B13FA0 in cCharacterInterface's TU):
// cos/tan of the angle as a double (45 and 50 times the float 0.017453, unrounded), then frsp.
#ifndef CHARACTER_CCHARACTERCONTROLLER_H
#define CHARACTER_CCHARACTERCONTROLLER_H

#include <math.h>

namespace CHARACTER
{
    class cCharacterController;

    static const float fDEG_TO_RAD = 0.017453f;
    static const float fSlopeDotLimit = (float)cos(45.0 * fDEG_TO_RAD);
    static const float fStepDotLimit = (float)cos(50.0 * fDEG_TO_RAD);
    static const float fStepDotTan = (float)tan(50.0 * fDEG_TO_RAD);
}

#endif // CHARACTER_CCHARACTERCONTROLLER_H

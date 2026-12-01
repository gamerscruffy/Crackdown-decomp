// Header-static sine limit (header and names made up: no PDB or CD2 evidence). Retail: one 52-byte dynamic
// initialiser per including TU (e.g. 82B0EF60, audio / VoA / front-end TUs): lfd 80 * ((double)3.1415927f / 180.0)
// (820EE548), bl sin, frsp, stfs. The angle constant is a float PI widened to double, unlike CD2's 0.017453f.
#ifndef FUNDAMENTAL_TRIGCONSTS_H
#define FUNDAMENTAL_TRIGCONSTS_H

#include <math.h>

static const float fTRIG_PI = 3.1415927f;
static const float fSIN_80_DEGREES = (float)sin(80.0 * (fTRIG_PI / 180.0));

#endif // FUNDAMENTAL_TRIGCONSTS_H

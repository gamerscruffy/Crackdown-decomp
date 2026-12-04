// Fun_Runtime::tGlobalConstants (Burn's and RuffKing's PDBs: struct with a constructor; RuffKing lists a
// `static tGlobalConstants g_GlobalConstants` in each object file, so the header defines one per TU). CD2's
// decomp places it in its cClass header; it has its own header here so only the files that read it get a copy.
// Retail's copy at 82C3E4C4 is zero in the image (dynamically initialised) and is read by cGameManager.cpp
// (82388310, 82388B80, the timer statics' initialisers) and three game-type functions. CD1's copy is 0x3C
// bytes: four more members follow CONST_FLOAT_0d25 (not modelled: names unknown).
#ifndef FUNDAMENTAL_TGLOBALCONSTANTS_H
#define FUNDAMENTAL_TGLOBALCONSTANTS_H

namespace Fun_Runtime
{

struct tGlobalConstants
{
    tGlobalConstants()
        : CONST_INT_0(0), CONST_INT_1(1), CONST_INT_2(2), CONST_INT_100(100), CONST_FLOAT_0(0.0f),
          CONST_FLOAT_1(1.0f), CONST_FLOAT_2(2.0f), CONST_FLOAT_100(100.0f), CONST_FLOAT_PI(3.14159265f),
          CONST_FLOAT_0d000001(0.000001f), CONST_FLOAT_0d25(0.25f)
    {
    }
    const int CONST_INT_0;            // +0x00
    const int CONST_INT_1;            // +0x04
    const int CONST_INT_2;            // +0x08
    const int CONST_INT_100;          // +0x0C
    const float CONST_FLOAT_0;        // +0x10
    const float CONST_FLOAT_1;        // +0x14
    const float CONST_FLOAT_2;        // +0x18
    const float CONST_FLOAT_100;      // +0x1C
    const float CONST_FLOAT_PI;       // +0x20
    const float CONST_FLOAT_0d000001; // +0x24
    const float CONST_FLOAT_0d25;     // +0x28
};

static tGlobalConstants g_GlobalConstants;

} // namespace Fun_Runtime

#endif // FUNDAMENTAL_TGLOBALCONSTANTS_H

// PROVISIONAL: see ExplosionConstsNoLTCG.cpp.
#ifndef EXPLOSIONCONSTS_H
#define EXPLOSIONCONSTS_H

// One object: retail addresses the floats from the int block's base (82C3E364 + 0x10).
struct sConstBlock_Provisional
{
    int m_nZero, m_nOne, m_nTwo, m_nHundred;   // +0x00
    float m_fZero, m_fOne, m_fTwo, m_fHundred; // +0x10
};
extern sConstBlock_Provisional g_Consts; // retail 82C3E364

#endif // EXPLOSIONCONSTS_H

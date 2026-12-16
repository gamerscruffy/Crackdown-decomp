// Constant table retail keeps in .data, one copy per translation unit that includes it (173 copies, e.g.
// 82BAAE84 in AIUtil's, 82BAE014 in cDamageMorphManager's). Loads go through the table, never folded.
// PROVISIONAL names (type, object and members); one shared copy is enough for the code to match.
#ifndef CNUMBERS_H
#define CNUMBERS_H

namespace Fun_Runtime
{

struct sNumbers
{
    int m_n0, m_n1, m_n2, m_n100;                 // +0x00
    float m_f0, m_f1, m_f2, m_f100;               // +0x10
    float m_fPi, m_fEpsilon, m_fQuarter;          // +0x20
    int m_nMinusOne;                              // +0x2C
}; // the floats after it are separate objects: retail addresses them with their own lis

extern float g_f2Pi;     // +0x30
extern float g_fHalfPi;  // +0x34

extern sNumbers g_Numbers;

} // namespace Fun_Runtime

#endif // CNUMBERS_H

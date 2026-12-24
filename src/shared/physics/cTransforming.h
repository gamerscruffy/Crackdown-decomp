// z:\rtw\depts\prog\libraries\shared\physics\cTransforming.h (part)
#ifndef CTRANSFORMING_H
#define CTRANSFORMING_H

#include "fundamental/cClass.h"
#include "fundamental/cString.h"
#include "rws/attributes.h"

// PROVISIONAL names: five of these at cTransforming+0x98; which member means what is unknown.
struct sTransformingPart
{
    float m_f00, m_f04, m_f08, m_f0C, m_f10, m_f14, m_f18, m_f1C;
    bool m_b20; // 0x20
};

// Modelled from the attribute handler's this pointer (at +0x2A4 of the transforming vehicles).
class cTransforming
{
public:
    // retail 824B2768. Builds the class descriptor on first use: class ID 82734, size 0x3630.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 82480998 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 824809A8 (non-virtual here)
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 824B5730, PROVISIONAL name

    Fun_Runtime::cString m_aNames[5];              // 0x00
    float m_f8C;                      // 0x8C
    float m_f90;                      // 0x90
    float m_f94;                      // 0x94
    sTransformingPart m_aParts[5];    // 0x98
    float m_f14C;                     // 0x14C
    float m_f150;
    float m_f154;
    float m_f158;
    float m_f15C;
    float m_f160;
    float m_f164;                     // 0x164
    void* m_pCollision;               // 0x168, PROVISIONAL (an RX2 resource)
    const unsigned int* m_pAnimation; // 0x16C, PROVISIONAL (an AEV resource)
    bool m_b170;                      // 0x170
    unsigned char m_n171;             // 0x171
    unsigned char m_a172[0x10];       // 0x172
    unsigned char m_Unknown182[4];
    unsigned char m_a186[4];          // 0x186
    unsigned char m_Unknown18A[6];
    unsigned char m_a190[4];          // 0x190
    unsigned char m_Unknown194[6];
    unsigned char m_a19A[4];          // 0x19A
    unsigned char m_Unknown19E[0x24];
    unsigned char m_a1C2[5];          // 0x1C2
};

#endif // CTRANSFORMING_H

// PROVISIONAL file and layout: Burn's AI::Squad (cNonGameBase+0xB4 points at one). Only what retail 822034C0
// touches is modelled.
#ifndef AI_CSQUAD_H
#define AI_CSQUAD_H

#include "fundamental/Matrix.h"

class cNonGameBase;
class cBaseMission;

namespace AI
{
class Squad
{
public:
    void ReleaseFromObject(); // retail 822034C0 PROVISIONAL name
    void DetachObject();      // retail 82203658 PROVISIONAL name
    bool Unknown82202C88(cNonGameBase* pObject); // retail 82202C88 PROVISIONAL name

    cBaseMission* m_pMission;    // +0x00 (IsInside is called on it by 82202C88)
    unsigned char m_Unknown04[0x1C];
    Fun_Runtime::Mtx m_mLocation; // +0x20 PROVISIONAL name: keeps the object's location when it is released
    cNonGameBase* m_pObject;      // +0x60
    unsigned int m_nFlags;        // +0x64
};
} // namespace AI

#endif // AI_CSQUAD_H

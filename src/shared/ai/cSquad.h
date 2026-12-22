// PROVISIONAL file and layout: Burn's AI::Squad (cNonGameBase+0xB4 points at one). Only what retail 822034C0
// touches is modelled.
#ifndef AI_CSQUAD_H
#define AI_CSQUAD_H

#include "fundamental/Matrix.h"

class cNonGameBase;

namespace AI
{
class Squad
{
public:
    void ReleaseFromObject(); // retail 822034C0 PROVISIONAL name
    void DetachObject();      // retail 82203658 PROVISIONAL name

    unsigned char m_Unknown00[0x20];
    Fun_Runtime::Mtx m_mLocation; // +0x20 PROVISIONAL name: keeps the object's location when it is released
    cNonGameBase* m_pObject;      // +0x60
    unsigned int m_nFlags;        // +0x64
};
} // namespace AI

#endif // AI_CSQUAD_H

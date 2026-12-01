// z:\rtw\depts\prog\libraries\shared\gamemanager\cGameManager.cpp (part)
// Retail 8238B4F0..8238B6E0: the game prototype's constructor, deleting destructor and destructor. Its
// factory (82387418) is inline in cGameManager.h in retail; see cGamePrototype.h.
#include "cGamePrototype.h"

// retail 8238B4F0
cGamePrototype::cGamePrototype(const RWS::CAttributePacket& attr) : GOM::cNonGameBasePrototype(attr)
{
}

// retail 8238B610 (deleting destructor 8238B5A8). The strings go last to first, then the inline
// cNonGameBasePrototype destructor (vptr reset) and cObjectPrototype's (82393738).
cGamePrototype::~cGamePrototype()
{
}

// retail 82387418 (cGameManager.h line 110)
GOM::cObjectPrototype* cGamePrototype::MakePrototype(const RWS::CAttributePacket& attr)
{
    return new(eMem_Prototype, __FILE__, 110) cGamePrototype(attr);
}

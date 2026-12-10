// XL_cSituation.h (partial)
#ifndef CSITUATION_H
#define CSITUATION_H

#include "live/utility/XL_U_cSingleton.h"

namespace Live
{

// PROVISIONAL name: its constructor lies among the XL_cSituation.cpp functions (retail path asserts)
// Instance() is retail 8213A868, constructor 82427190, vtable -. Only the size is modelled.
class cSituation : public cSingleton<cSituation>
{
public:
    cSituation(); // retail 82427190 todo

    unsigned char m_Unknown04[0x190 - 4];
};

} // namespace Live

#endif

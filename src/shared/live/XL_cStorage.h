// XL_cStorage.h (partial)
#ifndef CSTORAGE_H
#define CSTORAGE_H

#include "live/utility/XL_U_cSingleton.h"

namespace Live
{

// PROVISIONAL name: its constructor sits beside the XL_cStorage.cpp path asserts
// Instance() is retail 82458D60, constructor 824394B0, vtable 820ACB28. Only the size is modelled.
class cStorage : public cSingleton<cStorage>
{
public:
    cStorage(); // retail 824394B0 todo

    unsigned char m_Unknown04[0xB0 - 4];
};

} // namespace Live

#endif

// Z:\RTW\Depts\Prog\Libraries\Shared\Live/Utility/XL_U_cSingleton.h
// Lazily created Live singletons (Live::cLocalPlayer::Instance() in retail asserts). Every instantiation allocates
// with this header's path and line 47 in eMem_UI; the empty virtual destructor is the vtable all of them reset to.
#ifndef XL_U_CSINGLETON_H
#define XL_U_CSINGLETON_H

#include "fundamental/Memory.h"

namespace Live
{

template <class T>
class cSingleton
{
public:
    virtual ~cSingleton() {}

    static T& Instance()
    {
        static T* s_pInstance = new(eMem_UI, __FILE__, 47) T;
        return *s_pInstance;
    }
};

} // namespace Live

#endif

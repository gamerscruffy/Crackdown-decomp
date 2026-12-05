// z:\rtw\depts\prog\libraries\shared\fundamental\cClass.h (Burn: Fun_Runtime::cRegisteredClass, size 4, vfptr only)
// Interface of every class with a cClass descriptor: RetClass() const and IsA(). Retail's base constructor stores
// the vtable 82083EB0 (cNonGameBase ctor 823988F0).
#ifndef CREGISTEREDCLASS_H
#define CREGISTEREDCLASS_H

#include "cClass.h"

namespace Fun_Runtime
{

class cRegisteredClass
{
public:
    cRegisteredClass() {}
    virtual const cClass& RetClass() const = 0;
    virtual bool IsA(const cClass& TestClass) const = 0;
};

} // namespace Fun_Runtime

#endif // CREGISTEREDCLASS_H

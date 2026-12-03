// z:\rtw\depts\prog\libraries\shared\graphicaldebug\cDebugPageHandler.h
// GDb::cDebugPageHandler (namespace and base from Burn's and RuffKing's PDBs). Retail's class is 4 bytes (class ID 1300,
// size 0x4 in its descriptor): only the vptr. Its vtable 820A1B44 has three slots: RetClass() const (8213ACB8),
// IsA (8213AC48) and the deleting destructor (82470860); RuffKing's name string and page virtuals are not in CD1.
#ifndef CDEBUGPAGEHANDLER_H
#define CDEBUGPAGEHANDLER_H

#include "fundamental/cClass.h"
#include "fundamental/cRegisteredClass.h"

namespace GDb
{

class cDebugPageHandler : public Fun_Runtime::cRegisteredClass
{
public:
    // retail 823CED60. Builds the class descriptor on first use: class ID 1300, size 0x4. PROVISIONAL accessor name
    // (CD2/RuffKing: StaticCreateClass). While it is called RetClass, the class can't declare its own virtual
    // RetClass() const / IsA overrides (8213ACB8 / 8213AC48), so they stay pure here.
    static Fun_Runtime::cClass* RetClass();

    virtual ~cDebugPageHandler() {} // +0x08
};

} // namespace GDb

#endif // CDEBUGPAGEHANDLER_H

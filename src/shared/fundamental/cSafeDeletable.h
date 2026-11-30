// z:\rtw\depts\prog\libraries\shared\fundamental\cSafeDeletable.h
// Base for objects that cSafeDeletablePointer can point at (Burn: Fun_Runtime::cSafeDeletable, size 0x14).
// The list head at +0x04 is where every pointer to this object links itself in (retail 82371DE0 inserts
// after target+4). The constructor, destructor and NullifySafeDeletablePointers are not decompiled yet,
// so they are only declared.
#ifndef CSAFEDELETABLE_H
#define CSAFEDELETABLE_H

#include "cLinkedListItem.h"

namespace Fun_Runtime
{

class cSafeDeletable
{
public:
    cSafeDeletable();
    virtual ~cSafeDeletable();
    void NullifySafeDeletablePointers();

    // Burn types this as a cSafeDeletablePointerBase (size 0x10); only its list links are used so far.
    cLinkedListItem m_SafeDeletablePointerListHead; // +0x04
    void* m_pHeadPtr;                               // +0x10 (the head's own m_pPtr in Burn)
};

} // namespace Fun_Runtime

#endif // CSAFEDELETABLE_H

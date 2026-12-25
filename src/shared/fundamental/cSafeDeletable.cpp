// z:\rtw\depts\prog\libraries\shared\fundamental\cSafeDeletable.cpp (path from cSafeDeletable.h; part: destructor only)
#include "cSafeDeletable.h"
#include "cSafeDeletablePointer.h"

namespace Fun_Runtime
{

// retail 82382F38 (no .pdata; the body of the scalar deleting destructor 82382ED8): nulls the target pointer of every
// cSafeDeletablePointer linked into the list head at +0x04, then the head member's own destructor resets its links.
cSafeDeletable::~cSafeDeletable()
{
    cLinkedListItem* pHead = &m_SafeDeletablePointerListHead;
    for (cLinkedListItem* pItem = pHead->m_pNext; pItem != pHead; pItem = pItem->m_pNext)
    {
        static_cast<cSafeDeletablePointerBase*>(pItem)->m_pPtr = 0;
    }
    pHead->m_pNext = pHead;
    pHead->m_pPrev = pHead;
}

} // namespace Fun_Runtime

// z:\rtw\depts\prog\libraries\shared\fundamental\cLinkedListItem.h
// Intrusive doubly linked list node (Burn: Fun_Runtime::cLinkedListItem, size 0x0c). Only what retail
// inlines into cSafeDeletablePointer is declared. Layout and the order of the link stores come from retail
// 82371DE0 / 82372070 (cExplosionEffect). The constructor leaves the links uninitialised: a
// cSafeDeletablePointer built from a null pointer never writes them.
#ifndef CLINKEDLISTITEM_H
#define CLINKEDLISTITEM_H

namespace Fun_Runtime
{

class cLinkedListItem
{
public:
    cLinkedListItem() {}
    // Vtable retail 820E5958 (it is what every inlined cSafeDeletablePointer destructor leaves behind).
    virtual ~cLinkedListItem() {}

    // Links this node in directly after pAfter.
    void Insert(cLinkedListItem* pAfter)
    {
        m_pPrev = pAfter;
        m_pNext = pAfter->m_pNext;
        pAfter->m_pNext = this;
        m_pNext->m_pPrev = this;
    }

    // Unlinks this node; its own links are left stale.
    void Remove()
    {
        m_pPrev->m_pNext = m_pNext;
        m_pNext->m_pPrev = m_pPrev;
    }

    cLinkedListItem* m_pNext; // +0x04
    cLinkedListItem* m_pPrev; // +0x08
};

} // namespace Fun_Runtime

#endif // CLINKEDLISTITEM_H

// Scalar deleting destructors of one class (PROVISIONAL name cSlotObject, vtable 820DA414). Each destructor clears its slot
// in the global table at 82D9D678 and frees the object when bit 0 of the flags is set (cMemoryBlock + Deallocate inlined).
#include "fundamental/Memory.h"
struct cSlotObject { void* m_pVTable; };
extern void* const g_vtbl_cSlotObject[]; // retail 820DA414
extern char g_aSlotTable_82D9D678[]; // retail 82D9D678

cSlotObject* DeletingDtor_825F86B0(cSlotObject* pThis, unsigned nFlags) // retail 825F86B0
{
    *(void**)(g_aSlotTable_82D9D678 + 0x5C) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8720(cSlotObject* pThis, unsigned nFlags) // retail 825F8720
{
    *(void**)(g_aSlotTable_82D9D678 + 0x34) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8790(cSlotObject* pThis, unsigned nFlags) // retail 825F8790
{
    *(void**)(g_aSlotTable_82D9D678 + 0x14) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8800(cSlotObject* pThis, unsigned nFlags) // retail 825F8800
{
    *(void**)(g_aSlotTable_82D9D678 + 0x40) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8870(cSlotObject* pThis, unsigned nFlags) // retail 825F8870
{
    *(void**)(g_aSlotTable_82D9D678 + 0x38) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F88E0(cSlotObject* pThis, unsigned nFlags) // retail 825F88E0
{
    *(void**)(g_aSlotTable_82D9D678 + 0x2C) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8950(cSlotObject* pThis, unsigned nFlags) // retail 825F8950
{
    *(void**)(g_aSlotTable_82D9D678 + 0x30) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F89C0(cSlotObject* pThis, unsigned nFlags) // retail 825F89C0
{
    *(void**)(g_aSlotTable_82D9D678 + 0x28) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8A30(cSlotObject* pThis, unsigned nFlags) // retail 825F8A30
{
    *(void**)(g_aSlotTable_82D9D678 + 0x64) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8AA0(cSlotObject* pThis, unsigned nFlags) // retail 825F8AA0
{
    *(void**)(g_aSlotTable_82D9D678 + 0x4) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8B10(cSlotObject* pThis, unsigned nFlags) // retail 825F8B10
{
    *(void**)(g_aSlotTable_82D9D678 + 0x6C) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8B80(cSlotObject* pThis, unsigned nFlags) // retail 825F8B80
{
    *(void**)(g_aSlotTable_82D9D678 + 0x70) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8BF0(cSlotObject* pThis, unsigned nFlags) // retail 825F8BF0
{
    *(void**)(g_aSlotTable_82D9D678 + 0x4C) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8C60(cSlotObject* pThis, unsigned nFlags) // retail 825F8C60
{
    *(void**)(g_aSlotTable_82D9D678 + 0x18) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8CD0(cSlotObject* pThis, unsigned nFlags) // retail 825F8CD0
{
    *(void**)(g_aSlotTable_82D9D678 + 0x54) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8D40(cSlotObject* pThis, unsigned nFlags) // retail 825F8D40
{
    *(void**)(g_aSlotTable_82D9D678 + 0x50) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8E18(cSlotObject* pThis, unsigned nFlags) // retail 825F8E18
{
    *(void**)(g_aSlotTable_82D9D678 + 0x44) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8E88(cSlotObject* pThis, unsigned nFlags) // retail 825F8E88
{
    *(void**)(g_aSlotTable_82D9D678 + 0x24) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8EF8(cSlotObject* pThis, unsigned nFlags) // retail 825F8EF8
{
    *(void**)(g_aSlotTable_82D9D678 + 0x3C) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8F68(cSlotObject* pThis, unsigned nFlags) // retail 825F8F68
{
    *(void**)(g_aSlotTable_82D9D678 + 0x1C) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F8FD8(cSlotObject* pThis, unsigned nFlags) // retail 825F8FD8
{
    *(void**)(g_aSlotTable_82D9D678 + 0x8) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F9048(cSlotObject* pThis, unsigned nFlags) // retail 825F9048
{
    *(void**)(g_aSlotTable_82D9D678 + 0x10) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F90B8(cSlotObject* pThis, unsigned nFlags) // retail 825F90B8
{
    *(void**)(g_aSlotTable_82D9D678 + 0x68) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F9128(cSlotObject* pThis, unsigned nFlags) // retail 825F9128
{
    *(void**)(g_aSlotTable_82D9D678 + 0x20) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F9198(cSlotObject* pThis, unsigned nFlags) // retail 825F9198
{
    *(void**)(g_aSlotTable_82D9D678 + 0x48) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F9208(cSlotObject* pThis, unsigned nFlags) // retail 825F9208
{
    *(void**)(g_aSlotTable_82D9D678 + 0x60) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F9278(cSlotObject* pThis, unsigned nFlags) // retail 825F9278
{
    *(void**)(g_aSlotTable_82D9D678 + 0x58) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F92E8(cSlotObject* pThis, unsigned nFlags) // retail 825F92E8
{
    *(void**)(g_aSlotTable_82D9D678 + 0x74) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F9358(cSlotObject* pThis, unsigned nFlags) // retail 825F9358
{
    *(void**)(g_aSlotTable_82D9D678 + 0xC) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F93C8(cSlotObject* pThis, unsigned nFlags) // retail 825F93C8
{
    *(void**)(g_aSlotTable_82D9D678 + 0x78) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F9438(cSlotObject* pThis, unsigned nFlags) // retail 825F9438
{
    *(void**)(g_aSlotTable_82D9D678 + 0x7C) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSlotObject* DeletingDtor_825F94A8(cSlotObject* pThis, unsigned nFlags) // retail 825F94A8
{
    *(void**)(g_aSlotTable_82D9D678 + 0x80) = 0;
    pThis->m_pVTable = (void*)g_vtbl_cSlotObject;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

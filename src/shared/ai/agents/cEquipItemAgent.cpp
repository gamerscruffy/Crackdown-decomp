// cEquipItemAgent (evidenced by the RetName string "EquipItemAgent"; agent base unmodelled)

// retail 8218D4A8 (no .pdata): RetName virtual of cEquipItemAgent (PROVISIONAL free-function form)
const char* cEquipItemAgent_RetName_8218D4A8(void* pThis)
{
    return "EquipItemAgent";
}

extern char Vtbl_8207B734[]; // retail 8207B734: vtable of the stack link record

// retail 8218D668 (PROVISIONAL name): re-points the safe pointer at +0x7C to pObject (+0x20 link node), via a stack link record.
// (cEquipAgent::SetItem in cProtectAgents.h is declared with a float return, but retail returns nothing and the caller stores
// the stale f1 - kept as a free function so the C++ declaration stays untouched.)
void cEquipItemAgent_SetItem_8218D668(void* pThis, void* pObject)
{
    struct sRecord
    {
        void* m_pVtbl; // +0x00
        char* m_pNext; // +0x04
        char* m_pLink; // +0x08
        char* m_pNode; // +0x0C
    } rec;
    char* pNode = pObject ? (char*)pObject + 0x20 : 0;
    rec.m_pVtbl = Vtbl_8207B734;
    rec.m_pNode = pNode;
    if (pNode != 0)
    {
        char* pLink = pNode + 4;
        rec.m_pLink = pLink;
        rec.m_pNext = *(char**)(pLink + 4);
        *(void**)(pLink + 4) = &rec;
        *(void**)(rec.m_pNext + 8) = &rec;
    }
    // unlink the slot from its current ring
    char* pSlot = (char*)pThis + 0x7C;
    if (*(char**)(pSlot + 0xC) != 0)
    {
        *(char**)(*(char**)(pSlot + 8) + 4) = *(char**)(pSlot + 4);
        *(char**)(*(char**)(pSlot + 4) + 8) = *(char**)(pSlot + 8);
    }
    *(char**)(pSlot + 0xC) = rec.m_pNode;
    if (rec.m_pNode == 0)
        return;
    char* pNewLink = rec.m_pNode + 4;
    *(char**)(pSlot + 8) = pNewLink;
    *(char**)(pSlot + 4) = *(char**)(pNewLink + 4);
    *(char**)(pNewLink + 4) = pSlot;
    *(char**)(*(char**)(pSlot + 4) + 8) = pSlot;
    if (rec.m_pNode != 0)
    {
        *(char**)(rec.m_pLink + 4) = rec.m_pNext;
        *(char**)(rec.m_pNext + 8) = rec.m_pLink;
    }
}

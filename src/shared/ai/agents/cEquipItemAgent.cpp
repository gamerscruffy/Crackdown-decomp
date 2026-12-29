// cEquipItemAgent (evidenced by the RetName string "EquipItemAgent"; agent base unmodelled)

// retail 8218D4A8 (no .pdata): RetName virtual of cEquipItemAgent (PROVISIONAL free-function form)
const char* cEquipItemAgent_RetName_8218D4A8(void* pThis)
{
    return "EquipItemAgent";
}

// retail 8218D560: slot 3 - folds the bytes at +0x78/+0x70, the floats at +0x6C/+0x68 and the target's checksum (or the
// next sequence number at +0x48) into the running double sum at +0x38 (PROVISIONAL name)
void cEquipItemAgent_Slot3_8218D560(char* pThis)
{
    double* pSum = (double*)(pThis + 0x38);
    unsigned short* pCount = (unsigned short*)(pThis + 0x4A);
    double dByte1 = (double)(__int64)*(unsigned char*)(pThis + 0x78);
    double dByte0 = (double)(__int64)*(unsigned char*)(pThis + 0x70);
    *pCount = *pCount + 4;
    *pSum = dByte1 + dByte0 + *(float*)(pThis + 0x6C) + *(float*)(pThis + 0x68) + *pSum;

    char* pRef = *(char**)(pThis + 0x88);
    if (pRef != 0 && pRef - 0x20 != 0)
    {
        char* pTarget = *(char**)(pThis + 0x88);
        char* pSub = (pTarget != 0 ? pTarget - 0x20 : 0) + 0x18;
        typedef int (*tFn)(void*);
        int nValue = (*(tFn**)pSub)[1](pSub);
        *pCount = *pCount + 1;
        *pSum = (double)(__int64)nValue + *pSum;
    }
    else
    {
        *pCount = *pCount + 1;
        short nNext = (short)(*(unsigned short*)(pThis + 0x48) - 1);
        *(short*)(pThis + 0x48) = nNext;
        *pSum = (double)(__int64)nNext + *pSum;
    }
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

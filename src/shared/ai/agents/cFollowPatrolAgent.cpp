// cFollowPatrolAgent (evidenced by the RetName string "FollowPatrolAgent"; agent base unmodelled)

// retail 8218F038 (no .pdata): RetName virtual of cFollowPatrolAgent (PROVISIONAL free-function form)
const char* cFollowPatrolAgent_RetName_8218F038(void* pThis)
{
    return "FollowPatrolAgent";
}

#include "ai/agents/cMoveToAndActivateAgents.h"

extern char Vtbl_8207B734[]; // retail 8207B734: vtable of the stack link record

// retail 8218F890 (PROVISIONAL name): re-points the safe pointer at +0xD0 to pObject (+0x20 link node), via a stack link record.
void AI::cFollowPatrolAgent::SetTargetObject(cGameBase* pObject)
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
    char* pSlot = (char*)this + 0xD0;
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

extern void AI_cMoveAgent_Reset_82190820(char* pThis);

// retail 8218F6F0 (vtable 8207D970 slot 9; PROVISIONAL name Reset, overrides cMoveAgent's 82190820): resets the base, then
// detaches the two safe pointers at +0xD0 and +0xE0 from their target's ring and nulls the node. Retail builds a null
// stack link record (vtable 8207B734 / 820E5958) for each assignment; that record is not modelled here.
void AI_cFollowPatrolAgent_Reset_8218F6F0(char* pThis)
{
    AI_cMoveAgent_Reset_82190820(pThis);
    for (int nOff = 0xD0; nOff <= 0xE0; nOff += 0x10)
    {
        char* pSlot = pThis + nOff;
        if (*(char**)(pSlot + 0xC) != 0)
        {
            *(char**)(*(char**)(pSlot + 8) + 4) = *(char**)(pSlot + 4);
            *(char**)(*(char**)(pSlot + 4) + 8) = *(char**)(pSlot + 8);
        }
        *(char**)(pSlot + 0xC) = 0;
    }
}

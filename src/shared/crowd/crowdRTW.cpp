// z:\rtw\depts\prog\libraries\shared\crowd\crowd\crowdrtw.cpp
// Crowd pedestrian pool. Class name is PROVISIONAL (SCrowdCharacter is a Burn type name; layout only partly known).

#include <xtl.h>
#include <ppcintrinsics.h>

extern void sub_82335508(unsigned short* pFlags, __vector4 vA, __vector4 vB);

struct SCrowdCharacter
{
    char m_Unknown00[0x80];
    __vector4 m_vUnknown80;          // +0x80
    __vector4 m_vUnknown90;          // +0x90
    char m_UnknownA0[0xB0 - 0xA0];
    int m_nCountdownB0;              // +0xB0
    char m_UnknownB4[0xCC - 0xB4];
    float m_fValueCC;                 // +0xCC
    char m_UnknownD0[0x27C - 0xD0];
    unsigned short m_nFlags;         // +0x27C
    char m_Unknown27E[0x28E - 0x27E];
    unsigned short m_nPoolSlot;      // +0x28E
    char m_Unknown290[0x296 - 0x290];
    unsigned char m_bActive296;      // +0x296
    unsigned char m_bFlags297;       // +0x297
};

// Free-list ordered slot pool: one global block at 82E61D30.
struct SCrowdCharacterPool
{
    char m_Unknown00[0x18];
    SCrowdCharacter* m_pSlots[1];                    // +0x18, really 0x8C8 entries
    char m_Unknown1C[0x2340 - 0x1C];
    int m_nActive;                                   // +0x2340
    int m_nReleased;                                 // +0x2344
    int m_nFree;                                     // +0x2348
    char m_Unknown234C[0xFB450 - 0x234C];
    char m_MatrixTable[0x17C730 - 0xFB450];         // +0xFB450, entries of 0x70 bytes (see LoadCrowdCharacterMatrix)
    int m_nFlagged;                                  // +0x17C730
};
SCrowdCharacterPool g_CrowdPool; // 82E61D30

// 82331B48
int ReleaseCrowdCharacterSlot(SCrowdCharacter* pChar)
{
    int bReleased = 0;
    unsigned short* pFlags = &pChar->m_nFlags;
    if ((*pFlags & 0x30) == 0x30)
    {
        pChar->m_bActive296 = 0;
        *((unsigned char*)pChar + 0x27F) = 0;
        bReleased = 1;
        g_CrowdPool.m_nFree = g_CrowdPool.m_nFree - 1;
        g_CrowdPool.m_nActive = g_CrowdPool.m_nActive - 1;
        g_CrowdPool.m_nReleased = g_CrowdPool.m_nReleased + 1;
        SCrowdCharacter* pOther = g_CrowdPool.m_pSlots[g_CrowdPool.m_nFree];
        unsigned short nOld = pChar->m_nPoolSlot;
        g_CrowdPool.m_pSlots[g_CrowdPool.m_nFree] = pChar;
        pChar->m_nPoolSlot = (short)g_CrowdPool.m_nFree;
        g_CrowdPool.m_pSlots[nOld] = pOther;
        pOther->m_nPoolSlot = nOld;
        if (pChar->m_bFlags297 & 1)
        {
            g_CrowdPool.m_nFlagged = g_CrowdPool.m_nFlagged - 1;
        }
    }
    sub_82335508(pFlags, pChar->m_vUnknown80, pChar->m_vUnknown90);
    return bReleased;
}

extern unsigned int sub_827432B8();
char g_bCrowdForceUpdate; // 82DE2620 (PROVISIONAL name)

// 82331AD0 (PROVISIONAL name)
int ActivateCrowdCharacter(SCrowdCharacter* pChar)
{
    *((unsigned char*)pChar + 0xD8) = 0;
    unsigned int n = sub_827432B8();
    if (n == 2 || g_bCrowdForceUpdate != 0)
    {
        pChar->m_nFlags |= 0x30;
        return ReleaseCrowdCharacterSlot(pChar);
    }
    return 0;
}

extern void sub_82331228(SCrowdCharacter* pChar, __vector4* pOut);
extern void sub_82330E08(__vector4* pIn, SCrowdCharacter* pChar);
float g_fCrowdValue83071084; // 83071084 (PROVISIONAL name)

// 82331198 (PROVISIONAL name)
void StepCrowdCharacterMove(SCrowdCharacter* pChar)
{
    if (pChar->m_nCountdownB0 != 0)
    {
        *(__vector4*)((char*)pChar + 0x80) = __vaddfp(*(__vector4*)((char*)pChar + 0x80), *(__vector4*)((char*)pChar + 0x70));
        pChar->m_nCountdownB0 = pChar->m_nCountdownB0 - 1;
        return;
    }
    __vector4 vTemp;
    sub_82331228(pChar, &vTemp);
    sub_82330E08(&vTemp, pChar);
    pChar->m_fValueCC = g_fCrowdValue83071084;
}

extern void sub_82333D98();
extern void sub_82334478(SCrowdCharacter* pChar);
// 82333730 (PROVISIONAL name): transposes 4 stored vectors into the character's matrix at +0xA0
void LoadCrowdCharacterMatrix(SCrowdCharacter* pChar, int nIndex)
{
    const char* pBase = g_CrowdPool.m_MatrixTable + (nIndex - 1) * 0x70;
    // ORIGINAL: retail also issues a dead lvx128 of pBase+0x40 first (not reproducible; compiler drops it).
    __vector4 v0 = *(const __vector4*)(pBase);
    __vector4 v1 = *(const __vector4*)(pBase + 0x20);
    __vector4 v2 = *(const __vector4*)(pBase + 0x10);
    __vector4 v3 = *(const __vector4*)(pBase + 0x30);
    __vector4 a = __vmrghw(v0, v1);
    __vector4 b = __vmrglw(v0, v1);
    __vector4 c = __vmrghw(v2, v3);
    __vector4 d = __vmrglw(v2, v3);
    *(__vector4*)((char*)pChar + 0xA0) = __vmrghw(a, c);
    *(__vector4*)((char*)pChar + 0xB0) = __vmrglw(a, c);
    *(__vector4*)((char*)pChar + 0xC0) = __vmrghw(b, d);
    *(__vector4*)((char*)pChar + 0xD0) = __vmrglw(b, d);
    sub_82333D98();
    sub_82334478(pChar);
}

// z:\rtw\depts\prog\libraries\shared\damage\cVehicleDamageManager.cpp (PARTIAL; class not modeled, members are touched through raw offsets)
#include "../activitymanager/cActivityManager.h"
#include "../gameobjectmanager/cNonGameBase.h"
#include <math.h>
#include <string.h>
#include "../gameobjectmanager/cGameBase.h"
#include "fundamental/Memory.h"

char sub_8234E300(int nA, unsigned char nB, unsigned char nC);  // retail 8234E300 (defined below)
extern void sub_82348AD0(char* pEntry, int nA, bool bFlag);   // retail 82348AD0, declared only

extern char g_aPool_82BAF1C0[];                                // retail 82BAF1C0 (damage entry pool: +4 capacity, +8 used, +0xC cursor, +0x14 slot array)

// retail 82348458 - PROVISIONAL name: takes an entry from the pool at 82BAF1C0 (cleared to level 0xFF), fills it (+8 nKind, +0 nA, +4 nB, +9 nC, +0xA 0) and appends it to the manager's entry list (pointers from +8, count byte at +0x88). Returns 1.
int VehicleDamageManager_AddEntry_82348458(char* pThis, unsigned char nKind, int nA, int nB, unsigned char nC)
{
    char* pPool = g_aPool_82BAF1C0;
    char* pEntry = 0;
    if (*reinterpret_cast<unsigned int*>(pPool + 8) < *reinterpret_cast<unsigned int*>(pPool + 4))
    {
        int* pSlots = *reinterpret_cast<int**>(pPool + 0x14);
        unsigned int nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        char* pFree = reinterpret_cast<char*>(pSlots[nCursor]);
        if (pFree)
        {
            *reinterpret_cast<int*>(pFree) = 0;
            pFree[9] = 0;
            pFree[0xA] = 0;
            pFree[8] = static_cast<char>(0xFF);
            pEntry = pFree;
            pSlots = *reinterpret_cast<int**>(pPool + 0x14);
            nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        }
        pSlots[nCursor] = 0;
        nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC) + 1;
        *reinterpret_cast<unsigned int*>(pPool + 0xC) = nCursor;
        if (nCursor >= *reinterpret_cast<unsigned int*>(pPool + 4))
            *reinterpret_cast<unsigned int*>(pPool + 0xC) = 0;
        *reinterpret_cast<int*>(pPool + 8) += 1;
    }
    // ORIGINAL BUG: a full pool leaves pEntry null and the stores below fault
    pEntry[8] = static_cast<char>(nKind);
    *reinterpret_cast<int*>(pEntry) = nA;
    *reinterpret_cast<int*>(pEntry + 4) = nB;
    pEntry[9] = static_cast<char>(nC);
    pEntry[0xA] = 0;
    reinterpret_cast<char**>(pThis)[2 + (pThis[0x88] & 0xFF)] = pEntry;
    pThis[0x88] = static_cast<char>(pThis[0x88] + 1);
    return 1;
}

extern int g_nUnknown_82DE2708;                                // retail 82DE2708 (index into the 0x340-byte records at (this+4)->+0x170)
int VehicleDamageManager_AddEntry_82348458(char* pThis, unsigned char nKind, int nA, int nB, unsigned char nC);

// retail 8234E300 (PROVISIONAL name): walks up a chain of damage-zone records. Each record (0x340 bytes per 82DE2708 index, from the base at nA) owns the zone indices [+0x330, +0x330 + +0x331); the zone pointer for an index is at +0x10 + 0xE0 + 4 * (idx - +0x330), and its parent zone index comes from the definition table. Climbs while the index stays inside the range and differs from nC; returns 1 when the final index is still in range.
struct tDmgZoneRef
{
    int pBase;
    unsigned char nIdx;
};

char sub_8234E300(int nA, unsigned char nB, unsigned char nC)
{
    tDmgZoneRef cur;
    cur.pBase = nA;
    cur.nIdx = nB;
    for (;;)
    {
        bool bIn;
        if (cur.pBase == 0)
        {
            bIn = false;
        }
        else
        {
            char* pRec = (char*)cur.pBase + g_nUnknown_82DE2708 * 0x340;
            unsigned char nLo = (unsigned char)pRec[0x330];
            if (cur.nIdx < nLo)
                bIn = false;
            else
                bIn = (int)(cur.nIdx - nLo) < (int)(unsigned char)pRec[0x331];
        }
        // ORIGINAL BUG: cur.pBase never changes, so the pBase != nA half of this test is always false
        if (!bIn || !(cur.pBase != nA || cur.nIdx != nC))
            break;
        char* pRec = (char*)cur.pBase + g_nUnknown_82DE2708 * 0x340;
        unsigned int u = cur.nIdx - (unsigned char)pRec[0x330];
        int pZone;
        if (u < (unsigned char)pRec[0x331])
            pZone = *(int*)(pRec + 0x10 + (u + 0x38) * 4);
        else
            pZone = 0;
        cur.nIdx = *(unsigned char*)(*(int*)(*(int*)(*(int*)(pZone + 0x54) + 0x310) + 0x24) + *(unsigned char*)(pZone + 0x5C) * 0x70 + 0x69);
    }
    if (cur.pBase == 0)
        return 0;
    char* pRec = (char*)cur.pBase + g_nUnknown_82DE2708 * 0x340;
    unsigned char nLo = (unsigned char)pRec[0x330];
    if (cur.nIdx < nLo)
        return 0;
    return (int)(cur.nIdx - nLo) < (int)(unsigned char)pRec[0x331];
}

// retail 82348358 - PROVISIONAL name: finds the 0x70-byte record (array +0x24, count +0x20 of the definition at record[+0x320]) whose +0x64 equals (*pArg)->+0x40, records the end of this manager's entry list at pArg+8, zeroes pArg+0xC, then walks the record chain (next index byte +0x6B, start byte +0x6A, 0xFF ends) adding an entry (82348458, nB = pArg) for each record whose +0x6C is 1 and counting them in pArg+0xC.
void VehicleDamageManager_BuildEntryChain_82348358(char* pThis, char* pArg)
{
    char* pDef = *reinterpret_cast<char**>(*reinterpret_cast<char**>(pThis + 4) + 0x170 + g_nUnknown_82DE2708 * 0x340 + 0x320);
    unsigned int nKey = *reinterpret_cast<unsigned int*>(*reinterpret_cast<char**>(pArg) + 0x40);
    unsigned int nCount = *reinterpret_cast<unsigned int*>(pDef + 0x20);
    char* pRecs = *reinterpret_cast<char**>(pDef + 0x24);
    char* pFirst = 0;
    if (nCount != 0)
    {
        unsigned short i = 0;
        do
        {
            if (*reinterpret_cast<unsigned int*>(pRecs + i * 0x70 + 0x64) == nKey)
            {
                pFirst = pRecs + i * 0x70;
                break;
            }
            i++;
        } while (i < nCount);
    }
    *reinterpret_cast<char**>(pArg + 8) = pThis + ((pThis[0x88] & 0xFF) + 2) * 4;
    pArg[0xC] = 0;
    // ORIGINAL BUG: pFirst is null when no record matches and is dereferenced below
    unsigned int nIdx = static_cast<unsigned char>(pFirst[0x6A]);
    while (nIdx != 0xFF)
    {
        char* pRec = *reinterpret_cast<char**>(pDef + 0x24) + nIdx * 0x70;
        if (static_cast<unsigned char>(pRec[0x6C]) == 1)
        {
            VehicleDamageManager_AddEntry_82348458(pThis, pArg[0xC], *reinterpret_cast<int*>(pRec + 0x64), reinterpret_cast<int>(pArg), 0);
            pArg[0xC] = static_cast<char>(pArg[0xC] + 1);
        }
        nIdx = static_cast<unsigned char>(pRec[0x6B]);
    }
}

extern float sub_823A3620(char* pObj, unsigned int nId);  // retail 823A3620, declared only
extern void sub_823A0580(float fWeight, char* pBlock, unsigned int nHash);     // retail 823A0580, declared only
extern int sub_823A0430(unsigned int nId);                // retail 823A0430, declared only
extern int g_n82DE2708;                                   // retail 82DE2708

void sub_82348138(char* pThis, char* pEntry, int nFlag);

extern void sub_82348540(char* pThis);                    // retail 82348540, declared only

// retail 82347A80 - PROVISIONAL name: scalar deleting destructor of the damage manager (vtable 82096EB4).
extern char g_Vtbl_82096EB4[];
extern void sub_82380BC0(void* pBlock, void* pMem, int nFlag); // cMemoryBlock::cMemoryBlock(void*, int)
extern void sub_82380C78(void* pBlock);                        // cMemoryBlock::Deallocate
char* sub_82347A80(char* pThis, unsigned int nFlags)
{
    *(char**)pThis = g_Vtbl_82096EB4;
    sub_82348540(pThis);
    if (nFlags & 1)
    {
        char block[0x40];
        sub_82380BC0(block, pThis, 1);
        sub_82380C78(block);
    }
    return pThis;
}

// retail 82347AE0 - PROVISIONAL name: per-frame update; if the owner's flag (+0xBB & 1) is set, advances each
// entry's strength (byte +9) by (rate at entry->+4->+4) * fDt, clamped to [0,1], and re-applies it.
void sub_82347AE0(float fDt, char* pThis)
{
    if (!(*(unsigned char*)(*(char**)(pThis + 4) + 0xBB) & 1))
        return;
    char** pCur = (char**)(pThis + 8);
    char** pEnd = (char**)(pThis + ((unsigned char)pThis[0x88] + 2) * 4);
    for (; pCur != pEnd; ++pCur)
    {
        char* pEntry = *pCur;
        if ((unsigned char)pEntry[9] != 0xFF)
        {
            float fNew = *(float*)(*(char**)(pEntry + 4) + 4) * fDt + (float)(unsigned char)pEntry[9] * (1.0f / 255.0f);
            if (fNew > 1.0f)
                fNew = 1.0f;
            else if (fNew < 0.0f)
                fNew = 0.0f;
            pEntry[9] = (char)(int)(fNew * 255.0f);
            sub_82348138(pThis, pEntry, 1);
        }
    }
}

extern char sub_82348790(char* pEntry, float* pPos, void* pXform, void* pScratch);

// retail 82347BF0 - PROVISIONAL name: picks the first unsaturated entry whose shape contains the context's point
// (+0x10), copies its hit vector into the context (+0x50), then (when bAlways is set or the Y word is 0xE) raises
// that entry's strength (byte +9) by rate * ctx[+0x60], clamped to [0,1].
void sub_82347BF0(char* pThis, char* pCtx, unsigned int bAlways)
{
    if (!(*(unsigned char*)(*(char**)(pThis + 4) + 0xBB) & 1))
        return;
    char** pCur = (char**)(pThis + 8);
    char** pEnd = (char**)(pThis + ((unsigned char)pThis[0x88] + 2) * 4);
    char* pBest = 0;
    float fBest = 10000.0f;
    if (pCur == pEnd)
        return;
    for (; pCur != pEnd; ++pCur)
    {
        char* pEntry = *pCur;
        if ((unsigned char)pEntry[9] == 0xFF)
            continue;
        float fDist = 100.0f; // ORIGINAL BUG: constant candidate distance, so only the first hit can win
        char* pOwner = *(char**)(pThis + 4);
        void* pXform = ((void*(*)(char*))(*(int**)pOwner)[0x150 / 4])(pOwner);
        float fScratch[4];
        if (sub_82348790(pEntry, (float*)(pCtx + 0x10), pXform, fScratch) && fDist < fBest)
        {
            char* pSrc = **(char***)(pEntry + 4);
            *(int*)(pCtx + 0x50) = *(int*)(pSrc + 0xA0);
            *(int*)(pCtx + 0x54) = *(int*)(pSrc + 0xA4);
            *(int*)(pCtx + 0x58) = *(int*)(pSrc + 0xA8);
            fBest = fDist;
            pBest = pEntry;
        }
    }
    if (pBest != 0 && ((bAlways & 0xFF) == 0 || *(short*)(pCtx + 0x54) == 0xE))
    {
        float fNew = *(float*)(*(char**)(pBest + 4) + 4) * *(float*)(pCtx + 0x60) + (float)(unsigned char)pBest[9] * (1.0f / 255.0f);
        if (fNew > 1.0f)
            fNew = 1.0f;
        else if (fNew < 0.0f)
            fNew = 0.0f;
        pBest[9] = (char)(int)(fNew * 255.0f);
        sub_82348138(pThis, pBest, 1);
    }
}

// retail 82347DA8 - PROVISIONAL name: for each unsaturated entry whose shape contains the context's point (+0x10),
// copies the entry's hit vector (+0xA0..+0xA8 of the entry's source) into the context (+0x50) and raises the entry's
// strength (byte +9) by rate * ctx[+0x60], clamped to [0,1].
void sub_82347DA8(char* pThis, char* pCtx)
{
    if (!(*(unsigned char*)(*(char**)(pThis + 4) + 0xBB) & 1))
        return;
    char** pCur = (char**)(pThis + 8);
    char** pEnd = (char**)(pThis + ((unsigned char)pThis[0x88] + 2) * 4);
    for (; pCur != pEnd; ++pCur)
    {
        char* pEntry = *pCur;
        if ((unsigned char)pEntry[9] == 0xFF)
            continue;
        char* pOwner = *(char**)(pThis + 4);
        void* pXform = ((void*(*)(char*))(*(int**)pOwner)[0x150 / 4])(pOwner);
        float fScratch[4];
        if (!sub_82348790(pEntry, (float*)(pCtx + 0x10), pXform, fScratch))
            continue;
        // ORIGINAL BUG: tests the short at +0x54 (the Y word of the vector written below) against 0xE
        if (*(short*)(pCtx + 0x54) != 0xE)
        {
            char* pSrc = **(char***)(pEntry + 4);
            *(int*)(pCtx + 0x50) = *(int*)(pSrc + 0xA0);
            *(int*)(pCtx + 0x54) = *(int*)(pSrc + 0xA4);
            *(int*)(pCtx + 0x58) = *(int*)(pSrc + 0xA8);
        }
        float fNew = *(float*)(*(char**)(pEntry + 4) + 4) * *(float*)(pCtx + 0x60) + (float)(unsigned char)pEntry[9] * (1.0f / 255.0f);
        if (fNew > 1.0f)
            fNew = 1.0f;
        else if (fNew < 0.0f)
            fNew = 0.0f;
        pEntry[9] = (char)(int)(fNew * 255.0f);
        sub_82348138(pThis, pEntry, 1);
    }
}

// retail 82347F38 - PROVISIONAL name: raises the strength (byte +9) of the entry with id nId to at least fValue
// and re-applies it.
void sub_82347F38(char* pThis, int nId, float fValue)
{
    char** pCur = (char**)(pThis + 8);
    char** pEnd = (char**)(pThis + ((unsigned char)pThis[0x88] + 2) * 4);
    for (; pCur != pEnd; ++pCur)
    {
        char* pEntry = *pCur;
        if (*(int*)pEntry == nId)
        {
            float fCur = (float)(unsigned char)pEntry[9] * (1.0f / 255.0f);
            if (fCur < fValue)
                fCur = fValue;
            pEntry[9] = (char)(int)(fCur * 255.0f);
            sub_82348138(pThis, pEntry, 1);
            return;
        }
    }
}

// retail 82347FF0 - PROVISIONAL name: finds the first entry whose shape contains pPos, writes its hit vector to pOut
// and returns 1. When the winning entry is saturated (byte +9 == 0xFF) and pOut's Y word is 0xE, clears that word.
int sub_82347FF0(char* pThis, float* pPos, int* pOut)
{
    int nHit = 0;
    char* pBest = 0;
    if (!(*(unsigned char*)(*(char**)(pThis + 4) + 0xBB) & 1))
        return 0;
    char** pCur = (char**)(pThis + 8);
    char** pEnd = (char**)(pThis + ((unsigned char)pThis[0x88] + 2) * 4);
    float fBest = 10000.0f;
    if (pCur == pEnd)
        return 0;
    for (; pCur != pEnd; ++pCur)
    {
        char* pEntry = *pCur;
        float fDist = 100.0f; // ORIGINAL BUG: constant candidate distance, so only the first hit can win
        char* pOwner = *(char**)(pThis + 4);
        void* pXform = ((void*(*)(char*))(*(int**)pOwner)[0x150 / 4])(pOwner);
        float fScratch[4];
        if (sub_82348790(pEntry, pPos, pXform, fScratch) && fDist < fBest)
        {
            nHit = 1;
            char* pSrc = **(char***)(pEntry + 4);
            pOut[0] = *(int*)(pSrc + 0xA0);
            pOut[1] = *(int*)(pSrc + 0xA4);
            pOut[2] = *(int*)(pSrc + 0xA8);
            fBest = fDist;
            pBest = pEntry;
        }
    }
    if (pBest != 0)
    {
        if (pBest[9] != (char)-1)
            return nHit;
        if (*(short*)(pOut + 1) == 0xE)
        {
            *(short*)(pOut + 1) = 0;
            *(short*)((char*)pOut + 6) = 0;
        }
    }
    return nHit;
}

// retail 82348138 - PROVISIONAL name: applies one entry's strength (byte +9) to the owner's morph/damage level,
// either as a 4-bit nibble of the target slot's word +0x58 or through 823A0580, and flags the owner dirty.
void sub_82348138(char* pThis, char* pEntry, int nFlag)
{
    char* pObj = *(char**)(*(char**)(pThis + 4) + 0x170);
    unsigned int nId = *(unsigned int*)pEntry;
    float fLevel = sub_823A3620(pObj, nId);
    float fStrength = (float)(unsigned char)pEntry[9] * (1.0f / 255.0f);
    char* pBlock = pObj + g_n82DE2708 * 0x340;
    if (fLevel < 0.0f)
    {
        char* pTarget = **(char***)(pEntry + 4);
        if (pTarget == 0)
            goto done;
        unsigned char nIdx = (unsigned char)pTarget[0x114];
        if (pBlock[0x331] != 0 && (unsigned char)pBlock[0x330] <= nIdx
            && (unsigned int)nIdx < (unsigned int)(unsigned char)pBlock[0x330] + (unsigned int)(unsigned char)pBlock[0x331])
        {
            int nShift = (sub_823A0430(nId) << 2) & 0x3C;
            char* pSlot = *(char**)(pBlock + 0x10 + ((unsigned char)(nIdx - (unsigned char)pBlock[0x330]) + 0x38) * 4);
            unsigned int nOld = *(unsigned int*)(pSlot + 0x58);
            *(unsigned int*)(pSlot + 0x58) = ((int)(fStrength * 15.0f) << nShift) | (nOld & ~(0xFu << nShift));
        }
        *(unsigned int*)(pObj + 0x6B8) |= 8;
    }
    else
    {
        if (pBlock[0x331] != 0)
            sub_823A0580(fStrength, pBlock + 0x10, 0); // def order (float, block, hash); retail caller passes no hash
        *(unsigned int*)(pObj + 0x6B8) |= 0x10;
    }
done:
    if ((nFlag & 0xFF) != 0)
        pEntry[10] = 1;
}

extern void cVehicle_ReleaseEntries(char* pThis);         // retail 823485C0

// retail 823482F0 - PROVISIONAL name: clears the entries, re-adds every record of the source list (count byte +0x88,
// pointers from +0x08), then releases.
void sub_823482F0(char* pThis, char* pSrc)
{
    sub_82348540(pThis);
    char** pCur = (char**)(pSrc + 8);
    char** pEnd = (char**)(pSrc + ((unsigned char)pSrc[0x88] + 2) * 4);
    while (pCur != pEnd)
    {
        char* pRec = *pCur++;
        VehicleDamageManager_AddEntry_82348458(pThis, (unsigned char)pRec[8], *(int*)pRec, *(int*)(pRec + 4), (unsigned char)pRec[9]);
    }
    cVehicle_ReleaseEntries(pThis);
}
extern const float g_fScale_820ED464;                          // retail 820ED464

// retail 82348610 - PROVISIONAL name: scales fScale by 820ED464, truncates it to a byte and stores it at +9 of every entry (pointers from +8, count byte at +0x88), re-running 82348138 on each.
void VehicleDamageManager_SetEntryLevels_82348610(char* pThis, float fScale)
{
    int* pItem = reinterpret_cast<int*>(pThis + 8);
    int* pEnd = reinterpret_cast<int*>(pThis) + (pThis[0x88] & 0xFF) + 2;
    unsigned char nLevel = static_cast<unsigned char>(static_cast<long long>(fScale * g_fScale_820ED464));
    for (; pItem != pEnd; pItem++)
    {
        reinterpret_cast<char*>(*pItem)[9] = nLevel;
        sub_82348138(pThis, reinterpret_cast<char*>(*pItem), 1);
    }
}

// retail 82348790 - PROVISIONAL name: tests world-space point pPos against the entry's shape block.
// Builds the transform of pXform (8213C980 + 8224B030), maps the point through it, then runs the sphere test 82348680.
extern void sub_8213C980(float* pOut, void* pSrc);
extern void sub_8224B030(float* pMat);
extern char sub_82348680(float* pPoint, int nUnused, int nBlock, void* pScratch, float fRadius);
char sub_82348790(char* pEntry, float* pPos, void* pXform, void* pScratch)
{
    int nBlock = *(int*)(*(char**)(*(char**)(pEntry + 4)) + ((unsigned char)pEntry[8] + 0x2D) * 4);
    if (nBlock == 0)
        return 0;
    if (*(char*)(*(char**)*(char**)(pEntry + 4) + 0x114) == -1)
        return 0;
    float m[16]; // rows 0..3, row 3 = translation
    sub_8213C980(m, pXform);
    sub_8224B030(m);
    float x = pPos[0], y = pPos[1], z = pPos[2];
    float v[4];
    v[0] = z * m[8]  + m[12] + y * m[4] + x * m[0];
    v[1] = z * m[9]  + m[13] + y * m[5] + x * m[1];
    v[2] = z * m[10] + m[14] + y * m[6] + x * m[2];
    return sub_82348680(v, 0, nBlock, pScratch, 1.6f);
}

// retail 82349B30 - PROVISIONAL name: calls virtual slot 2 (+8) on each object of the manager's component list (from +0x94, count byte at +0x314; same object layout as the slot list at +0x214 / +0x31A used by 8234A260).
void VehicleDamageManager_NotifyComponents_82349B30(char* pThis)
{
    int* pItem = reinterpret_cast<int*>(pThis + 0x94);
    int* pEnd = reinterpret_cast<int*>(pThis) + (pThis[0x314] & 0xFF) + 0x25;
    for (; pItem != pEnd; pItem++)
        (*reinterpret_cast<void (**)(void*)>(*reinterpret_cast<char**>(*pItem) + 8))(reinterpret_cast<void*>(*pItem));
}

extern void sub_82349118(char* pThis);                         // retail 82349118, declared only
extern void sub_824D6EB0(void* pThis);                         // retail 824D6EB0 (also declared in cCar.cpp)
extern const float g_fScale_8206F3D4;                          // retail 8206F3D4

// retail 82349B98 - PROVISIONAL name: runs 82349118, then (when +0x31C is set and +0xD8 clear) pushes every active entry's byte +9 * 8206F3D4 into virtual slot 0 of each slot object (list from +0x214, count byte +0x31A; per-object entry array at +0xC, count byte +0x10), clears byte +0xA of the entries from +0x10 (count byte +0x90, list based at +8), and notifies 824D6EB0 on the owner (+4) when anything was pushed and its +0xBF0 byte is set.
void VehicleDamageManager_UpdateSlotLevels_82349B98(char* pThis)
{
    int nPushed = 0;
    sub_82349118(pThis);
    if (pThis[0x31C] != 0 && pThis[0xD8] == 0)
    {
        char** pSlot = reinterpret_cast<char**>(pThis + 0x214);
        char** pEnd = reinterpret_cast<char**>(pThis) + (pThis[0x31A] & 0xFF) + 0x85;
        float fScale = g_fScale_8206F3D4;
        for (; pSlot != pEnd; pSlot++)
        {
            char* pObj = *pSlot;
            if ((pObj[0x10] & 0xFF) != 0)
            {
                unsigned int i = 0;
                do
                {
                    char* pEntry = (*reinterpret_cast<char***>(pObj + 0xC))[i];
                    if (pEntry[0xA] != 0)
                    {
                        nPushed = 1;
                        (*reinterpret_cast<void (**)(char*, unsigned int, float)>(*reinterpret_cast<char**>(pObj)))(pObj, i, static_cast<float>(static_cast<unsigned char>(pEntry[9])) * fScale);
                    }
                    pObj = *pSlot;
                    i = (i + 1) & 0xFF;
                } while (i < static_cast<unsigned int>(pObj[0x10] & 0xFF));
            }
        }
    }
    char** pEntry = reinterpret_cast<char**>(pThis) + 4;
    char** pEntryEnd = reinterpret_cast<char**>(pThis + 8) + (pThis[0x90] & 0xFF) + 2;
    for (; pEntry != pEntryEnd; pEntry++)
        (*pEntry)[0xA] = 0;
    if ((nPushed & 0xFF) != 0)
    {
        char* pOwner = *reinterpret_cast<char**>(pThis + 4);
        if (pOwner[0xBF0] != 0)
            sub_824D6EB0(pOwner);
    }
}

extern char g_aPool_82BE9D00[];                               // retail 82BE9D00 (entry pool object)
extern int sub_8234EAB8(char* pPool);                         // retail 8234EAB8, declared only
extern float g_fUnknown_82BAF160;                             // retail 82BAF160
extern float g_fUnknown_82BAF164;                             // retail 82BAF164

extern char sub_8234C4B8(char* pEntry);                       // retail 8234C4B8, declared only
extern int g_nUnknown_8309E1D8;                               // retail 8309E1D8
extern int g_nUnknown_82DE3F20;                               // retail 82DE3F20

extern int GetSlotPtr85(int pThis);                           // retail 8234A110 (legacy HandSmall33.cpp)
extern void sub_8252CE70(int pTarget, char* pObj);            // retail 8252CE70, declared only
extern int g_pUnknown82DE3F88;                                // retail 82DE3F88
extern char g_bUnknown82DE3F54;                               // retail 82DE3F54
void VehicleDamageManager_UpdateSlots_8234A260(char* pThis, int* pOther);
char* VehicleDamageManager_Spawn_8234A4E0(char* pThis, int nParam, int* pSlot);

// retail 8234A188 - PROVISIONAL name: resolves the slot for this manager (GetSlotPtr85); when it exists and is not flagged (+0xE), builds the damage object (8234A4E0, with 82DE3F54 holding the slot owner's byte +0x114 during the call), hands it to 8252CE70 when its vtable slot 0x260 returns non-zero and nKind is outside 6..9, then updates the slots. Returns the built object or 0.
char* VehicleDamageManager_Build_8234A188(char* pThis, unsigned char nKind, int nParam)
{
    char* pObj = 0;
    int* pSlot = reinterpret_cast<int*>(GetSlotPtr85(reinterpret_cast<int>(pThis)));
    if (pSlot != 0 && reinterpret_cast<char*>(pSlot)[0xE] == 0)
    {
        g_bUnknown82DE3F54 = (*reinterpret_cast<char**>(pSlot))[0x114];
        pObj = VehicleDamageManager_Spawn_8234A4E0(pThis, nParam, pSlot);
        g_bUnknown82DE3F54 = 0;
        if (pObj != 0 && (*reinterpret_cast<int (**)(char*)>(*reinterpret_cast<char**>(pObj) + 0x260))(pObj) != 0)
        {
            if (nKind < 6 || nKind > 9)
                sub_8252CE70(g_pUnknown82DE3F88, pObj);
        }
        VehicleDamageManager_UpdateSlots_8234A260(pThis, pSlot);
    }
    return pObj;
}

// retail 8234A260 - PROVISIONAL name: walks the manager's slot list (from +0x214, count byte at +0x31A). For each slot, flags it (+0x12) when 8234E300 accepts the slot's and the passed object's byte at +0x114, then runs 82348AD0 on the slot's sub-record with that flag inverted.
void VehicleDamageManager_UpdateSlots_8234A260(char* pThis, int* pOther)
{
    int* pSlot = reinterpret_cast<int*>(pThis + 0x214);
    int* pEnd = reinterpret_cast<int*>(pThis) + (pThis[0x31A] & 0xFF) + 0x85;
    if (pSlot != pEnd)
    {
        do
        {
            char* pEntry = reinterpret_cast<char*>(*pSlot);
            if (sub_8234E300(*reinterpret_cast<int*>(*reinterpret_cast<char**>(pThis + 4) + 0x170),
                             (*reinterpret_cast<char**>(pEntry + 4))[0x114],
                             reinterpret_cast<char*>(*pOther)[0x114]) != 0)
                pEntry[0x12] = 1;
            sub_82348AD0(reinterpret_cast<char*>(*pSlot) + 4, *reinterpret_cast<int*>(*reinterpret_cast<char**>(pThis + 4) + 0x170),
                         reinterpret_cast<char*>(*pSlot)[0x12] == 0);
            pSlot++;
        } while (pSlot != pEnd);
    }
}

// retail 8234A488 - PROVISIONAL name: queries virtual slot 1 of the owner's sub-object (+0x34 of the object at +4) with 8309E1D8 and returns 82DE3F20 + 0x3C when it answers non-zero, else 82DE3F20 + 0x20.
int VehicleDamageManager_GetProfile_8234A488(char* pThis)
{
    char* pSub = *reinterpret_cast<char**>(pThis + 4) + 0x34;
    char bResult = (*reinterpret_cast<char (**)(char*, int)>(*reinterpret_cast<char**>(pSub) + 4))(pSub, g_nUnknown_8309E1D8);
    int nBase = g_nUnknown_82DE3F20 + 0x3C;
    if (bResult == 0)
        nBase = g_nUnknown_82DE3F20 + 0x20;
    return nBase;
}

namespace Fun_Runtime { class cClass; struct Mtx; }
class cNonGameBase;
extern cNonGameBase* SpawnClassAtMatrix(Fun_Runtime::cClass* pClass, const char* pName, const Fun_Runtime::Mtx& m, int a,
    bool b, int c, int d, int e, float f);                       // retail 8213B9D8
extern Fun_Runtime::cClass* g_pClass_830A771C;                   // retail 830A771C
extern unsigned int VehicleDamageManager_NextLocalID_8234E288(); // retail 8234E288
extern void cDynamicBody_CacheCentre_824887B0(void* pThis);      // retail 824887B0
extern void sub_82392140(void* pObj);                            // retail 82392140 (cNonGameBase::Unknown82392140)
extern void sub_82396898(void* pThis, float fHealth);            // retail 82396898 (cGameBase::SetHealth)
extern void sub_8234E448(char* pOwner, char* pObj);              // retail 8234E448, declared only
extern void sub_8236AC78(char* pThis, float* pVec, void* pArg, char* pLink); // retail 8236AC78, declared only
extern char g_aConsts_8206F3D4[];                                // retail 8206F3D4 (float table: +0, +0x2EF8, +0x2F08)
extern float g_f82BAE744;                                        // retail 82BAE744

// retail 8234A4E0 - PROVISIONAL name: spawns the damage-fragment object (class 830A771C, named by the manager's virtual slot 0x10 string) at the owner's matrix, tells it about the owner (virtual 0x430, 0x230/0x234 fed from the owner's slots 0x23C/0x248), bails out (0) when its +0x170 block (82DE2708 * 0x340 + 0x331) is not flagged. Otherwise copies the owner's +0x6C4, links the damage manager (+0x494) to the owner's one, scales the health (+0x198) by 1/pSlot[1] and the largest (1 - byte * scale) of the pSlot list, sets it, then registers the object with the owner (8234E448) and the link list (+0x48C). Returns the object.
char* VehicleDamageManager_Spawn_8234A4E0(char* pThis, int nParam, int* pSlot)
{
    char* pVeh = *reinterpret_cast<char**>(pThis + 4);
    float aMat[0x20];
    char* pMatSrc = (*reinterpret_cast<char* (**)(char*)>(*reinterpret_cast<char**>(pVeh) + 0x150))(pVeh);
    sub_8213C980(aMat, pMatSrc);

    char* pStr = (*reinterpret_cast<char* (**)(char*)>(*reinterpret_cast<char**>(pThis) + 0x10))(pThis);
    const char* pName = (*reinterpret_cast<unsigned*>(pStr + 0x18) >= 0x10) ? *reinterpret_cast<const char**>(pStr + 4) : pStr + 4;
    float fZero = *reinterpret_cast<float*>(g_aConsts_8206F3D4 + 0x2F08);
    unsigned int nId = VehicleDamageManager_NextLocalID_8234E288();
    char* pObj = reinterpret_cast<char*>(SpawnClassAtMatrix(g_pClass_830A771C, pName, *reinterpret_cast<const Fun_Runtime::Mtx*>(aMat), 0, false, nId, 0, nParam, fZero));
    if (pObj == 0)
        return 0;

    char* pObjVtbl = *reinterpret_cast<char**>(pObj);
    (*reinterpret_cast<void (**)(char*, char*)>(pObjVtbl + 0x430))(pObj, pVeh);
    char* pVehNow = *reinterpret_cast<char**>(pThis + 4);
    char* pArg = (*reinterpret_cast<char* (**)(char*)>(*reinterpret_cast<char**>(pVehNow) + 0x23C))(pVehNow);
    (*reinterpret_cast<void (**)(char*, char*)>(pObjVtbl + 0x230))(pObj, pArg);
    pVehNow = *reinterpret_cast<char**>(pThis + 4);
    pObjVtbl = *reinterpret_cast<char**>(pObj);
    pArg = (*reinterpret_cast<char* (**)(char*)>(*reinterpret_cast<char**>(pVehNow) + 0x248))(pVehNow);
    (*reinterpret_cast<void (**)(char*, char*)>(pObjVtbl + 0x234))(pObj, pArg);

    char* pBlock = *reinterpret_cast<char**>(pObj + 0x170);
    if (*reinterpret_cast<unsigned char*>(pBlock + g_n82DE2708 * 0x340 + 0x331) == 0)
    {
        sub_82392140(pObj);
        return 0;
    }
    *reinterpret_cast<int*>(pBlock + 0x6C4) = *reinterpret_cast<int*>(*reinterpret_cast<char**>(*reinterpret_cast<char**>(pThis + 4) + 0x170) + 0x6C4);

    int nLink = *reinterpret_cast<int*>(*reinterpret_cast<char**>(pSlot) + 0x40);
    char* pOwnerMgr = (*reinterpret_cast<char* (**)(char*)>(**reinterpret_cast<char***>(pThis + 4) + 0x4D8))(*reinterpret_cast<char**>(pThis + 4));
    char* pDmg = pObj + 0x494;
    sub_823482F0(pDmg + 4, pOwnerMgr + 8);
    (*reinterpret_cast<void (**)(char*, char*, int)>(**reinterpret_cast<char***>(pDmg + 0x90) + 4))(pDmg + 0x90, pOwnerMgr, nLink);

    float fSlotF = reinterpret_cast<float*>(pSlot)[1];
    float fOne = *reinterpret_cast<float*>(g_aConsts_8206F3D4 + 0x2EF8);
    float fInv = (fSlotF > fZero) ? fOne / fSlotF : fZero;
    *reinterpret_cast<float*>(pObj + 0x194) = fInv;

    float fMax = fZero;
    unsigned char nCount = reinterpret_cast<unsigned char*>(pSlot)[0xC];
    if (nCount != 0)
    {
        char** pList = *reinterpret_cast<char***>(pSlot + 2);
        float fScale = *reinterpret_cast<float*>(g_aConsts_8206F3D4);
        for (unsigned char i = 0; i < nCount; ++i)
        {
            float fV = fOne - static_cast<float>(static_cast<int>(static_cast<unsigned char>(pList[i][9]))) * fScale;
            if (!(fMax > fV))
                fMax = fOne - static_cast<float>(static_cast<int>(static_cast<unsigned char>(pList[i][9]))) * fScale;
        }
    }
    float fProd = *reinterpret_cast<float*>(pObj + 0x198) * fInv;
    float fHealth = (fProd == fZero) ? g_f82BAE744 : fProd * fMax;
    sub_82396898(pObj, fHealth);

    (*reinterpret_cast<void (**)(char*)>(*reinterpret_cast<char**>(pObj) + 0x1C))(pObj);
    if (*reinterpret_cast<unsigned char*>(*reinterpret_cast<char**>(pThis + 4) + 0xBB) & 2)
        (*reinterpret_cast<void (**)(char*, int)>(*reinterpret_cast<char**>(pObj) + 0x78))(pObj, 0x1E);
    cDynamicBody_CacheCentre_824887B0(pObj);
    sub_8234E448(*reinterpret_cast<char**>(pThis + 4), pObj);

    float aVec[8];
    aVec[0] = fZero; aVec[1] = fZero; aVec[2] = fZero;
    aVec[4] = fZero; aVec[5] = fZero; aVec[6] = fZero;
    (*reinterpret_cast<void (**)(char*, float*)>(*reinterpret_cast<char**>(pObj) + 0x15C))(pObj, aVec);
    char* pOwner = *reinterpret_cast<char**>(pThis + 4);
    char* pLink = pOwner ? pOwner + 0x48C : 0;
    void* pR = (*reinterpret_cast<void* (**)(char*)>(*reinterpret_cast<char**>(pObj) + 0x150))(pObj);
    sub_8236AC78(pObj + 0x48C, aVec, pR, pLink);
    return pObj;
}

extern char g_aPool_82BEA620[];                               // retail 82BEA620 (second entry pool object)
extern int sub_8234EB90(char* pPool);                         // retail 8234EB90, declared only
extern char g_aPool_82BEF640[];                               // retail 82BEF640 (third entry pool object)
extern int sub_8234EC58(char* pPool);                         // retail 8234EC58, declared only
extern char g_aPool_82BD3000[];                               // retail 82BD3000 (fourth entry pool object)
extern int sub_8234E768(char* pPool);                         // retail 8234E768, declared only

extern char g_aPool_82BCE5E0[];                               // retail 82BCE5E0 (fifth entry pool object)
int VehicleDamageManager_AllocEntryE_8234E5B8(char* pPool);    // retail 8234E5B8
extern void sub_8234C370(char* pEntry, float* pMatrix, int nA, int nOwner);  // retail 8234C370, declared only

// retail 8234A888 - PROVISIONAL name: adds a component: takes one entry from the 82BD3000 pool (list +0xBC) and one from the 82BCE5E0 pool (list +0xAC, shared count byte +0x315), sets the owner (+0x18), kind (+0x14: nKind) and scale (+8 from pParams[0], 82BAF160 / 82BAF164 clamp), initialises the second via 8234C370, sets its +0x80 = nType, +8 = scale, +0x84 = pMatrix[0x10] and +0x88 = the first entry, then also appends it to the +0x94 list (count byte +0x314).
void VehicleDamageManager_AddComponent_8234A888(char* pThis, int nA, unsigned char nKind, unsigned char nType, float* pMatrix, float* pParams)
{
    reinterpret_cast<int*>(pThis + 0xBC)[static_cast<unsigned char>(pThis[0x315])] = sub_8234E768(g_aPool_82BD3000);
    reinterpret_cast<int*>(pThis + 0xAC)[static_cast<unsigned char>(pThis[0x315])] = VehicleDamageManager_AllocEntryE_8234E5B8(g_aPool_82BCE5E0);
    char* pEntry = reinterpret_cast<char*>(reinterpret_cast<int*>(pThis + 0xBC)[static_cast<unsigned char>(pThis[0x315])]);
    *reinterpret_cast<int*>(pEntry + 0x18) = *reinterpret_cast<int*>(pThis + 4);
    pEntry[0x14] = nKind;
    float fScale = g_fUnknown_82BAF160;
    if (pParams[0] > g_fUnknown_82BAF160)
        fScale = g_fUnknown_82BAF164 / pParams[0];
    *reinterpret_cast<float*>(pEntry + 8) = fScale;
    char* pComp = reinterpret_cast<char*>(reinterpret_cast<int*>(pThis + 0xAC)[static_cast<unsigned char>(pThis[0x315])]);
    char* pLink = reinterpret_cast<char*>(reinterpret_cast<int*>(pThis + 0xBC)[static_cast<unsigned char>(pThis[0x315])]);
    sub_8234C370(pComp, pMatrix, nA, *reinterpret_cast<int*>(pThis + 4));
    pComp[0x80] = nType;
    float fScale2 = g_fUnknown_82BAF160;
    if (pMatrix[0] > g_fUnknown_82BAF160)
        fScale2 = g_fUnknown_82BAF164 / pMatrix[0];
    *reinterpret_cast<float*>(pComp + 8) = fScale2;
    *reinterpret_cast<float*>(pComp + 0x84) = pMatrix[0x10];
    *reinterpret_cast<char**>(pComp + 0x88) = pLink;
    reinterpret_cast<int*>(pThis + 0x94)[static_cast<unsigned char>(pThis[0x314])] = reinterpret_cast<int*>(pThis + 0xAC)[static_cast<unsigned char>(pThis[0x315])];
    pThis[0x314] = pThis[0x314] + 1;
    pThis[0x315] = pThis[0x315] + 1;
}

// retail 8234A9C8 - PROVISIONAL name: allocates two entries from the 82BEF640 pool (lists at +0x1B4 and +0x1D4) and one from the 82BEA620 pool (list at +0x1F4), all sharing the count byte +0x319; each gets its kind byte (+0x14: nKindA, nKindB, nKindC) and the owner (+4) at +0x18, then the count is incremented.
void VehicleDamageManager_AddEntryTriple_8234A9C8(char* pThis, unsigned char nKindA, unsigned char nKindB, unsigned char nKindC)
{
    reinterpret_cast<int*>(pThis + 0x1B4)[static_cast<unsigned char>(pThis[0x319])] = sub_8234EC58(g_aPool_82BEF640);
    reinterpret_cast<int*>(pThis + 0x1D4)[static_cast<unsigned char>(pThis[0x319])] = sub_8234EC58(g_aPool_82BEF640);
    reinterpret_cast<int*>(pThis + 0x1F4)[static_cast<unsigned char>(pThis[0x319])] = sub_8234EB90(g_aPool_82BEA620);
    char* pEntry = reinterpret_cast<char*>(reinterpret_cast<int*>(pThis + 0x1B4)[static_cast<unsigned char>(pThis[0x319])]);
    pEntry[0x14] = nKindA;
    *reinterpret_cast<int*>(pEntry + 0x18) = *reinterpret_cast<int*>(pThis + 4);
    pEntry = reinterpret_cast<char*>(reinterpret_cast<int*>(pThis + 0x1D4)[static_cast<unsigned char>(pThis[0x319])]);
    pEntry[0x14] = nKindB;
    *reinterpret_cast<int*>(pEntry + 0x18) = *reinterpret_cast<int*>(pThis + 4);
    pEntry = reinterpret_cast<char*>(reinterpret_cast<int*>(pThis + 0x1F4)[static_cast<unsigned char>(pThis[0x319])]);
    pEntry[0x14] = nKindC;
    *reinterpret_cast<int*>(pEntry + 0x18) = *reinterpret_cast<int*>(pThis + 4);
    pThis[0x319] = pThis[0x319] + 1;
}

// retail 8234AB38 - PROVISIONAL name: like AddEntry_8234AAA8 but from the 82BD3000 pool into the list at +0xE4 (count byte +0x317): owner (+0x18), kind (+0x14), scale (+8: 82BAF160, or 82BAF164 / pParams[0] when pParams[0] exceeds it), and when nSlot >= 0 registers the entry in the slot table of the object at +0xD4 (per-slot count byte at +0x38C).
void VehicleDamageManager_AddSlotScaledEntry_8234AB38(char* pThis, unsigned char nKind, float* pParams, int nSlot)
{
    int* pList = reinterpret_cast<int*>(pThis + 0xE4);
    pList[static_cast<unsigned char>(pThis[0x317])] = sub_8234E768(g_aPool_82BD3000);
    char* pEntry = reinterpret_cast<char*>(pList[static_cast<unsigned char>(pThis[0x317])]);
    *reinterpret_cast<int*>(pEntry + 0x18) = *reinterpret_cast<int*>(pThis + 4);
    pEntry[0x14] = nKind;
    float fScale = g_fUnknown_82BAF160;
    if (g_fUnknown_82BAF160 < pParams[0])
        fScale = g_fUnknown_82BAF164 / pParams[0];
    *reinterpret_cast<float*>(pEntry + 8) = fScale;
    char* pTable = *reinterpret_cast<char**>(pThis + 0xD4);
    if (nSlot >= 0)
    {
        char* pSlot = pTable + nSlot;
        unsigned char nCount = static_cast<unsigned char>(pSlot[0x38C]);
        reinterpret_cast<int*>(pTable)[nSlot * 24 + nCount + 0xB] = pList[static_cast<unsigned char>(pThis[0x317])];
        pSlot[0x38C] = nCount + 1;
    }
    pThis[0x317] = pThis[0x317] + 1;
}

extern float g_f82070478;                                   // retail 82070478
extern char g_Vtbl_82074DC4[];                               // retail 82074DC4
extern char g_Vtbl_82096F78[];                               // retail 82096F78

// retail 8234EC58 - PROVISIONAL name: takes an entry from the 82BEF640 pool and initialises it (level 0xFF, scale 82070478, kind 0x62, vtable 82074DC4); 0 when the pool is full.
int VehicleDamageManager_AllocEntryC_8234EC58(char* pUnusedPool)
{
    char* pPool = g_aPool_82BEF640;
    char* pEntry = 0;
    if (*reinterpret_cast<unsigned int*>(pPool + 8) < *reinterpret_cast<unsigned int*>(pPool + 4))
    {
        int* pSlots = *reinterpret_cast<int**>(pPool + 0x14);
        unsigned int nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        char* pFree = reinterpret_cast<char*>(pSlots[nCursor]);
        if (pFree)
        {
            pFree[0x11] = static_cast<char>(0xFF);
            *reinterpret_cast<float*>(pFree + 8) = g_f82070478;
            *reinterpret_cast<int*>(pFree + 4) = 0;
            *reinterpret_cast<int*>(pFree + 0xC) = 0;
            pFree[0x10] = 0;
            pFree[0x12] = 0;
            *reinterpret_cast<char**>(pFree) = g_Vtbl_82074DC4;
            pFree[0x14] = 0x62;
            *reinterpret_cast<int*>(pFree + 0x18) = 0;
            pEntry = pFree;
            pSlots = *reinterpret_cast<int**>(pPool + 0x14);
            nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        }
        pSlots[nCursor] = 0;
        nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC) + 1;
        *reinterpret_cast<unsigned int*>(pPool + 0xC) = nCursor;
        if (nCursor >= *reinterpret_cast<unsigned int*>(pPool + 4))
            *reinterpret_cast<unsigned int*>(pPool + 0xC) = 0;
        *reinterpret_cast<unsigned int*>(pPool + 8) += 1;
    }
    return reinterpret_cast<int>(pEntry);
}

extern char* sub_8234C078(char* pEntry);                        // retail 8234C078 (base constructor of the entry)
extern char g_Vtbl_820E69FC[], g_Vtbl_82096F14[], g_Vtbl_82096F34[], g_Vtbl_82096F3C[], g_Vtbl_82096F50[];
extern float g_f820709A8;                                        // retail 820709A8

// retail 8234E5B8 - PROVISIONAL name: takes an entry from the 82BCE5E0 pool and constructs it; 0 when the pool is full.
int VehicleDamageManager_AllocEntryE_8234E5B8(char* pUnusedPool)
{
    char* pPool = g_aPool_82BCE5E0;
    char* pEntry = 0;
    if (*reinterpret_cast<unsigned int*>(pPool + 8) < *reinterpret_cast<unsigned int*>(pPool + 4))
    {
        char* pFree = reinterpret_cast<char*>((*reinterpret_cast<int**>(pPool + 0x14))[*reinterpret_cast<unsigned int*>(pPool + 0xC)]);
        if (pFree)
        {
            pEntry = sub_8234C078(pFree);
            *reinterpret_cast<char**>(pEntry + 0x70) = g_Vtbl_820E69FC;
            *reinterpret_cast<char**>(pEntry) = g_Vtbl_82096F14;
            *reinterpret_cast<char**>(pEntry + 0x1C) = g_Vtbl_82096F34;
            *reinterpret_cast<char**>(pEntry + 0x20) = g_Vtbl_82096F3C;
            *reinterpret_cast<char**>(pEntry + 0x70) = g_Vtbl_82096F50;
            *reinterpret_cast<int*>(pEntry + 0x74) = 0;
            *reinterpret_cast<int*>(pEntry + 0x78) = 0;
            *reinterpret_cast<float*>(pEntry + 0x7C) = g_fUnknown_82BAF160;
            pEntry[0x80] = static_cast<char>(0xFF);
            *reinterpret_cast<float*>(pEntry + 0x84) = g_f820709A8;
            *reinterpret_cast<int*>(pEntry + 0x88) = 0;
        }
        (*reinterpret_cast<int**>(pPool + 0x14))[*reinterpret_cast<unsigned int*>(pPool + 0xC)] = 0;
        unsigned int nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC) + 1;
        *reinterpret_cast<unsigned int*>(pPool + 0xC) = nCursor;
        if (nCursor >= *reinterpret_cast<unsigned int*>(pPool + 4))
            *reinterpret_cast<unsigned int*>(pPool + 0xC) = 0;
        *reinterpret_cast<unsigned int*>(pPool + 8) += 1;
    }
    return reinterpret_cast<int>(pEntry);
}

extern char g_aPool_82BE0C20[], g_aPool_82BE1AC0[], g_aPool_82BE2960[];
extern char g_Vtbl_82096EE0[], g_Vtbl_82096F54[], g_Vtbl_82096F5C[], g_Vtbl_82096F70[];

extern unsigned int sub_8292D500(const char* pText, unsigned int nSeed); // retail 8292D500 (FNV hash)
extern const unsigned int g_n8203D150;                                   // retail 8203D150 (FNV seed)
extern const float g_f82BA8F38, g_f82071FE0;                             // retail 82BA8F38 / 82071FE0

// retail 8234AD68 - PROVISIONAL name: finds which "DMG_BODY*" zone each of the component's +0x10 parts is (parts array
// at +0xC, first dword = name hash) and stores the zone index per part at +0x1C (0xFF = none).
void VehicleDamageComponent_MapBodyZones_8234AD68(char* pThis)
{
    static const unsigned int s_aZone[9] =
    {
        sub_8292D500("DMG_BODYF", g_n8203D150),  sub_8292D500("DMG_BODYFL", g_n8203D150), sub_8292D500("DMG_BODYFR", g_n8203D150),
        sub_8292D500("DMG_BODYL", g_n8203D150),  sub_8292D500("DMG_BODYR", g_n8203D150),  sub_8292D500("DMG_BODYBL", g_n8203D150),
        sub_8292D500("DMG_BODYBR", g_n8203D150), sub_8292D500("DMG_BODYB", g_n8203D150),  sub_8292D500("DMG_BODYROOF", g_n8203D150)
    };
    *reinterpret_cast<int*>(pThis + 0x1C) = -1;
    *reinterpret_cast<int*>(pThis + 0x20) = -1;
    *reinterpret_cast<int*>(pThis + 0x24) = -1;
    *reinterpret_cast<int*>(pThis + 0x28) = -1;
    for (unsigned char i = 0; i < static_cast<unsigned char>(pThis[0x10]); ++i)
    {
        for (unsigned char j = 0; j < 9; ++j)
        {
            if (s_aZone[j] == **reinterpret_cast<unsigned int**>(*reinterpret_cast<char**>(pThis + 0xC) + i * 4))
            {
                pThis[0x1C + i] = static_cast<char>(j);
                break;
            }
        }
    }
}

static __forceinline void DamageDoor_8234AF00(char* pThis, const char* pName, float fValue)
{
    char* pVehicle = *reinterpret_cast<char**>(pThis + 0x18);
    typedef char* (*GetFn)(char*);
    char* pDamage = reinterpret_cast<GetFn>((*reinterpret_cast<void***>(pVehicle))[0x4D8 / 4])(pVehicle);
    sub_82347F38(pDamage + 8, sub_8292D500(pName, g_n8203D150), fValue);
}

// retail 8234AF00 - PROVISIONAL name: on a hit to part nPart above 82BA8F38, damages the doors next to the part's body
// zone (near side at half strength first, far side at a quarter) and notifies the zone's attached objects.
void VehicleDamageComponent_OnPartHit_8234AF00(char* pThis, int nPart, float fAmount)
{
    if (!(fAmount > g_f82BA8F38))
        return;
    unsigned char nZone = static_cast<unsigned char>(pThis[0x1C + nPart]);
    if (nZone == 2)
    {
        DamageDoor_8234AF00(pThis, "DMG_DOORFR", fAmount * 0.5f);
        DamageDoor_8234AF00(pThis, "DMG_DOORBR", fAmount * g_f82071FE0);
    }
    else if (nZone == 1)
    {
        DamageDoor_8234AF00(pThis, "DMG_DOORFL", fAmount * 0.5f);
        DamageDoor_8234AF00(pThis, "DMG_DOORBL", fAmount * g_f82071FE0);
    }
    else if (nZone == 6)
    {
        DamageDoor_8234AF00(pThis, "DMG_DOORBR", fAmount * 0.5f);
        DamageDoor_8234AF00(pThis, "DMG_DOORFR", fAmount * g_f82071FE0);
    }
    else if (nZone == 5)
    {
        DamageDoor_8234AF00(pThis, "DMG_DOORBL", fAmount * 0.5f);
        DamageDoor_8234AF00(pThis, "DMG_DOORFL", fAmount * g_f82071FE0);
    }
    else if (nZone == 0)
    {
        DamageDoor_8234AF00(pThis, "DMG_DOORFL", fAmount * g_f82071FE0);
        DamageDoor_8234AF00(pThis, "DMG_DOORFR", fAmount * g_f82071FE0);
    }
    for (unsigned char k = 0; k < static_cast<unsigned char>(pThis[0x38C + nZone]); ++k)
    {
        char* pListener = *reinterpret_cast<char**>(pThis + (nZone * 24 + k + 0xB) * 4);
        if (pListener)
        {
            typedef void (*NotifyFn)(char*);
            reinterpret_cast<NotifyFn>((*reinterpret_cast<void***>(pListener))[1])(pListener);
        }
    }
}

// retail 8234E448 - PROVISIONAL name: gives pObj the velocity of the owner's rigid body at pObj's position (lin + ang x r). VMX in retail.
void sub_8234E448(char* pOwner, char* pObj)
{
    typedef char* (*GetFn)(char*);
    typedef void (*SetFn)(char*, float*);
    char* pObjBody = *reinterpret_cast<char**>(reinterpret_cast<GetFn>((*reinterpret_cast<void***>(pObj))[0x260 / 4])(pObj) + 0x50);
    char* pBody = *reinterpret_cast<char**>(reinterpret_cast<GetFn>((*reinterpret_cast<void***>(pOwner))[0x260 / 4])(pOwner) + 0x50);
    const float* pPos = reinterpret_cast<const float*>(pObjBody + 0x60);
    const float* pCentre = reinterpret_cast<const float*>(pBody + 0x60);
    const float* pLin = reinterpret_cast<const float*>(pBody + 0xD0);
    const float* pAng = reinterpret_cast<const float*>(pBody + 0xE0);
    float rx = pPos[0] - pCentre[0];
    float ry = pPos[1] - pCentre[1];
    float rz = pPos[2] - pCentre[2];
    float vVel[3];
    vVel[0] = pAng[1] * rz - pAng[2] * ry + pLin[0];
    vVel[1] = pAng[2] * rx - pAng[0] * rz + pLin[1];
    vVel[2] = pAng[0] * ry - pAng[1] * rx + pLin[2];
    reinterpret_cast<SetFn>((*reinterpret_cast<void***>(pObj))[0x174 / 4])(pObj, vVel);
}

// retail 8234E6E0 - PROVISIONAL name: destroys the entry through its +0x1C base and returns it to the pool's free ring.
void VehicleDamageManager_FreeEntry_8234E6E0(char* pPool, char* pEntry)
{
    char* pBase = pEntry + 0x1C;
    typedef void (*DestroyFn)(char*, int);
    reinterpret_cast<DestroyFn>((*reinterpret_cast<void***>(pBase))[1])(pBase, 0);
    reinterpret_cast<char**>(*reinterpret_cast<int**>(pPool + 0x14))[*reinterpret_cast<unsigned int*>(pPool + 0x10)] = pEntry;
    unsigned int nCursor = *reinterpret_cast<unsigned int*>(pPool + 0x10) + 1;
    int nUsed = *reinterpret_cast<int*>(pPool + 8) - 1;
    unsigned int nSize = *reinterpret_cast<unsigned int*>(pPool + 4);
    *reinterpret_cast<unsigned int*>(pPool + 0x10) = nCursor;
    *reinterpret_cast<int*>(pPool + 8) = nUsed;
    if (nCursor >= nSize)
        *reinterpret_cast<unsigned int*>(pPool + 0x10) = 0;
}

// retail 8234E830 - PROVISIONAL name: takes an entry from the 82BE0C20 pool and constructs it; 0 when the pool is full.
int VehicleDamageManager_AllocEntry_8234E830(char* pUnusedPool)
{
    char* pPool = g_aPool_82BE0C20;
    char* pEntry = 0;
    if (*reinterpret_cast<unsigned int*>(pPool + 8) < *reinterpret_cast<unsigned int*>(pPool + 4))
    {
        char* pFree = reinterpret_cast<char*>((*reinterpret_cast<int**>(pPool + 0x14))[*reinterpret_cast<unsigned int*>(pPool + 0xC)]);
        if (pFree)
        {
            pEntry = sub_8234C078(pFree);
            *reinterpret_cast<char**>(pEntry) = g_Vtbl_82096EE0;
            *reinterpret_cast<char**>(pEntry + 0x1C) = g_Vtbl_82096F54;
            *reinterpret_cast<char**>(pEntry + 0x20) = g_Vtbl_82096F5C;
        }
        (*reinterpret_cast<int**>(pPool + 0x14))[*reinterpret_cast<unsigned int*>(pPool + 0xC)] = 0;
        unsigned int nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC) + 1;
        *reinterpret_cast<unsigned int*>(pPool + 0xC) = nCursor;
        if (nCursor >= *reinterpret_cast<unsigned int*>(pPool + 4))
            *reinterpret_cast<unsigned int*>(pPool + 0xC) = 0;
        *reinterpret_cast<unsigned int*>(pPool + 8) += 1;
    }
    return reinterpret_cast<int>(pEntry);
}

// retail 8234E910 - PROVISIONAL name: takes an entry from the 82BE1AC0 pool and constructs it; 0 when the pool is full.
int VehicleDamageManager_AllocEntry_8234E910(char* pUnusedPool)
{
    char* pPool = g_aPool_82BE1AC0;
    char* pEntry = 0;
    if (*reinterpret_cast<unsigned int*>(pPool + 8) < *reinterpret_cast<unsigned int*>(pPool + 4))
    {
        char* pFree = reinterpret_cast<char*>((*reinterpret_cast<int**>(pPool + 0x14))[*reinterpret_cast<unsigned int*>(pPool + 0xC)]);
        if (pFree)
        {
            pEntry = sub_8234C078(pFree);
            *reinterpret_cast<char**>(pEntry) = g_Vtbl_82096EE0;
            *reinterpret_cast<char**>(pEntry + 0x1C) = g_Vtbl_82096F54;
            *reinterpret_cast<char**>(pEntry + 0x20) = g_Vtbl_82096F5C;
        }
        (*reinterpret_cast<int**>(pPool + 0x14))[*reinterpret_cast<unsigned int*>(pPool + 0xC)] = 0;
        unsigned int nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC) + 1;
        *reinterpret_cast<unsigned int*>(pPool + 0xC) = nCursor;
        if (nCursor >= *reinterpret_cast<unsigned int*>(pPool + 4))
            *reinterpret_cast<unsigned int*>(pPool + 0xC) = 0;
        *reinterpret_cast<unsigned int*>(pPool + 8) += 1;
    }
    return reinterpret_cast<int>(pEntry);
}

// retail 8234E9F0 - PROVISIONAL name: takes an entry from the 82BE2960 pool and initialises it (vtable 82096F70); 0 when the pool is full.
int VehicleDamageManager_AllocEntry_8234E9F0(char* pUnusedPool)
{
    char* pPool = g_aPool_82BE2960;
    char* pEntry = 0;
    if (*reinterpret_cast<unsigned int*>(pPool + 8) < *reinterpret_cast<unsigned int*>(pPool + 4))
    {
        int* pSlots = *reinterpret_cast<int**>(pPool + 0x14);
        unsigned int nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        char* pFree = reinterpret_cast<char*>(pSlots[nCursor]);
        if (pFree)
        {
            pFree[0x11] = static_cast<char>(0xFF);
            *reinterpret_cast<float*>(pFree + 8) = g_f82070478;
            *reinterpret_cast<int*>(pFree + 4) = 0;
            *reinterpret_cast<int*>(pFree + 0xC) = 0;
            pFree[0x10] = 0;
            pFree[0x12] = 0;
            pFree[0x14] = 0x62;
            *reinterpret_cast<int*>(pFree + 0x18) = 0;
            *reinterpret_cast<char**>(pFree) = g_Vtbl_82096F70;
            pEntry = pFree;
            pSlots = *reinterpret_cast<int**>(pPool + 0x14);
            nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        }
        pSlots[nCursor] = 0;
        nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC) + 1;
        *reinterpret_cast<unsigned int*>(pPool + 0xC) = nCursor;
        if (nCursor >= *reinterpret_cast<unsigned int*>(pPool + 4))
            *reinterpret_cast<unsigned int*>(pPool + 0xC) = 0;
        *reinterpret_cast<unsigned int*>(pPool + 8) += 1;
    }
    return reinterpret_cast<int>(pEntry);
}

// Pool layout: +4 capacity, +8 live count, +0x10 free-ring write cursor, +0x14 free-slot array, +0x18 element base, +0x20 slot storage (N pointers) then N elements.
// Marks every slot still in the free list, then returns all the others to it.
template <int N, int S, bool bDestroy>
__forceinline void ReleaseLiveEntries(char* pPool)
{
    if (*reinterpret_cast<unsigned int*>(pPool + 8) > 0)
    {
        char aLive[N];
        memset(aLive, 1, N);
        char** pSlots = reinterpret_cast<char**>(pPool + 0x20);
        for (int i = 0; i < N; ++i)
        {
            if (pSlots[i])
                aLive[(pSlots[i] - *reinterpret_cast<char**>(pPool + 0x18)) / S] = 0;
        }
        char* pElement = pPool + 0x20 + N * 4;
        for (unsigned int j = 0; j < N; ++j, pElement += S)
        {
            if (!aLive[j])
                continue;
            if (bDestroy)
            {
                VehicleDamageManager_FreeEntry_8234E6E0(pPool, pElement);
            }
            else
            {
                reinterpret_cast<char**>(*reinterpret_cast<int**>(pPool + 0x14))[*reinterpret_cast<unsigned int*>(pPool + 0x10)] = pElement;
                unsigned int nCursor = *reinterpret_cast<unsigned int*>(pPool + 0x10) + 1;
                int nUsed = *reinterpret_cast<int*>(pPool + 8) - 1;
                unsigned int nSize = *reinterpret_cast<unsigned int*>(pPool + 4);
                *reinterpret_cast<unsigned int*>(pPool + 0x10) = nCursor;
                *reinterpret_cast<int*>(pPool + 8) = nUsed;
                if (nCursor >= nSize)
                    *reinterpret_cast<unsigned int*>(pPool + 0x10) = 0;
            }
        }
    }
}

// retail 8234F300 - PROVISIONAL name: releases every live entry of a 8000 x 0xC pool.
void VehicleDamageManager_ReleaseAll_8234F300(char* pPool)
{
    ReleaseLiveEntries<8000, 0xC, false>(pPool);
}

// retail 8234F3F8 - PROVISIONAL name: releases every live entry of a 128 x 0x90 pool.
void VehicleDamageManager_ReleaseAll_8234F3F8(char* pPool)
{
    ReleaseLiveEntries<128, 0x90, true>(pPool);
}

// retail 8234F548 - PROVISIONAL name: releases every live entry of a 1408 x 0x24 pool.
void VehicleDamageManager_ReleaseAll_8234F548(char* pPool)
{
    ReleaseLiveEntries<1408, 0x24, false>(pPool);
}

// retail 8234F7A0 - PROVISIONAL name: releases every live entry of a 32 x 0x70 pool.
void VehicleDamageManager_ReleaseAll_8234F7A0(char* pPool)
{
    ReleaseLiveEntries<32, 0x70, true>(pPool);
}

// retail 8234F900 - PROVISIONAL name: releases every live entry of a 32 x 0x398 pool.
void VehicleDamageManager_ReleaseAll_8234F900(char* pPool)
{
    ReleaseLiveEntries<32, 0x398, false>(pPool);
}

// retail 8234FB40 - PROVISIONAL name: releases every live entry of a 64 x 0x20 pool.
void VehicleDamageManager_ReleaseAll_8234FB40(char* pPool)
{
    ReleaseLiveEntries<64, 0x20, false>(pPool);
}

// retail 8234FD48 - PROVISIONAL name: releases every live entry of a 640 x 0x1C pool.
void VehicleDamageManager_ReleaseAll_8234FD48(char* pPool)
{
    ReleaseLiveEntries<640, 0x1C, false>(pPool);
}

// retail 82350028 - PROVISIONAL name: releases every live entry of a 512 x 0x1C pool.
void VehicleDamageManager_ReleaseAll_82350028(char* pPool)
{
    ReleaseLiveEntries<512, 0x1C, false>(pPool);
}

// retail 82350290 - PROVISIONAL name: releases every live entry of a 2048 x 0x1C pool.
void VehicleDamageManager_ReleaseAll_82350290(char* pPool)
{
    ReleaseLiveEntries<2048, 0x1C, false>(pPool);
}

// retail 823504F8 - PROVISIONAL name: releases every live entry of a 12000 x 0x10 pool.
void VehicleDamageManager_ReleaseAll_823504F8(char* pPool)
{
    ReleaseLiveEntries<12000, 0x10, false>(pPool);
}

// retail 8234EAB8 - PROVISIONAL name: takes an entry from the 82BE9D00 pool and initialises it like 8234EC58 (vtable 82096F78) plus +0x1C = 82BAF164; 0 when the pool is full.
int VehicleDamageManager_AllocEntryB_8234EAB8(char* pUnusedPool)
{
    char* pPool = g_aPool_82BE9D00;
    char* pEntry = 0;
    if (*reinterpret_cast<unsigned int*>(pPool + 8) < *reinterpret_cast<unsigned int*>(pPool + 4))
    {
        int* pSlots = *reinterpret_cast<int**>(pPool + 0x14);
        unsigned int nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        char* pFree = reinterpret_cast<char*>(pSlots[nCursor]);
        if (pFree)
        {
            pFree[0x11] = static_cast<char>(0xFF);
            *reinterpret_cast<float*>(pFree + 8) = g_f82070478;
            *reinterpret_cast<int*>(pFree + 4) = 0;
            *reinterpret_cast<int*>(pFree + 0xC) = 0;
            pFree[0x10] = 0;
            pFree[0x12] = 0;
            *reinterpret_cast<char**>(pFree) = g_Vtbl_82096F78;
            pFree[0x14] = 0x62;
            *reinterpret_cast<int*>(pFree + 0x18) = 0;
            *reinterpret_cast<float*>(pFree + 0x1C) = g_fUnknown_82BAF164;
            pEntry = pFree;
            pSlots = *reinterpret_cast<int**>(pPool + 0x14);
            nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        }
        pSlots[nCursor] = 0;
        nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC) + 1;
        *reinterpret_cast<unsigned int*>(pPool + 0xC) = nCursor;
        if (nCursor >= *reinterpret_cast<unsigned int*>(pPool + 4))
            *reinterpret_cast<unsigned int*>(pPool + 0xC) = 0;
        *reinterpret_cast<unsigned int*>(pPool + 8) += 1;
    }
    return reinterpret_cast<int>(pEntry);
}

extern char g_Vtbl_82096F80[]; // retail 82096F80

// retail 8234EB90 - PROVISIONAL name: takes an entry from the 82BEA620 pool and initialises it like 8234EC58 (vtable 82096F80); 0 when the pool is full.
int VehicleDamageManager_AllocEntryD_8234EB90(char* pUnusedPool)
{
    char* pPool = g_aPool_82BEA620;
    char* pEntry = 0;
    if (*reinterpret_cast<unsigned int*>(pPool + 8) < *reinterpret_cast<unsigned int*>(pPool + 4))
    {
        int* pSlots = *reinterpret_cast<int**>(pPool + 0x14);
        unsigned int nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        char* pFree = reinterpret_cast<char*>(pSlots[nCursor]);
        if (pFree)
        {
            pFree[0x11] = static_cast<char>(0xFF);
            *reinterpret_cast<float*>(pFree + 8) = g_f82070478;
            *reinterpret_cast<int*>(pFree + 4) = 0;
            *reinterpret_cast<int*>(pFree + 0xC) = 0;
            pFree[0x10] = 0;
            pFree[0x12] = 0;
            *reinterpret_cast<char**>(pFree) = g_Vtbl_82096F80;
            pFree[0x14] = 0x62;
            *reinterpret_cast<int*>(pFree + 0x18) = 0;
            pEntry = pFree;
            pSlots = *reinterpret_cast<int**>(pPool + 0x14);
            nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        }
        pSlots[nCursor] = 0;
        nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC) + 1;
        *reinterpret_cast<unsigned int*>(pPool + 0xC) = nCursor;
        if (nCursor >= *reinterpret_cast<unsigned int*>(pPool + 4))
            *reinterpret_cast<unsigned int*>(pPool + 0xC) = 0;
        *reinterpret_cast<unsigned int*>(pPool + 8) += 1;
    }
    return reinterpret_cast<int>(pEntry);
}

// retail 8234AAA8 - PROVISIONAL name: allocates an entry from the 82BE9D00 pool into the manager's list at +0xDC (count byte +0x316), points it back at the owner (+4), stores nKind (+0x14), a scale (+8: 82BAF160, or 82BAF164 / pParams[0] when pParams[0] exceeds 82BAF160) and pParams[1] * scale (+0x1C).
void VehicleDamageManager_AddEntry_8234AAA8(char* pThis, unsigned char nKind, float* pParams)
{
    int* pList = reinterpret_cast<int*>(pThis + 0xDC);
    int nIdx = static_cast<unsigned char>(pThis[0x316]);
    pList[nIdx] = sub_8234EAB8(g_aPool_82BE9D00);
    char* pEntry = reinterpret_cast<char*>(pList[static_cast<unsigned char>(pThis[0x316])]);
    pThis[0x316] = pThis[0x316] + 1;
    *reinterpret_cast<int*>(pEntry + 0x18) = *reinterpret_cast<int*>(pThis + 4);
    pEntry[0x14] = nKind;
    float fScale = g_fUnknown_82BAF160;
    if (g_fUnknown_82BAF160 < pParams[0])
        fScale = g_fUnknown_82BAF164 / pParams[0];
    *reinterpret_cast<float*>(pEntry + 8) = fScale;
    *reinterpret_cast<float*>(pEntry + 0x1C) = pParams[1] * fScale;
}

// retail 8234AC18 - PROVISIONAL name: allocates an entry from the 82BEA620 pool into the manager's list at +0x184 (count byte +0x318), points it back at the owner (+4) with kind nKind (+0x14) and, when nSlot >= 0, also registers it in the slot table of the object at +0xD4 (per-slot count byte at +0x38C).
void VehicleDamageManager_AddSlotEntry_8234AC18(char* pThis, unsigned char nKind, int nSlot)
{
    int* pList = reinterpret_cast<int*>(pThis + 0x184);
    pList[static_cast<unsigned char>(pThis[0x318])] = sub_8234EB90(g_aPool_82BEA620);
    char* pEntry = reinterpret_cast<char*>(pList[static_cast<unsigned char>(pThis[0x318])]);
    pEntry[0x14] = nKind;
    *reinterpret_cast<int*>(pEntry + 0x18) = *reinterpret_cast<int*>(pThis + 4);
    char* pTable = *reinterpret_cast<char**>(pThis + 0xD4);
    if (nSlot >= 0)
    {
        char* pSlot = pTable + nSlot;
        unsigned char nCount = static_cast<unsigned char>(pSlot[0x38C]);
        reinterpret_cast<int*>(pTable)[nSlot * 24 + nCount + 0xB] = pList[static_cast<unsigned char>(pThis[0x318])];
        pSlot[0x38C] = nCount + 1;
    }
    pThis[0x318] = pThis[0x318] + 1;
}

// retail 8234ACC8 - PROVISIONAL name: returns 1 when any component in the list (+0x94, count +0x314) is flagged (+0x12), passes 8234C4B8 with a zero result, and has a non-zero +0x44; otherwise 0.
int VehicleDamageManager_HasActiveComponent_8234ACC8(char* pThis)
{
    int* pItem = reinterpret_cast<int*>(pThis + 0x94);
    int* pEnd = reinterpret_cast<int*>(pThis) + (pThis[0x314] & 0xFF) + 0x25;
    for (; pItem != pEnd; pItem++)
    {
        char* pEntry = reinterpret_cast<char*>(*pItem);
        bool bActive = true;
        if (pEntry[0x12] == 0 || sub_8234C4B8(pEntry) != 0 || *reinterpret_cast<int*>(pEntry + 0x44) == 0)
            bActive = false;
        if (bActive)
            return 1;
    }
    return 0;
}

// retail 8234B298 - PROVISIONAL name: fTime (f1) is compared against the float at +0x1C; when the entry is unflagged (+0x12 == 0) and the time has been reached, builds the damage object on the owner (+0x18) manager from virtual slot 0x4D8, using the kind byte at +0x14 and parameter 3.
void VehicleDamageManager_EntryTimeout_8234B298(float fTime, char* pEntry)
{
    if (pEntry[0x12] == 0 && !(fTime < *reinterpret_cast<float*>(pEntry + 0x1C)))
    {
        unsigned char nKind = static_cast<unsigned char>(pEntry[0x14]);
        char* pOwner = *reinterpret_cast<char**>(pEntry + 0x18);
        char* pMgr = (*reinterpret_cast<char* (**)(char*)>(*reinterpret_cast<char**>(pOwner) + 0x4D8))(pOwner);
        VehicleDamageManager_Build_8234A188(pMgr, nKind, 3);
    }
}

// retail 8234B300 - PROVISIONAL name: same as 8234B298 without the flag/time test; builds only when the kind byte (+0x14) is below 0x62.
void VehicleDamageManager_EntryBuild_8234B300(char* pEntry)
{
    unsigned char nKind = static_cast<unsigned char>(pEntry[0x14]);
    if (nKind < 0x62)
    {
        char* pOwner = *reinterpret_cast<char**>(pEntry + 0x18);
        char* pMgr = (*reinterpret_cast<char* (**)(char*)>(*reinterpret_cast<char**>(pOwner) + 0x4D8))(pOwner);
        VehicleDamageManager_Build_8234A188(pMgr, nKind, 3);
    }
}

// retail 8234D2B0 - PROVISIONAL name: builds the damage object on the owner (+0x18) manager (virtual slot 0x4D8) with the entry's kind byte (+0x14) and parameter 3.
void VehicleDamageManager_EntryBuildAlways_8234D2B0(char* pEntry)
{
    char* pOwner = *reinterpret_cast<char**>(pEntry + 0x18);
    char* pMgr = (*reinterpret_cast<char* (**)(char*)>(*reinterpret_cast<char**>(pOwner) + 0x4D8))(pOwner);
    VehicleDamageManager_Build_8234A188(pMgr, static_cast<unsigned char>(pEntry[0x14]), 3);
}

extern char* g_p82DE3EA0;                                      // retail 82DE3EA0 (net session)
extern void* g_p82DE3EA8;                                      // retail 82DE3EA8
extern unsigned int g_nNextLocalUniqueID;                      // retail 82BA9AA0 (counts down for locally assigned IDs)
extern char sub_82466358();                                    // retail 82466358

// retail 8234E288 - PROVISIONAL name: hands out the next local unique ID (counting down) unless a net session is up and 82466358 refuses; returns 0 when refused.
unsigned int VehicleDamageManager_NextLocalID_8234E288()
{
    if (g_p82DE3EA0 == 0 || g_p82DE3EA8 != 0)
    {
        if (sub_82466358() == 0)
            return 0;
    }
    return g_nNextLocalUniqueID--;
}

// retail 8234D518 - PROVISIONAL name: scalar deleting destructor of a damage-manager sub-object (vtable 82096FA4); same
// shape as sub_82347A80 (vtable store, teardown call, optional free).
extern char g_Vtbl_82096FA4[];
extern void sub_8234D578(char* pThis); // retail 8234D578, declared only
char* sub_8234D518(char* pThis, unsigned int nFlags)
{
    *(char**)pThis = g_Vtbl_82096FA4;
    sub_8234D578(pThis);
    if (nFlags & 1)
    {
        char block[0x40];
        sub_82380BC0(block, pThis, 1);
        sub_82380C78(block);
    }
    return pThis;
}

extern void sub_82518F10(void* pProp, int nMotionType);        // retail 82518F10 (cProp::SetMotionType)
extern void cDynamicBody_CacheCentre_824887B0(void* pThis);    // retail 824887B0

// retail 8234DD58: vtable 82096FA4 slot 5 (PROVISIONAL name) - on the owner (+4): remembers its motion type (+0x640), runs its virtual slots 0x68 and
// 0x1C, then restores the motion type and re-caches the centre.
void VehicleDamageManager_ResetOwnerPhysics_8234DD58(char* pThis)
{
    char* pOwner = *reinterpret_cast<char**>(pThis + 4);
    int nMotionType = *reinterpret_cast<int*>(pOwner + 0x640);
    (*reinterpret_cast<void (**)(char*)>(*reinterpret_cast<char**>(pOwner) + 0x68))(pOwner);
    pOwner = *reinterpret_cast<char**>(pThis + 4);
    (*reinterpret_cast<void (**)(char*)>(*reinterpret_cast<char**>(pOwner) + 0x1C))(pOwner);
    sub_82518F10(*reinterpret_cast<void**>(pThis + 4), nMotionType);
    cDynamicBody_CacheCentre_824887B0(*reinterpret_cast<void**>(pThis + 4));
}

// retail 8234A810 - PROVISIONAL name: returns the first entry (pointer list from +0xAC, count byte +0x315) whose type byte (+0x80) equals nType and whose linked object (+4) has +0x114 != -1; 0 when none.
char* VehicleDamageManager_FindEntryByType_8234A810(char* pThis, unsigned char nType)
{
    char** pCur = reinterpret_cast<char**>(pThis + 0xAC);
    char** pEnd = reinterpret_cast<char**>(pThis + ((static_cast<unsigned char>(pThis[0x315]) + 0x2B) << 2));
    while (pCur != pEnd)
    {
        char* pEntry = *pCur;
        if (static_cast<unsigned char>(pEntry[0x80]) == nType)
        {
            char* pLinked = *reinterpret_cast<char**>(pEntry + 4);
            bool bValid = false;
            // ORIGINAL BUG: a byte read (lbz) is compared against -1, so the comparison is always true when the link exists
            if (pLinked && *reinterpret_cast<unsigned char*>(pLinked + 0x114) != -1)
                bValid = true;
            if (bValid)
                return *pCur;
        }
        pCur++;
    }
    return 0;
}

extern void sub_8234D5F8(char* pThis, unsigned char nA, unsigned int nB, unsigned char nC, float fValue, unsigned int* pOut,
                         unsigned char nCount);               // retail 8234D5F8, declared only
extern void sub_8234DE30(char* pThis, int nArg);              // retail 8234DE30, declared only
extern void sub_8234DDC8(char* pThis);                        // retail 8234DDC8, declared only
extern unsigned char cEnvColLoader_GetItemCount_824E5770(char* pHolder); // retail 824E5770 (cEnvColLoader.cpp)

// retail 8234D6E0: vtable 82096FA4 slot 2 (PROVISIONAL name) - builds the output words for each entry of the list at
// pData+8 (count byte +0x108), then marks the owner's block (+0x634).
void VehicleDamageManager_ApplyEntries_8234D6E0(char* pThis, char* pData, int nArg)
{
    sub_8234D578(pThis);
    unsigned char nUsed = 0;
    char** pCur = reinterpret_cast<char**>(pData + 8);
    char** pEnd = reinterpret_cast<char**>(pData + ((static_cast<unsigned char>(pData[0x108]) + 2) << 2));
    unsigned int* pOut = reinterpret_cast<unsigned int*>(*reinterpret_cast<char**>(pThis + 4) + 0x498);
    while (pCur != pEnd)
    {
        char* pEntry = *pCur++;
        sub_8234D5F8(pThis, pEntry[0xD], *reinterpret_cast<unsigned int*>(pEntry), pEntry[0xE],
                     *reinterpret_cast<float*>(pEntry + 4), pOut + nUsed + 2, pEntry[0xC]);
        nUsed = static_cast<unsigned char>(static_cast<unsigned char>(pEntry[0xC]) + nUsed);
    }
    sub_8234DE30(pThis, nArg);
    (*reinterpret_cast<void (***)(char*)>(pThis))[4](pThis);
    (*reinterpret_cast<char**>(pThis + 4))[0x634] = 1;
}

// retail 8234D7A0: vtable 82096FA4 slot 1 (PROVISIONAL name) - the same for the list at pData+0x214 (count byte +0x31A).
void VehicleDamageManager_ApplySlots_8234D7A0(char* pThis, char* pData, int nArg)
{
    sub_8234D578(pThis);
    unsigned char nUsed = 0;
    char** pCur = reinterpret_cast<char**>(pData + 0x214);
    char** pEnd = reinterpret_cast<char**>(pData + ((static_cast<unsigned char>(pData[0x31A]) + 0x85) << 2));
    unsigned int* pOut = reinterpret_cast<unsigned int*>(*reinterpret_cast<char**>(pThis + 4) + 0x498);
    while (pCur != pEnd)
    {
        char* pEntry = *pCur++;
        sub_8234D5F8(pThis, pEntry[0x11], *reinterpret_cast<unsigned int*>(pEntry + 4), pEntry[0x12],
                     *reinterpret_cast<float*>(pEntry + 8), pOut + nUsed + 2, pEntry[0x10]);
        nUsed = static_cast<unsigned char>(static_cast<unsigned char>(pEntry[0x10]) + nUsed);
    }
    sub_8234DE30(pThis, nArg);
    (*reinterpret_cast<void (***)(char*)>(pThis))[4](pThis);
    (*reinterpret_cast<char**>(pThis + 4))[0x634] = 1;
}

// retail 8234E0E0: vtable 82096FA4 slot 3 (PROVISIONAL name) - binds the list at +8 to the owner's records and gives
// every entry the factor 1 / (owner +0x198 * owner +0x194).
void VehicleDamageManager_BindEntries_8234E0E0(char* pThis)
{
    char* pOwner = *reinterpret_cast<char**>(pThis + 4);
    char* pHolder = (*reinterpret_cast<char* (***)(char*)>(pOwner))[0x1EC / 4](pOwner);
    if (pThis[0x108] == 0)
        pThis[0x108] = cEnvColLoader_GetItemCount_824E5770(pHolder);
    pOwner = *reinterpret_cast<char**>(pThis + 4);
    char** pCur = reinterpret_cast<char**>(pThis + 8);
    unsigned char nIndex = 0;
    char** pEnd = reinterpret_cast<char**>(pThis + ((static_cast<unsigned char>(pThis[0x108]) + 2) << 2));
    float fFactor = 1.0f / (*reinterpret_cast<float*>(pOwner + 0x198) * *reinterpret_cast<float*>(pOwner + 0x194));
    while (pCur != pEnd)
    {
        (*pCur)[0xD] = nIndex;
        char* pRecord = *reinterpret_cast<char**>(pHolder + 8);
        unsigned int nValue = 0;
        if (pRecord != 0)
            nValue = (*reinterpret_cast<unsigned int**>(pRecord + 0x108))[nIndex];
        *reinterpret_cast<unsigned int*>(*pCur) = nValue;
        char* pEntry = *pCur;
        if (pEntry[0xE] != 0)
            sub_82348AD0(pEntry, *reinterpret_cast<int*>(*reinterpret_cast<char**>(pThis + 4) + 0x170), false);
        char* pDone = *pCur++;
        ++nIndex;
        *reinterpret_cast<float*>(pDone + 4) = fFactor;
    }
    sub_8234DDC8(pThis);
}

extern float g_f82BAF160; // retail 82BAF160

// retail 823482D0: vtable 82096EB4 slot 2 (PROVISIONAL name) - forwards the tuning value to virtual slot 3.
void VehicleDamageManager_Slot2_823482D0(char* pThis)
{
    (*reinterpret_cast<void (***)(char*, float)>(pThis))[3](pThis, g_f82BAF160);
}


extern void sub_8234B4E0(char* pThis);                          // retail 8234B4E0, declared only
extern int sub_8234BBC0(char* pEntry);                          // retail 8234BBC0, declared only
extern void sub_82257E20(int nA, int nB, float fA, int nC);     // retail 82257E20 (plays a UI sound/effect)

extern void sub_82986278(void* pWorld, void* pObject);          // retail 82986278, declared only

// retail 8234B4E0 (PROVISIONAL name): removes the timed action object (+0x78) and restores the body and the settings value.
void sub_8234B4E0(char* pThis)
{
    char* pAction = *(char**)(pThis + 0x78);
    if (pAction == 0)
        return;
    void* pWorld = *(void**)(pAction + 8);
    if (pWorld != 0)
        sub_82986278(pWorld, pAction);
    char* pRef = *(char**)(pThis + 0x78);
    if (*(unsigned short*)(pRef + 4) != 0)
    {
        short n = (short)(*(unsigned short*)(pRef + 6) - 1);
        *(short*)(pRef + 6) = n;
        if (n == 0)
            ((void (*)(void*, int))(*(void***)pRef)[0])(pRef, 1);
    }
    *(char**)(pThis + 0x78) = 0;
    char* pLink = *(char**)(pThis + 0x38);
    char* pBody = pLink != 0 ? pLink - 0x20 : 0;
    void* pOwner = *(void**)(pThis + 0x18);
    char* pInfo = (char*)((void* (*)(void*))(*(void***)pOwner)[0x260 / 4])(pOwner);
    ((void (*)(void*, int, int, int))(*(void***)pBody)[0x28C / 4])(pBody, *(int*)(pInfo + 0x30), 1, 1);
    pLink = *(char**)(pThis + 0x38);
    pBody = pLink != 0 ? pLink - 0x20 : 0;
    *(int*)(pBody + 4) &= ~2;
    *(float*)(*(char**)(pThis + 0x3C) + 0x14) = *(float*)(pThis + 0x7C);
    *(int*)(pThis + 0x74) = 0;
}

extern int IsActiveAndHasTarget(char* p);                       // retail 8234C548
extern char g_Unknown82BAF150[];        // retail 82BAF150 (settings block; float at +0x14)

// retail 8234C4B8 (PROVISIONAL name): true when the part is live (+0x12) and either has no body or its flags +0x28/+0x29 allow it
char sub_8234C4B8(char* pThis)
{
    if (pThis[0x12] == 0)
        return 0;
    char* pLink = *(char**)(pThis + 0x38);
    if (pLink == 0 || pLink - 0x20 == 0)
        return true;
    pLink = *(char**)(pThis + 0x38);
    if (pLink != 0 && pLink - 0x20 != 0 && pThis[0x28] != 0 && pThis[0x29] != 0)
        return true;
    pLink = *(char**)(pThis + 0x38);
    if (pLink != 0 && pLink - 0x20 != 0 && pThis[0x28] == 0)
        return true;
    return false;
}

extern char g_Unknown82BAE734[];        // retail 82BAE734 (settings block; float at +0x14)

// retail 8234BBC0 (PROVISIONAL name): true when the live part should fire: the damage ratio is under +0x24 or the owner asks
int sub_8234BBC0(char* pThis)
{
    if ((unsigned char)(pThis[0x12] != 0 && !sub_8234C4B8(pThis) && *(int*)(pThis + 0x44) != 0))
    {
        char* pLink = *(char**)(pThis + 0x38);
        char* pBody = pLink != 0 ? pLink - 0x20 : 0;
        float fMax = *(float*)(pBody + 0x198) * *(float*)(pBody + 0x194);
        float fRatio = fMax == 0.0f ? *(float*)(g_Unknown82BAE734 + 0x14) : *(float*)(pBody + 0x190) / fMax;
        if (1.0f - fRatio < *(float*)(pThis + 0x24))
            return 1;
        void* pOwner = *(void**)(pThis + 0x18);
        if ((unsigned char)((int (*)(void*))(*(void***)pOwner)[0x448 / 4])(pOwner))
            return 1;
    }
    return 0;
}

// retail 8234C5A0 (PROVISIONAL name): progress value of the part's action range (+0x3C) at the sampled time
float cVehicleDamageManager_Progress_8234C5A0(char* pThis)
{
    if (pThis[0x12] == 0)
        return *(float*)(g_Unknown82BAF150 + 0x10);
    float fResult = *(float*)(g_Unknown82BAF150 + 0x14);
    if ((unsigned char)IsActiveAndHasTarget(pThis))
    {
        char* pRange = *(char**)(pThis + 0x3C);
        float fLow = *(float*)(pRange + 0xC);
        float fHigh = *(float*)(pRange + 0x10);
        if (fHigh != fLow)
        {
            char* p = *(char**)(*(char**)(*(char**)(pThis + 0x44) + 0x24) + 0x18);
            fResult = (*(float*)(p + 0x38) - fLow) / (fHigh - fLow);
        }
    }
    return fResult;
}

// retail 8234BB48 (PROVISIONAL name): per-frame update (vtable 82096EB4 slot 31); when 8234BBC0 reports it, runs virtual
// slot 2 and plays sound 0x11 for the owner (+0x18, +0x184)
void cVehicleDamageManager_Update_8234BB48(char* pThis, float fTime)
{
    sub_8234B4E0(pThis);
    if ((unsigned char)sub_8234BBC0(pThis))
    {
        ((void (*)(void*))(*(void***)pThis)[2])(pThis);
        sub_82257E20(*(int*)(*(char**)(pThis + 0x18) + 0x184), 0x11, fTime, 0);
    }
}

extern void* g_pUnknown82D1AEE8;             // retail 82D1AEE8 (allocator object; virtual slot 4 allocates a chunk)
extern char g_Vtbl82096EF0[];                // vtable of the cloned object
extern void* sub_8234B350(void* pThis, void* pEntity, const void* pVec, float fA, float fB); // retail 8234B350 (constructor)

// retail 8234D440 (PROVISIONAL name): clone for new entities (vtable 82096EB4 slot 21)
char* cVehicleDamageManager_Clone_8234D440(char* pThis, void*** pNewEntities)
{
    void* pMem = g_pUnknown82D1AEE8;
    char* pNew = (char*)((void* (*)(void*, int, int))(*(void***)pMem)[4])(pMem, 0x50, 0x26);
    *(unsigned short*)(pNew + 4) = 0x50;
    int n40 = *(int*)(pThis + 0x40);
    sub_8234B350(pNew, **pNewEntities, pThis + 0x20, *(float*)(pThis + 0x30), *(float*)(pThis + 0x34));
    *(int*)(pNew + 0x40) = n40;
    *(char**)pNew = g_Vtbl82096EF0;
    return pNew;
}

extern char g_Unknown82BAF150[];        // retail 82BAF150 (settings block; float at +0x14)
extern void sub_8234BDC0(char* pThis);  // retail 8234BDC0, declared only

extern int IsActiveAndHasTarget(char* p);                       // retail 8234C548
extern void sub_829848E8(void* pWorld, void* pObject);          // retail 829848E8, declared only
extern char* g_pUnknown_82DE3EEC;                               // retail 82DE3EEC: the Havok world

// retail 8234B850 (PROVISIONAL name): vtable 82096EB4 slot 29; once the owner (+0x18) allows it, adds a timed action object
// (vtable 82096EF0) to the world and flags the body. Returns false only while the owner still blocks it.
bool cVehicleDamageManager_Slot29_8234B850(char* pThis, float fTime)
{
    void* pOwner = *(void**)(pThis + 0x18);
    if ((unsigned char)((int (*)(void*))(*(void***)pOwner)[0x44C / 4])(pOwner))
        return false;
    sub_8234B4E0(pThis);
    if ((unsigned char)IsActiveAndHasTarget(pThis))
    {
        char* pLink = *(char**)(pThis + 0x38);
        if ((*(unsigned char*)((pLink != 0 ? pLink - 0x20 : 0) + 0xBB) & 1) != 0)
        {
            pLink = *(char**)(pThis + 0x38);
            if ((*(int*)((pLink != 0 ? pLink - 0x20 : 0) + 4) & 2) == 0)
            {
                void* pAllocator = g_pUnknown82D1AEE8;
                char* pRange = *(char**)(pThis + 0x3C);
                float fRate = (*(float*)(pRange + 0x10) - *(float*)(pRange + 0xC)) / fTime;
                char* pNew = (char*)((void* (*)(void*, int, int))(*(void***)pAllocator)[4])(pAllocator, 0x50, 0x26);
                *(unsigned short*)(pNew + 4) = 0x50;
                pLink = *(char**)(pThis + 0x38);
                char* pBody = pLink != 0 ? pLink - 0x20 : 0;
                float f84 = *(float*)(pThis + 0x84);
                char* pVec = *(char**)(pThis + 0x3C) + 0x30;
                void* pEntity = ((void* (*)(void*))(*(void***)pBody)[0x260 / 4])(pBody);
                sub_8234B350(pNew, pEntity, pVec, fRate, f84);
                *(char**)(pNew + 0x40) = pThis + 0x70;
                *(char**)pNew = g_Vtbl82096EF0;
                *(char**)(pThis + 0x78) = pNew;
                sub_829848E8(g_pUnknown_82DE3EEC, pNew);
                char* pSettings = *(char**)(pThis + 0x3C);
                *(float*)(pThis + 0x7C) = *(float*)(pSettings + 0x14);
                *(float*)(pSettings + 0x14) = *(float*)(g_Unknown82BAF150 + 0x10);
                pLink = *(char**)(pThis + 0x38);
                pBody = pLink != 0 ? pLink - 0x20 : 0;
                ((void (*)(void*))(*(void***)pBody)[0x258 / 4])(pBody);
                pLink = *(char**)(pThis + 0x38);
                pBody = pLink != 0 ? pLink - 0x20 : 0;
                pOwner = *(void**)(pThis + 0x18);
                unsigned short nId = (unsigned short)((int (*)(void*))(*(void***)pOwner)[0x2C0 / 4])(pOwner);
                ((void (*)(void*, int, int, int))(*(void***)pBody)[0x28C / 4])(pBody, (nId << 16) | 0x18, 1, 1);
                pLink = *(char**)(pThis + 0x38);
                pBody = pLink != 0 ? pLink - 0x20 : 0;
                *(int*)(pBody + 4) |= 2;
                *(int*)(pThis + 0x74) = 2;
            }
        }
    }
    return true;
}

// retail 8234C058 (PROVISIONAL name): vtable 82096EB4 slot 22; acts once fTime reaches the threshold
void cVehicleDamageManager_TimeCheck_8234C058(char* pThis, float fTime)
{
    if (fTime < *(float*)(g_Unknown82BAF150 + 0x14))
        return;
    sub_8234BDC0(pThis);
}

// retail 82348B90 (PROVISIONAL name): vtable 82096EB4 slot 6; stores the owner and resets the sub-object at +8
void cVehicleDamageManager_Attach_82348B90(char* pThis, void* pOwner)
{
    *(void**)(pThis + 4) = pOwner;
    pThis[0xD8] = 0;
    char* pSub = pThis + 8;
    ((void (*)(void*))(*(void***)pSub)[1])(pSub);
}

// retail 829D9F70 (PROVISIONAL name; vtable 82096F80 slot 8): clone for a single new entity.
char* cVehicleDamageManager_Clone_829D9F70(char* pThis, const int* pNewEntities, const int* pNewPhantoms)
{
    if (pNewEntities[1] != 1 || pNewPhantoms[1] != 0)
        return 0;
    void* pMem = g_pUnknown82D1AEE8;
    char* pNew = (char*)((void* (*)(void*, int, int))(*(void***)pMem)[4])(pMem, 0x40, 0x26);
    *(unsigned short*)(pNew + 4) = 0x40;
    char* p = (char*)sub_8234B350(pNew, **(void***)pNewEntities, pThis + 0x20, *(float*)(pThis + 0x30), *(float*)(pThis + 0x34));
    p[0x38] = pThis[0x38];
    *(int*)(p + 0x10) = *(int*)(pThis + 0x10);
    return p;
}

extern unsigned g_uDamagePoolSize_82BD3004;
extern unsigned g_uDamagePoolUsed_82BD3008;
extern unsigned g_uDamagePoolNext_82BD300C;
extern void** g_ppDamagePool_82BD3014;
extern "C" void* vtbl_82096F0C[];

// retail 8234E768: PROVISIONAL name; takes the next entry from the damage-entry ring pool and default-initialises it.
void* cVehicleDamageManager_PoolAlloc_8234E768()
{
    if (g_uDamagePoolSize_82BD3004 <= g_uDamagePoolUsed_82BD3008)
        return 0;
    char* p = (char*)g_ppDamagePool_82BD3014[g_uDamagePoolNext_82BD300C];
    if (p != 0)
    {
        p[0x11] = (char)0xFF;
        *(float*)(p + 8) = 0.01f;
        *(int*)(p + 4) = 0;
        *(int*)(p + 0xC) = 0;
        p[0x10] = 0;
        p[0x12] = 0;
        p[0x14] = 0x62;
        *(int*)(p + 0x18) = 0;
        *(void**)p = vtbl_82096F0C;
        *(int*)(p + 0x1C) = 0;
    }
    g_ppDamagePool_82BD3014[g_uDamagePoolNext_82BD300C] = 0;
    g_uDamagePoolNext_82BD300C++;
    if (g_uDamagePoolSize_82BD3004 <= g_uDamagePoolNext_82BD300C)
        g_uDamagePoolNext_82BD300C = 0;
    g_uDamagePoolUsed_82BD3008++;
    return p;
}


// retail 8234DE30: PROVISIONAL name; selects the entry with the given id and flags those that conflict with it.
void cVehicleDamageManager_Select_8234DE30(char* pThis, int nId)
{
    char nIndex = 0;
    char*** ppBegin = (char***)(pThis + 8);
    char*** ppEnd = ppBegin + *(unsigned char*)(pThis + 0x108);
    char*** ppFound = ppBegin;
    while (ppFound != ppEnd && *(int*)(**ppFound + 0x40) != nId)
    {
        ++ppFound;
        ++nIndex;
    }
    if (ppFound == ppEnd)
        return;
    *(pThis + 0x109) = nIndex;
    for (char*** ppSlot = ppBegin; ppSlot != ppEnd; ++ppSlot)
    {
        char** pEntry = *ppSlot;
        if (!sub_8234E300(*(int*)(*(char**)(pThis + 4) + 0x170), *(unsigned char*)(*pEntry + 0x114),
                          *(unsigned char*)(**ppFound + 0x114)))
            *((char*)pEntry + 0xE) = 1;
    }
}

// retail 82348680: PROVISIONAL name; point-versus-box test with 0.2 tolerance, also returning the distance to the box centre.
bool cVehicleDamageManager_PointNearBox_82348680(const float* pPoint, float fUnused, const float* pBox, float* pDistance)
{
    float fX = pPoint[0] - (pBox[4] + pBox[0]) * 0.5f;
    float fY = pPoint[1] - (pBox[5] + pBox[1]) * 0.5f;
    float fZ = pPoint[2] - (pBox[6] + pBox[2]) * 0.5f;
    *pDistance = sqrtf(fX * fX + fY * fY + fZ * fZ);
    if (*pDistance <= 0.2f)
        return true;
    float fSqr = 0.0f;
    for (int i = 0; i < 3; i++)
    {
        float f = pPoint[i];
        if (f < pBox[i])
            fSqr += (f - pBox[i]) * (f - pBox[i]);
        else if (f > pBox[i + 4])
            fSqr += (f - pBox[i + 4]) * (f - pBox[i + 4]);
    }
    return fSqr <= 0.040000003f;
}

extern char g_aPool_82BF3660[]; // retail 82BF3660

// retail 8234ED20 - PROVISIONAL name: as 8234EC58, from the 82BF3660 pool.
int VehicleDamageManager_AllocEntryE_8234ED20(char* pUnusedPool)
{
    char* pPool = g_aPool_82BF3660;
    char* pEntry = 0;
    if (*reinterpret_cast<unsigned int*>(pPool + 8) < *reinterpret_cast<unsigned int*>(pPool + 4))
    {
        int* pSlots = *reinterpret_cast<int**>(pPool + 0x14);
        unsigned int nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        char* pFree = reinterpret_cast<char*>(pSlots[nCursor]);
        if (pFree)
        {
            pFree[0x11] = static_cast<char>(0xFF);
            *reinterpret_cast<float*>(pFree + 8) = g_f82070478;
            *reinterpret_cast<int*>(pFree + 4) = 0;
            *reinterpret_cast<int*>(pFree + 0xC) = 0;
            pFree[0x10] = 0;
            pFree[0x12] = 0;
            *reinterpret_cast<char**>(pFree) = g_Vtbl_82074DC4;
            pFree[0x14] = 0x62;
            *reinterpret_cast<int*>(pFree + 0x18) = 0;
            pEntry = pFree;
            pSlots = *reinterpret_cast<int**>(pPool + 0x14);
            nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        }
        pSlots[nCursor] = 0;
        nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC) + 1;
        *reinterpret_cast<unsigned int*>(pPool + 0xC) = nCursor;
        if (nCursor >= *reinterpret_cast<unsigned int*>(pPool + 4))
            *reinterpret_cast<unsigned int*>(pPool + 0xC) = 0;
        *reinterpret_cast<unsigned int*>(pPool + 8) += 1;
    }
    return reinterpret_cast<int>(pEntry);
}

extern char g_Vtbl82096EE0[];           // retail 82096EE0
extern char g_Vtbl82096F54[];           // retail 82096F54
extern char g_Vtbl82096F5C[];           // retail 82096F5C
extern char g_Vtbl82096FF0[];           // retail 82096FF0
extern char g_Vtbl820B3B84[];           // retail 820B3B84
extern char g_Vtbl8207B734_Damage[];    // retail 8207B734

// retail 8234C078 (PROVISIONAL name): base constructor of a component entry
char* sub_8234C078(char* pThis)
{
    *(float*)(pThis + 8) = g_f82070478;
    *(int*)(pThis + 4) = 0;
    pThis[0x11] = (char)0xFF;
    *(int*)(pThis + 0xC) = 0;
    pThis[0x10] = 0;
    pThis[0x12] = 0;
    pThis[0x14] = 0x62;
    *(int*)(pThis + 0x18) = 0;
    *(char**)(pThis + 0x1C) = g_Vtbl820B3B84;
    *(char**)(pThis + 0x20) = g_Vtbl82096FF0;
    *(char**)pThis = g_Vtbl82096EE0;
    *(char**)(pThis + 0x1C) = g_Vtbl82096F54;
    *(char**)(pThis + 0x20) = g_Vtbl82096F5C;
    *(float*)(pThis + 0x24) = *(float*)(g_Unknown82BAF150 + 0x14);
    pThis[0x28] = 1;
    pThis[0x29] = 0;
    *(int*)(pThis + 0x38) = 0;
    *(char**)(pThis + 0x2C) = g_Vtbl8207B734_Damage;
    *(int*)(pThis + 0x3C) = 0;
    *(int*)(pThis + 0x40) = 0;
    *(int*)(pThis + 0x44) = 0;
    float f = *(float*)(g_Unknown82BAF150 + 0x10);
    *(float*)(pThis + 0x50) = f;
    *(float*)(pThis + 0x58) = f;
    *(float*)(pThis + 0x54) = f;
    f = *(float*)(g_Unknown82BAF150 + 0x10);
    *(float*)(pThis + 0x60) = f;
    *(float*)(pThis + 0x68) = f;
    *(float*)(pThis + 0x64) = f;
    return pThis;
}

extern char g_aPool_82C03680[];         // retail 82C03680

// retail 8234D5F8 (PROVISIONAL name): takes a 16-byte entry from the 82C03680 pool, fills it and appends it (count +0x108)
void VehicleDamageManager_AddEntry_8234D5F8(char* pThis, unsigned char n4, int n5, unsigned char n6, float f, int n8, unsigned char n9)
{
    char* pPool = g_aPool_82C03680;
    char* pEntry = 0;
    if (*reinterpret_cast<unsigned int*>(pPool + 8) < *reinterpret_cast<unsigned int*>(pPool + 4))
    {
        unsigned int nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        int* pSlots = *reinterpret_cast<int**>(pPool + 0x14);
        char* pFree = reinterpret_cast<char*>(pSlots[nCursor]);
        if (pFree)
        {
            *(int*)pFree = 0;
            *(int*)(pFree + 8) = 0;
            pFree[0xC] = 0;
            pFree[0xE] = 0;
            *(float*)(pFree + 4) = g_f82070478;
            pFree[0xD] = (char)0xFF;
            pEntry = pFree;
            pSlots = *reinterpret_cast<int**>(pPool + 0x14);
            nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC);
        }
        pSlots[nCursor] = 0;
        nCursor = *reinterpret_cast<unsigned int*>(pPool + 0xC) + 1;
        *reinterpret_cast<unsigned int*>(pPool + 0xC) = nCursor;
        if (nCursor >= *reinterpret_cast<unsigned int*>(pPool + 4))
            *reinterpret_cast<unsigned int*>(pPool + 0xC) = 0;
        *reinterpret_cast<unsigned int*>(pPool + 8) += 1;
    }
    *(float*)(pEntry + 4) = f;
    pEntry[0xD] = n4;
    *(int*)pEntry = n5;
    pEntry[0xE] = n6;
    *(int*)(pEntry + 8) = n8;
    pEntry[0xC] = n9;
    reinterpret_cast<char**>(pThis)[(unsigned char)pThis[0x108] + 2] = pEntry;
    pThis[0x108] = pThis[0x108] + 1;
}

extern void* sub_8298BDB8(void* pMem);                          // retail 8298BDB8 (constructor)
extern void* sub_8298C970(void* pMem, void* pObject, void* pWorld); // retail 8298C970 (constructor)
extern char g_Vtbl820E5958[];           // retail 820E5958

// retail 8234C370 (PROVISIONAL name): initialises a component entry from its parameter block and creates its two Havok objects
void sub_8234C370(char* pThis, float* pParams, int nKind, int nOwner)
{
    void* pAllocator = g_pUnknown82D1AEE8;
    *(int*)(pThis + 0x18) = nOwner;
    pThis[0x14] = (char)nKind;
    char* pMem = (char*)((void* (*)(void*, int, int))(*(void***)pAllocator)[4])(pAllocator, 0x90, 0x29);
    *(unsigned short*)(pMem + 4) = 0x90;
    char* pRange = (char*)sub_8298BDB8(pMem);
    *(char**)(pThis + 0x3C) = pRange;
    pAllocator = g_pUnknown82D1AEE8;
    *(float*)(pRange + 0xC) = *(float*)(g_Unknown82BAF150 + 0x10);
    *(float*)(*(char**)(pThis + 0x3C) + 0x10) = *(float*)(g_Unknown82BAF150 + 0x10);
    pMem = (char*)((void* (*)(void*, int, int))(*(void***)pAllocator)[4])(pAllocator, 0x20, 0x29);
    *(unsigned short*)(pMem + 4) = 0x20;
    char* pAction = (char*)sub_8298C970(pMem, *(void**)(pThis + 0x3C), g_pUnknown_82DE3EEC);
    *(char**)(pThis + 0x40) = pAction;
    *(float*)(pAction + 0x14) = *(float*)(g_Unknown82BAF150 + 0x10);
    *(*(char**)(pThis + 0x40) + 0x19) = 1;
    *(char**)(*(char**)(pThis + 0x40) + 0x1C) = pThis + 0x1C;
    float fValue = pParams[0];
    float fScale = *(float*)(g_Unknown82BAF150 + 0x10);
    if (fValue > fScale)
        fScale = *(float*)(g_Unknown82BAF150 + 0x14) / fValue;
    *(float*)(pThis + 8) = fScale;
    *(float*)(pThis + 0x24) = pParams[1] * fScale;
    *(__vector4*)(pThis + 0x50) = *(__vector4*)(pParams + 4);
    *(__vector4*)(pThis + 0x60) = *(__vector4*)(pParams + 8);
    *(float*)(*(char**)(pThis + 0x3C) + 0xC) = *(float*)(g_Unknown82BAF150 + 0x10);
    *(float*)(*(char**)(pThis + 0x3C) + 0x10) = pParams[14];
    *(float*)(*(char**)(pThis + 0x3C) + 0x14) = pParams[13];
    *(float*)(*(char**)(pThis + 0x40) + 0x14) = pParams[12];
}

// drops one reference of a Havok object (deletes it at zero; objects without a size are not counted)
static __forceinline void ReleaseHavok_Damage(char* pObj)
{
    if (*(unsigned short*)(pObj + 4) != 0)
    {
        short n = (short)(*(unsigned short*)(pObj + 6) - 1);
        *(short*)(pObj + 6) = n;
        if (n == 0)
            ((void (*)(void*, int))(*(void***)pObj)[0])(pObj, 1);
    }
}

// retail 8234C238 (PROVISIONAL name): releases the component's Havok objects (+0x44, +0x40, +0x3C)
void cVehicleDamageManager_Release_8234C238(char* pThis)
{
    char* pObj = *(char**)(pThis + 0x44);
    if (pObj != 0)
    {
        ReleaseHavok_Damage(pObj);
        *(char**)(pThis + 0x44) = 0;
    }
    pObj = *(char**)(pThis + 0x40);
    if (*(unsigned short*)(pObj + 6) == 2)
        ReleaseHavok_Damage(pObj);
    ReleaseHavok_Damage(*(char**)(pThis + 0x3C));
    ReleaseHavok_Damage(*(char**)(pThis + 0x40));
}

// retail 8234C1B8 (PROVISIONAL name): component entry destructor body (unlinks the list node at +0x2C)
void sub_8234C1B8(char* pThis)
{
    *(char**)pThis = g_Vtbl82096EE0;
    *(char**)(pThis + 0x1C) = g_Vtbl82096F54;
    *(char**)(pThis + 0x20) = g_Vtbl82096F5C;
    char** pNode = (char**)(pThis + 0x2C);
    bool bLinked = pNode[3] != 0;
    pNode[0] = g_Vtbl8207B734_Damage;
    if (bLinked)
    {
        *(char**)(pNode[2] + 4) = pNode[1];
        *(char**)(pNode[1] + 8) = pNode[2];
    }
    pNode[0] = g_Vtbl820E5958;
    *(char**)(pThis + 0x20) = g_Vtbl82096FF0;
    *(char**)(pThis + 0x1C) = g_Vtbl820B3B84;
}

// retail 8234D578 (PROVISIONAL name): returns every appended entry (count +0x108) to the 82C03680 pool
void VehicleDamageManager_ReleaseEntries_8234D578(char* pThis)
{
    char** pIt = (char**)(pThis + 8);
    char** pEnd = (char**)pThis + ((unsigned char)pThis[0x108] + 2);
    for (; pIt != pEnd; ++pIt)
    {
        char* pPool = g_aPool_82C03680;
        unsigned int nFree = *(unsigned int*)(pPool + 0x10);
        (*(char***)(pPool + 0x14))[nFree] = *pIt;
        nFree = *(unsigned int*)(pPool + 0x10) + 1;
        *(unsigned int*)(pPool + 0x10) = nFree;
        *(unsigned int*)(pPool + 8) -= 1;
        if (nFree >= *(unsigned int*)(pPool + 4))
            *(unsigned int*)(pPool + 0x10) = 0;
    }
    pThis[0x108] = 0;
}

extern unsigned char g_u82DE3F54;       // retail 82DE3F54
extern void* sub_8234DEF0(char* pThis, int nPiece);              // retail 8234DEF0, declared only

// retail 8234D860 (PROVISIONAL name): detaches every appended piece except the excluded one (+0x109), then notifies
char VehicleDamageManager_DetachAll_8234D860(char* pThis, char* pInfo)
{
    char bResult = 0;
    char bAny = 0;
    for (unsigned char i = 0; i < (unsigned char)pThis[0x108]; ++i)
    {
        char* pEntry = reinterpret_cast<char**>(pThis)[i + 2];
        if (i != (unsigned char)pThis[0x109] && pEntry[0xE] == 0)
        {
            char* pPiece = *(char**)pEntry;
            bAny = 1;
            g_u82DE3F54 = pPiece[0x114];
            void* pObject = sub_8234DEF0(pThis, *(int*)(pPiece + 0x40));
            g_u82DE3F54 = 0;
            if (pInfo != 0 && pObject != 0)
                ((cGameBase*)pObject)->Unknown823967C0(pInfo);
            pEntry[0xE] = 1;
        }
    }
    if (bAny)
    {
        ((void (*)(void*))(*(void***)pThis)[0x10 / 4])(pThis);
        ((void (*)(void*))(*(void***)pThis)[0x14 / 4])(pThis);
    }
    else if (*(*(char**)(*(char**)(pThis + 4) + 0x98) + 0x29B) != 0)
        bResult = 1;
    if (pInfo != 0)
        (*(cGameBase**)(pThis + 4))->Unknown823967C0(pInfo);
    pThis[0x10A] = 1;
    return bResult;
}

// retail 8234BA80 (PROVISIONAL name): timed-action callback on the listener at +0x70; fires slot 6 / 7 when the progress
// passes the half way point in the matching direction (state +4 of the listener: 1 = opening, 2 = closing)
bool cVehicleDamageManager_OnAction_8234BA80(char* pListener)
{
    char* pThis = pListener - 0x70;
    float fValue = *(float*)(g_Unknown82BAF150 + 0x10);
    char* pRef = *(char**)(pThis + 0x44);
    if (pRef != 0)
    {
        char* pNode = *(char**)(pRef + 0x24);
        if (pNode != 0)
            fValue = *(float*)(*(char**)(pNode + 0x18) + 0x10);
    }
    if (fabsf(fValue) > g_f82070478)
    {
        float fProgress = cVehicleDamageManager_Progress_8234C5A0(pThis);
        int nState = *(int*)(pListener + 4);
        if (nState == 1)
        {
            if (fProgress > 0.5f)
                ((void (*)(void*, float))(*(void***)pThis)[0x18 / 4])(pThis, fValue);
        }
        else if (nState == 2)
        {
            if (fProgress < 0.5f)
                ((void (*)(void*, float))(*(void***)pThis)[0x1C / 4])(pThis, fValue);
        }
    }
    return true;
}

extern int g_i82DE2708;                 // retail 82DE2708 (active player index)

// retail 82348AD0 (PROVISIONAL name): sets bit 3 of the flags (+0x5D) of the glass object of the piece on the current
// player's render slot and flags that slot set dirty (+0x6B8)
void sub_82348AD0(char* pEntry, int nSet, bool bFlag)
{
    unsigned char nPiece = *(unsigned char*)(*(char**)pEntry + 0x114);
    int nPlayer = g_i82DE2708;
    char* pSet = (char*)nSet;
    bool bHas = false;
    if (pSet != 0)
    {
        char* pSlot = pSet + nPlayer * 0x340;
        unsigned nFirst = *(unsigned char*)(pSlot + 0x330);
        bHas = nPiece >= nFirst && (int)(nPiece - nFirst) < *(unsigned char*)(pSlot + 0x331);
    }
    if (bHas)
    {
        char* pSlot = pSet + nPlayer * 0x340;
        unsigned nFirst = *(unsigned char*)(pSlot + 0x330);
        pSlot += 0x10;
        unsigned nIndex = nPiece - nFirst;
        char* pObj = 0;
        if (nIndex < *(unsigned char*)(pSlot + 0x321))
            pObj = *(char**)(pSlot + (nIndex + 0x38) * 4);
        *(unsigned char*)(pObj + 0x5D) = (unsigned char)((*(unsigned char*)(pObj + 0x5D) & 0xF7) | (bFlag << 3));
        *(int*)(pSet + 0x6B8) |= 0x40000;
    }
}

// retail 8234A2F8 (PROVISIONAL name): takes over the pieces of pOther that match this manager's glass entries (+0x214,
// count +0x31A) and moves pOther's attached object list (+0x48C) to this manager's vehicle
void sub_8234A2F8(char* pThis, char* pOther)
{
    char* pPieces = pOther + 0x524;
    char** pIt = (char**)(pThis + 0x214);
    char** pEnd = (char**)pThis + ((unsigned char)pThis[0x31A] + 0x85);
    for (; pIt != pEnd; ++pIt)
    {
        char* pSlot = *pIt;
        unsigned char nPiece = pSlot[0x11];
        if (nPiece < (unsigned char)pPieces[0x108])
        {
            char* pEntry = ((char**)pPieces)[nPiece + 2];
            if (pEntry != 0 && pEntry[0xE] == 0)
            {
                pSlot[0x12] = 0;
                sub_82348AD0(*pIt + 4, *(int*)(*(char**)(pThis + 4) + 0x170), true);
                pSlot = *pIt;
                if (pSlot[0x10] != 0)
                {
                    for (unsigned char i = 0; i < (unsigned char)(*pIt)[0x10]; ++i)
                    {
                        char* pSource = (*(char***)(pEntry + 8))[i];
                        char* pTarget = (*(char***)(*pIt + 0xC))[i];
                        pTarget[9] = pSource[9];
                        sub_82348138(pThis + 8, (*(char***)(*pIt + 0xC))[i], 1);
                    }
                }
            }
        }
    }
    char* pSource = pOther != 0 ? pOther + 0x48C : 0;
    char* pNode = *(char**)(pSource + 4);
    char* pDest = *(char**)(pThis + 4) + 0x48C;
    while (pNode != 0)
    {
        char* pCurrent = pNode;
        pNode = *(char**)(pNode + 0x604);
        if (*(char**)(pDest + 4) != 0)
            *(char**)(*(char**)(pDest + 4) + 0x608) = pCurrent;
        *(char**)(pCurrent + 0x608) = 0;
        *(char**)(pCurrent + 0x604) = *(char**)(pDest + 4);
        *(char**)(pDest + 4) = pCurrent;
        *(char**)(pCurrent + 0x60C) = pDest;
        ((void (*)(void*, void*))(*(void***)pSource)[2])(pSource, pCurrent);
        ((void (*)(void*, void*))(*(void***)pDest)[1])(pDest, pCurrent);
    }
    *(char**)(pSource + 4) = 0;
}

// retail 8234C630 (PROVISIONAL name): fires virtual slot 3 with 1 while the live part is attached
void cVehicleDamageManager_Fire_8234C630(char* pThis)
{
    if ((unsigned char)(pThis[0x12] != 0 && !sub_8234C4B8(pThis) && *(int*)(pThis + 0x44) != 0))
        ((void (*)(void*, int))(*(void***)pThis)[3])(pThis, 1);
}

// retail 8234C6A8 (PROVISIONAL name): listener (+0x1C) callback, forwards to slot 3 with 1
void cVehicleDamageManager_OnAdded_8234C6A8(char* pListener)
{
    char* pThis = pListener - 0x1C;
    ((void (*)(void*, int))(*(void***)pThis)[3])(pThis, 1);
}

// retail 8234C6C0 (PROVISIONAL name): listener (+0x20) callback, forwards to slot 3 with 0
void cVehicleDamageManager_OnRemoved_8234C6C0(char* pListener)
{
    char* pThis = pListener - 0x20;
    ((void (*)(void*, int))(*(void***)pThis)[3])(pThis, 0);
}

// retail 8234DDC8 (PROVISIONAL name): when no piece is excluded (+0x109 == 0xFF), excludes the first piece of id 0
void VehicleDamageManager_PickExcluded_8234DDC8(char* pThis)
{
    if ((unsigned char)pThis[0x109] != 0xFF)
        return;
    char** pIt = (char**)(pThis + 8);
    char** pEnd = (char**)pThis + ((unsigned char)pThis[0x108] + 2);
    for (unsigned char i = 0; pIt != pEnd; ++pIt, ++i)
    {
        if (*(*(char**)*pIt + 0x114) == 0)
        {
            pThis[0x109] = i;
            return;
        }
    }
}

extern void sub_8298B2B8(void* pObject, void* pListener);       // retail 8298B2B8, declared only
extern void sub_82980870(void* pResult, void* pWorld, void* pObject); // retail 82980870 (removes pObject from the world)

// unlinks the list node at +0x2C of a component entry
static __forceinline void UnlinkNode_Damage(char* pThis)
{
    char** pNode = (char**)(pThis + 0x2C);
    if (pNode[3] != 0)
    {
        *(char**)(pNode[2] + 4) = pNode[1];
        *(char**)(pNode[1] + 8) = pNode[2];
    }
    pNode[3] = 0;
}

// retail 8234D2F8 (PROVISIONAL name): detaches the live part from its body and hands the body back to the activity manager
void cVehicleDamageManager_Detach_8234D2F8(char* pThis)
{
    char* pLink = *(char**)(pThis + 0x38);
    if (pLink == 0 || pLink - 0x20 == 0)
        return;
    char* pBody = pLink != 0 ? pLink - 0x20 : 0;
    void* pOwner = *(void**)(pThis + 0x18);
    sub_8234A2F8((char*)((void* (*)(void*))(*(void***)pOwner)[0x4D8 / 4])(pOwner), pBody);
    pLink = *(char**)(pThis + 0x38);
    pBody = pLink != 0 ? pLink - 0x20 : 0;
    Activity::cActivityManager::RetActivityManager().Unknown82131278(pBody);
    UnlinkNode_Damage(pThis);
    pThis[0x12] = 0;
}

// retail 8234C6D8 (PROVISIONAL name): releases the body to the world (optionally re-adding it) and drops the constraint
void cVehicleDamageManager_Drop_8234C6D8(char* pThis, char bNotify)
{
    char* pLink = *(char**)(pThis + 0x38);
    if (pLink != 0 && pLink - 0x20 != 0)
    {
        char* pFirst = pLink != 0 ? pLink - 0x20 : 0;
        char* pBody = pLink != 0 ? pLink - 0x20 : 0;
        unsigned char nState = (unsigned char)((int (*)(void*))(*(void***)pFirst)[0x2BC / 4])(pFirst);
        ((void (*)(void*, int, int, int))(*(void***)pBody)[0x28C / 4])(pBody, nState, 1, 1);
        pLink = *(char**)(pThis + 0x38);
        ((cNonGameBase*)(pLink != 0 ? pLink - 0x20 : 0))->SetOwner(0);
        pLink = *(char**)(pThis + 0x38);
        pBody = pLink != 0 ? pLink - 0x20 : 0;
        *(int*)(pBody + 0xE0) = 3;
        if (bNotify != 0)
        {
            pLink = *(char**)(pThis + 0x38);
            pBody = pLink != 0 ? pLink - 0x20 : 0;
            if (((void* (*)(void*))(*(void***)pBody)[0x260 / 4])(pBody) != 0)
            {
                char* pListener = pThis != 0 ? pThis + 0x20 : 0;
                pLink = *(char**)(pThis + 0x38);
                pBody = pLink != 0 ? pLink - 0x20 : 0;
                sub_8298B2B8(((void* (*)(void*))(*(void***)pBody)[0x260 / 4])(pBody), pListener);
            }
        }
        UnlinkNode_Damage(pThis);
    }
    char* pAction = *(char**)(pThis + 0x44);
    pThis[0x29] = 1;
    if (pAction != 0)
    {
        int aResult[4];
        sub_82980870(aResult, g_pUnknown_82DE3EEC, pAction);
        ReleaseHavok_Damage(*(char**)(pThis + 0x44));
        *(char**)(pThis + 0x44) = 0;
    }
}

struct sPieceStats_Damage
{
    double m_Data[10];
};
extern void sub_82297678(sPieceStats_Damage* pStats);            // retail 82297678 (constructor)

// retail 8234DB38 (PROVISIONAL name): recomputes the vehicle's health from the pieces still attached
void VehicleDamageManager_UpdateHealth_8234DB38(char* pThis)
{
    char bPerPiece = *(*(char**)(*(char**)(pThis + 4) + 0x98) + 0x29A);
    float fSum = *(float*)(g_Unknown82BAF150 + 0x10);
    float fMax = fSum;
    sPieceStats_Damage stats;
    sub_82297678(&stats);
    char** pIt = (char**)(pThis + 8);
    char** pEnd = (char**)pThis + ((unsigned char)pThis[0x108] + 2);
    unsigned char i = 0;
    if (!bPerPiece && pIt != pEnd)
    {
        stats = *(sPieceStats_Damage*)(*(char**)*pIt + 0x50);
        fMax = *(float*)&stats;
    }
    for (; pIt != pEnd; ++pIt)
    {
        char* pEntry = *pIt;
        unsigned char bRemoved = pEntry[0xE];
        (*(char**)(pThis + 4) + i)[0x37B] = bRemoved == 0;
        ++i;
        sub_82348AD0(*pIt, *(int*)(*(char**)(pThis + 4) + 0x170), bRemoved == 0);
        stats = *(sPieceStats_Damage*)(*(char**)*pIt + 0x50);
        if (bPerPiece)
            fMax += *(float*)&stats;
        fSum += bRemoved ? *(float*)(g_Unknown82BAF150 + 0x10) : *(float*)&stats;
    }
    void* pVehicle = *(void**)(pThis + 4);
    float fHealth = ((float (*)(void*))(*(void***)pVehicle)[0x16C / 4])(pVehicle) * (fSum / fMax);
    if (fHealth < 1.0f)
        fHealth = 1.0f;
    pVehicle = *(void**)(pThis + 4);
    ((void (*)(void*, float))(*(void***)pVehicle)[0x34C / 4])(pVehicle, fHealth);
}

// retail 8234D980 (PROVISIONAL name): detaches the pieces hanging off the excluded piece (+0x109)
char VehicleDamageManager_DetachChildren_8234D980(char* pThis, char* pInfo)
{
    char bResult = 0;
    char* pSet = *(char**)(*(char**)(*(char**)(pThis + 4) + 0x170) + g_i82DE2708 * 0x340 + 0x320);
    char* pRoot = *(char**)reinterpret_cast<char**>(pThis)[(unsigned char)pThis[0x109] + 2];
    int nId = *(int*)(pRoot + 0x40);
    char* pNode = 0;
    for (unsigned short n = 0; n < *(unsigned*)(pSet + 0x20); ++n)
    {
        char* pCandidate = *(char**)(pSet + 0x24) + n * 0x70;
        if (nId == *(int*)(pCandidate + 0x64))
        {
            pNode = pCandidate;
            break;
        }
    }
    char bAny = 0;
    for (unsigned char nChild = pNode[0x6A]; nChild != 0xFF;)
    {
        char* pChild = *(char**)(pSet + 0x24) + nChild * 0x70;
        if (pChild[0x6C] == 0)
        {
            for (unsigned char i = 0; i < (unsigned char)pThis[0x108]; ++i)
            {
                char* pEntry = reinterpret_cast<char**>(pThis)[i + 2];
                char* pPiece = *(char**)pEntry;
                if (nChild == (unsigned char)pPiece[0x114] && i != (unsigned char)pThis[0x109] && pEntry[0xE] == 0)
                {
                    bAny = 1;
                    g_u82DE3F54 = pPiece[0x114];
                    void* pObject = sub_8234DEF0(pThis, *(int*)(pPiece + 0x40));
                    g_u82DE3F54 = 0;
                    if (pInfo != 0 && pObject != 0)
                        ((cGameBase*)pObject)->Unknown823967C0(pInfo);
                    pEntry[0xE] = 1;
                }
            }
        }
        nChild = pChild[0x6B];
    }
    if (bAny || *(*(char**)(*(char**)(pThis + 4) + 0x98) + 0x29B) != 0)
        bResult = 1;
    if (pInfo != 0)
        (*(cGameBase**)(pThis + 4))->Unknown823967C0(pInfo);
    pThis[0x10A] = 1;
    return bResult;
}

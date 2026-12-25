#include "gameobjectmanager/cManagerBase.h"
#include "gameobjectmanager/cNonGameBase.h"

// cCharacterManager (z:\rtw\depts\prog\libraries\shared\character\cCharacterManager.cpp) - raw-offset functional pass.

extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine);
extern void* sub_82297498(void* pThis, int nArg);          // GOM::cMemoryBlockList::cMemoryBlockList
extern void sub_825F52B8(void* pVec, void* pValue);        // Fun_Runtime::cVector<...>::push_back
extern void sub_82297560(void* pList, int nArg, int nMode); // GOM::cMemoryBlockList::Init
extern char Glob_82089458[];   // retail 82089458 (source file path string)
extern char* g_pUnknown82E52ACC;
extern char* g_pUnknown82E5253C;

extern void sub_82392140(void* pObj);   // retail 82392140 (cNonGameBase::Unknown82392140)
extern void sub_8239B2E0(void* pThis);  // retail 8239B2E0 (cLimboListManager::DestroyLimboObjects, base of cCharacterManager)

// retail 82299740 - PROVISIONAL name: despawns every character in the list at +0x10..+0x14 (the callee removes each entry; the loop re-reads the vector every pass), then flushes the limbo list.
void AI_cCharacterManager_DestroyAll_82299740(char* pThis)
{
    if (*(int*)(pThis + 0x14) != *(int*)(pThis + 0x10))
    {
        do
        {
            char* pChar = **(char***)(pThis + 0x10);
            char* pTarget = pChar; // the object itself when it has no link at +0x141C
            int nLink = *(int*)(pChar + 0x141C);
            if (nLink != 0 && nLink - 0x20 != 0)
                pTarget = (char*)(nLink - 0x20);
            sub_82392140(pTarget);
        } while (*(int*)(pThis + 0x14) != *(int*)(pThis + 0x10));
    }
    sub_8239B2E0(pThis);
}

// retail 82299B18 - PROVISIONAL name: create the two memory block lists (sizes at +0x3D18 / +0x3D1C) and init them
void AI_cCharacterManager_InitMemoryLists_82299B18(char* pThis)
{
    void* pList = sub_82381650(0xC, 3, Glob_82089458, 0x126);
    void* pStored = 0;
    if (pList != 0)
        pStored = sub_82297498(pList, *(int*)(pThis + 0x3D18));
    sub_825F52B8(pThis + 0x34, &pStored);
    sub_82297560(**(void***)(pThis + 0x38), *(int*)(g_pUnknown82E52ACC + 8), 3);
    pList = sub_82381650(0xC, 3, Glob_82089458, 0x12D);
    pStored = 0;
    if (pList != 0)
        pStored = sub_82297498(pList, *(int*)(pThis + 0x3D1C));
    sub_825F52B8(pThis + 0x34, &pStored);
    sub_82297560(*(void**)(*(char**)(pThis + 0x38) + 4), *(int*)(g_pUnknown82E5253C + 8), 3);
}

extern float g_f82072F40;                                   // retail 82072F40 (2.0f)
void AI_cCharacterManager_UpdatePass2_8229A600(char* pThis, float fTime, float fDouble); // retail 8229A600 (defined below)
void AI_cCharacterManager_UpdatePass3_8229AB58(char* pThis, float fTime, float fDouble); // retail 8229AB58 (defined below)
extern void sub_8229A738(void* pThis, float fTime, float fDouble); // retail 8229A738

void AI_cCharacterManager_UpdatePass1_8229A498(char* pThis, float fTime, float fDouble); // retail 8229A498 (defined below)
char AI_cCharacterManager_CanUpdate_8229AA28(char* pChar, char bArg);          // retail 8229AA28 (defined below)
extern void sub_822A0C30(void* pChar, float fTime);                // retail 822A0C30

// retail 82299C00 - PROVISIONAL name: per-frame character update; characters whose +0x234A byte matches +0x3D16 of the manager get the doubled time.
void AI_cCharacterManager_TickCharacters_82299C00(char* pThis, float fTime)
{
    float fDouble = fTime * g_f82072F40;
    AI_cCharacterManager_UpdatePass1_8229A498(pThis, fTime, fDouble);
    int* pIt = *(int**)(pThis + 0x10);
    if (*(int**)(pThis + 0x14) != pIt)
    {
        do
        {
            char* pChar = (char*)*pIt;
            if ((*(unsigned char*)(pChar + 0x234D) & 0x80) != 0)
            {
                if (AI_cCharacterManager_CanUpdate_8229AA28(pChar, 1) != 0)
                {
                    if (*(unsigned char*)(pChar + 0x234A) == *(unsigned char*)(pThis + 0x3D16))
                        sub_822A0C30(pChar, fDouble);
                }
                else
                    sub_822A0C30(pChar, fTime);
            }
            else
                sub_822A0C30(pChar, fTime);
            pIt++;
        } while (*(int**)(pThis + 0x14) != pIt);
    }
}

// retail 82299CE0 - PROVISIONAL name: tick that runs the three character update passes with the time and its double.
void AI_cCharacterManager_Tick_82299CE0(char* pThis, float fTime)
{
    float fDouble = fTime * g_f82072F40;
    AI_cCharacterManager_UpdatePass2_8229A600(pThis, fTime, fDouble);
    AI_cCharacterManager_UpdatePass3_8229AB58(pThis, fTime, fDouble);
    sub_8229A738(pThis, fTime, fDouble);
}

// retail 8229A128 - PROVISIONAL name (RegisterGameObject override, vslot 0x3C): adds the character to the sorted list at +0xC and assigns it to a group (+0x234A) by the +0x3D14/+0x3D15 counters.
void AI_cCharacterManager_RegisterGameObject_8229A128(char* pThis, char* pChar)
{
    InsertSortedObject(*(cManagerBase::tObjectList*)(pThis + 0xC), (cNonGameBase*)pChar);
    *(int*)(pThis + 0x3D20) = *(int*)(pThis + 0x3D20) + 1;
    *(unsigned char*)(pChar + 0xEC) = 0;
    if ((*(unsigned char*)(pChar + 0x234D) & 0x80) != 0)
    {
        unsigned char nB = *(unsigned char*)(pThis + 0x3D15);
        unsigned char nA = *(unsigned char*)(pThis + 0x3D14);
        if (nA > nB)
        {
            *(unsigned char*)(pThis + 0x3D15) = nB + 1;
            *(unsigned char*)(pChar + 0x234A) = 1;
        }
        else
        {
            *(unsigned char*)(pThis + 0x3D14) = nA + 1;
            *(unsigned char*)(pChar + 0x234A) = 0;
        }
    }
    else
        *(unsigned char*)(pChar + 0x234A) = 2;
}

// retail 8229A1C8 - PROVISIONAL name (UnRegisterGameObject override, vslot 0x40): removes the character from the sorted list at +0xC (lower-bound search) when found and not yet unregistered (+0xEC), and gives its group slot back (+0x234A set to 0xFE).
void AI_cCharacterManager_UnRegisterGameObject_8229A1C8(char* pThis, char* pChar)
{
    cManagerBase::tObjectList& list = *(cManagerBase::tObjectList*)(pThis + 0xC);
    cManagerBase::tObjectList::iterator it = list.begin();
    int nCount = list.end() - list.begin();
    while (nCount > 0)
    {
        int nHalf = nCount / 2;
        if ((char*)it[nHalf] < pChar)
        {
            it += nHalf + 1;
            nCount -= nHalf + 1;
        }
        else
        {
            nCount = nHalf;
        }
    }
    if ((char*)*it == pChar && *(unsigned char*)(pChar + 0xEC) == 0)
    {
        *(int*)(pThis + 0x3D20) = *(int*)(pThis + 0x3D20) - 1;
        list.erase(it);
        *(unsigned char*)(pChar + 0xEC) = 1;
        unsigned char nGroup = *(unsigned char*)(pChar + 0x234A);
        if (nGroup < 1)
        {
            *(unsigned char*)(pThis + 0x3D14) = *(unsigned char*)(pThis + 0x3D14) - 1;
            *(unsigned char*)(pChar + 0x234A) = 0xFE;
        }
        else if (nGroup == 1)
        {
            *(unsigned char*)(pThis + 0x3D15) = *(unsigned char*)(pThis + 0x3D15) - 1;
            *(unsigned char*)(pChar + 0x234A) = 0xFE;
        }
        else if (nGroup < 3)
        {
            *(unsigned char*)(pChar + 0x234A) = 0xFE;
        }
    }
}

// retail 82299D50 (PROVISIONAL name): re-buckets a character between the manager's two byte counters (+0x3D14 / +0x3D15) according to the mode byte at +0x3D16: counts it into the new bucket, takes it out of the old one (flag at obj+0x234A) and stores the new bucket flag. Does nothing unless the object's +0x107B or +0x107A byte is zero.
void sub_82299D50(void* pThis, void* pObj)
{
    char* pMgr = (char*)pThis;
    char* pChr = (char*)pObj;
    bool bRun = false;
    if (pChr[0x107B] == 0 || pChr[0x107A] == 0)
        bRun = true;
    if (!bRun)
        return;
    bool bNew;
    if ((unsigned char)pMgr[0x3D16] == 1)
    {
        bNew = false;
        pMgr[0x3D14] = (char)(pMgr[0x3D14] + 1);
    }
    else
    {
        bNew = true;
        pMgr[0x3D15] = (char)(pMgr[0x3D15] + 1);
    }
    if ((unsigned char)pChr[0x234A] == 1)
        pMgr[0x3D15] = (char)(pMgr[0x3D15] - 1);
    else
        pMgr[0x3D14] = (char)(pMgr[0x3D14] - 1);
    pChr[0x234A] = (char)bNew;
}
extern void sub_823C7310(void* pPool, void* pNode); // retail 823C7310 (node free)
extern char* g_pUnknown82DE2674;                     // retail 82DE2674 (cGameManager instance)
extern unsigned int g_nUnknown8307107C;              // retail 8307107C (game tick count, bit 0 tested)

// retail 8229A3A0 - PROVISIONAL name: empties the intrusive list at +0x3DF0 (first/last at +8/+0xC, count at +0x10, node pool at +4), passing each node's object (link at node+0x14, object = link-0x20) to 82299D50 first; then caches bit 0 of the game tick in +0x3D16.
void AI_cCharacterManager_ClearList_8229A3A0(char* pThis)
{
    if (*(int*)(pThis + 0x3DF8) != 0)
    {
        char* pList = pThis + 0x3DF0;
        do
        {
            int nLink = *(int*)(*(char**)(pThis + 0x3DF8) + 0x14);
            if (nLink != 0 && nLink - 0x20 != 0)
                sub_82299D50(pThis, (void*)(nLink - 0x20));
            int* pNode = *(int**)(pThis + 0x3DF8);
            if (*(int**)(pList + 0xC) == pNode)
                *(int*)(pList + 0xC) = pNode[0];
            if (*(int**)(pList + 0x8) == pNode)
                *(int*)(pList + 0x8) = pNode[1];
            if (pNode[0] != 0)
                *(int*)(pNode[0] + 4) = pNode[1];
            if (pNode[1] != 0)
                *(int*)(pNode[1]) = pNode[0];
            pNode[1] = 0;
            pNode[0] = 0;
            *(int*)(pList + 0x10) = *(int*)(pList + 0x10) - 1;
            sub_823C7310(*(void**)(pList + 0x4), pNode);
        } while (*(int*)(pThis + 0x3DF8) != 0);
    }
    if (g_pUnknown82DE2674 != 0)
        *(unsigned char*)(pThis + 0x3D16) = (g_nUnknown8307107C & 1) != 0;
}

extern char sub_822A0088(void* pChar);              // retail 822A0088
extern void sub_822A11D8(void* pChar);              // retail 822A11D8
extern void sub_822A28D0(void* pChar, float fTime); // retail 822A28D0

// retail 8229A498 - PROVISIONAL name: first update pass over the character list at +0x10..+0x14 (flagged characters of the active group use the doubled time and virtual slots 0x54/0x58).
void AI_cCharacterManager_UpdatePass1_8229A498(char* pThis, float fTime, float fDouble)
{
    int* pIt = *(int**)(pThis + 0x10);
    if (*(int**)(pThis + 0x14) != pIt)
    {
        do
        {
            char* pChar = (char*)*pIt;
            if ((*(unsigned char*)(pChar + 0x234D) & 0x80) != 0)
            {
                if (sub_822A0088(pChar) != 0)
                {
                    unsigned char bDone = 0;
                    if (*(unsigned char*)(pChar + 0x234B) == 1)
                    {
                        sub_822A28D0(pChar, fDouble);
                        bDone = 1;
                    }
                    if (*(unsigned char*)(pChar + 0x234A) == *(unsigned char*)(pThis + 0x3D16))
                    {
                        sub_822A11D8(pChar);
                        if (bDone == 0)
                            sub_822A28D0(pChar, fDouble);
                        ((void (*)(void*, float))(*(void***)pChar)[0x54 / 4])(pChar, fDouble);
                        ((void (*)(void*, float))(*(void***)pChar)[0x58 / 4])(pChar, fDouble);
                    }
                }
            }
            else if (sub_822A0088(pChar) != 0)
            {
                sub_822A11D8(pChar);
                sub_822A28D0(pChar, fTime);
                ((void (*)(void*, float))(*(void***)pChar)[0x54 / 4])(pChar, fTime);
                ((void (*)(void*, float))(*(void***)pChar)[0x58 / 4])(pChar, fTime);
            }
            pIt++;
        } while (*(int**)(pThis + 0x14) != pIt);
    }
}

extern void sub_822DA9E0(void* pSub, int nValue, unsigned char nA, unsigned char nB); // retail 822DA9E0
extern void sub_822DAD00(void* pSub, int nValue, unsigned char nA, unsigned char nB); // retail 822DAD00

// retail 8229A600 - PROVISIONAL name: second update pass; calls virtual slot 0x5C (active-group flagged characters get the doubled time), then runs the character's +0x1430 sub-object action (bit 0x10 / 0x04 of +0x121).
void AI_cCharacterManager_UpdatePass2_8229A600(char* pThis, float fTime, float fDouble)
{
    int* pIt = *(int**)(pThis + 0x10);
    if (*(int**)(pThis + 0x14) != pIt)
    {
        do
        {
            char* pChar = (char*)*pIt;
            float fUse;
            bool bCall;
            if ((*(unsigned char*)(pChar + 0x234D) & 0x80) != 0)
            {
                bCall = sub_822A0088(pChar) != 0 && *(unsigned char*)(pChar + 0x234A) == *(unsigned char*)(pThis + 0x3D16);
                fUse = fDouble;
            }
            else
            {
                bCall = sub_822A0088(pChar) != 0;
                fUse = fTime;
            }
            if (bCall)
                ((void (*)(void*, float))(*(void***)pChar)[0x5C / 4])(pChar, fUse);
            char* pSub = pChar + 0x1430;
            int nVal = *(int*)(pSub + 0x19C);
            if (nVal != 0)
            {
                unsigned char nFl = *(unsigned char*)(pSub + 0x121);
                if ((nFl & 0x10) != 0)
                    sub_822DA9E0(pSub, nVal, *(unsigned char*)(pSub + 0x12E), *(unsigned char*)(pSub + 0x12F));
                else if ((nFl & 0x04) != 0)
                    sub_822DAD00(pSub, nVal, *(unsigned char*)(pSub + 0x12E), *(unsigned char*)(pSub + 0x12F));
            }
            pIt++;
        } while (*(int**)(pThis + 0x14) != pIt);
    }
}

extern char* sub_8213BD68(void* pMgr, int nType);  // returns object with vector begin at +4, end at +8
extern char* g_pUnknown82DE267C;                    // retail 82DE267C
extern int g_nTrait_830A33AC;                       // retail 830A33AC
extern float g_f82070E6C;                           // retail 82070E6C
extern float g_f82BAE7F4;                           // retail 82BAE7F4

// retail 8229AA28 - PROVISIONAL name: whether the character may be updated this frame (state +0x234B: >4 always, 4 only when not out of range or the trait list holds no character linked to it).
char AI_cCharacterManager_CanUpdate_8229AA28(char* pChar, char bArg)
{
    unsigned int nState = *(unsigned char*)(pChar + 0x234B);
    if ((int)nState > 4)
        return 1;
    if (nState == 4)
    {
        if (!(*(float*)(pChar + 0x2344) > g_f82070E6C) || !(*(float*)(pChar + 0x233C) < g_f82BAE7F4))
        {
            if (bArg == 0)
                return 1;
            char* pList = sub_8213BD68(g_pUnknown82DE267C, g_nTrait_830A33AC);
            int* pIt = *(int**)(pList + 4);
            if (*(int**)(pList + 8) != pIt)
            {
                do
                {
                    int nLink = *(int*)(*(char**)pIt + 0x124);
                    char* pOwner = (char*)(nLink - 0x20);
                    if (nLink == 0)
                        pOwner = 0;
                    void* pSub = *(void**)(pOwner + 0x1420);
                    void* pResult = ((void* (*)(void*))(*(void***)pSub)[0x1C / 4])(pSub);
                    if (pResult == pChar + 0x20)
                        return 0;
                    pIt++;
                } while (*(int**)(pList + 8) != pIt);
            }
            if (!((char (*)(void*))(*(void***)pChar)[0xC4 / 4])(pChar))
            {
                // ORIGINAL BUG: the +0x53C flag is read and its result discarded; the function returns 0 either way.
                (void)(*(unsigned char*)(pChar + 0x53C) & 0x40);
            }
        }
    }
    return 0;
}

extern void sub_822A0780(void* pChar, float fTime); // retail 822A0780
extern char* g_pUnknown82DE23D4;                     // retail 82DE23D4

// retail 8229AB58 - PROVISIONAL name: third update pass; calls virtual slot 0x64 then 822A0780 for characters that may update (active-group flagged characters use the doubled time and mark their slot in the 82DE23D4 table).
void AI_cCharacterManager_UpdatePass3_8229AB58(char* pThis, float fTime, float fDouble)
{
    int* pIt = *(int**)(pThis + 0x10);
    if (*(int**)(pThis + 0x14) != pIt)
    {
        do
        {
            char* pChar = (char*)*pIt;
            if ((*(unsigned char*)(pChar + 0x234D) & 0x80) != 0 && sub_822A0088(pChar) != 0)
            {
                if (AI_cCharacterManager_CanUpdate_8229AA28(pChar, 0) != 0)
                {
                    if (*(unsigned char*)(pChar + 0x234A) == *(unsigned char*)(pThis + 0x3D16))
                    {
                        ((void (*)(void*))(*(void***)pChar)[0x64 / 4])(pChar);
                        sub_822A0780(pChar, fDouble);
                        char* pMgr = g_pUnknown82DE23D4;
                        char* pTable = *(char**)(pMgr + (*(int*)(pMgr + 0xFC0) + 0x5B) * 4);
                        *(unsigned char*)(pTable + *(int*)(pChar + 0x19A4) * 0x28 + 6) = 1;
                    }
                    else
                    {
                        ((void (*)(void*))(*(void***)pChar)[0x64 / 4])(pChar);
                    }
                }
                else
                {
                    ((void (*)(void*))(*(void***)pChar)[0x64 / 4])(pChar);
                    sub_822A0780(pChar, fTime);
                }
            }
            else if (sub_822A0088(pChar) != 0)
            {
                ((void (*)(void*))(*(void***)pChar)[0x64 / 4])(pChar);
                sub_822A0780(pChar, fTime);
            }
            pIt++;
        } while (*(int**)(pThis + 0x14) != pIt);
    }
}

// retail 82299A70 - PROVISIONAL name: maps the key *pKey to list 0 (key == *82E52ACC) or list 1 (key == *82E5253C) of the block lists at +0x38 and returns the first 8-byte entry whose first byte is set (0 when none).
char* AI_cCharacterManager_FindActiveEntry_82299A70(char* pThis, int* pKey)
{
    int nKey = *pKey;
    int nIdx;
    if (nKey == *(int*)g_pUnknown82E52ACC)
        nIdx = 0;
    else if (nKey == *(int*)g_pUnknown82E5253C)
        nIdx = 1;
    else
        return 0;
    char** ppLists = *(char***)(pThis + 0x38);
    unsigned int nCount = *(unsigned int*)(ppLists[nIdx] + 4);
    for (unsigned int i = 0; i < nCount; i++)
    {
        char* pEntry = *(char**)ppLists[nIdx] + i * 8;
        if (*(unsigned char*)pEntry != 0)
            return pEntry;
    }
    return 0;
}

// z:\rtw\depts\prog\libraries\shared\ai\kaimskel/rsaibigfiledatareader.cpp (Kynapse big-file reader; raw-offset pass)
#include "fundamental/Memory.h"
#include "ai/cAiPlayer.h"

// retail 82163680 (PROVISIONAL name): frees the buffer owned by the descriptor at pSource+8 (its +4) and clears the
// two reader fields at +0x800C / +0x8010.
void rsAiBigFileDataReader_ReleaseBuffer_82163680(char* pThis, char* pSource)
{
    char* pDescriptor = *(char**)(pSource + 8);
    if (*(void**)(pDescriptor + 4) != 0)
    {
        Fun_Runtime::cMemoryBlock block(*(void**)(pDescriptor + 4), Fun_Runtime::eMemCtorType_ArrayNew);
        block.Deallocate();
        *(void**)(pDescriptor + 4) = 0;
    }
    *(int*)(pThis + 0x800C) = 0;
    *(int*)(pThis + 0x8010) = 0;
}

extern char* g_pBigFileReader82DE2388; // retail 82DE2388 (singleton)
extern char Vtbl_8207B4E4[];           // retail 8207B4E4
extern void* sub_82185520(unsigned int nSize); // retail 82185520 (pool allocate)

// retail 82164020 (PROVISIONAL name): creates the 0x8014-byte reader singleton on first use and clears its state
// words at +0x8004 / +0x8008 / +0x800C / +0x8010.
void rsAiBigFileDataReader_CreateInstance_82164020()
{
    if (g_pBigFileReader82DE2388)
        return;
    char* pReader = (char*)sub_82185520(0x8014);
    if (pReader)
    {
        *(char**)pReader = Vtbl_8207B4E4;
        *(int*)(pReader + 0x8004) = 0;
        *(int*)(pReader + 0x800C) = 0;
        *(int*)(pReader + 0x8010) = 0;
        *(int*)(pReader + 0x8008) = 0;
    }
    g_pBigFileReader82DE2388 = pReader;
}

class cAIFileIO // defined in ai/cAIFileIO.cpp (no header yet)
{
public:
    unsigned Read(void* pBuf, unsigned nBytes); // retail 82187158
};

extern void sub_82A18AA0(void* pNode, const char* pStr); // retail 82A18AA0 (sets the first string, declared only)
extern void sub_82A18B48(void* pNode, const char* pStr); // retail 82A18B48 (sets the second string, declared only)

static inline unsigned int Swap32(unsigned int v)
{
    return (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000) | (v << 24);
}

extern void sub_82A189F8(void* pNode, const char* pStr); // retail 82A189F8 (sets a node string, declared only)

// retail 82163248 (PROVISIONAL name): reads two length-prefixed strings into the node, then a big-endian child count into *pCount.
// A zero length skips the string read. ORIGINAL BUG: lengths are not bounds-checked against the 0x100-byte stack buffer.
bool rsAiBigFileDataReader_ReadNodeHeader_82163248(cAIFileIO* pFile, void* pNode, unsigned int* pCount)
{
    unsigned int nLen;
    char aBuf[0x100];
    if (pFile->Read(&nLen, 4) != 4)
        return false;
    nLen = Swap32(nLen);
    if (nLen != 0 && pFile->Read(aBuf, nLen) != nLen)
        return false;
    aBuf[nLen] = 0;
    sub_82A189F8(pNode, aBuf);
    if (pFile->Read(&nLen, 4) != 4)
        return false;
    nLen = Swap32(nLen);
    if (nLen != 0 && pFile->Read(aBuf, nLen) != nLen)
        return false;
    aBuf[nLen] = 0;
    sub_82A18AA0(pNode, aBuf);
    if (pFile->Read(pCount, 4) != 4)
        return false;
    *pCount = Swap32(*pCount);
    return true;
}

// retail 82163398 (PROVISIONAL name): reads two length-prefixed (big-endian u32) strings into the node.
// ORIGINAL BUG: the lengths are not bounds-checked against the 0x100-byte stack buffer.
bool rsAiBigFileDataReader_ReadNodeStrings_82163398(cAIFileIO* pFile, void* pNode)
{
    unsigned int nLen;
    char aBuf[0x100];
    if (pFile->Read(&nLen, 4) != 4)
        return false;
    nLen = Swap32(nLen);
    if (pFile->Read(aBuf, nLen) != nLen)
        return false;
    aBuf[nLen] = 0;
    sub_82A18AA0(pNode, aBuf);
    if (pFile->Read(&nLen, 4) != 4)
        return false;
    nLen = Swap32(nLen);
    if (pFile->Read(aBuf, nLen) != nLen)
        return false;
    aBuf[nLen] = 0;
    sub_82A18B48(pNode, aBuf);
    return true;
}

extern void* sub_82A18D98(void* pNode); // retail 82A18D98 (appends a child node, declared only)
extern char Str_8207A33C[];             // retail 8207A33C "RawData"

// retail 821638E8 (PROVISIONAL name): recursively reads one node from the big file. Type 0 = group (header, then children),
// type 1 = "RawData" blob (size, then bytes), type 2 or less = two strings.
bool rsAiBigFileDataReader_ReadNode_821638E8(char* pThis, cAIFileIO* pFile, void* pNode)
{
    char* pFileRaw = (char*)pFile;
    unsigned int nType;
    if (*(int*)(pFileRaw + 0x9C) == *(int*)(pFileRaw + 0x98))
        return false;
    if (pFile->Read(&nType, 4) != 4)
        return false;
    nType = Swap32(nType);
    if (nType == 0)
    {
        unsigned int nChildren;
        if (!rsAiBigFileDataReader_ReadNodeHeader_82163248(pFile, pNode, &nChildren))
            return false;
        for (unsigned int i = 0; i < nChildren; ++i)
        {
            if (!rsAiBigFileDataReader_ReadNode_821638E8(pThis, pFile, sub_82A18D98(pNode)))
                return false;
        }
        return true;
    }
    if (nType == 1)
    {
        sub_82A18AA0(pNode, Str_8207A33C);
        int nUsed = *(int*)(pThis + 0x8004);
        int* pEntry;
        if (nUsed == 0x1000)
            pEntry = 0;
        else
        {
            pEntry = (int*)(pThis + 4 + nUsed * 8);
            *(int*)(pThis + 0x8004) = nUsed + 1;
        }
        pEntry[0] = 1; // ORIGINAL BUG: pEntry is null when the 0x1000-entry table is full
        pEntry[1] = *(int*)(pFileRaw + 0x9C);
        *(int**)((char*)pNode + 8) = pEntry;
        unsigned int nSize;
        if (pFile->Read(&nSize, 4) != 4)
            return false;
        nSize = Swap32(nSize);
        *(unsigned int*)((char*)pNode + 4) = nSize;
        void* pData = new((eMemType)0x26, "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\kaimskel/rsaibigfiledatareader.cpp", 0x209) char[nSize];
        pEntry[1] = (int)pData;
        pFile->Read(pData, nSize);
        return true;
    }
    if (nType < 3)
        return rsAiBigFileDataReader_ReadNodeStrings_82163398(pFile, pNode);
    return false;
}

#include <string.h>

extern int Linear_82186F88(int pFile);                              // retail 82186F88 (cAIFileIO constructor)
extern void sub_821872B0(void* pFile, const char* pPath, int nFlag); // retail 821872B0 (cAIFileIO open, declared only)
extern void sub_821870C8(void* pFile);                              // retail 821870C8 (cAIFileIO destructor, declared only)
extern void CloseHandle_82742480(void* hHandle);                    // retail 82742480
extern int g_nUnknown82DE2384;                                      // retail 82DE2384 (open flags)
extern void (*g_apUnknown82BA2C08[])(void*);                        // retail 82BA2C08 (function table; slot 0x54 releases the reader's buffer)
extern char Str_82072F78[];                                         // retail 82072F78 "KS BIG FILE"

// retail 82163748 (PROVISIONAL name): opens a big file, checks the 11-byte "KS BIG FILE" magic and version 1, then reads the
// root node. The reader's +0x8008 word is cleared on every failure path.
bool rsAiBigFileDataReader_Load_82163748(char* pThis, const char* pPath, void* pRoot)
{
    char aFile[0xB0];
    char aMagic[0x10];
    unsigned int nVersion;
    int nFlags = g_nUnknown82DE2384;
    Linear_82186F88((int)aFile);
    sub_821872B0(aFile, pPath, nFlags);
    unsigned nRead = ((cAIFileIO*)aFile)->Read(aMagic, 0xB);
    ((cAIFileIO*)aFile)->Read(&nVersion, 4);
    if (nRead != 0xB)
    {
        if (*(int*)(aFile + 4) != -1)
        {
            CloseHandle_82742480(*(void**)(aFile + 4));
            *(int*)(aFile + 4) = -1;
        }
        *(int*)(pThis + 0x8008) = 0;
        sub_821870C8(aFile);
        return false;
    }
    aMagic[0xB] = 0;
    if (strcmp(Str_82072F78, aMagic) != 0)
    {
        g_apUnknown82BA2C08[0x54 / 4](*(void**)(pThis + 0x8008));
        *(int*)(pThis + 0x8008) = 0;
        sub_821870C8(aFile);
        return false;
    }
    nVersion = Swap32(nVersion);
    if (nVersion != 1)
    {
        if (*(int*)(aFile + 4) != -1)
        {
            CloseHandle_82742480(*(void**)(aFile + 4));
            *(int*)(aFile + 4) = -1;
        }
        *(int*)(pThis + 0x8008) = 0;
        sub_821870C8(aFile);
        return false;
    }
    bool bResult = rsAiBigFileDataReader_ReadNode_821638E8(pThis, (cAIFileIO*)aFile, pRoot);
    if (*(int*)(aFile + 4) != -1)
    {
        CloseHandle_82742480(*(void**)(aFile + 4));
        *(int*)(aFile + 4) = -1;
    }
    sub_821870C8(aFile);
    return bResult;
}

extern unsigned (*g_apUnknown82BA2C08_Read[])(void*, unsigned, unsigned, int); // retail 82BA2C08 slot 0x64 (fread-like: buffer, 1, count, stream)

// retail 821635A8 (PROVISIONAL name): copies up to nBytes of the node's remaining data (reader+0x800C counts down) into pBuf,
// either from the open stream (entry type 0) or from the loaded memory blob (entry type 1). Returns the bytes copied.
unsigned rsAiBigFileDataReader_ReadData_821635A8(char* pThis, char* pNode, void* pBuf, unsigned nBytes)
{
    unsigned* pRemaining = (unsigned*)(pThis + 0x800C);
    unsigned nRemaining = *pRemaining;
    if (nRemaining < nBytes)
        nBytes = nRemaining;
    int* pEntry = *(int**)(pNode + 8);
    if (pEntry[0] == 0)
    {
        if (*(int*)(pThis + 0x8008) != 0)
        {
            unsigned nRead = g_apUnknown82BA2C08_Read[0x64 / 4](pBuf, 1, nBytes, *(int*)(pThis + 0x8008));
            *pRemaining -= nRead;
            return nRead;
        }
    }
    else if (pEntry[0] == 1)
    {
        memcpy(pBuf, (char*)pEntry[1] + (*(unsigned*)(pNode + 4) - nRemaining), nBytes);
        *pRemaining -= nBytes;
        return nBytes;
    }
    return 0;
}

extern int (*g_apUnknown82BA2C08_Seek[])(int, int, int); // retail 82BA2C08 slot 0x68 (fseek-like: stream, offset, origin)

// retail 821634A8 (PROVISIONAL name): starts reading the node's data: resets the two counters at +0x800C/+0x8010, then takes the
// size from the blob node (entry type 1) or seeks the stream to the entry offset and reads the big-endian size (entry type 0).
bool rsAiBigFileDataReader_BeginRead_821634A8(char* pThis, char* pNode)
{
    unsigned* pRemaining = (unsigned*)(pThis + 0x800C);
    unsigned* pTotal = (unsigned*)(pThis + 0x8010);
    *pRemaining = 0;
    *pTotal = 0;
    int* pEntry = *(int**)(pNode + 8);
    if (pEntry != 0)
    {
        if (pEntry[0] == 0)
        {
            int hStream = *(int*)(pThis + 0x8008);
            if (hStream != 0 && g_apUnknown82BA2C08_Seek[0x68 / 4](hStream, pEntry[1], 0) == 0 &&
                g_apUnknown82BA2C08_Read[0x64 / 4](pRemaining, 4, 1, *(int*)(pThis + 0x8008)) == 1)
            {
                unsigned nSize = Swap32(*pRemaining);
                *pRemaining = nSize;
                *pTotal = nSize;
                return true;
            }
        }
        else if (pEntry[0] == 1)
        {
            unsigned nSize = *(unsigned*)(pNode + 4);
            *pRemaining = nSize;
            *pTotal = nSize;
            return true;
        }
    }
    return false;
}

extern char g_Unknown82DEDB7C[]; // retail 82DEDB7C (data object)

// retail 82165528: vtable 8207B4E4 slot 12 - returns the address of the data object at 82DEDB7C (PROVISIONAL name)
void* rsaibigfiledatareader_Slot12_82165528()
{
    return g_Unknown82DEDB7C;
}


extern char g_Unknown82DEDC94[]; // retail 82DEDC94 (data object)

// retail 82165780: vtable 8207B4E4 slot 26 - returns the address of the data object at 82DEDC94 (PROVISIONAL name)
void* rsaibigfiledatareader_Slot26_82165780()
{
    return g_Unknown82DEDC94;
}


// retail 82163498: vtable 8207B4E4 slot 1 - tail-forwards to virtual slot 8 (PROVISIONAL name)
void rsaibigfiledatareader_Slot1_82163498(char* pThis)
{
    typedef void (*tFn)(void*);
    (*(tFn**)pThis)[0x20 / 4](pThis);
}

// retail 821636E0: vtable 8207B4E4 slot 5 - returns the pointer at +0x8010 (PROVISIONAL name)
int rsaibigfiledatareader_Slot5_821636E0(char* pThis)
{
    return *(int*)(pThis + 0x8010);
}

// retail 821636F0: vtable 8207B4E4 slot 6 - allocates the next 8-byte entry (+0x8004 = count, max 0x1000) of the table at pThis+4,
// stores nValue and a 1 flag (PROVISIONAL name)
void* rsaibigfiledatareader_Slot6_821636F0(char* pThis, int nValue)
{
    unsigned int* pCount = (unsigned int*)(pThis + 0x8004);
    unsigned int nIndex = *pCount;
    unsigned int* pEntry;
    if (nIndex == 0x1000)
    {
        pEntry = 0; // ORIGINAL BUG: table full writes through a null entry pointer
    }
    else
    {
        *pCount = nIndex + 1;
        pEntry = (unsigned int*)(pThis + nIndex * 8 + 4);
    }
    pEntry[1] = nValue;
    pEntry[0] = 1;
    return pEntry;
}

// retail 82165598: vtable 8207B4E4 slot 22 - compares one table value of two objects; *pbOut = (value == -1), *pbDone = 1 (PROVISIONAL name)
int rsaibigfiledatareader_Slot22_82165598(char* pThis, char* pA, char* pB, unsigned char* pbOut, unsigned char* pbDone)
{
    // arguments: r4 = pA, r5 = pB (pThis unused)
    int nValue = 0;
    char* pInfoB = *(char**)(*(char**)(pB + 0x20) + 0x114);
    if (pInfoB != 0)
        nValue = *(int*)(*(char**)(*(char**)(pA + 0x20) + 0x114) + ((*(int*)(pInfoB + 0x64) + 0x44) << 2));
    *pbOut = (nValue + 1 == 0);
    *pbDone = 1;
    return 1;
}

// retail 821849C8 (vtable 8207B4E4 slot 21; PROVISIONAL name): bumps the counter at +0x4C, resolves two values via 82179A28 and forwards to 82179940
extern bool sub_82179A28(char* pThis, int nArg, int* pOutB, int* pOutA);
extern int sub_82179940(char* pThis, int nB, int nA, int nArg, int nArg2);
int rsaibigfiledatareader_Slot21_821849C8(char* pThis, int nArg, int nArg2)
{
    int nA = 0;
    int nB = 0;
    *(int*)(pThis + 0x4C) = *(int*)(pThis + 0x4C) + 1;
    if (!sub_82179A28(pThis, nArg, &nB, &nA))
        return 0;
    return sub_82179940(pThis, nB, nA, nArg, nArg2);
}

// retail 82184E28 (vtable 8207B4E4 slot 16; PROVISIONAL name): sums the per-entry sizes (+0x20 of each pointer in the array at +0x78),
// reserves nCount * sum bytes in the buffer at +0x54 and reads them; returns the byte count (0 when busy)
extern void sub_82184ED8(char* pBuf, int nBytes, int nFlag);
extern void sub_82A1D830(int nHandle, int nBytes);
int rsaibigfiledatareader_Slot16_82184E28(char* pThis, int nCount)
{
    if (*(unsigned char*)(pThis + 0x44) != 0)
        return 0;
    *(int*)(pThis + 0x70) = 0;
    unsigned nEntries = *(unsigned*)(pThis + 0x80);
    if (nEntries != 0)
    {
        int** ppEntry = *(int***)(pThis + 0x78);
        for (unsigned i = 0; i < nEntries; i++)
        {
            *(int*)(pThis + 0x70) = *(int*)(*ppEntry + 8) + *(int*)(pThis + 0x70);
            ppEntry++;
        }
    }
    int nBytes = *(int*)(pThis + 0x70) * nCount;
    sub_82184ED8(pThis + 0x54, nBytes, 0);
    sub_82A1D830(*(int*)(pThis + 0x6C), nBytes);
    return nBytes;
}

// retail 821658E8 (vtable 8207B4E4 slot 27; PROVISIONAL name): comparator of two entries (+0x20 = character). True when they are the same
// character, when the second's level byte exceeds the first's limit, when the second is not flagged (+0xBB bit 0), or when the first
// character does not report the second as hostile
bool rsaibigfiledatareader_Slot27_821658E8(char* pThis, char* pA, char* pB)
{
    char* pCharA = *(char**)(pA + 0x20);
    char* pCharB = *(char**)(pB + 0x20);
    bool bSame = (pCharA == pCharB);
    char* pSec = *(char**)(pCharB + 0x124);
    pSec = (pSec != 0) ? pSec - 0x20 : 0;
    bool bOver = (int)*(unsigned char*)(pSec + 0x234B) > *(int*)(pCharA + 0xA00);
    if (bOver | bSame)
        return true;
    if ((*(unsigned char*)(pCharB + 0xBB) & 1) == 0)
        return true;
    return !((cAiPlayer*)pCharA)->Unknown821557E0((cCharacterInterface*)pCharB);
}

extern unsigned char sub_82A1C9F0(char* pThis, void* pNode);   // retail 82A1C9F0 (declared only; true when the node is handled elsewhere)
extern const char* sub_82690BC0(void* pNode);                  // retail 82690BC0 (node name)
extern const char* sub_8290FF18(void* pNode);                  // retail 8290FF18 (XGRAPHICS::IRInst::OperationInputs; first input name)
extern void sub_821796C8(void* pVector, void* ppElem);         // retail 821796C8 (appends an element pointer)

// retail 82185C30: vtable 8207B4E4 slot 11 (PROVISIONAL name) - for a "ComputeWith" node, finds the entry of the vector at (+4)->+0x50
// whose name (+0x1c) equals the node's first input, appends it to the list at +0x74 and adds its +0x20 size to the total at +0x70.
unsigned char rsaibigfiledatareader_Slot11_82185C30(char* pThis, void* pNode)
{
    if (sub_82A1C9F0(pThis, pNode) == 1)
        return 1;
    if (strcmp("ComputeWith", sub_82690BC0(pNode)) != 0)
        return 0;
    const char* pInput = sub_8290FF18(pNode);
    if (pInput == 0)
        return 0;
    char* pVec = *(char**)(pThis + 4) + 0x50;
    for (unsigned i = 0; i < *(unsigned*)(pVec + 0xC); i++)
    {
        char* pEntry = (*(char***)(pVec + 4))[i];
        if (strcmp(*(const char**)(pEntry + 0x1C), pInput) == 0)
        {
            pEntry = (*(char***)(pVec + 4))[i];
            if (pEntry == 0)
                return 0;
            void* pElem = pEntry;
            sub_821796C8(pThis + 0x74, &pElem);
            *(int*)(pThis + 0x70) += *(int*)(pEntry + 0x20);
            return 1;
        }
    }
    return 0;
}

extern char Vtbl_8207CAEC[]; // retail 8207CAEC
extern void (*g_pfnRelease_82BA2BFC)(void*); // retail 82BA2BFC (function pointer variable; block free)
extern void sub_82185860(void* pThis); // retail 82185860
extern void sub_82185790(void* pThis); // retail 82185790

// retail 82185BA0: vtable 8207B4E4 slot 0 (PROVISIONAL name) - scalar deleting destructor: resets the four 8207CAEC vtable pointers
// (+0x84/+0x98/+0xAC/+0xC0), runs the member destructor 82185860 (+0x74) and the base destructor 82185790, then releases the block.
void* rsaibigfiledatareader_DeletingDtor_82185BA0(void* pThis, unsigned nFlags)
{
    char* p = reinterpret_cast<char*>(pThis);
    *reinterpret_cast<char**>(p + 0xC0) = Vtbl_8207CAEC;
    *reinterpret_cast<char**>(p + 0xAC) = Vtbl_8207CAEC;
    *reinterpret_cast<char**>(p + 0x98) = Vtbl_8207CAEC;
    *reinterpret_cast<char**>(p + 0x84) = Vtbl_8207CAEC;
    sub_82185860(p + 0x74);
    sub_82185790(pThis);
    if (nFlags & 1)
        g_pfnRelease_82BA2BFC(pThis);
    return pThis;
}

// retail 82165A70: vtable 8207B4E4 slot 35 (PROVISIONAL name): releases the agent unless it is busy.
bool rsaiBigfileDataReader_Slot35_82165A70(void*, int, char* pContext)
{
    char* pAgent = *(char**)(pContext + 0x20);
    if ((*(unsigned char*)(pAgent + 0xBB) & 1)
        && (*(unsigned char (**)(char*))(*(char**)pAgent + 0xC4))(pAgent))
        return false;
    (*(void (**)(char*))(*(char**)pAgent + 0x18C))(pAgent);
    return true;
}

// retail 82165C98: vtable 8207B4E4 slot 42 (PROVISIONAL name): whether the agent is free.
bool rsaiBigfileDataReader_Slot42_82165C98(void*, int, char* pContext)
{
    char* pAgent = *(char**)(pContext + 0x20);
    if ((*(unsigned char*)(pAgent + 0xBB) & 1)
        && (*(unsigned char (**)(char*))(*(char**)pAgent + 0xC4))(pAgent))
        return false;
    return true;
}

// retail 82165AF8: vtable 8207B4E4 slot 34 (PROVISIONAL name): releases the agent once the target is out of range.
bool rsaiBigfileDataReader_Slot34_82165AF8(void*, int, const char* pContext, const char* pTarget)
{
    float fX = *(const float*)(pTarget + 0x30) - *(const float*)(pContext + 0x30);
    float fY = *(const float*)(pTarget + 0x34) - *(const float*)(pContext + 0x34);
    float fZ = *(const float*)(pTarget + 0x38) - *(const float*)(pContext + 0x38);
    char* pAgent = *(char* const*)(pContext + 0x20);
    float fRange = *(const float*)(((char**)pAgent)[0x275] + 0xEC);
    if (fRange * fRange < fX * fX + fY * fY + fZ * fZ)
    {
        (*(void (**)(char*))(*(char**)pAgent + 0x18C))(pAgent);
        return true;
    }
    return false;
}

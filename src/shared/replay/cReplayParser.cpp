// cReplayParser.cpp - text replay parser (z:\rtw\depts\prog\libraries\shared\replay\cReplayParser.cpp)
// The parser object layout is not modeled: an embedded cParser sits at +0x10 (token +0x78, lexeme +0x80 in
// the raw object); +0x8C receives the parsed int; +0x94 is the number of buffered bytes.
#include <wchar.h>
#include <stdlib.h>
#include <string.h>
#include <xtl.h>
#include "fundamental/Memory.h"
#include "fundamental/cFile.h"
#include "fundamental/cParser.h"

extern char cReplayParser_Refill_82537B10(void* pThis);   // refill/pump (cReplayParser.cpp)

struct sReplayParserData
{
    char m_Unknown00[0x10];
    Fun_Runtime::cParser m_Parser;                  // +0x10
};

// PROVISIONAL: pThis points at a holder whose first word is the parser object. retail 82537CE0
void cReplayParser_SkipToChangeClient(int** pThis)
{
    do
    {
        if (0 < *(int*)(*pThis + 0x94 / 4))
        {
            do
            {
                if (*(int*)(*pThis + 0x78 / 4) != 9)
                    break;
            } while (cReplayParser_Refill_82537B10(*pThis));
        }
        sReplayParserData* p = (sReplayParserData*)*pThis;
        if (wcscmp(L"Change_Client", *(const wchar_t**)((char*)p + 0x80)) != 0)
            return;
        p->m_Parser.NextToken();
        p = (sReplayParserData*)*pThis;
        if (*(int*)((char*)p + 0x78) == 0)
        {
            int n = _wtoi(*(const wchar_t**)((char*)p + 0x80));
            p->m_Parser.NextToken();
            *(int*)((char*)*pThis + 0x8C) = n;
        }
    } while (true);
}

// retail 82537B10: keeps the unparsed tail, reads more bytes, widens them and cuts at the last complete line.
char cReplayParser_Refill_82537B10(void* pThis)
{
    char* p = (char*)pThis;
    wchar_t*& pBuffer = *(wchar_t**)(p + 0x90);
    int nSize = *(int*)(p + 0x94);
    int& nEnd = *(int*)(p + 0x98);
    int& nPos = *(int*)(p + 0x9C);
    int nKeep = nEnd - nPos;
    memcpy(pBuffer, pBuffer + nPos, nKeep * 2);
    char* pBytes = (char*)operator new(nSize - nKeep + 2, (eMemType)0, "z:\\rtw\\depts\\prog\\libraries\\shared\\replay\\cReplayParser.cpp", 0x49);
    DWORD nRead = 0;
    ReadFile(*(HANDLE*)(p + 4), pBytes, *(int*)(p + 0x94) - nKeep, &nRead, 0);
    pBytes[*(int*)(p + 0x94) - nKeep] = 0;
    wchar_t* pOut = pBuffer + nKeep;
    int nLimit = *(int*)(p + 0x94) - nKeep + 1;
    int i = 0;
    if (pBytes[0])
    {
        for (; i < nLimit; )
        {
            pOut[i] = (wchar_t)pBytes[i];
            ++i;
            if (!pBytes[i])
                break;
        }
    }
    pOut[i] = 0;
    {
        Fun_Runtime::cMemoryBlock block(pBytes, (Fun_Runtime::eMemCtorType)2);
        block.Deallocate();
    }
    if ((int)nRead <= 0)
    {
        *(bool*)(p + 0x88) = true;
        return 0;
    }
    nEnd = (int)nRead + nKeep;
    if (nEnd == *(int*)(p + 0x94))
    {
        int j = nEnd - 1;
        while (j >= 0 && pBuffer[j] != L'\n' && pBuffer[j] != 0xFFFF)
            --j;
        nPos = j;
        pBuffer[j] = 0;
        ++nPos;
    }
    else
    {
        nPos = nEnd;
        pBuffer[nEnd] = 0;
    }
    if (((Fun_Runtime::cFile*)p)->IsEOF())
        *(bool*)(p + 0x88) = true;
    return ((sReplayParserData*)p)->m_Parser.InitString(pBuffer);
}

// retail 82537E00 - PROVISIONAL name: skips pending Change_Client records, then tests whether the parsed client id (+0x8C) equals the holder's id (+4); false once the stream is drained.
bool cReplayParser_IsCurrentClient_82537E00(int** pThis)
{
    cReplayParser_SkipToChangeClient(pThis);
    char* p = (char*)*pThis;
    bool bDrained = true;
    if (0 < *(int*)(p + 0x98) - *(int*)(p + 0x9C) || *(int*)(p + 0x78) != 9)
        bDrained = false;
    if (bDrained)
        return false;
    return pThis[1] == *(int**)(p + 0x8C);
}

// retail 82537F20 - PROVISIONAL name: reads an int32 token into *pValue, refilling the buffer while the parser sits at the end-of-buffer token (9).
unsigned int cReplayParser_ReadInt_82537F20(int** pThis, int* pValue)
{
    cReplayParser_SkipToChangeClient(pThis);
    unsigned int nResult = ((sReplayParserData*)*pThis)->m_Parser.HaveInt32(pValue);
    if (nResult == 0 && 0 < *(int*)((char*)*pThis + 0x94))
    {
        do
        {
            if (*(int*)((char*)*pThis + 0x78) != 9)
                return nResult;
            if (cReplayParser_Refill_82537B10(*pThis) == 0)
                return nResult;
            sReplayParserData* p = (sReplayParserData*)*pThis;
            bool bOk = *(int*)((char*)p + 0x78) == 0;
            if (bOk)
            {
                *pValue = _wtoi(*(const wchar_t**)((char*)p + 0x80));
                p->m_Parser.NextToken();
            }
            nResult = bOk;
        } while (nResult == 0);
    }
    return nResult;
}

// retail 82537FF8 - PROVISIONAL name: consumes the expected word, refilling the buffer while the parser sits at the end-of-buffer token (9).
void cReplayParser_ExpectWord_82537FF8(int** pThis, const wchar_t* pText)
{
    cReplayParser_SkipToChangeClient(pThis);
    if (!((sReplayParserData*)*pThis)->m_Parser.Have(pText) && 0 < *(int*)((char*)*pThis + 0x94))
    {
        while (*(int*)((char*)*pThis + 0x78) == 9)
        {
            if (cReplayParser_Refill_82537B10(*pThis) == 0)
                break;
            if (((sReplayParserData*)*pThis)->m_Parser.Have(pText))
                break;
        }
    }
}

// retail 82538098 - PROVISIONAL name: consumes the expected string token (buffer, 16 chars), refilling while the parser sits at the end-of-buffer token (9).
bool cReplayParser_HaveString_82538098(int** pThis, wchar_t* pBuffer)
{
    cReplayParser_SkipToChangeClient(pThis);
    if (((sReplayParserData*)*pThis)->m_Parser.IsString(pBuffer, 0x10))
    {
        ((sReplayParserData*)*pThis)->m_Parser.NextToken();
        return true;
    }
    if (0 < *(int*)((char*)*pThis + 0x94))
    {
        while (*(int*)((char*)*pThis + 0x78) == 9)
        {
            if (cReplayParser_Refill_82537B10(*pThis) == 0)
                break;
            if (((sReplayParserData*)*pThis)->m_Parser.IsString(pBuffer, 0x10))
            {
                ((sReplayParserData*)*pThis)->m_Parser.NextToken();
                return true;
            }
        }
    }
    return false;
}

// retail 82538180 - PROVISIONAL name: tests for an int32 token after refilling while the parser sits at the end-of-buffer token (9).
bool cReplayParser_HaveInt_82538180(int** pThis, int* pValue)
{
    cReplayParser_SkipToChangeClient(pThis);
    if (0 < *(int*)((char*)*pThis + 0x94))
    {
        do
        {
            if (*(int*)((char*)*pThis + 0x78) != 9)
                break;
        } while (cReplayParser_Refill_82537B10(*pThis));
    }
    return ((sReplayParserData*)*pThis)->m_Parser.HaveInt32(pValue) != 0;
}

// retail 82538218 - PROVISIONAL name: after refilling while at the end-of-buffer token (9), consumes a token of type 5 and reports whether one was present.
bool cReplayParser_HaveToken5_82538218(int** pThis)
{
    cReplayParser_SkipToChangeClient(pThis);
    if (0 < *(int*)((char*)*pThis + 0x94))
    {
        do
        {
            if (*(int*)((char*)*pThis + 0x78) != 9)
                break;
        } while (cReplayParser_Refill_82537B10(*pThis));
    }
    bool bMatch = *(int*)((char*)*pThis + 0x78) == 5;
    if (bMatch)
        ((sReplayParserData*)*pThis)->m_Parser.NextToken();
    return bMatch;
}

// retail 825382B8 - PROVISIONAL name: refills while at the end-of-buffer token (9), then tests for (and consumes) the given word.
bool cReplayParser_HaveWord_825382B8(int** pThis, const wchar_t* pText)
{
    cReplayParser_SkipToChangeClient(pThis);
    if (0 < *(int*)((char*)*pThis + 0x94))
    {
        do
        {
            if (*(int*)((char*)*pThis + 0x78) != 9)
                break;
        } while (cReplayParser_Refill_82537B10(*pThis));
    }
    return ((sReplayParserData*)*pThis)->m_Parser.Have(pText) != 0;
}

// retail 82537A68. PROVISIONAL name: close the file handle and free the text buffer
void cReplayParser_Close_82537A68(char* pThis)
{
    HANDLE hFile = *(HANDLE*)(pThis + 4);
    if (hFile != INVALID_HANDLE_VALUE && *(HANDLE*)(pThis + 4) != INVALID_HANDLE_VALUE) {
        CloseHandle(hFile);
        *(HANDLE*)(pThis + 4) = INVALID_HANDLE_VALUE;
    }
    void* pBuffer = *(void**)(pThis + 0x10);
    if (pBuffer != 0) {
        Fun_Runtime::cMemoryBlock tBlock(pBuffer, (Fun_Runtime::eMemCtorType)1);
        tBlock.Deallocate();
        *(int*)(pThis + 0x10) = 0;
    }
    *(int*)(pThis + 0x10) = 0;
    *(int*)(pThis + 0x14) = 0;
    *(int*)(pThis + 0x18) = 0;
    *(int*)(pThis + 0x1C) = 0;
    *(int*)(pThis + 0xC) = 2;
}

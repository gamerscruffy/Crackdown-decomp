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

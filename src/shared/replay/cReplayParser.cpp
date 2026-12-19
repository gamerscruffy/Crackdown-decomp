// cReplayParser.cpp - text replay parser (z:\rtw\depts\prog\libraries\shared\replay\cReplayParser.cpp)
// The parser object layout is not modeled: an embedded cParser sits at +0x10 (token +0x78, lexeme +0x80 in
// the raw object); +0x8C receives the parsed int; +0x94 is the number of buffered bytes.
#include <wchar.h>
#include <stdlib.h>
#include "fundamental/cParser.h"

extern char sub_82537B10(void* pThis);   // refill/pump (cReplayParser.cpp)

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
            } while (sub_82537B10(*pThis));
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

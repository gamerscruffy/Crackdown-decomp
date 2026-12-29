// \Rtw\Depts\Prog\Libraries\Shared\RWStudio\game_framework\source\framework\toolkits\txtresource\txtresource.cpp
#include "rwlegacy/src/plcore/bastream.h"
#include <string.h>

extern void* sub_82380E50(unsigned nSize, int a, int nType, int b, int c, const char* pFile, int nLine); // FunMalloc

static const char s_TxtResourceFile[] =
    "\\Rtw\\Depts\\Prog\\Libraries\\Shared\\RWStudio\\game_framework\\source\\framework\\toolkits\\txtresource\\txtresource.cpp"; // 820C7878

// PROVISIONAL: reads nSize bytes of the stream into a new buffer (null if nSize is 0); the first four arguments are
// untouched (called through a vtable; real owner unknown). retail 8254C478
void* TxtResource_ReadBuffer(int, int, int, int, RwStream* pStream, unsigned int nSize, unsigned int* pOutSize)
{
    void* pBuf = 0;
    if (nSize != 0)
    {
        pBuf = sub_82380E50(nSize, 0, 0x23, 0, 0, s_TxtResourceFile, 0x48);
        RwStreamRead(pStream, pBuf, nSize);
    }
    *pOutSize = nSize;
    return pBuf;
}

// PROVISIONAL: accepts the TEXT and BIN resource types (same vtable 820C78F4 as the reader). retail 8254C4E8
bool TxtResource_IsHandled(int, const char* pType)
{
    return strcmp(pType, "TEXT") == 0 || strcmp(pType, "BIN") == 0;
}

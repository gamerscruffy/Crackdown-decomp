// hkOstream (Havok stream writer)
extern int sub_8294DFF8(const char* pStr); // strlen

namespace {
typedef void (*WriteFn)(void* pThis, const char* pBuf, int nLen);
}

// PROVISIONAL name: hkOstream::operator<<(const char*) -- null string prints "(null)"
void hkOstream_WriteString_8294ECA8(char* pThis, const char* pStr)
{
    if (pStr == 0) {
        (*(WriteFn**)pThis)[3](pThis, "(null)", 6);
    } else {
        int nLen = sub_8294DFF8(pStr);
        (*(WriteFn**)pThis)[3](pThis, pStr, nLen);
    }
}

// .\copier\hkObjectCopier.cpp
extern void sub_8294EF80(void* pStream, char* pBuffer, int nSize, bool bFlag); // retail 8294EF80 (hkOstream over a buffer)
extern void sub_8294ED58(void* pStream, const char* pText);                    // retail 8294ED58 (stream write)
extern void sub_8294F000(void* pStream);                                       // retail 8294F000 (hkOstream destructor)
extern void sub_82953148(void* pWriter, void* pData, int nElemSize, int nCount); // retail 82953148
extern void** g_pUnknown82D1AF94;                                              // retail 82D1AF94: the Havok error handler

// retail 82AB3068 - PROVISIONAL name: writes a plain-data array; vector-like member types (0xC..0x12) are written as
// 4-byte elements, scalar types (1..0xB) and 0x18 as-is; anything else is reported as an error
void hkObjectCopier_WritePlainDataArray_82AB3068(void* pWriter, int nType, unsigned nSize, int nCount, void* pData)
{
    if (nType < 0x18)
    {
        if (nType < 0x14 && nType > 0)
        {
            if (nType > 0xB)
            {
                if (nType > 0x12)
                    goto error;
                nCount = (nSize >> 2) * nCount;
                nSize = 4;
            }
            sub_82953148(pWriter, pData, nSize, nCount);
            return;
        }
    }
    else if (nType == 0x18)
    {
        sub_82953148(pWriter, pData, nSize, nCount);
        return;
    }
error:
    char szBuffer[0x200];
    char stream[0x18];
    sub_8294EF80(stream, szBuffer, 0x200, true);
    sub_8294ED58(stream, "Unknown class member found during write of plain data array.");
    ((void (*)(void*, int, int, const char*, const char*, int))(*(void***)g_pUnknown82D1AF94)[2])(
        g_pUnknown82D1AF94, 3, 0x747E1E03, szBuffer, ".\\copier\\hkObjectCopier.cpp", 0xDC);
    sub_8294F000(stream);
}

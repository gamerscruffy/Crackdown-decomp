// .\error\hkError.cpp
extern void sub_8294EF80(void* pStream, char* pBuffer, int nSize, int nFlag); // retail 8294EF80 (hkOstream over a buffer)
extern void sub_8294ED58(void* pStream, const char* pText);                  // retail 8294ED58 (stream write)
extern void sub_8294F000(void* pStream);                                     // retail 8294F000 (hkOstream destructor)
extern void** g_pUnknown82D1AF94;                                            // retail 82D1AF94: the Havok error handler

// retail 829535A8 - PROVISIONAL name: formats pText into a 0x200-byte buffer and reports it to the error handler
// (slot 2: id 0x2636FE25, severity 3, line 0x1B)
void hkError_ReportMessage_829535A8(const char* pText)
{
    char szBuffer[0x200];
    char stream[0x18];
    sub_8294EF80(stream, szBuffer, 0x200, 1);
    sub_8294ED58(stream, pText);
    ((void (*)(void*, int, int, const char*, const char*, int))(*(void***)g_pUnknown82D1AF94)[2])(
        g_pUnknown82D1AF94, 3, 0x2636FE25, szBuffer, ".\\error\\hkError.cpp", 0x1B);
    sub_8294F000(stream);
}

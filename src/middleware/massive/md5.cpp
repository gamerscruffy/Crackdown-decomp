// md5.c helpers of the Massive ad client SDK (third-party); PROVISIONAL raw model.
extern void sub_82AA7D28(void* pCtx);                                 // MD5Init
extern void sub_82AA7DB0(void* pCtx, const void* pData, unsigned n);  // MD5Update
extern void sub_82AA7ED0(void* pCtx, unsigned char* pHash);           // MD5Final
extern int sub_82ABD620(char* pBuf, int nSize, const char* pFmt, ...); // _snprintf
extern const char Glob_82061860[];                                    // "%02x"
extern char g_f82D2B2D4[];                                            // 33-byte hex digest buffer

// retail 82AA2B20 - PROVISIONAL name: MD5 of the data, written as lowercase hex into the global digest buffer
void AI_MD5HexDigest_82AA2B20(const void* pData, unsigned nLen)
{
    char aCtx[0xF0];
    unsigned char aHash[16];
    sub_82AA7D28(aCtx);
    sub_82AA7DB0(aCtx, pData, nLen);
    sub_82AA7ED0(aCtx, aHash);
    unsigned nIdx = 0;
    char* pOut = g_f82D2B2D4;
    do
    {
        sub_82ABD620(pOut, 0x21, Glob_82061860, aHash[nIdx]);
        nIdx = nIdx + 1;
        pOut = pOut + 2;
    } while (nIdx < 0x10);
}

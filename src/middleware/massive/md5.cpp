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

extern void sub_82AA9888(const char* pFile, const char* pExpr, int nLine); // assert failure
extern const char Glob_820628C0[]; // ".\zeromem.c"
extern const char Glob_820628CC[]; // "dst != NULL"

// retail 82AA9840 - PROVISIONAL name: wipe roughly nBytes of stack, 0x20 at a time, by recursion
void AI_MD5_WipeStack_82AA9840(unsigned nBytes);

// retail 82AA9890 - zeromem.c: zero nBytes at pDst
void AI_ZeroMem_82AA9890(unsigned char* pDst, unsigned nBytes)
{
    if (pDst == 0)
    {
        sub_82AA9888(Glob_820628C0, Glob_820628CC, 0x10);
    }
    if (nBytes != 0)
    {
        do
        {
            *pDst = 0;
            pDst = pDst + 1;
            nBytes = nBytes - 1;
        } while (nBytes != 0);
    }
}

void AI_MD5_WipeStack_82AA9840(unsigned nBytes)
{
    unsigned char aBuf[0x20];
    AI_ZeroMem_82AA9890(aBuf, 0x20);
    if (nBytes > 0x20)
    {
        AI_MD5_WipeStack_82AA9840(nBytes - 0x20);
    }
}

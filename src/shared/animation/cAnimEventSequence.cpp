// z:\rtw\depts\prog\libraries\shared\animation\cAnimEventSequence.cpp (raw-offset pass; class not modelled)

extern int RwStreamRead_8254AAF8(void* pStream, void* pBuffer, int nLength);
extern int RwStreamSkip_8254ADC0(void* pStream, int nBytes);
extern void* sub_82380E50(unsigned nSize, unsigned nAlign, int nMemType, int bZero, int nCtor, const char* szFile, int nLine);
extern char Glob_820847C0[]; // source path string

static inline unsigned ByteSwap32(unsigned v)
{
    return (v << 24) | ((v & 0xFF00) << 8) | ((v >> 8) & 0xFF00) | (v >> 24);
}

// retail 82214BA0: PROVISIONAL name; stream callback loading an "AEV" chunk: count byte then count 8-byte events
char* cAnimEventSequence_LoadChunk_82214BA0(int a, int b, int c, int d, void* pStream, unsigned nLength, unsigned* pOutSize)
{
    unsigned char nCount = 0;
    RwStreamRead_8254AAF8(pStream, &nCount, 1);
    if (nCount == 0)
        return 0;
    if (nCount * 8 + 1 > nLength)
    {
        RwStreamSkip_8254ADC0(pStream, nLength - 1);
        return 0;
    }
    *pOutSize = nCount * 8 + 8;
    char* pSeq = (char*)sub_82380E50(nCount * 8 + 8, 0, 0x30, 0, 0, Glob_820847C0, 0x27);
    pSeq[4] = nCount;
    *(char**)pSeq = pSeq + 8;
    RwStreamRead_8254AAF8(pStream, pSeq + 8, nCount * 8);
    for (unsigned i = 0; i < pSeq[4]; ++i)
    {
        unsigned* pEvent = (unsigned*)(*(char**)pSeq + i * 8);
        *pEvent = ByteSwap32(*pEvent);
    }
    RwStreamSkip_8254ADC0(pStream, nLength - (unsigned char)pSeq[4] * 8 - 1);
    return pSeq;
}

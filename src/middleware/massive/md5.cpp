// md5.c helpers of the Massive ad client SDK (third-party); PROVISIONAL raw model.
void AI_MD5Init_82AA7D28(void* pCtx);                                  // MD5Init
int AI_MD5Update_82AA7DB0(void* pCtx, const void* pData, unsigned n);   // MD5Update
int AI_MD5Final_82AA7ED0(void* pCtx, unsigned char* pHash);            // MD5Final
extern int sub_82ABD620(char* pBuf, int nSize, const char* pFmt, ...); // _snprintf
extern const char Glob_82061860[];                                    // "%02x"
extern char g_f82D2B2D4[];                                            // 33-byte hex digest buffer

// retail 82AA2B20 - PROVISIONAL name: MD5 of the data, written as lowercase hex into the global digest buffer
void AI_MD5HexDigest_82AA2B20(const void* pData, unsigned nLen)
{
    char aCtx[0xF0];
    unsigned char aHash[16];
    AI_MD5Init_82AA7D28(aCtx);
    AI_MD5Update_82AA7DB0(aCtx, pData, nLen);
    AI_MD5Final_82AA7ED0(aCtx, aHash);
    unsigned nIdx = 0;
    char* pOut = g_f82D2B2D4;
    do
    {
        sub_82ABD620(pOut, 0x21, Glob_82061860, aHash[nIdx]);
        nIdx = nIdx + 1;
        pOut = pOut + 2;
    } while (nIdx < 0x10);
}

extern "C" int raise(int nSignal);
void sub_82AA9888(const char* pFile, const char* pExpr, int nLine); // assert failure (defined below)
extern const char Glob_820628C0[]; // ".\zeromem.c"
extern const char Glob_820628CC[]; // "dst != NULL"
extern const char Glob_820626E8[], Glob_820626F4[]; // "md != NULL", ".\\md5.c"

// retail 82AA9840 - PROVISIONAL name: wipe roughly nBytes of stack, 0x20 at a time, by recursion
void AI_MD5_WipeStack_82AA9840(unsigned nBytes);

// retail 82AA9888 - assert failure handler: ignores its arguments and raises signal 0x16 (SIGABRT)
void sub_82AA9888(const char* pFile, const char* pExpr, int nLine)
{
    raise(0x16);
}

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

// retail 82AA7D28 - MD5Init (md5.c)
void AI_MD5Init_82AA7D28(void* pCtx)
{
    unsigned* p = (unsigned*)pCtx;
    if (pCtx == 0)
        sub_82AA9888(Glob_820626E8, Glob_820626F4, 0xD1);
    p[2] = 0x67452301;
    p[3] = 0xEFCDAB89;
    p[4] = 0x98BADCFE;
    p[5] = 0x10325476;
    p[6] = 0;
    p[7] = 0;
    p[0] = 0;
    p[1] = 0;
}

// retail 82AA7DB0 - MD5Update (md5.c): ctx +0 bit count, +0x18 buffered byte count, +0x1C 64-byte buffer
#include <string.h>
void AI_MD5Transform_82AA7AB0(void* pCtx, const void* pBlock); // MD5 transform
extern const char Glob_820626FC[];                         // "buf != NULL"
int AI_MD5Update_82AA7DB0(void* pCtx, const void* pData, unsigned nLen)
{
    char* pBase = (char*)pCtx;
    const unsigned char* pIn = (const unsigned char*)pData;
    if (pCtx == 0)
        sub_82AA9888(Glob_820626E8, Glob_820626F4, 0xDA);
    if (pData == 0)
        sub_82AA9888(Glob_820626FC, Glob_820626F4, 0xDA);
    if (*(unsigned*)(pBase + 0x18) > 0x40)
        return 0x10;
    while (nLen != 0)
    {
        unsigned nBuf = *(unsigned*)(pBase + 0x18);
        if (nBuf == 0 && nLen >= 0x40)
        {
            AI_MD5Transform_82AA7AB0(pCtx, pIn);
            AI_MD5_WipeStack_82AA9840(0x54);
            pIn += 0x40;
            nLen -= 0x40;
            *(long long*)pBase += 0x200;
            continue;
        }
        unsigned nCopy = 0x40 - nBuf;
        if (nLen < nCopy)
            nCopy = nLen;
        memcpy(pBase + 0x1C + nBuf, pIn, nCopy);
        pIn += nCopy;
        nLen -= nCopy;
        *(unsigned*)(pBase + 0x18) = nBuf + nCopy;
        if (nBuf + nCopy == 0x40)
        {
            AI_MD5Transform_82AA7AB0(pCtx, pBase + 0x1C);
            AI_MD5_WipeStack_82AA9840(0x54);
            *(unsigned*)(pBase + 0x18) = 0;
            *(long long*)pBase += 0x200;
        }
    }
    return 0;
}

// retail 82AA7ED0 - MD5Final (md5.c): pad, append the little-endian bit count, emit the digest as little-endian words
extern const char Glob_82062708[]; // "hash != NULL"
int AI_MD5Final_82AA7ED0(void* pCtx, unsigned char* pHash)
{
    unsigned char* pBase = (unsigned char*)pCtx;
    if (pCtx == 0)
        sub_82AA9888(Glob_820626E8, Glob_820626F4, 0xE0);
    if (pHash == 0)
        sub_82AA9888(Glob_82062708, Glob_820626F4, 0xE1);
    unsigned nBuf = *(unsigned*)(pBase + 0x18);
    if (nBuf >= 0x40)
        return 0x10;
    *(long long*)pBase += (long long)((nBuf & 0x1FFFFFFF) * 8);
    pBase[0x1C + nBuf] = 0x80;
    nBuf = *(unsigned*)(pBase + 0x18) + 1;
    *(unsigned*)(pBase + 0x18) = nBuf;
    if (nBuf > 0x38)
    {
        while (nBuf < 0x40)
        {
            pBase[0x1C + *(unsigned*)(pBase + 0x18)] = 0;
            nBuf = *(unsigned*)(pBase + 0x18) + 1;
            *(unsigned*)(pBase + 0x18) = nBuf;
        }
        AI_MD5Transform_82AA7AB0(pCtx, pBase + 0x1C);
        AI_MD5_WipeStack_82AA9840(0x54);
        *(unsigned*)(pBase + 0x18) = 0;
    }
    while (*(unsigned*)(pBase + 0x18) < 0x38)
    {
        pBase[0x1C + *(unsigned*)(pBase + 0x18)] = 0;
        *(unsigned*)(pBase + 0x18) = *(unsigned*)(pBase + 0x18) + 1;
    }
    for (int i = 0; i < 8; i++)
        pBase[0x5B - i] = pBase[i];
    AI_MD5Transform_82AA7AB0(pCtx, pBase + 0x1C);
    AI_MD5_WipeStack_82AA9840(0x54);
    const unsigned char* pState = pBase + 8;
    for (int w = 0; w < 4; w++)
    {
        pHash[0] = pState[3];
        pHash[1] = pState[2];
        pHash[2] = pState[1];
        pHash[3] = pState[0];
        pState += 4;
        pHash += 4;
    }
    return 0;
}

// retail 82AA7AB0 - MD5 transform (table-driven; K at 820625E8, word index at 82062568, shifts at 820625A8)
extern const unsigned char Glob_82062568[64]; // message word index per step
extern const unsigned char Glob_820625A8[64]; // rotate amount per step
extern const unsigned Glob_820625E8[64];      // sine constants
void AI_MD5Transform_82AA7AB0(void* pCtx, const void* pBlock)
{
    unsigned* pState = (unsigned*)((char*)pCtx + 8);
    const unsigned char* pIn = (const unsigned char*)pBlock;
    unsigned x[16];
    for (int i = 0; i < 16; i++)
        x[i] = pIn[i * 4] | (pIn[i * 4 + 1] << 8) | (pIn[i * 4 + 2] << 16) | ((unsigned)pIn[i * 4 + 3] << 24);
    unsigned a = pState[0], b = pState[1], c = pState[2], d = pState[3];
    for (int i = 0; i < 64; i++)
    {
        unsigned f;
        if (i < 16)
            f = ((c ^ d) & b) ^ d;
        else if (i < 32)
            f = ((b ^ c) & d) ^ c;
        else if (i < 48)
            f = b ^ c ^ d;
        else
            f = (b | ~d) ^ c;
        unsigned t = f + x[Glob_82062568[i]] + Glob_820625E8[i] + a;
        unsigned r = Glob_820625A8[i] & 0x1F;
        a = d;
        d = c;
        c = b;
        b = ((t << r) | (t >> (32 - r))) + b;
    }
    pState[0] += a;
    pState[1] += b;
    pState[2] += c;
    pState[3] += d;
}

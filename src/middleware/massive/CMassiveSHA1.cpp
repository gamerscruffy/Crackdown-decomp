// Massive ad client SDK (third-party); PROVISIONAL raw-offset model of the SHA-1 context.
// Layout (evidenced): +0x00 H[5], +0x14/+0x18 length lo/hi, +0x1E message block[64], +0x60 computed, +0x64 corrupted.
extern char* sub_82AA2E80(char* pCtx); // pad message (returns the context)

// retail 82AA2FA0 - PROVISIONAL name: SHA1Result - finish the hash and write the 20-byte big-endian digest
int AI_CMassiveSHA1_Result_82AA2FA0(char* pThis, unsigned char* pDigest)
{
    if (pThis == 0 || pDigest == 0)
        return 1;
    int nRet = *(int*)(pThis + 0x64);
    if (nRet == 0)
    {
        if (*(int*)(pThis + 0x60) == 0)
        {
            pThis = sub_82AA2E80(pThis);
            short i = 0;
            do
            {
                *(unsigned char*)(pThis + i + 0x1E) = 0;
                i++;
            } while (i < 0x40);
            *(int*)(pThis + 0x14) = 0;
            *(int*)(pThis + 0x18) = 0;
            *(int*)(pThis + 0x60) = 1;
        }
        short j = 0;
        do
        {
            pDigest[j] = (unsigned char)(*(unsigned*)(pThis + (j >> 2) * 4) >> ((3 - (j & 3)) * 8));
            j++;
        } while (j < 0x14);
        nRet = 0;
    }
    return nRet;
}

extern char* sub_82AA2C18(char* pCtx); // process message block (returns the context)

// retail 82AA2E80 - PROVISIONAL name: SHA1PadMessage - 0x80 terminator, zero fill, 64-bit big-endian bit length, final block
char* AI_CMassiveSHA1_PadMessage_82AA2E80(char* pThis)
{
    unsigned short nIdx = *(unsigned short*)(pThis + 0x1C);
    *(unsigned char*)(nIdx + pThis + 0x1E) = 0x80;
    unsigned short nNext = (unsigned short)(*(short*)(pThis + 0x1C) + 1);
    *(unsigned short*)(pThis + 0x1C) = nNext;
    if (nIdx < 0x38)
    {
        while (nNext < 0x38)
        {
            *(unsigned char*)(*(unsigned short*)(pThis + 0x1C) + pThis + 0x1E) = 0;
            nNext = (unsigned short)(*(short*)(pThis + 0x1C) + 1);
            *(unsigned short*)(pThis + 0x1C) = nNext;
        }
    }
    else
    {
        while (nNext < 0x40)
        {
            *(unsigned char*)(*(unsigned short*)(pThis + 0x1C) + pThis + 0x1E) = 0;
            nNext = (unsigned short)(*(short*)(pThis + 0x1C) + 1);
            *(unsigned short*)(pThis + 0x1C) = nNext;
        }
        pThis = sub_82AA2C18(pThis);
        while (*(unsigned short*)(pThis + 0x1C) < 0x38)
        {
            *(unsigned char*)(*(unsigned short*)(pThis + 0x1C) + pThis + 0x1E) = 0;
            *(short*)(pThis + 0x1C) = (short)(*(short*)(pThis + 0x1C) + 1);
        }
    }
    unsigned nHi = *(unsigned*)(pThis + 0x18);
    unsigned nLo = *(unsigned*)(pThis + 0x14);
    *(unsigned char*)(pThis + 0x59) = (unsigned char)nHi;
    *(unsigned char*)(pThis + 0x5D) = (unsigned char)nLo;
    *(unsigned char*)(pThis + 0x57) = (unsigned char)(nHi >> 16);
    *(unsigned char*)(pThis + 0x58) = (unsigned char)(nHi >> 8);
    *(unsigned char*)(pThis + 0x5B) = (unsigned char)(nLo >> 16);
    *(unsigned char*)(pThis + 0x5C) = (unsigned char)(nLo >> 8);
    *(unsigned char*)(pThis + 0x56) = (unsigned char)(nHi >> 24);
    *(unsigned char*)(pThis + 0x5A) = (unsigned char)(nLo >> 24);
    return sub_82AA2C18(pThis);
}

// retail 82AA2C18 - PROVISIONAL name: SHA1ProcessMessageBlock (standard SHA-1 compression of the 64-byte block at +0x1E)
char* AI_CMassiveSHA1_ProcessBlock_82AA2C18(char* pThis)
{
    unsigned W[80];
    unsigned* H = (unsigned*)pThis;
    const unsigned char* pBlock = (const unsigned char*)(pThis + 0x1E);
    int t;
    for (t = 0; t < 16; t++)
    {
        W[t] = ((unsigned)pBlock[t * 4] << 24) | ((unsigned)pBlock[t * 4 + 1] << 16)
             | ((unsigned)pBlock[t * 4 + 2] << 8) | (unsigned)pBlock[t * 4 + 3];
    }
    for (t = 16; t < 80; t++)
    {
        unsigned x = W[t - 3] ^ W[t - 8] ^ W[t - 14] ^ W[t - 16];
        W[t] = (x << 1) | (x >> 31);
    }
    unsigned A = H[0], B = H[1], C = H[2], D = H[3], E = H[4];
    for (t = 0; t < 80; t++)
    {
        unsigned f, k;
        if (t < 20)      { f = (B & C) | (~B & D);          k = 0x5A827999; }
        else if (t < 40) { f = B ^ C ^ D;                   k = 0x6ED9EBA1; }
        else if (t < 60) { f = (B & C) | (B & D) | (C & D); k = 0x8F1BBCDC; }
        else             { f = B ^ C ^ D;                   k = 0xCA62C1D6; }
        unsigned nTemp = ((A << 5) | (A >> 27)) + f + E + W[t] + k;
        E = D;
        D = C;
        C = (B << 30) | (B >> 2);
        B = A;
        A = nTemp;
    }
    H[0] += A;
    H[1] += B;
    H[2] += C;
    H[3] += D;
    H[4] += E;
    *(unsigned short*)(pThis + 0x1C) = 0;
    return pThis;
}

// retail 82AA3078 - PROVISIONAL name: SHA1Input - feed nLen bytes (0 success, 1 null, 3 state error, else corrupted code)
int AI_CMassiveSHA1_Input_82AA3078(char* pThis, const unsigned char* pData, unsigned nLen)
{
    if (nLen != 0)
    {
        if (pThis == 0 || pData == 0)
            return 1;
        if (*(int*)(pThis + 0x60) != 0)
        {
            *(int*)(pThis + 0x64) = 3;
            return 3;
        }
        if (*(int*)(pThis + 0x64) != 0)
            return *(int*)(pThis + 0x64);
        do
        {
            nLen--;
            if (*(int*)(pThis + 0x64) != 0)
                return 0;
            *(unsigned char*)(*(unsigned short*)(pThis + 0x1C) + pThis + 0x1E) = *pData;
            short nIdx = (short)(*(short*)(pThis + 0x1C) + 1);
            unsigned nLow = *(unsigned*)(pThis + 0x14) + 8;
            *(unsigned*)(pThis + 0x14) = nLow;
            *(short*)(pThis + 0x1C) = nIdx;
            if (nLow == 0)
            {
                unsigned nHigh = *(unsigned*)(pThis + 0x18) + 1;
                *(unsigned*)(pThis + 0x18) = nHigh;
                if (nHigh == 0)
                    *(int*)(pThis + 0x64) = 1;
            }
            if (nIdx == 0x40)
                AI_CMassiveSHA1_ProcessBlock_82AA2C18(pThis);
            pData++;
        } while (nLen != 0);
    }
    return 0;
}

// retail 82AA2BA8 (SHA1Reset, PROVISIONAL name): initialises the SHA-1 context (length counters +0x14/+0x18, block index +0x1C, state words +0x00..+0x10, flags +0x60/+0x64); returns 1 for a null context, else 0
int sub_82AA2BA8(char* pCtx)
{
    if (pCtx == 0)
        return 1;
    *(unsigned*)(pCtx + 0x14) = 0;
    *(unsigned*)(pCtx + 0x18) = 0;
    *(unsigned short*)(pCtx + 0x1C) = 0;
    *(unsigned*)(pCtx + 0x00) = 0x67452301;
    *(unsigned*)(pCtx + 0x04) = 0xEFCDAB89;
    *(unsigned*)(pCtx + 0x08) = 0x98BADCFE;
    *(unsigned*)(pCtx + 0x0C) = 0x10325476;
    *(unsigned*)(pCtx + 0x10) = 0xC3D2E1F0;
    *(unsigned*)(pCtx + 0x60) = 0;
    *(unsigned*)(pCtx + 0x64) = 0;
    return 0;
}
extern void* sub_82ABDE40(void* pDst, int nVal, unsigned nSize);    // memset
extern void* sub_82ABDF90(void* pDst, const void* pSrc, unsigned nSize); // memcpy
extern void* (*g_f82BA37F4)(unsigned nSize);                        // SDK alloc hook

// retail 82AA3160 - PROVISIONAL name: HMAC-SHA1(data, key); returns a freshly allocated 20-byte digest (0 on alloc failure)
unsigned char* AI_CMassiveSHA1_HmacSha1_82AA3160(const unsigned char* pData, unsigned nDataLen, const unsigned char* pKey, int nKeyLen)
{
    char ctx[0x68];
    unsigned char digest[0x14];
    unsigned char ipad[0x41];
    unsigned char opad[0x41];
    if (nKeyLen > 0x40)
    {
        sub_82AA2BA8(ctx);
        AI_CMassiveSHA1_Input_82AA3078(ctx, pKey, nKeyLen);
        AI_CMassiveSHA1_Result_82AA2FA0(ctx, digest);
        pKey = digest;
        nKeyLen = 0x14;
    }
    sub_82ABDE40(ipad, 0, 0x41);
    sub_82ABDE40(opad, 0, 0x41);
    sub_82ABDF90(ipad, pKey, nKeyLen);
    sub_82ABDF90(opad, pKey, nKeyLen);
    int i = 0;
    do
    {
        unsigned char* pI = ipad + i;
        unsigned char* pO = opad + i;
        i++;
        *pI = *pI ^ 0x36;
        *pO = *pO ^ 0x5C;
    } while (i < 0x40);
    sub_82AA2BA8(ctx);
    AI_CMassiveSHA1_Input_82AA3078(ctx, ipad, 0x40);
    AI_CMassiveSHA1_Input_82AA3078(ctx, pData, nDataLen);
    AI_CMassiveSHA1_Result_82AA2FA0(ctx, digest);
    sub_82AA2BA8(ctx);
    AI_CMassiveSHA1_Input_82AA3078(ctx, opad, 0x40);
    AI_CMassiveSHA1_Input_82AA3078(ctx, digest, 0x14);
    AI_CMassiveSHA1_Result_82AA2FA0(ctx, digest);
    unsigned char* pOut = (unsigned char*)g_f82BA37F4(0x14);
    if (pOut == 0)
        return 0;
    sub_82ABDF90(pOut, digest, 0x14);
    return pOut;
}

// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/SignIn/DLCValidate.cpp
// Owner evidenced by the __FILE__ string passed to the allocator.
#include <xtl.h>
#include "../../../fundamental/Memory.h"

extern int sub_8237A240(void* pFile, const wchar_t* pName, unsigned nAccess, int a, int b); // cFile::Open
extern bool cFile_IsEOF(void* pFile);                                        // retail cFile::IsEOF
extern void cFile_Dtor(void* pFile);                                         // retail cFile::~cFile
extern void sub_8267AFB8(void* pCtx, unsigned int* pBlock);                  // retail 8267AFB8, MD5 transform
extern void sub_8267BC90(void* pDigest, void* pCtx);                         // retail 8267BC90, digest final
extern void cMemoryBlock_Ctor(void* pBlock, void* pMem, int n);              // retail cMemoryBlock::cMemoryBlock(void*)
extern void cMemoryBlock_Deallocate(void* pBlock);                           // retail cMemoryBlock::Deallocate

struct cDlcFile // retail cFile (vtable 82088280)
{
    const void* m_pVtbl;
    HANDLE m_hFile;
};
extern const void* const g_apDlcFileVtbl_82088280[];

struct cDlcDigest
{
    unsigned int m_anState[4];
    unsigned __int64 m_an64[9];
};

struct tMD5Context
{
    unsigned int  m_aState[4];  // +0x00
    unsigned int  m_aCount[2];  // +0x10, bits
    unsigned char m_aBuffer[64]; // +0x18
};

// the digest works on little-endian words
static inline void MD5ByteReverse(unsigned int* pWords)
{
    for (int i = 16; i != 0; --i, ++pWords)
    {
        unsigned char* p = (unsigned char*)pWords;
        *pWords = ((((p[3] << 8) | p[2]) << 8 | p[1]) << 8) | p[0];
    }
}

// retail 8267BB20 (PROVISIONAL name): MD5 digest update.
void DLC_MD5Update_8267BB20(void* pCtx, const void* pData, unsigned int nLen)
{
    tMD5Context* pContext = (tMD5Context*)pCtx;
    const unsigned char* pSrc = (const unsigned char*)pData;
    unsigned int nBits = pContext->m_aCount[0];
    if ((pContext->m_aCount[0] = nBits + (nLen << 3)) < nBits)
        ++pContext->m_aCount[1];
    pContext->m_aCount[1] += nLen >> 29;
    unsigned int nUsed = (nBits >> 3) & 0x3F;
    if (nUsed != 0)
    {
        unsigned int nFree = 0x40 - nUsed;
        unsigned char* pDst = pContext->m_aBuffer + nUsed;
        if (nLen < nFree)
        {
            memcpy(pDst, pSrc, nLen);
            return;
        }
        memcpy(pDst, pSrc, nFree);
        MD5ByteReverse((unsigned int*)pContext->m_aBuffer);
        sub_8267AFB8(pContext, (unsigned int*)pContext->m_aBuffer);
        pSrc += nFree;
        nLen -= nFree;
    }
    while (nLen >= 0x40)
    {
        memcpy(pContext->m_aBuffer, pSrc, 0x40);
        MD5ByteReverse((unsigned int*)pContext->m_aBuffer);
        sub_8267AFB8(pContext, (unsigned int*)pContext->m_aBuffer);
        pSrc += 0x40;
        nLen -= 0x40;
    }
    memcpy(pContext->m_aBuffer, pSrc, nLen);
}

// retail 8267AA68 - PROVISIONAL name: digests a DLC file in 1 MB blocks. Returns 1 when the file was read.
int DLC_ValidateFile_8267AA68(const wchar_t* pName, void* pDigestOut)
{
    cDlcFile file;
    file.m_pVtbl = g_apDlcFileVtbl_82088280;
    file.m_hFile = INVALID_HANDLE_VALUE;
    if ((unsigned char)sub_8237A240(&file, pName, 0x80000000, 0, 1)) {
        cDlcDigest ctx;
        ctx.m_anState[1] = 0;
        ctx.m_anState[2] = 0;
        ctx.m_anState[3] = 0;
        for (int i = 0; i < 9; i++)
            ctx.m_an64[i] = 0;
        ctx.m_anState[0] = 0x67452301;
        ctx.m_anState[1] = 0xEFCDAB89;
        ctx.m_anState[2] = 0x98BADCFE;
        ctx.m_anState[3] = 0x10325476;
        void* pBuffer = Fun_Runtime::FunMalloc(0x100000, 0, (eMemType)0x23, false, Fun_Runtime::eMemCtorType_None,
                                               "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/SignIn/DLCValidate.cpp", 0x23);
        if (pBuffer != 0) {
            while (!cFile_IsEOF(&file)) {
                DWORD nRead = 0;
                ReadFile(file.m_hFile, pBuffer, 0x100000, &nRead, 0);
                DLC_MD5Update_8267BB20(&ctx, pBuffer, nRead);
            }
            sub_8267BC90(pDigestOut, &ctx);
            cMemoryBlock_Ctor(&ctx, pBuffer, 0);
            cMemoryBlock_Deallocate(&ctx);
            cFile_Dtor(&file);
            return 1;
        }
    }
    if (file.m_hFile != INVALID_HANDLE_VALUE)
        CloseHandle(file.m_hFile);
    return 0;
}

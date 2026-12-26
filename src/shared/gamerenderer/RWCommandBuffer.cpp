// z:\rtw\depts\prog\libraries\shared\gamerenderer\RWCommandBuffer.cpp (partial)
#include <xtl.h>
#include <xgraphics.h>
#include "fundamental/Memory.h"

struct sBoundShaderFileHeader
{
    unsigned int m_nShaders;
    unsigned int m_nRecordBytes;
    unsigned int m_nVirtualBytes;
    unsigned int m_nPhysicalBytes;
};

struct sBoundShaderRecord
{
    unsigned int m_nHash;
    unsigned int m_nShader;              // file offset until loaded, then the shader
    union { unsigned int m_nPhysical; sBoundShaderRecord* m_pNext; };
};

int g_nBoundShaders_82DE2798;
sBoundShaderRecord* g_apBoundShaders_82D825C0[32];

struct sBoundShaderState_82DE2778
{
    unsigned int m_nCount;                 // +0x00 number of words of g_anBoundShaderKey_82D82640 that take part in the hash
    char m_Unknown04[0x10 - 0x04];
    char* m_pShader;                       // +0x10 its +0x10 is the shader's own hash
    char m_Unknown14[0x1C - 0x14];
    D3DVertexDeclaration* m_pDeclaration;  // +0x1C its +0x10 caches the declaration hash
};
extern sBoundShaderState_82DE2778 g_BoundShaderState_82DE2778;
extern unsigned int g_anBoundShaderKey_82D82640[];

// retail 823BC678 - PROVISIONAL name: hash of the current bound shader state (vertex declaration hash, cached in the declaration, plus the shader hash plus the key words).
unsigned int ComputeBoundShaderHash_823BC678()
{
    char* pDecl = (char*)g_BoundShaderState_82DE2778.m_pDeclaration;
    unsigned int nShaderHash = *(unsigned int*)(g_BoundShaderState_82DE2778.m_pShader + 0x10);
    unsigned int nDeclHash = *(unsigned int*)(pDecl + 0x10);
    if (nDeclHash == 0)
    {
        unsigned int nCount = 0x100;
        unsigned char aElements[0x100 * 12];
        D3DVertexDeclaration_GetDeclaration((D3DVertexDeclaration*)pDecl, (D3DVERTEXELEMENT9*)aElements, &nCount);
        unsigned int nHash = 0;
        const unsigned char* pElem = aElements;
        for (unsigned int i = nCount; i != 0; --i)
        {
            for (unsigned int b = 0; b < 11; ++b)
                nHash = (nHash * 33) ^ pElem[b];
            pElem += 12;
        }
        nDeclHash = nHash;
        *(unsigned int*)(pDecl + 0x10) = nHash;
    }
    unsigned int nKey = g_BoundShaderState_82DE2778.m_nCount;
    if (nKey != 0)
    {
        unsigned int nWords = nKey;
        const unsigned int* pWord = g_anBoundShaderKey_82D82640;
        do
        {
            nKey = (nKey * 33) ^ *pWord++;
        } while (--nWords != 0);
    }
    return nKey + nDeclHash + nShaderHash;
}

// retail 823BC758 - PROVISIONAL name: looks the current bound shader state up in the hash table the boundshaders.bsh loader fills; null when absent.
unsigned int FindBoundShader_823BC758()
{
    unsigned int nHash = ComputeBoundShaderHash_823BC678();
    for (sBoundShaderRecord* p = g_apBoundShaders_82D825C0[(nHash >> 6) & 0x1f]; p != 0; p = p->m_pNext)
    {
        if (p->m_nHash == nHash)
            return p->m_nShader;
    }
    return 0;
}

// retail 823BC8C8 - PROVISIONAL name: loads d:\boundshaders.bsh and hashes its vertex shaders.
void LoadBoundShaders_823BC8C8()
{
    HANDLE hFile = CreateFileA("d:\\boundshaders.bsh", GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return;

    DWORD nRead;
    sBoundShaderFileHeader header = { 0 };
    ReadFile(hFile, &header, sizeof(header), &nRead, NULL);
    sBoundShaderRecord* pRecords = new sBoundShaderRecord[header.m_nRecordBytes / sizeof(sBoundShaderRecord)];
    ReadFile(hFile, pRecords, header.m_nRecordBytes, &nRead, NULL);
    char* pVirtual = new((eMemType)0x2c, "z:\\rtw\\depts\\prog\\libraries\\shared\\gamerenderer\\RWCommandBuffer.cpp", 0x736) char[header.m_nVirtualBytes];
    ReadFile(hFile, pVirtual, header.m_nVirtualBytes, &nRead, NULL);
    char* pPhysical = (char*)Fun_Runtime::FunMalloc_Contiguous(header.m_nPhysicalBytes, 0x20, (eMemType)0x2c, 0x404, (Fun_Runtime::eMemCtorType)0,
        "z:\\rtw\\depts\\prog\\libraries\\shared\\gamerenderer\\RWCommandBuffer.cpp", 0x742);
    ReadFile(hFile, pPhysical, header.m_nPhysicalBytes, &nRead, NULL);

    g_nBoundShaders_82DE2798 += header.m_nShaders;
    for (unsigned int i = 0; i < header.m_nShaders; ++i)
    {
        sBoundShaderRecord& record = pRecords[i];
        char* pShader = pVirtual + record.m_nShader;
        XGRegisterVertexShader((D3DVertexShader*)pShader, pPhysical + record.m_nPhysical);
        record.m_nShader = (unsigned int)pShader;
        unsigned int nBucket = (record.m_nHash >> 6) & 0x1f;
        record.m_pNext = g_apBoundShaders_82D825C0[nBucket];
        g_apBoundShaders_82D825C0[nBucket] = &record;
    }
    CloseHandle(hFile);
}

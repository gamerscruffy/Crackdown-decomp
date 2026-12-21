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

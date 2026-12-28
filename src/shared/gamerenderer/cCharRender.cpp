// z:\rtw\depts\prog\libraries\shared\gamerenderer\cCharRender.cpp (part; PROVISIONAL layout)
// Owner evidence: 823B9708 is only called from 823BAEF8, whose strings (B_SMSHP_R, B_SMSHP, B_SMSH) and caller chain
// name cCharRender.cpp; the neighbouring helpers 823B88A8/823B8980/823B7F88/823B8268 sit in the same address range.
#include <stdlib.h>
#include <xtl.h>
#include <xgraphics.h>
#include "fundamental/Memory.h"

int cCharRender_CreateVB_823B88A8(void* pOut, unsigned nVertices, unsigned nStride, unsigned nUsage);  // retail 823B88A8
int cCharRender_CreateIB_823B8980(void* pOut, unsigned nIndices, unsigned nUsage);                    // retail 823B8980
extern void* sub_826AC8F0(void* pRes, int nFlags, int nA, unsigned nBase, int nB, unsigned nBase2, unsigned nSize, int nC); // retail D3D::LockResource
extern void D3DResource_UnlockInline_823B98EC(void* pResource, unsigned nBase); // inlined D3D::UnlockResource tail (atomic ref drop + cache flush), declared only

// retail 823B9708 (PROVISIONAL name): duplicates a mesh description. The 0x20-byte copy keeps the first two words, and
// holds a vertex-buffer record (+0x10: buffer, count) and an index-buffer record (+0x18: buffer, count) whose contents
// are copied from the source's CPU-side arrays (source +8 / +0xC point at {array, count}).
char* cCharRender_CloneMesh_823B9708(char* pSrc)
{
    char* pCopy = (char*)malloc(0x20);
    *(int*)(pCopy + 0x00) = *(int*)(pSrc + 0x00);
    *(char**)(pCopy + 0x08) = pCopy + 0x10;
    *(int*)(pCopy + 0x04) = *(int*)(pSrc + 0x04);
    *(char**)(pCopy + 0x0C) = pCopy + 0x18;
    *(int*)(pCopy + 0x14) = *(int*)(*(char**)(pSrc + 0x08) + 4);
    *(int*)(pCopy + 0x1C) = *(int*)(*(char**)(pSrc + 0x0C) + 4);

    unsigned nVertices = *(unsigned*)(*(char**)(pCopy + 0x08) + 4);
    unsigned* pVB = 0;
    cCharRender_CreateVB_823B88A8(&pVB, nVertices, 0x18, 0x1F);
    *(unsigned**)*(char**)(pCopy + 0x08) = pVB;
    const unsigned char* pSrcVertex = *(const unsigned char**)*(char**)(pSrc + 0x08);
    unsigned char* pDst = (unsigned char*)sub_826AC8F0(pVB, 0xA, 0, pVB[6] & ~3u, 0, pVB[6] & ~3u, pVB[7] & 0x03FFFFFC, 0);
    for (unsigned i = 0; i < nVertices; i++)
    {
        for (int b = 0; b < 0x18; b++)   // 0x18-byte vertex: 4 halves, 2 words, 8 bytes
            pDst[b] = pSrcVertex[b];
        pSrcVertex += 0x18;
        pDst += 0x18;
    }
    D3DResource_UnlockInline_823B98EC(pVB, pVB[6] & ~3u);

    unsigned nIndices = *(unsigned*)(*(char**)(pCopy + 0x0C) + 4);
    unsigned* pIB = 0;
    cCharRender_CreateIB_823B8980(&pIB, nIndices, 0x1F);
    *(unsigned**)*(char**)(pCopy + 0x0C) = pIB;
    const unsigned short* pSrcIndex = *(const unsigned short**)*(char**)(pSrc + 0x0C);
    unsigned short* pDstIndex = (unsigned short*)sub_826AC8F0(pIB, 0xC, 0, pIB[6], 0, pIB[6], pIB[7], 2);
    for (unsigned i = 0; i < nIndices; i++)
        *pDstIndex++ = *pSrcIndex++;
    D3DResource_UnlockInline_823B98EC(pIB, pIB[6]);
    return pCopy;
}

#include <string.h>

extern char* sub_823BADA8(char* pArg);                       // retail 823BADA8
extern void  sub_82345A30(char* pMesh, int nArg);            // retail 82345A30
extern void  sub_823B7F88(char* pMesh, int nArg);            // retail 823B7F88
extern void  sub_823B8268(char* pMesh, int nArg);            // retail 823B8268
extern void  sub_D3DFixupSkin(char* pMesh);                  // retail D3DFixupSkin
extern void  sub_D3DFixupSkinReduced(char* pMesh);           // retail D3DFixupSkinReduced
extern float** sub_FindScale(char* pTable, int nA, int nId); // retail sAnimEntryTable::FindScale
extern void  sub_8233A9D0(int nArg);                         // retail 8233A9D0
extern void  sub_cMemoryBlock_ctor(void* pBlock, void* pData, int nArg);   // retail cMemoryBlock::cMemoryBlock(void*)
extern void  sub_cMemoryBlock_Deallocate(void* pBlock);                     // retail cMemoryBlock::Deallocate
extern int   g_82D07F98[];                                   // retail 82D07F98
extern int   g_82DE2758;                                     // retail 82DE2758
extern char  g_83055AB0[];                                   // retail 83055AB0 (crowd anim scale table)

// retail 823BAEF8 (PROVISIONAL name): builds the six per-LOD mesh entries of a character render object.
int cCharRender_BuildMeshes_823BAEF8(char* pThis, char* pArg)
{
    const char* pName = *(const char**)(pArg + 0x34);
    g_82DE2758 = g_82D07F98[1];
    char* pRes = sub_823BADA8(*(char**)(pThis + 0xCC));
    *(char**)(pThis + 0xD0) = pRes;
    if (!pRes)
        return 0;
    *(int*)(pThis + 0x13C) = *(int*)(pThis + 0x138);
    char* pHolder = *(char**)(pThis + 0x134);
    if (pHolder)
        *(int*)(pThis + 0x13C) = ((int (*)(char*))(*(void***)pHolder)[0x28 / 4])(pHolder);

    char* p = pThis + 0x104;
    for (int i = 0; i < 6; i++, p += 4)
    {
        char* pFirst = *(char**)(p - 0x30);
        if (pFirst)
        {
            char* pMesh = ((char* (*)(char*))(*(void***)pFirst)[0x28 / 4])(pFirst);
            *(char**)(p - 0x18) = pMesh;
            if (!pMesh)
                return 0;
        }
        char* pEntry = *(char**)p;
        if (!pEntry)
            continue;
        const char* pEntryName = *(const char**)(pEntry + 0x10);
        if (strcmp(pEntryName, "B_SMSH") == 0)
        {
            *(unsigned char*)(pThis + 0x140) = 0;
            *(int*)(pThis + 0x144) = 0x24;
            char* pM = *(char**)p;
            pM = ((char* (*)(char*))(*(void***)pM)[0x28 / 4])(pM);
            if (!pM)
                continue;
            sub_82345A30(pM, *(int*)(pThis + 0x13C));
            char* pClone = cCharRender_CloneMesh_823B9708(pM);
            *(char**)(p + 0x18) = pClone;
            *(int*)(*(char**)p + 0x14) = 0;
            char block[0x20];
            sub_cMemoryBlock_ctor(block, pM, 0);
            sub_cMemoryBlock_Deallocate(block);
        }
        else if (strcmp(pEntryName, "B_SMSHP") == 0)
        {
            *(unsigned char*)(pThis + 0x140) = 0;
            *(int*)(pThis + 0x144) = 0x24;
            char* pM = *(char**)p;
            pM = ((char* (*)(char*))(*(void***)pM)[0x28 / 4])(pM);
            sub_823B7F88(pM, *(int*)(pThis + 0x13C));
            sub_D3DFixupSkin(pM);
        }
        else if (strcmp(pEntryName, "B_SMSHP_R") == 0)
        {
            *(unsigned char*)(pThis + 0x140) = 1;
            *(int*)(pThis + 0x144) = 0x18;
            char* pM = *(char**)p;
            pM = ((char* (*)(char*))(*(void***)pM)[0x28 / 4])(pM);
            sub_823B8268(pM, *(int*)(pThis + 0x13C));
            sub_D3DFixupSkinReduced(pM);
            *(char**)(p + 0x18) = pM;
        }
    }

    if (strstr(pName, "Civ"))
    {
        int nArg = *(int*)(pArg + 0x200);
        char* pAnim = ((char* (*)(char*, int))(*(void***)pArg)[0x48 / 4])(pArg, 0);
        float fA = **sub_FindScale(pAnim, 0, 0xDAD);
        float fB = **sub_FindScale(pAnim, 0, 0xDB4);
        char* pTab = g_83055AB0;
        int idx = *(int*)(pTab + 0x2810);
        *(float*)(pTab + 0x2E04 + idx * 8) = fB;
        *(float*)(pTab + 0x2E08 + idx * 8) = fA;
        sub_8233A9D0(nArg);
        char* pBase = pAnim ? pAnim + 0x90 : 0;
        *(float*)(pTab + 0x2EA4 + idx * 4) = *(float*)(pBase + 0x1C);
        *(float*)(pTab + 0x2EF4 + idx * 4) = *(float*)(pBase + 0x8);
        *(char**)(pTab + 0x2F44 + idx * 4) = pArg;
    }
    *(unsigned char*)pThis = 1;
    return 1;
}

extern void  sub_823466B8(char* pMesh);                      // retail 823466B8
extern int   sub_8294D538(char* pObj, void* pBuf, int nSize, int nFlags, int nA); // retail 8294D538
extern char* g_82DE23D4;                                     // retail 82DE23D4 (default resource table)

// retail 823BADA8 (PROVISIONAL name): resolves a resource entry to its data pointer ("DDST" entries return it directly).
char* sub_823BADA8(char* pArg)
{
    const char* pA = *(const char**)(pArg + 0x10);
    const char* pB = "DDST";
    char cA, cB;
    do
    {
        cA = *pA;
        cB = *pB;
        if (cA == '\0')
            break;
        pA++;
        pB++;
    } while (cA == cB);
    char* pData = ((char* (*)(char*))(*(void***)pArg)[0x28 / 4])(pArg);
    if (cA == cB)
        return pData;
    if (!pData)
        return 0;
    __declspec(align(8)) char buf[0x28];
    sub_8294D538(pData, buf, 0x28, 0x20003, 0);
    return *(char**)(buf + 0x10);
}

// retail 823BB230 (PROVISIONAL name): resolves the five LOD entries' textures/meshes for a character render object.
int cCharRender_ResolveMeshes_823BB230(char* pThis, char* pArg)
{
    *(int*)(pThis + 0x144) = 0x24;
    *(unsigned char*)(pThis + 0x140) = 0;
    char* pSlot = pThis + 0xA4;
    for (int i = 0; i < 5; i++, pSlot += 4)
    {
        int nType = ((int (*)(char*, int))(*(void***)pArg)[0x58 / 4])(pArg, i & 0xFF);
        int nVal;
        if (nType < 5)
            nVal = *(int*)(g_82DE23D4 + (nType + 0x6B) * 4);
        else
            nVal = 0;
        *(int*)(pSlot + 0x14) = nVal;
        char* pObj = *(char**)pSlot;
        if (pObj)
            *(int*)(pSlot + 0x14) = ((int (*)(char*))(*(void***)pObj)[0x28 / 4])(pObj);
    }
    int* p = (int*)(pThis + 0x54);
    for (int n = 5; n != 0; n--, p++)
    {
        char* pA = (char*)p[0];
        p[5] = ((int (*)(char*))(*(void***)pA)[0x28 / 4])(pA);
        char* pB = (char*)p[10];
        char* pMesh = ((char* (*)(char*))(*(void***)pB)[0x28 / 4])(pB);
        sub_823B7F88(pMesh, p[0x19]);
        sub_823466B8(pMesh);
        p[0xF] = (int)pMesh;
    }
    int* q = (int*)(pThis + 4);
    for (int n = 5; n != 0; n--, q += 4)
    {
        q[0] = (int)sub_823BADA8((char*)q[2]);
        q[1] = (int)sub_823BADA8((char*)q[3]);
    }
    *(unsigned char*)pThis = 1;
    return 1;
}

// retail 823BAE78 (PROVISIONAL name): builds the render meshes once, picking the plain or skinned path.
int cCharRender_Build_823BAE78(char* pThis, char* pArg)
{
    if (pThis[1] == 0)
        return 0;
    if (pThis[0] != 0)
        return 1;
    if (pThis[2] == 0)
        return cCharRender_BuildMeshes_823BAEF8(pThis, pArg);
    return cCharRender_ResolveMeshes_823BB230(pThis, pArg);
}

// retail 823B88A8 / 823B8980 (PROVISIONAL names): allocate write-combined physical memory for a vertex / index buffer,
// build its D3D header on the heap and point it at the memory (only called from CloneMesh)
int cCharRender_CreateVB_823B88A8(void* pOut, unsigned nVertices, unsigned nStride, unsigned nUsage)
{
    unsigned int nBytes = (nVertices * nStride + 0x1F) & ~0x1F;
    Fun_Runtime::cMemoryBlock block(Fun_Runtime::cMemoryAttributes_Contiguous(nBytes, 4, (eMemType)0x1F, 0x404));
    if (block.Attributes().MemoryPool() == Fun_Runtime::eMemoryPool_ContiguousPhysical)
        block.AllocatePhysical();
    else
        block.Allocate();
    void* pData = (char*)block.MemoryUser() + 0x18;
    D3DVertexBuffer* pVB = new D3DVertexBuffer;
    *(D3DVertexBuffer**)pOut = pVB;
    XGSetVertexBufferHeader(nBytes, 0, D3DPOOL_DEFAULT, 0, pVB);
    XGOffsetResourceAddress(*(D3DVertexBuffer**)pOut, pData);
    return 1;
}

int cCharRender_CreateIB_823B8980(void* pOut, unsigned nIndices, unsigned nUsage)
{
    unsigned int nBytes = (nIndices * 2 + 0x1F) & ~0x1F;
    Fun_Runtime::cMemoryBlock block(Fun_Runtime::cMemoryAttributes_Contiguous(nBytes, 4, (eMemType)0x1F, 0x404));
    if (block.Attributes().MemoryPool() == Fun_Runtime::eMemoryPool_ContiguousPhysical)
        block.AllocatePhysical();
    else
        block.Allocate();
    void* pData = (char*)block.MemoryUser() + 0x18;
    D3DIndexBuffer* pIB = new D3DIndexBuffer;
    *(D3DIndexBuffer**)pOut = pIB;
    XGSetIndexBufferHeader(nBytes, 0, D3DFMT_INDEX16, D3DPOOL_DEFAULT, 0, pIB);
    XGOffsetResourceAddress(*(D3DIndexBuffer**)pOut, pData);
    return 1;
}

// retail 823B8810. PROVISIONAL name
bool cCharRender_ParseLevel_823B8810(const char* pName, int* pLevel)
{
    char aName[256];
    strcpy(aName, pName);
    _strlwr(aName);
    *pLevel = -1;
    char* pFound = strstr(aName, "level");
    if (pFound != 0) {
        *pLevel = atoi(pFound + 5) - 1;
    }
    return *pLevel != -1;
}

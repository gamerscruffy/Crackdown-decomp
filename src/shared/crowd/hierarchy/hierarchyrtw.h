// z:\rtw\depts\prog\libraries\shared\crowd\hierarchy\hierarchyrtw.h (PARTIAL: only what the crowd resource handlers use)
// Function names from Burn's hierarchyRTW.obj; CD1's resource layouts are not in any PDB, so struct names are PROVISIONAL.
#ifndef HIERARCHYRTW_H
#define HIERARCHYRTW_H

// PROVISIONAL: a buffer reference inside a loaded skin. Before the fixup m_pResource points at the raw vertex/index
// data; the skin handler replaces it with a D3D buffer header pointing at that data.
struct sHierarchyBufferRef
{
    void* m_pResource;     // +0x00
    unsigned int m_nCount; // +0x04 vertex/index count
};

// PROVISIONAL: the start of a loaded B_PSKN / B_PSKN_R resource; the two pointers are stored as offsets.
struct sHierarchySkin
{
    unsigned int m_nNumVertexBuffers;  // +0x00
    unsigned int m_nNumIndexBuffers;   // +0x04
    sHierarchyBufferRef* m_pVertices;  // +0x08
    sHierarchyBufferRef* m_pIndices;   // +0x0C
};

// PROVISIONAL: the skinned vertex of each path; bone indices are matrix numbers times 3.
struct sHierarchySkinVertex
{
    unsigned char m_Unknown00[0x1C];
    unsigned char m_aBones[4];   // +0x1C
    unsigned char m_aWeights[4]; // +0x20
};
struct sHierarchySkinVertexReduced
{
    unsigned char m_Unknown00[0x10];
    unsigned char m_aBones[4];   // +0x10
    unsigned char m_aWeights[4]; // +0x14
};

// PROVISIONAL: the start of a loaded BASE_B_PANIM resource (offsets relocated by HierarchyFixupPANMB).
struct sHierarchyBaseAnim
{
    unsigned int m_nNumAnims;       // +0x00
    unsigned int m_Unknown04;
    unsigned char* m_pData;         // +0x08 stored as an offset from the resource start
    unsigned char** m_ppAnims;      // +0x0C stored as an offset; each entry is an offset too
};

void* HierarchyFixupPANM(void* pResource);        // retail 8233FD90
void HierarchyFixupPANMB(void* pResource);        // inlined into retail 82346368 (no retail copy)
void HierarchyFixupPSKL(void* pResource);         // retail 8233FBE8
void HierarchyFixupPSKN_Common(void* pResource);  // retail 8233FE40 (PROVISIONAL: Burn has _Common and _Player; this is the full-LOD path)
void HierarchyFixupPSKN_Reduced(void* pResource); // retail 82340008 (the "_R" path)

#endif // HIERARCHYRTW_H

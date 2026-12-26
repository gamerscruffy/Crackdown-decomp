// z:\rtw\depts\prog\libraries\shared\vfx\ParticleSystem/cParticleEffectResource.cpp
// VFX::cParticleEffectResource. Only CreateInstance is written so far; retail inlines it into
// cParticleEffectManager::SpawnParticleEffect, which is why that function's allocation names this file.
#include <string.h>
#include "rws/attributes.h"
#include "vfx/ParticleSystem/cParticleEffectResource.h"
#include "vfx/ParticleSystem/cParticleEffectManager.h"
#include "vfx/ParticleSystem/cParticleEffectInstance.h"
#include "vfx/ParticleSystem/cparticleeffectdatastream.h"
#include "vfx/ParticleSystem/particleeffectdata.h"
#include "vfx/ParticleSystem/nodes/cParticleEffectNode.h"
#include "vfx/ParticleSystem/nodes/cEmitterNode.h"
#include "fundamental/cVector.h"
#include "fundamental/Memory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "rws/classfactory.h"
#include "rws/resourcehandler.h"
#include "rwlegacy/src/plcore/bastream.h"
#include <float.h>
#include <xgraphics.h>
#include <algorithm>

namespace VFX
{

const cParticleEffectResource::ParameterTextureFormat
    cParticleEffectResource::msc_ParameterTextureFormats[msc_NumParameterTextureFormats] = {
        {D3DFMT_LIN_A16B16G16R16F, D3DTEXF_POINT, 8},
        {D3DFMT_LIN_G16R16F, D3DTEXF_POINT, 4},
        {D3DFMT_LIN_A8R8G8B8, D3DTEXF_LINEAR, 4},
        {D3DFMT_LIN_R16F, D3DTEXF_POINT, 2},
}; // retail 8206F4A0
cParticleEffectResource* cParticleEffectResource::ms_pFixupResource; // retail 82DE4450
SamplerState cParticleEffectResource::ms_OldSampler[msc_NumParameterTextureFormats]; // retail 82D9D880

// retail 825E6100. The top bit of the reference count records that the resource owns its data.
cParticleEffectResource::cParticleEffectResource(PFXResource* data, const bool owndata)
    : m_pData(data), m_pTextures(0), m_RefCount(1), m_pVtxBuffer(0), m_pIdxBuffer(0)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        m_pParamTexture[i] = 0;
    }
    if (owndata)
    {
        m_RefCount |= 0x80000000;
    }
    if (m_pData)
    {
        cParticleEffectDataStream stream(m_pData->CPUData);
        Fixup(&stream);
    }
}

cParticleEffectInstance* cParticleEffectResource::CreateInstance(const Fun_Runtime::Mtx* mtx, const float priority,
                                                                 ParticleEffectParentPtr* parent) const
{
    if (m_pData == 0)
    {
        return 0;
    }
    cParticleEffectDataStream stream(m_pData->CPUData);
    cParticleEffectInstance* instance = new(eMem_Effects, __FILE__, __LINE__)
        cParticleEffectInstance(this, &stream, priority < FLT_MAX ? priority : m_fDefaultPriority, parent);
    if (mtx != 0)
    {
        instance->SetMatrix(mtx);
    }
    return instance;
}

// retail 825DCF68. The top bit of the count is a flag kept out of the test.
void cParticleEffectResource::Release() const
{
    if ((--m_RefCount & 0x7FFFFFFF) == 0)
    {
        delete this;
    }
}

// retail 825E6180. The top bit of the reference count marks a resource that owns its effect data.
cParticleEffectResource::~cParticleEffectResource()
{
    const ParticleEffectHeader* header = static_cast<const ParticleEffectHeader*>(m_pData->CPUData);
    for (unsigned int i = 0; i < header->NumTextures; ++i)
    {
        if (m_pTextures[i])
        {
            m_pTextures[i]->Release();
        }
    }
    if (m_pTextures)
    {
        delete[] m_pTextures;
        m_pTextures = 0;
    }

    if (m_RefCount & 0x80000000)
    {
        if (m_pData)
        {
            if (m_pData->CPUData)
            {
                Fun_Runtime::cMemoryBlock block(m_pData->CPUData, Fun_Runtime::eMemCtorType_None);
                block.Deallocate();
                m_pData->CPUData = 0;
            }
            if (m_pData->GPUData)
            {
                Fun_Runtime::cMemoryBlock block(m_pData->GPUData, Fun_Runtime::eMemCtorType_None);
                block.Deallocate();
            }
            delete m_pData;
            m_pData = 0;
        }
    }

    for (unsigned int i = 0; i < 4; ++i)
    {
        if (m_pParamTexture[i])
        {
            delete m_pParamTexture[i];
            m_pParamTexture[i] = 0;
        }
    }
    if (m_pVtxBuffer)
    {
        delete m_pVtxBuffer;
        m_pVtxBuffer = 0;
    }
    if (m_pIdxBuffer)
    {
        delete m_pIdxBuffer;
        m_pIdxBuffer = 0;
    }
    if (m_pNodeSyncList)
    {
        delete[] m_pNodeSyncList;
        m_pNodeSyncList = 0;
    }
    if (m_pNodeAllocInfo)
    {
        delete[] m_pNodeAllocInfo;
        m_pNodeAllocInfo = 0;
    }
}

// retail 825E6350. Points the header's tables into the loaded data, loads the textures, builds the headers of the
// parameter textures and vertex and index buffers over the GPU data, fixes up the node tree, and packs the nodes' data
// into node blocks: m_pNodeAllocInfo gets each node's block (top byte) and offset in it.
void cParticleEffectResource::Fixup(cParticleEffectDataStream* stream)
{
    ParticleEffectHeader* header;
    stream->GetPtr(&header, 1);
    stream->GetPtr(&header->PreRenderers, header->NumPreRenderers);
    stream->GetPtr(&header->Renderers, header->NumRenderers);
    stream->GetPtr(&header->PostRenderers, header->NumPostRenderers);
    stream->GetPtr(&header->Emitters, header->NumEmitters);
    stream->GetPtr(&header->Lights, header->NumLights);
    stream->GetPtr(&header->BoneNames, header->NumBoneNames);

    if (header->NumTextures)
    {
        ParticleTexture* textures;
        stream->GetPtr(&textures, header->NumTextures);
        m_pTextures = new D3DTexture*[header->NumTextures];
        for (unsigned int i = 0; i < header->NumTextures; ++i)
        {
            m_pTextures[i] = cParticleEffectManager::GetTexture(textures[i].Filename);
        }
    }

    stream->GetPtr(&header->GPUMeshes, header->NumGPUMeshes);
    stream->GetPtr(&header->CPUMeshes, header->NumCPUMeshes);
    stream->GetPtr(&header->SubMeshes, header->NumSubMeshes);

    if (header->ParameterTextureSize)
    {
        for (unsigned int i = 0; i < msc_NumParameterTextureFormats; ++i)
        {
            m_pParamTexture[i] = new(eMem_Effects, __FILE__, __LINE__) D3DTexture;
            XGSetTextureHeader(header->ParameterTexturePitch / msc_ParameterTextureFormats[i].BPP,
                               header->ParameterTextureSize / header->ParameterTexturePitch, 1, 0,
                               msc_ParameterTextureFormats[i].Format, D3DPOOL_DEFAULT, 0, 0, 0, m_pParamTexture[i], 0,
                               0);
            XGOffsetResourceAddress(m_pParamTexture[i], m_pData->GPUData);
        }
    }
    if (header->GPUVertexDataSize)
    {
        m_pVtxBuffer = new(eMem_Effects, __FILE__, __LINE__) D3DVertexBuffer;
        XGSetVertexBufferHeader(header->GPUVertexDataSize, 0, D3DPOOL_DEFAULT, header->ParameterTextureSize,
                                m_pVtxBuffer);
        XGOffsetResourceAddress(m_pVtxBuffer, m_pData->GPUData);
    }
    if (header->GPUIndexDataSize)
    {
        m_pIdxBuffer = new(eMem_Effects, __FILE__, __LINE__) D3DIndexBuffer;
        XGSetIndexBufferHeader(header->GPUIndexDataSize, 0, D3DFMT_INDEX16, D3DPOOL_DEFAULT,
                               header->ParameterTextureSize + header->GPUVertexDataSize, m_pIdxBuffer);
        XGOffsetResourceAddress(m_pIdxBuffer, m_pData->GPUData);
    }

    ms_pFixupResource = this;
    m_pNodeSyncList = new(eMem_Effects, __FILE__, __LINE__) unsigned int[header->NumNodes];
    m_NumReservedParticles = 0;
    m_NumSyncNodes = 0;
    NodeConstructInfo* construct_info = new(eMem_Effects, __FILE__, __LINE__) NodeConstructInfo[header->NumNodes];
    stream->Align(16);
    unsigned int* sync_end = FixupNode(stream, m_pNodeSyncList, construct_info, 0);
    ms_pFixupResource = 0;
    m_NumSyncNodes = sync_end - m_pNodeSyncList;

    stream->GetPtr(&header->CPUVertexData, header->CPUVertexDataSize);
    stream->GetPtr(&header->CPUIndexData, header->CPUIndexDataSize / sizeof(unsigned short));

    cEmitterNode::SetMaxEffectEmitters(header->NumEmitters);

    // The first block starts with the instance's node and bone pointer tables.
    const unsigned int table_size = ((header->NumNodes + header->NumBoneNames) * sizeof(void*) + 15) & ~15;
    Fun_Runtime::cVector<unsigned int, Fun_Runtime::cAllocator<unsigned int, eMem_Effects> > block_sizes;
    block_sizes.push_back(table_size);

    std::sort(construct_info, construct_info + header->NumNodes);
    for (unsigned int i = 0; i < header->NumNodes; ++i)
    {
        unsigned int block = 0;
        for (; block < block_sizes.size(); ++block)
        {
            if (construct_info[i].Size + block_sizes[block] <= 1024) // a node block (cParticleEffectManager::ParticleNodeBlock)
            {
                break;
            }
        }
        if (block == block_sizes.size())
        {
            block_sizes.push_back(0);
        }
        block_sizes[block] += construct_info[i].Size;
        construct_info[i].Block = block;
    }

    m_NumNodeBlocks = block_sizes.size();
    m_pNodeAllocInfo = new(eMem_Effects, __FILE__, __LINE__) unsigned int[header->NumNodes];
    for (unsigned int block = 0; block < block_sizes.size(); ++block)
    {
        unsigned int offset = block == 0 ? table_size : 0;
        for (unsigned int i = 0; i < header->NumNodes; ++i)
        {
            if (construct_info[i].Block == block)
            {
                m_pNodeAllocInfo[construct_info[i].Index] = (block << 24) | offset;
                offset += construct_info[i].Size;
            }
        }
    }

    delete[] construct_info;
}

// retail 825E69E0. Walks one node of the effect tree and its children: records each node's index and size, lets its
// factory fix up the node data, stores the size of that data in the template and lists the nodes that need syncing.
// Returns the end of sync_list.
unsigned int* cParticleEffectResource::FixupNode(cParticleEffectDataStream* stream, unsigned int* sync_list,
                                                 NodeConstructInfo* construct_info, unsigned int* node_index)
{
    unsigned int index = 0;
    if (node_index == 0)
    {
        node_index = &index;
    }

    NodeTemplate* node;
    stream->GetPtr(&node, 1);

    construct_info[*node_index].Index = *node_index;
    construct_info[*node_index].Size =
        cParticleEffectNodeFactory::ms_pFactoryMap[node->Type] ? cParticleEffectNodeFactory::ms_pFactoryMap[node->Type]->GetSize() : 0;
    if (cParticleEffectNodeFactory::ms_pFactoryMap[node->Type])
    {
        cParticleEffectNodeFactory::ms_pFactoryMap[node->Type]->Fixup(stream);
    }
    node->Size = static_cast<unsigned short>(stream->GetPtr() - reinterpret_cast<unsigned char*>(node + 1));

    if (cParticleEffectNodeFactory::ms_pFactoryMap[node->Type] &&
        cParticleEffectNodeFactory::ms_pFactoryMap[node->Type]->NeedSync())
    {
        *sync_list++ = *node_index;
    }
    ++*node_index;

    for (unsigned int i = 0; i < node->NumChildren; ++i)
    {
        sync_list = FixupNode(stream, sync_list, construct_info, node_index);
    }
    return sync_list;
}

// retail 825E6B58. Binds the four parameter textures to vertex samplers 16-19 (saving what was there for
// UnsetParameterTexture) and passes each texture's width in texels to the vertex shader.
void cParticleEffectResource::SetParameterTexture() const
{
    D3DDevice* device = GameRenderer::g_pD3DDevice;
    const ParticleEffectHeader* header = GetHeader();
    float texture_widths[msc_NumParameterTextureFormats];
    for (unsigned int i = 0; i < msc_NumParameterTextureFormats; ++i)
    {
        const unsigned int stage = msc_ParameterTextureStage + i;
        ms_OldSampler[i].Save(device, stage);
        device->SetTexture(stage, m_pParamTexture[i]);
        device->SetSamplerState(stage, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
        device->SetSamplerState(stage, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
        device->SetSamplerState(stage, D3DSAMP_MAGFILTER, msc_ParameterTextureFormats[i].Filter);
        device->SetSamplerState(stage, D3DSAMP_MINFILTER, msc_ParameterTextureFormats[i].Filter);
        device->SetSamplerState(stage, D3DSAMP_MIPFILTER, D3DTEXF_POINT);
        texture_widths[i] = (float)(header->ParameterTexturePitch / msc_ParameterTextureFormats[i].BPP);
    }
    device->SetVertexShaderConstantF(msc_TextureWidthConstant, texture_widths, 1);
}

// Loads .pfx resources for the RWS resource manager (Burn: cParticleEffectResourceHandler).
class cParticleEffectResourceHandler : public RWS::CResourceHandler
{
public:
    virtual bool IsHandled(const char* psType);
    virtual void* Load(const char* psName, const char* psType, const char* psResourcePath, RwStream* pStream,
                       unsigned int uiStreamSize, unsigned int& uiResourceSize); // retail 825E5F78
    virtual bool UnLoad(const char* pStrType, void* pResource, unsigned int nSize); // retail 825E6098 (legacy SL_825E6098)

    static bool ms_bLoadEnabled; // retail 82BA72A0 (PROVISIONAL name; cleared by 825E6FA8)
};

// Zero in retail's data; its only direct writer (825E6FA8) also clears it, so it is set elsewhere through a computed address.
bool cParticleEffectResourceHandler::ms_bLoadEnabled;

void* cParticleEffectResourceHandler::Load(const char* psName, const char* psType, const char* psResourcePath,
                                           RwStream* pStream, unsigned int uiStreamSize, unsigned int& uiResourceSize)
{
    uiResourceSize = uiStreamSize;
    if (!ms_bLoadEnabled)
    {
        RwStreamSkip(pStream, uiStreamSize);
        return 0;
    }

    PFXFileHeader header = {0, 0, 0};
    RwStreamRead(pStream, &header, sizeof(header));
    if (header.Magic != PFX_MAGIC)
    {
        RwStreamSkip(pStream, uiStreamSize - sizeof(header));
        return 0;
    }

    PFXResource* data = new(eMem_Effects, __FILE__, __LINE__) PFXResource(header.CPUSize, header.GPUSize);
    RwStreamRead(pStream, data->CPUData, header.CPUSize);
    RwStreamRead(pStream, data->GPUData, header.GPUSize);
    return new(eMem_Effects, __FILE__, __LINE__) cParticleEffectResource(data, true);
}

// retail 825E60C0 (vtable 820DAC60 slot 7): true when the resource type is "PFX".
bool cParticleEffectResourceHandler::IsHandled(const char* psType)
{
    return strcmp(psType, "PFX") == 0;
}

} // namespace VFX

// retail 82712760 PROVISIONAL name: finds the loaded resource with this GUID and returns its name through ppName.
extern VFX::cParticleEffectResource* sub_82712760(const RWS::RWSGUID& guid, void* pUnknown, int nUnknown, const char** ppName);

// Holds the particle effect resources a level's attribute block names, registered with the manager while it lives.
class cParticleEffectResourceHolder : public cNonGameBase
{
public:
    const Fun_Runtime::cClass& RetClass() const; // retail 825DCFC8 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 825DCFD8 (non-virtual here)
    const char* RetName() const; // retail 825DD108 (non-virtual here)
    virtual ~cParticleEffectResourceHolder(); // retail 825E6D28 (deleting 825E6CC0)

    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 825DD048
    // retail 825E5ED0 (PROVISIONAL accessor name). Builds the class descriptor on first use: class ID 4712, size 0x118.
    static Fun_Runtime::cClass* StaticCreateClass();
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 825E6E00

private:
    // Element type and allocator PROVISIONAL: the names 825E6E00 registers (the destructor unregisters each).
    typedef Fun_Runtime::cVector<const char*, Fun_Runtime::cAllocator<const char*, eMem_Effects> > tNameVector;
    tNameVector m_ResourceNames;  // +0x100
    float m_fDefaultPriority;     // +0x110, copied into each resource's m_fDefaultPriority
    unsigned int m_Unknown114;    // +0x114
};

// retail 825E6E00
void cParticleEffectResourceHolder::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cParticleEffectResourceHolder";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0: m_fDefaultPriority = SwapFloat(&cursor.m_pEntry->m_Data); break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }

    cursor.m_pEntry = &attr;
    cursor.m_pTag = "CSystemCommands";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        if (cursor.m_pEntry->m_nType == 0)
        {
            const RWS::RWSGUID guid = ReadEntryGuid(*cursor.m_pEntry);
            const char* pName;
            char unknown[8];
            VFX::cParticleEffectResource* pResource = sub_82712760(guid, unknown, 0, &pName);
            if (pResource)
            {
                pResource->m_fDefaultPriority = m_fDefaultPriority;
                m_ResourceNames.push_back(pName);
                ++pResource->m_RefCount;
                VFX::cParticleEffectManager::ms_pInstance->RegisterParticleEffectResource(pName, pResource);
            }
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

// retail 825E6D28
cParticleEffectResourceHolder::~cParticleEffectResourceHolder()
{
    for (unsigned int i = 0; i < m_ResourceNames.size(); ++i)
    {
        VFX::cParticleEffectManager::ms_pInstance->UnregisterParticleEffectResource(m_ResourceNames[i]);
    }
}

Fun_Runtime::cClass* cParticleEffectResourceHolder::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 58) Fun_Runtime::cClass(4712, "cParticleEffectResourceHolder", 0x118);
    return s_pClass;
}

// retail 82B41300: static initialiser caching the class descriptor in 831984A8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cParticleEffectResourceHolder = cParticleEffectResourceHolder::StaticCreateClass();

// retail 82B41390: static initialiser registering the class with the RWS class factory (object 831984AC).
RWS_REGISTERCLASS(cParticleEffectResourceHolder, 0x118);

// retail 82B41328: cParticleEffectResourceHolder inherits cNonGameBase (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cParticleEffectResourceHolder_cNonGameBase(*cParticleEffectResourceHolder::StaticCreateClass(), *cNonGameBase::StaticCreateClass());

extern char Vtbl_820DA2C0[]; // retail 820DA2C0
extern char Vtbl_820DA3C4[]; // retail 820DA3C4
extern char Vtbl_820DA3DC[]; // retail 820DA3DC
extern char Vtbl_820DA3F4[]; // retail 820DA3F4
extern char Vtbl_820DA3FC[]; // retail 820DA3FC
extern char Glob_820722DC[]; // retail 820722DC (float)
struct sRaw_825DD048 { char b[0x118]; };
extern void* sub_823988F0(void* pMem, const RWS::CAttributePacket& attr); // retail 823988F0
RWS::CAttributeHandler* cParticleEffectResourceHolder::MakeNew(const RWS::CAttributePacket& attr) // retail 825DD048
{
    void* pMem = new((eMemType)0x10, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\cParticleEffectResource.h", 167) sRaw_825DD048;
    if (pMem)
    {
        sub_823988F0(pMem, attr);
        float f0 = *(float*)Glob_820722DC;
        *(int*)pMem = (int)Vtbl_820DA2C0;
        *(int*)((char*)pMem + 0x18) = (int)Vtbl_820DA3C4;
        *(int*)((char*)pMem + 0x20) = (int)Vtbl_820DA3DC;
        *(int*)((char*)pMem + 0x34) = (int)Vtbl_820DA3F4;
        *(int*)((char*)pMem + 0x40) = (int)Vtbl_820DA3FC;
        *(volatile int*)((char*)pMem + 0x104) = 0;
        *(volatile int*)((char*)pMem + 0x108) = 0;
        *(volatile int*)((char*)pMem + 0x10c) = 0;
        *(volatile float*)((char*)pMem + 0x110) = f0;
        return (RWS::CAttributeHandler*)pMem;
    }
    return 0;
}

// retail 825DCFC8 (no .pdata)
const Fun_Runtime::cClass& cParticleEffectResourceHolder::RetClass() const
{
    return *g_pClass_cParticleEffectResourceHolder;
}

// retail 825DCFD8 (no .pdata)
bool cParticleEffectResourceHolder::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cParticleEffectResourceHolder->IsA(testClass);
}

// retail 825DD108 (no .pdata)
const char* cParticleEffectResourceHolder::RetName() const
{
    return "cParticleEffectResourceHolder";
}

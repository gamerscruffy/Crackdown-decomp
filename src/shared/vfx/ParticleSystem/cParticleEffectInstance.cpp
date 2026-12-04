// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\cparticleeffectinstance.cpp
// VFX::cParticleEffectInstance: one running particle effect.
#include "vfx/ParticleSystem/cParticleEffectInstance.h"
#include "vfx/ParticleSystem/cParticleEffectManager.h"
#include "vfx/ParticleSystem/nodes/cParticleEffectNode.h"
#include "vfx/ParticleSystem/nodes/cParticleRendererNode.h"
#include "vfx/ParticleSystem/cParticleEffectResource.h"
#include "vfx/ParticleSystem/cparticleeffectdatastream.h"
#include "vfx/ParticleSystem/particleeffectdata.h"

namespace VFX
{

cParticleEffectInstance* cParticleEffectInstance::ms_pOrphanRoot; // retail 82DE4448

// retail 82205280: puts an instance whose spawner kept no pointer on the orphan list, if it has a parent object.
void cParticleEffectInstance::SetAsOrphan()
{
    if (m_Parent.GetParent())
    {
        m_pNextOrphan = ms_pOrphanRoot;
        if (ms_pOrphanRoot != 0)
        {
            ms_pOrphanRoot->m_ppPrevOrphan = &m_pNextOrphan;
        }
        m_ppPrevOrphan = &ms_pOrphanRoot;
        ms_pOrphanRoot = this;
    }
}

// retail 822052C8 (with the inlined operator delete: the out-of-line delete of an instance, called from Release).
cParticleEffectInstance::~cParticleEffectInstance()
{
    if (m_ppPrevOrphan)
    {
        if (m_pNextOrphan)
        {
            m_pNextOrphan->m_ppPrevOrphan = m_ppPrevOrphan;
        }
        *m_ppPrevOrphan = m_pNextOrphan;
    }
    FreeNodes();
    m_pResource->Release();
}

// retail 825E5040
cParticleEffectInstance::cParticleEffectInstance(const cParticleEffectResource* resource,
                                                 const cParticleEffectDataStream* stream, const float priority,
                                                 ParticleEffectParentPtr* parent)
    : m_pResource(resource), m_pRoot(0), m_pNodes(0), m_Priority(priority), m_Time(0.0f), m_SpawnRateMod(1.0f),
      m_Alpha(1.0f), m_MaxAlpha(1.0f), m_LightBrightness(1.0f), m_Unknown88(1.0f), m_RefCount(1),
      m_StatusFlags(Status_Initial), m_pBoneMapping(0), m_Parent(parent), m_ppPrevOrphan(0), m_pNextOrphan(0)
{
    m_pResource->AddRef();
    stream->GetPtr(&m_pHeader, 1);
    if (m_pHeader->NumPreRenderers != 0)
    {
        m_StatusFlags |= Status_HasPreRenderers;
    }
    if (m_pHeader->NumPostRenderers != 0)
    {
        m_StatusFlags |= Status_HasPostRenderers;
    }
    if (m_pHeader->Flags & ParticleEffectHeader::Flag_Downsample)
    {
        m_StatusFlags |= Status_Downsample;
    }

    // Take the node blocks now if enough are free, else reserve them and allocate the nodes later.
    cParticleEffectManager* manager = cParticleEffectManager::ms_pInstance;
    if (manager->m_NumFreeNodeBlocks < m_pResource->m_NumNodeBlocks)
    {
        manager->m_NumReservedNodeBlocks += m_pResource->m_NumNodeBlocks;
        m_StatusFlags |= Status_NeedNodeAlloc;
    }
    else
    {
        AllocNodes();
    }
    m_Matrix = XMMatrixIdentity();
}

// retail 825E5278: takes the resource's node blocks from the manager, maps the effect's bone names onto the parent's
// bones and builds the node tree in the blocks.
void cParticleEffectInstance::AllocNodes()
{
    // The node data follows the header's tables.
    cParticleEffectDataStream stream(const_cast<ParticleEffectHeader*>(m_pHeader + 1));
    stream.Skip(m_pHeader->NumPreRenderers * sizeof(unsigned int));
    stream.Skip(m_pHeader->NumRenderers * sizeof(unsigned int));
    stream.Skip(m_pHeader->NumPostRenderers * sizeof(unsigned int));
    stream.Skip(m_pHeader->NumEmitters * sizeof(unsigned int));
    stream.Skip(m_pHeader->NumLights * sizeof(unsigned int));
    stream.Skip(m_pHeader->NumBoneNames * sizeof(unsigned int));
    stream.Skip(m_pHeader->NumTextures * 64); // texture names
    // TODO typed member: sizeof(Mesh) and sizeof(SubMesh) once those types are modelled (8 and 0x1C bytes in retail).
    stream.Skip(m_pHeader->NumGPUMeshes * 8);
    stream.Skip(m_pHeader->NumCPUMeshes * 8);
    stream.Skip(m_pHeader->NumSubMeshes * 0x1C);
    stream.Align(16);

    cParticleEffectManager* manager = cParticleEffectManager::ms_pInstance;
    void* blocks[64]; // PROVISIONAL size, from the stack frame
    void** block = blocks;
    for (unsigned int i = m_pResource->m_NumNodeBlocks; i != 0; --i)
    {
        *block++ = manager->AllocNodeBlock();
    }

    // The first block starts with the node table, followed by the bone mapping.
    m_pNodes = static_cast<cParticleEffectNode**>(blocks[0]);
    if (m_pHeader->NumBoneNames)
    {
        m_pBoneMapping = reinterpret_cast<unsigned int*>(m_pNodes + m_pHeader->NumNodes);
        for (unsigned int i = 0; i < m_pHeader->NumBoneNames; ++i)
        {
            m_pBoneMapping[i] = m_Parent.FindBone(m_pHeader->BoneNames[i]);
        }
    }

    cParticleEffectNode** nodelist = m_pNodes;
    unsigned int* allocinfo = m_pResource->m_pNodeAllocInfo;
    cParticleEffectNode::ms_pUpdateInstance = this;
    CreateNode(&stream, &m_pRoot, nodelist, blocks, allocinfo);
    m_StatusFlags &= ~Status_NeedNodeAlloc;
}

// retail 825E5448: destroys the nodes and returns their blocks, then the node table's block, to the manager.
void cParticleEffectInstance::FreeNodes()
{
    if (m_pNodes)
    {
        for (unsigned int i = 0; i < m_pHeader->NumNodes; ++i)
        {
            m_pNodes[i]->~cParticleEffectNode();
        }

        cParticleEffectManager* manager = cParticleEffectManager::ms_pInstance;
        const unsigned int* allocInfo = m_pResource->m_pNodeAllocInfo;
        for (unsigned int i = 0; i < m_pHeader->NumNodes; ++i)
        {
            // A node whose offset inside its block is zero owns the block.
            if ((allocInfo[i] & 0xFFFFFF) == 0)
            {
                manager->FreeNodeBlock(m_pNodes[i]);
            }
        }
        manager->FreeNodeBlock(m_pNodes);
        m_pNodes = 0;
    }
}

// retail 825E5550: builds one node and, recursively, its children. Each node is placed where the resource's allocation
// info says (block index in the top byte, offset in the low 24 bits) and is also appended to the node table.
void cParticleEffectInstance::CreateNode(const cParticleEffectDataStream* stream, cParticleEffectNode** node,
                                         cParticleEffectNode**& nodelist, void** blocks, unsigned int*& allocinfo)
{
    const NodeTemplate* tmpl;
    stream->GetPtr(&tmpl, 1);
    const unsigned int info = *allocinfo++;
    unsigned char* address = static_cast<unsigned char*>(blocks[info >> 24]) + (info & 0xFFFFFF);

    cParticleEffectNodeFactory* factory = cParticleEffectNodeFactory::ms_pFactoryMap[tmpl->Type];
    cParticleEffectNode* created;
    if (factory)
    {
        cParticleEffectDataStream nodeStream(*stream);
        created = factory->CreateInstance(&nodeStream, address);
    }
    else
    {
        created = 0;
    }
    *node = created;
    *nodelist++ = created;
    stream->Skip(tmpl->Size);

    for (unsigned int i = 0; i < tmpl->NumChildren; ++i)
    {
        cParticleEffectNode* child;
        CreateNode(stream, &child, nodelist, blocks, allocinfo);
        child->m_pNext = (*node)->m_pChildren;
        (*node)->m_pChildren = child;
    }
}

// retail 825E59D8. Draws one of the effect's renderer lists with the effect's parameter textures bound.
void cParticleEffectInstance::Render(Renderer::cCamera* camera, const unsigned int pass)
{
    unsigned int count;
    const unsigned int* renderers;
    if (pass & Render_PreRenderers)
    {
        renderers = m_pHeader->PreRenderers;
        count = m_pHeader->NumPreRenderers;
    }
    else if (pass & Render_PostRenderers)
    {
        renderers = m_pHeader->PostRenderers;
        count = m_pHeader->NumPostRenderers;
    }
    else
    {
        renderers = m_pHeader->Renderers;
        count = m_pHeader->NumRenderers;
    }
    if (count == 0)
    {
        return;
    }

    cParticleEffectNode::BeginRender(this, m_pNodes, XMVector3Length(m_Matrix.r[0]).x);
    m_pResource->SetParameterTexture();
    for (unsigned int i = 0; i < count; ++i)
    {
        static_cast<cParticleRendererNode*>(m_pNodes[renderers[i]])->Render(camera);
    }
    m_pResource->UnsetParameterTexture();
}

// retail 825E5B38: publishes the update's results for rendering. An instance that is no longer live gives its nodes back
// and reports false.
bool cParticleEffectInstance::Synchronise()
{
    if ((m_StatusFlags & (Status_Running | Status_Stopping | Status_Initial)) == 0)
    {
        FreeNodes();
        return false;
    }

    m_Parent.Synchronise();
    if (m_StatusFlags & Status_Initial)
    {
        m_StatusFlags = (m_StatusFlags & ~(Status_Running | Status_Initial)) | Status_Running;
    }

    cParticleEffectNode::ms_pUpdateNodes = m_pNodes;
    cParticleEffectNode::ms_pUpdateInstance = this;
    const unsigned int* syncList = m_pResource->m_pNodeSyncList;
    for (unsigned int i = m_pResource->m_NumSyncNodes; i != 0; --i)
    {
        m_pNodes[*syncList]->Synchronise();
        ++syncList;
    }
    return true;
}

} // namespace VFX

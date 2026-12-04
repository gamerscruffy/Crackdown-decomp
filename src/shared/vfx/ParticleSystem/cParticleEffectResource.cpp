// z:\rtw\depts\prog\libraries\shared\vfx\ParticleSystem/cParticleEffectResource.cpp
// VFX::cParticleEffectResource. Only CreateInstance is written so far; retail inlines it into
// cParticleEffectManager::SpawnParticleEffect, which is why that function's allocation names this file.
#include "vfx/ParticleSystem/cParticleEffectResource.h"
#include "vfx/ParticleSystem/cParticleEffectManager.h"
#include "vfx/ParticleSystem/cParticleEffectInstance.h"
#include "vfx/ParticleSystem/cparticleeffectdatastream.h"
#include "vfx/ParticleSystem/particleeffectdata.h"
#include "fundamental/Memory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "rws/classfactory.h"
#include "rws/resourcehandler.h"
#include "rwlegacy/src/plcore/bastream.h"
#include <float.h>

namespace VFX
{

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

} // namespace VFX

// Holds the particle effect resources a level's attribute block names, registered with the manager while it lives.
class cParticleEffectResourceHolder : public cNonGameBase
{
public:
    virtual ~cParticleEffectResourceHolder(); // retail 825E6D28 (deleting 825E6CC0)

    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 825DD048
    // retail 825E5ED0 (PROVISIONAL accessor name). Builds the class descriptor on first use: class ID 4712, size 0x118.
    static Fun_Runtime::cClass* RetClass();

private:
    // Element type and allocator PROVISIONAL: the names 825E6E00 registers (the destructor unregisters each).
    typedef Fun_Runtime::cVector<const char*, Fun_Runtime::cAllocator<const char*, eMem_Effects> > tNameVector;
    tNameVector m_ResourceNames;  // +0x100
    float m_fDefaultPriority;     // +0x110, copied into each resource's m_fDefaultPriority
    unsigned int m_Unknown114;    // +0x114
};

// retail 825E6D28
cParticleEffectResourceHolder::~cParticleEffectResourceHolder()
{
    for (unsigned int i = 0; i < m_ResourceNames.size(); ++i)
    {
        VFX::cParticleEffectManager::ms_pInstance->UnregisterParticleEffectResource(m_ResourceNames[i]);
    }
}

Fun_Runtime::cClass* cParticleEffectResourceHolder::RetClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 58) Fun_Runtime::cClass(4712, "cParticleEffectResourceHolder", 0x118);
    return s_pClass;
}

// retail 82B41300: static initialiser caching the class descriptor in 831984A8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cParticleEffectResourceHolder = cParticleEffectResourceHolder::RetClass();

// retail 82B41390: static initialiser registering the class with the RWS class factory (object 831984AC).
RWS_REGISTERCLASS(cParticleEffectResourceHolder, 0x118);

// retail 82B41328: cParticleEffectResourceHolder inherits cNonGameBase (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cParticleEffectResourceHolder_cNonGameBase(*cParticleEffectResourceHolder::RetClass(), *cNonGameBase::RetClass());

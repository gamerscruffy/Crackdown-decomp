// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\nodes\cparticleeffectnode.cpp
// VFX::cParticleEffectNode. Only the statics and BeginRender so far.
#include "vfx/ParticleSystem/nodes/cParticleEffectNode.h"
#include "vfx/ParticleSystem/cParticleEffectInstance.h"
#include "vfx/ParticleSystem/cParticleEffectResource.h"
#include "vfx/ParticleSystem/cParticleEffectManager.h"
#include "vfx/ParticleSystem/particleeffectdata.h"
#include "vfx/ParticleSystem/nodes/cLightNode.h"
#include "gamerenderer/cLODClump.h"

namespace VFX
{

cParticleEffectInstance* cParticleEffectNode::ms_pUpdateInstance;       // retail 82DE4468
cParticleEffectInstance* cParticleEffectNode::ms_pRenderInstance;       // retail 82DE446C
cParticleEffectNode** cParticleEffectNode::ms_pUpdateNodes;             // retail 82DE4470
cParticleEffectNode** cParticleEffectNode::ms_pRenderNodes;             // retail 82DE4474
const cParticleEffectResource* cParticleEffectNode::ms_pRenderResource; // retail 82DE4478
Renderer::cCamera* cParticleEffectNode::ms_pUpdateCamera;               // retail 82DE447C
float cParticleEffectNode::ms_fRenderScaleFactor = 1.0f;               // retail 82BA73C0
int cParticleEffectNode::ms_NumLights[4] = {0, 0, 1, 0};                // retail 82BA73C4
cParticleEffectNode::ShaderLightVars cParticleEffectNode::ms_LightVars;  // retail 82D9D700

cParticleEffectNodeFactory* cParticleEffectNodeFactory::ms_pFactoryMap[34]; // retail 82D9D678

// Inlined into cParticleEffectInstance::Render 825E59D8.
void cParticleEffectNode::BeginRender(cParticleEffectInstance* instance, cParticleEffectNode** nodes, const float scale)
{
    ms_pRenderResource = instance->GetResource();
    ms_pRenderNodes = nodes;
    ms_fRenderScaleFactor = scale;
    ms_pRenderInstance = instance;
    SetRenderLights(ms_pRenderResource->GetHeader());
}

// retail 825F0B50. The base update just updates the children; most nodes call it from their own Update.
void cParticleEffectNode::Update(const float dt, Attributes& attr)
{
    for (cParticleEffectNode* child = m_pChildren; child != 0; child = child->m_pNext)
    {
        child->Update(dt, attr);
    }
}

// retail 825F0BC0. Loads the effect's first eight lights, scaled to the instance, into the shader light constants.
void cParticleEffectNode::SetRenderLights(const ParticleEffectHeader* header)
{
    D3DDevice* device = GameRenderer::g_pD3DDevice;
    unsigned int num_lights = header->NumLights;
    if (num_lights > sc_MaxPointLights)
    {
        num_lights = sc_MaxPointLights;
    }
    const XMVECTOR one = XMVectorReplicate(1.0f);
    for (unsigned int i = 0; i < num_lights; ++i)
    {
        const cLightNode* light = static_cast<const cLightNode*>(ms_pRenderNodes[header->Lights[i]]);
        PointLightVars& vars = ms_LightVars.PointLight[i];
        vars.Position = XMVectorInsert(light->GetPosition(), one, 0, 0, 0, 0, 1);
        vars.Colour = XMVectorInsert(light->GetColour(), one, 0, 0, 0, 0, 1);
        vars.Falloff = XMVectorSet(1.0f / (light->GetRadius() * ms_fRenderScaleFactor), 0.0f, 0.0f, 0.0f);
    }
    ms_NumLights[0] = num_lights;
    if (num_lights != 0)
    {
        device->SetVertexShaderConstantF(36, reinterpret_cast<const float*>(&ms_LightVars), num_lights * 3);
        device->SetPixelShaderConstantF(36, reinterpret_cast<const float*>(&ms_LightVars), num_lights * 3);
    }
    device->SetVertexShaderConstantI(0, ms_NumLights, 1);
    device->SetPixelShaderConstantI(0, ms_NumLights, 1);
}

// retail 825F0D70. Loads the effect's own lighting, or the level's (cParticleEffectManager) when asked, into shader
// constants 32-35; the ambient term is scaled by ambient_scale.
void cParticleEffectNode::SetGlobalLighting(const __vector4 ambient_scale, const bool use_level_lighting)
{
    ShaderGlobalLightVars vars;
    XMVECTOR ambient;
    if (use_level_lighting)
    {
        const cParticleEffectManager* manager = cParticleEffectManager::ms_pInstance;
        vars.DirLight.Direction = XMVectorSet(manager->m_LightDir.X(), manager->m_LightDir.Y(), manager->m_LightDir.Z(), 1.0f);
        vars.DirLight.Colour =
            XMVectorSet(manager->m_LightColour.X(), manager->m_LightColour.Y(), manager->m_LightColour.Z(), 1.0f);
        ambient = XMVectorSet(manager->m_AmbientLight.X(), manager->m_AmbientLight.Y(), manager->m_AmbientLight.Z(), 1.0f);
    }
    else
    {
        const ParticleEffectHeader* header = ms_pRenderResource->GetHeader();
        vars.DirLight.Direction = header->LightDirection.m_Vector;
        vars.DirLight.Colour = header->LightColour.m_Vector;
        ambient = header->AmbientLight.m_Vector;
    }
    vars.AmbientLight = XMVectorMultiply(ambient, ambient_scale);

    D3DDevice* device = GameRenderer::g_pD3DDevice;
    device->SetVertexShaderConstantF(32, reinterpret_cast<const float*>(&vars), 4);
    device->SetPixelShaderConstantF(32, reinterpret_cast<const float*>(&vars), 4);
}

} // namespace VFX

// z:\rtw\depts\prog\libraries\shared\vfx\renderstateutil.h
// Save and restore one sampler's or the shader stage's device state around a draw (Burn PDB: VFX::SamplerState 0x18,
// VFX::ShaderState 0xC, inline Save/Restore). Retail keeps out-of-line copies of all four, each with 12-13 callers.
#ifndef VFX_RENDERSTATEUTIL_H
#define VFX_RENDERSTATEUTIL_H

#include <xtl.h>

namespace VFX
{

struct SamplerState
{
    D3DBaseTexture* Texture;  // +0x00: AddRef'd by Save, released by Restore
    unsigned long MipFilter;  // +0x04
    unsigned long MinFilter;  // +0x08
    unsigned long MagFilter;  // +0x0C
    unsigned long AddressU;   // +0x10
    unsigned long AddressV;   // +0x14

    // retail 825A72F0
    inline void Save(D3DDevice* device, const unsigned int stage)
    {
        device->GetTexture(stage, &Texture);
        device->GetSamplerState(stage, D3DSAMP_MIPFILTER, &MipFilter);
        device->GetSamplerState(stage, D3DSAMP_MINFILTER, &MinFilter);
        device->GetSamplerState(stage, D3DSAMP_MAGFILTER, &MagFilter);
        device->GetSamplerState(stage, D3DSAMP_ADDRESSU, &AddressU);
        device->GetSamplerState(stage, D3DSAMP_ADDRESSV, &AddressV);
    }

    // retail 825A73B8
    inline void Restore(D3DDevice* device, const unsigned int stage)
    {
        device->SetTexture(stage, Texture);
        if (Texture)
        {
            Texture->Release();
        }
        device->SetSamplerState(stage, D3DSAMP_MIPFILTER, MipFilter);
        device->SetSamplerState(stage, D3DSAMP_MINFILTER, MinFilter);
        device->SetSamplerState(stage, D3DSAMP_MAGFILTER, MagFilter);
        device->SetSamplerState(stage, D3DSAMP_ADDRESSU, AddressU);
        device->SetSamplerState(stage, D3DSAMP_ADDRESSV, AddressV);
    }
};

struct ShaderState
{
    D3DVertexShader* VShader;    // +0x0
    D3DPixelShader* PShader;     // +0x4
    D3DVertexDeclaration* Decl;  // +0x8

    // retail 825A7490
    inline void Save(D3DDevice* device)
    {
        device->GetVertexShader(&VShader);
        device->GetPixelShader(&PShader);
        device->GetVertexDeclaration(&Decl);
    }

    // retail 825A74F8
    inline void Restore(D3DDevice* device)
    {
        device->SetVertexShader(VShader);
        device->SetPixelShader(PShader);
        device->SetVertexDeclaration(Decl);
        if (VShader)
        {
            VShader->Release();
        }
        if (PShader)
        {
            PShader->Release();
        }
        if (Decl)
        {
            Decl->Release();
        }
    }
};

} // namespace VFX

#endif // VFX_RENDERSTATEUTIL_H

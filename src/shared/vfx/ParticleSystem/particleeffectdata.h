// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\particleeffectdata.h
// The data of a loaded particle effect (.pfx). Layouts from Burn's PDB; every offset the decompiled code reads is
// confirmed against retail (SpawnParticleEffect 825E3AD8, cParticleEffectInstance's constructor 825E5040).
#ifndef VFX_PARTICLEEFFECTDATA_H
#define VFX_PARTICLEEFFECTDATA_H

#include "fundamental/Vector.h"
#include "fundamental/Memory.h"
#include <xtl.h>

namespace VFX
{

// A value and the random variance around it (Burn PDB layout). Burn lists constructors only for the vector
// instantiations; the float one is left uninitialised (cEmitterNode::GlobalUpdate 825EA468 zeroes only the Vec3s).
template <typename T> struct ValuePlusVariance
{
    T Value;
    T Variance;
};

template <> struct ValuePlusVariance<Fun_Runtime::Vec3>
{
    Fun_Runtime::Vec3 Value;    // +0x00
    Fun_Runtime::Vec3 Variance; // +0x10

    ValuePlusVariance() : Value(0.0f, 0.0f, 0.0f), Variance(0.0f, 0.0f, 0.0f) {}
};

// A range of sub-meshes in the effect's mesh data (Burn PDB layout).
struct Mesh
{
    unsigned int NumSubMeshes; // +0x0
    unsigned int FirstSubMesh; // +0x4
};

struct SubMesh
{
    unsigned int Flags;        // +0x00
    unsigned int TextureIndex; // +0x04
    unsigned int NumVertices;  // +0x08
    unsigned int NumIndices;   // +0x0C
    unsigned int VertexOffset; // +0x10
    unsigned int FirstVertex;  // +0x14
    unsigned int FirstIndex;   // +0x18
};

// The file name of one texture an effect uses (Burn PDB layout).
struct ParticleTexture
{
    char Filename[64]; // +0x0
};

// File header in front of a .pfx: magic, then the sizes of the CPU and GPU halves.
struct PFXFileHeader // PROVISIONAL name
{
    unsigned int Magic;   // +0x0: PFX_MAGIC
    unsigned int CPUSize; // +0x4
    unsigned int GPUSize; // +0x8
};
const unsigned int PFX_MAGIC = 0x0F584650; // PROVISIONAL name

// The two halves of a loaded .pfx file. The CPU half starts with the ParticleEffectHeader.
struct PFXResource
{
    // Inline in ParticleEffectData.h; retail 825A7118 is the compiler's out-of-line copy. The GPU half lives in
    // write-combined physical memory.
    PFXResource(const unsigned int cpuSize, const unsigned int gpuSize)
    {
        CPUData = Fun_Runtime::AllocateNormalForced(cpuSize, 16, eMem_Effects);
        if (gpuSize)
        {
            GPUData = Fun_Runtime::FunMalloc_Contiguous(gpuSize, 0, eMem_Effects, PAGE_READWRITE | PAGE_WRITECOMBINE,
                                                        Fun_Runtime::eMemCtorType_None, __FILE__, __LINE__);
        }
        else
        {
            GPUData = 0;
        }
    }

    void* CPUData; // +0x0
    void* GPUData; // +0x4
};

// 0xB0 bytes, read from the start of the CPU data (cParticleEffectDataStream::GetPtr aligns it to 16).
struct ParticleEffectHeader
{
    enum
    {
        Flag_Downsample = 1,
        Flag_HasAudio = 2
    };

    unsigned short Flags;                // +0x00
    unsigned short NumNodes;             // +0x02
    unsigned int NumPreRenderers;        // +0x04
    unsigned int NumRenderers;           // +0x08
    unsigned int NumPostRenderers;       // +0x0C
    unsigned int NumEmitters;            // +0x10
    unsigned int NumLights;              // +0x14
    unsigned int NumTextures;            // +0x18
    unsigned int NumGPUMeshes;           // +0x1C
    unsigned int NumCPUMeshes;           // +0x20
    unsigned int NumSubMeshes;           // +0x24
    unsigned int NumBoneNames;           // +0x28
    unsigned int MaxParticleCount;       // +0x2C
    unsigned int ParameterTextureSize;   // +0x30
    unsigned int ParameterTexturePitch;  // +0x34
    unsigned int GPUVertexDataSize;      // +0x38
    unsigned int GPUIndexDataSize;       // +0x3C
    unsigned int CPUVertexDataSize;      // +0x40
    unsigned int CPUIndexDataSize;       // +0x44
    Fun_Runtime::Vec3 LightDirection;    // +0x50
    Fun_Runtime::Vec3 LightColour;       // +0x60
    Fun_Runtime::Vec3 AmbientLight;      // +0x70
    unsigned int* PreRenderers;          // +0x80
    unsigned int* Renderers;             // +0x84
    unsigned int* PostRenderers;         // +0x88
    unsigned int* Emitters;              // +0x8C
    unsigned int* Lights;                // +0x90
    unsigned int* BoneNames;             // +0x94
    Mesh* GPUMeshes;                     // +0x98
    Mesh* CPUMeshes;                     // +0x9C
    SubMesh* SubMeshes;                  // +0xA0
    unsigned char* CPUVertexData;        // +0xA4
    unsigned short* CPUIndexData;        // +0xA8
};

} // namespace VFX

#endif // VFX_PARTICLEEFFECTDATA_H

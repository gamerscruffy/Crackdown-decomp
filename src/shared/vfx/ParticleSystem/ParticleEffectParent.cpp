// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\ParticleEffectParent.cpp
#include "vfx/ParticleSystem/ParticleEffectParent.h"
#include "gameobjectmanager/cGameBase.h"
#include "gamerenderer/cLODClump.h"

namespace VFX
{

// retail 825E70F0: the index of the bone with this name hash, or -1.
unsigned int cParticleEffectParent::FindBone(const unsigned int name) const
{
    if (!m_Parent)
        return -1;
    switch (m_Parent.Type)
    {
    case ParticleEffectParentPtr::Type_Character:
        for (int i = 0; i < 69; ++i)
        {
            if (g_anCharacterBoneNameHashes[i] == name)
            {
                if (g_CharacterBoneTable.m_anBoneIndex[i + 1] != -1)
                    return g_CharacterBoneTable.m_anBoneIndex[i + 1];
                return g_CharacterBoneTable.m_anBoneIndex[i];
            }
        }
        break;
    case ParticleEffectParentPtr::Type_Body:
    {
        GameRenderer::cLODClump* pLODClump = reinterpret_cast<cGameBase*>(m_Parent.Body)->RetPtrClump();
        GameRenderer::cClump& clump = pLODClump->m_LODClumps[GameRenderer::g_nGameIndex];
        unsigned int nEnd = clump.m_nRootNode + clump.m_nNumFrames;
        for (unsigned int i = clump.m_nRootNode; i < nEnd; ++i)
        {
            GameRenderer::cFrameData* pFrame = clump.RetPtrFrame(static_cast<unsigned char>(i) - clump.m_nRootNode);
            if (pFrame->m_pClump->m_pClumpInfo->m_pNodes[pFrame->m_nNodeIndex].nHashName == name)
                return i;
        }
        break;
    }
    }
    return -1;
}

} // namespace VFX

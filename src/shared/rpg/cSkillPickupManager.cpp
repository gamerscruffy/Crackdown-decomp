// cSkillPickupManager.cpp (z:\rtw\depts\prog\libraries\shared\rpg\cSkillPickupManager.cpp)
// Manager layout is only partly modeled; entries are 0x1C bytes, raw offsets.
#include <xtl.h>
#include <xboxmath.h>
#include <string.h>
#include "gameobjectmanager/cGameBase.h"
#include "vfx/ParticleSystem/cParticleEffectInstance.h"
#include "fundamental/cRandGen.h"

extern char* g_pRPGData_82DE3FA0; // PROVISIONAL: RPG data block; +0x58.. hold 5 (count, ptr) pairs

// PROVISIONAL layout. Vtable 820C7770 (slots unknown). Five 0x1C-byte entries at +4.
class cSkillPickupManager
{
public:
    cSkillPickupManager();
    void ResetEntries(); // PROVISIONAL name, retail 82548A20
    void Unknown82547768(); // retail 82547768 (dtor body)
    void UpdateEffects();   // PROVISIONAL name, retail 825479A8
    virtual ~cSkillPickupManager() {}
    char m_Entries[0x8C];   // +0x04
    cRandGen m_Rand;        // +0x90
    int m_nUnknown98;       // +0x98
};

extern void* sub_82380E50(unsigned nSize, int a, int nType, int b, int c, const char* pFile, int nLine); // FunMalloc
extern void* sub_82380F80(void* p, unsigned nSize, int a, int b, const char* pFile, int nLine);           // FunRealloc

static const char s_SkillPickupManagerFile[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\rpg\\cSkillPickupManager.cpp"; // 820C73C0

extern float g_fUnknown82BADDD8;                                  // retail 82BADDD8 (cSmokeGrenade.cpp)
extern void sub_822052C8(void* pEffect, int nFlags);              // retail 822052C8 (effect instance deleting dtor)
extern void sub_82543A28(double fValue, void* pSkills, int nArg); // retail 82543A28, declared only
extern void sub_82205280(void* pEffect);                          // retail 82205280 (SetAsOrphan)

// PROVISIONAL: resizes the 64-byte-element block of entry nIndex to nCount elements. retail 825478C0
void cSkillPickupManager_ResizeEntry(char* pEntries, int nIndex, unsigned nCount)
{
    char* e = pEntries + nIndex * 0x1C;
    unsigned short n = (unsigned short)nCount;
    if (nCount < *(unsigned short*)(e + 0x14))
    {
        *(unsigned short*)(e + 0x14) = n;
        *(unsigned short*)(e + 0x1C) = 0;   // ORIGINAL BUG?: writes into the next entry's first field
        *(unsigned short*)(e + 0x0A) = n;
    }
    else if (nCount < *(unsigned short*)(e + 0x0A))
    {
        *(unsigned short*)(e + 0x0A) = n;
        *(unsigned short*)(e + 0x1C) = 0;
    }
    char* p;
    if (*(short*)(e + 8) == 0)
        p = (char*)sub_82380E50((nCount & 0x3FFFFFF) << 6, 0, 3, 0, 0, s_SkillPickupManagerFile, 0xB0);
    else
        p = (char*)sub_82380F80(*(void**)(e + 4), (nCount & 0x3FFFFFF) << 6, 0, 0, s_SkillPickupManagerFile, 0xB8);
    *(char**)(e + 4) = p;
    *(unsigned short*)(e + 8) = n;
    *(char**)(e + 0x10) = p;
    *(char**)(e + 0x18) = p + *(unsigned short*)(e + 0x14) * 0x40;
}

// retail 82547610 (cRandGen::cRandGen called out of line)
cSkillPickupManager::cSkillPickupManager()
{
    m_nUnknown98 = 0;
    memset(m_Entries, 0, 0x8C);
    cSkillPickupManager_ResizeEntry(m_Entries - 4, 0, *(unsigned*)(g_pRPGData_82DE3FA0 + 0x58));
    cSkillPickupManager_ResizeEntry(m_Entries - 4, 1, *(unsigned*)(g_pRPGData_82DE3FA0 + 0x60));
    cSkillPickupManager_ResizeEntry(m_Entries - 4, 2, *(unsigned*)(g_pRPGData_82DE3FA0 + 0x68));
    cSkillPickupManager_ResizeEntry(m_Entries - 4, 3, *(unsigned*)(g_pRPGData_82DE3FA0 + 0x70));
    cSkillPickupManager_ResizeEntry(m_Entries - 4, 4, *(unsigned*)(g_pRPGData_82DE3FA0 + 0x78));
    int* pSrc = (int*)(g_pRPGData_82DE3FA0 + 0x58);
    for (int* p = (int*)m_Entries; p != (int*)(m_Entries + 0x8C); p += 7)
    {
        p[2] = (int)pSrc;
        p[3] = p[0];
        p[5] = p[0];
        pSrc += 2;
    }
}

// retail 82548A20: hands every live effect to the orphan list and clears the entries
void cSkillPickupManager::ResetEntries()
{
    char* pBase = (char*)this;
    for (unsigned* pEntry = (unsigned*)(pBase + 4); pEntry != (unsigned*)(pBase + 0x90); pEntry += 7)
    {
        unsigned uItem = *pEntry;
        unsigned uEnd = *(unsigned short*)((char*)pEntry + 6) * 0x40 + uItem;
        for (; uItem < uEnd; uItem += 0x40)
        {
            int nLink = *(int*)(*(int*)(pBase + 0x98) + 0x124);
            int* pLinked = nLink ? (int*)(nLink - 0x20) : 0;
            void* pSkills = ((void* (*)(int*))(*(void***)pLinked)[0x4C4 / 4])(pLinked);
            sub_82543A28(*(float*)(uItem + 0x10), pSkills, *(int*)(uItem + 0x14));
            char* pEffect = *(char**)(uItem + 0x18);
            if (pEffect != 0)
            {
                *(float*)(pEffect + 0x78) = g_fUnknown82BADDD8;
                *(unsigned*)(pEffect + 0x90) |= 0x10;
                sub_82205280(*(void**)(uItem + 0x18));
                pEffect = *(char**)(uItem + 0x18);
                if (--*(int*)(pEffect + 0x8C) == 0)
                    sub_822052C8(pEffect, 1);
                *(void**)(uItem + 0x18) = 0;
            }
        }
        *(unsigned short*)(pEntry + 6) = 0;
        *(unsigned short*)(pEntry + 4) = 0;
        *(unsigned short*)((char*)pEntry + 6) = 0;
        pEntry[3] = *pEntry;
        pEntry[5] = *pEntry;
    }
}

extern void sub_82380BC0(void* pBlock, void* pMem, int nFlag); // cMemoryBlock::cMemoryBlock(void*, int)
extern void sub_82380C78(void* pBlock);                        // cMemoryBlock::Deallocate
extern void sub_823781C0(void* pMgr, void* pRandGen);          // cRandManager::Unregister
extern void* g_pRandManager_82DE2648;                          // PROVISIONAL name
extern char Vtbl_820A1B44[];                                   // retail 820A1B44 (base vtable)
extern char Vtbl_820C7770[];                                   // retail 820C7770

// retail 82547768: dtor body (called from DeletingDtor_82547700): releases every entry's effect, frees the five entry blocks,
// unregisters the cRandGen at +0x90 and resets the vtable to the base.
void cSkillPickupManager::Unknown82547768()
{
    char* p = (char*)this;
    *(int*)p = (int)Vtbl_820C7770;
    unsigned uIdx = 0;
    do
    {
        unsigned* pEntry = (unsigned*)(p + 4 + uIdx * 0x1C);
        unsigned uItem = pEntry[0];
        unsigned uEnd = *(unsigned short*)((char*)pEntry + 6) * 0x40 + uItem;
        for (; uItem != uEnd; uItem += 0x40)
        {
            char* pEffect = *(char**)(uItem + 0x18);
            if (pEffect != 0)
            {
                *(float*)(pEffect + 0x78) = g_fUnknown82BADDD8;
                *(unsigned*)(pEffect + 0x90) |= 0x10;
                sub_82205280(*(void**)(uItem + 0x18));
                pEffect = *(char**)(uItem + 0x18);
                if (--*(int*)(pEffect + 0x8C) == 0)
                    sub_822052C8(pEffect, 1);
                *(void**)(uItem + 0x18) = 0;
            }
        }
        if (pEntry[0] != 0)
        {
            char aBlock[0x40];
            sub_82380BC0(aBlock, (void*)pEntry[0], 0);
            sub_82380C78(aBlock);
            pEntry[0] = 0;
        }
        *(unsigned short*)((char*)pEntry + 4) = 0;
        *(unsigned short*)((char*)pEntry + 0x18) = 0;
        uIdx = (uIdx + 1) & 0xFF;
        *(unsigned short*)((char*)pEntry + 0x10) = 0;
        *(unsigned short*)((char*)pEntry + 6) = 0;
        *(unsigned*)((char*)pEntry + 0x14) = 0;
        *(unsigned*)((char*)pEntry + 0xC) = 0;
    } while (uIdx < 5);
    sub_823781C0(g_pRandManager_82DE2648, p + 0x90);
    *(int*)p = (int)Vtbl_820A1B44;
}

extern const float g_flt8206F3B4; // retail 8206F3B4: scale per unit of squared distance
extern const float g_flt8206F9AC; // retail 8206F9AC: squared distance where the scale stops

// retail 825479A8: shrinks each live effect near its attach point and moves it to its entry
void cSkillPickupManager::UpdateEffects()
{
    char* pBase = (char*)this;
    Fun_Runtime::Mtx mtx;
    for (char* pEntry = pBase + 4; pEntry != pBase + 0x90; pEntry += 0x1C)
    {
        char* pItem = *(char**)pEntry;
        char* pEnd = pItem + *(unsigned short*)(pEntry + 6) * 0x40;
        for (; pItem != pEnd; pItem += 0x40)
        {
            if (*(void**)(pItem + 0x18) == 0)
                continue;
            int nLink = *(int*)(*(int*)(pBase + 0x98) + 0x124);
            int* pLinked = nLink ? (int*)(nLink - 0x20) : 0;
            if (((void* (*)(int*, unsigned char))(*(void***)pLinked)[0x1A8 / 4])(pLinked, *(unsigned char*)(pItem + 0x34)) != 0)
            {
                nLink = *(int*)(*(int*)(pBase + 0x98) + 0x124);
                pLinked = nLink ? (int*)(nLink - 0x20) : 0;
                cAttachPoint* pPoint = (cAttachPoint*)
                    ((void* (*)(int*, unsigned char))(*(void***)pLinked)[0x1A8 / 4])(pLinked, *(unsigned char*)(pItem + 0x34));
                Fun_Runtime::Vec3 vPos = pPoint->RetWorldPosition();
                XMVECTOR vDelta = XMVectorSubtract(*(XMVECTOR*)&vPos, *(XMVECTOR*)pItem);
                float fDistSq = XMVector3Dot(vDelta, vDelta).x;
                float fScale = 1.0f;
                if (fDistSq < g_flt8206F9AC)
                    fScale = fDistSq * g_flt8206F3B4;
                char* pEffect = *(char**)(pItem + 0x18);
                *(float*)(pEffect + 0x7C) = fScale;
                pEffect = *(char**)(pItem + 0x18);
                *(float*)(pEffect + 0x80) = fScale;
                pEffect = *(char**)(pItem + 0x18);
                *(float*)(pEffect + 0x84) = fScale;
            }
            float* pRow = (float*)&mtx.m_Matrix.r[3];
            const float* pPos = (const float*)pItem;
            pRow[0] = pPos[0];
            pRow[1] = pPos[1];
            pRow[2] = pPos[2];
            (*(VFX::cParticleEffectInstance**)(pItem + 0x18))->SetMatrix(&mtx);
        }
    }
}

// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cRooftopRaceCheckPoint.cpp (part: map icon creation only)
#include "fundamental/cClass.h"
#include "vfx/cAmbientVFX.h"

extern char Vtbl_820A83D0[]; // retail 820A83D0: rooftop-race map icon parameter block
extern char* HUD_SingletonInstance_823ECE08();
extern char* HUD_cMapRaceIcon_Ctor_823EB6A8(void* pMem, void* pParams); // retail 823EB6A8 (blocked: smart-ptr tail), declared only
extern void sub_82400520(void* pList, void* pItem);                     // retail 82400520 (vector push_back)

extern float sub_8254C568();                                        // retail 8254C568 (frame time)
extern void sub_825E3F38(void* pA, void* pB);                       // retail 825E3F38
extern void sub_822052C8(void* pEffect, int nFlags);                // retail 822052C8 (effect instance deleting dtor)
extern void sub_82257E20(int nA, int nB, float fA, int nC);         // retail 82257E20 (plays a UI sound/effect)
extern void* g_pUnknown82D9D8F0;                                    // retail 82D9D8F0: the particle effect manager
extern const float g_f820722CC;                                     // retail 820722CC (fade ceiling)

// retail 8220CC48 - PROVISIONAL name: per-frame fade of the checkpoint's particle effect (+0x10). Flag +0x44 set = fade in toward the
// ceiling (then plays the checkpoint sound), clear = fade out and release the effect. Fade value kept at +0x40; sound voice at +0x14.
void RooftopRaceCheckPoint_UpdateFade_8220CC48(char* pThis, float fSoundArg)
{
    bool bReached = false;
    if (*(unsigned char*)(pThis + 0x44) == 0)
    {
        char* pEffect = *(char**)(pThis + 0x10);
        if (pEffect != 0)
        {
            float fFade = *(float*)(pThis + 0x40) - sub_8254C568();
            *(float*)(pThis + 0x40) = fFade;
            if (fFade < 0.0f)
            {
                sub_825E3F38(g_pUnknown82D9D8F0, pEffect);
                pEffect = *(char**)(pThis + 0x10);
                int nRefs = *(int*)(pEffect + 0x8C) - 1;
                *(int*)(pEffect + 0x8C) = nRefs;
                if (nRefs == 0)
                    sub_822052C8(pEffect, 1);
                *(float*)(pThis + 0x40) = 0.0f;
                *(int*)(pThis + 0x10) = 0;
            }
            else
            {
                if (fFade < 0.0f)
                    fFade = 0.0f;
                *(float*)(pEffect + 0x7C) = fFade;
                *(float*)(pEffect + 0x80) = fFade;
                *(float*)(pEffect + 0x84) = fFade;
                *(float*)(pEffect + 0x88) = fFade;
            }
        }
    }
    else
    {
        char* pEffect = *(char**)(pThis + 0x10);
        if (pEffect != 0)
        {
            float fFade = sub_8254C568() + *(float*)(pThis + 0x40);
            float fMax = g_f820722CC;
            *(float*)(pThis + 0x40) = fFade;
            if (fMax < fFade)
            {
                *(float*)(pThis + 0x40) = fMax;
                bReached = true;
            }
            else
            {
                if (fMax <= fFade)
                    fFade = fMax;
                *(float*)(pEffect + 0x7C) = fFade;
                bReached = true;
                *(float*)(pEffect + 0x80) = fFade;
                *(float*)(pEffect + 0x84) = fFade;
                *(float*)(pEffect + 0x88) = fFade;
            }
        }
    }
    if (bReached)
    {
        if (*(int*)(pThis + 0x14) == -8)
        {
            int nVoice = PlayAmbientSound(6, pThis + 0x20);
            *(int*)(pThis + 0x14) = nVoice;
            if (nVoice >= 0 && g_c82DE239E && (unsigned int)nVoice < 800 && g_aVoices82D57968[nVoice].m_bUsed)
                g_aVoices82D57968[nVoice].m_bUnknown01 = 1;
        }
        sub_82257E20(*(int*)(pThis + 0x14), 0x3B, fSoundArg, 0);
    }
}

// Constructor parameter block for 823EB6A8 (built on the stack by the caller).
struct sRooftopRaceIconParams
{
    char* m_pVTable;      // +0x00
    unsigned char m_b04;  // +0x04
    char* m_pOwner;       // +0x08
    int m_nType;          // +0x0C
    unsigned char m_bArg; // +0x10
};

// retail 8220D0C0: lazily create the checkpoint's map icon at +0x38 and register it with the map (PROVISIONAL name).
void RooftopRaceCheckPoint_CreateMapIcon_8220D0C0(char* pThis, unsigned char bArg)
{
    if (*(int*)(pThis + 0x38) != 0)
        return;
    unsigned nFlags = *(unsigned*)(*(char**)(pThis + 0xC) + 0x130);
    if ((nFlags & 1) != 0)
        *(int*)(pThis + 0x30) = 1;
    else if ((~nFlags & 1) != 0)
        *(int*)(pThis + 0x30) = 0; // redundant test in retail (bit 0 is already clear)
    void* pMem = new((eMemType)0x33, __FILE__, 0x11C) char[0x510];
    char* pIcon = 0;
    if (pMem != 0)
    {
        sRooftopRaceIconParams params;
        params.m_b04 = 0;
        params.m_pOwner = pThis;
        params.m_nType = *(int*)(pThis + 0x30);
        params.m_bArg = bArg;
        params.m_pVTable = Vtbl_820A83D0;
        pIcon = HUD_cMapRaceIcon_Ctor_823EB6A8(pMem, &params);
    }
    *(char**)(pThis + 0x38) = pIcon;
    char* pMap = HUD_SingletonInstance_823ECE08();
    char* pItemA = pIcon;
    sub_82400520(pMap + 0x158, &pItemA);
    char* pItemB = pIcon;
    sub_82400520(pMap + 0x1C4, &pItemB);
}

extern void HUD_cMap_RemoveItemLocked_823EE3D8(char* pMap, int pItem); // retail 823EE3D8

// retail 8220D1A0: unregister and destroy the checkpoint's map icon (PROVISIONAL name).
void RooftopRaceCheckPoint_DestroyMapIcon_8220D1A0(char* pThis)
{
    int pIcon = *(int*)(pThis + 0x38);
    if (pIcon != 0)
    {
        HUD_cMap_RemoveItemLocked_823EE3D8(HUD_SingletonInstance_823ECE08(), pIcon);
        void** pObj = *(void***)(pThis + 0x38);
        if (pObj != 0)
        {
            ((void (*)(void*, int))(*(void***)pObj)[0])(pObj, 1);
            *(int*)(pThis + 0x38) = 0;
        }
    }
}

extern float g_af820722DC[]; // retail 820722DC: [0] 0.0f

// retail 823E9768 (PROVISIONAL name; slot 0 of the map icon parameter block, vtable 820A83D0): writes the two floats at
// +0x20/+0x28 of the object at pArg+8 as (x, z) into the block, or (0, 0) when there is none.
void RooftopRaceCheckPoint_IconPos_823E9768(float* pThis, char* pArg)
{
    char* pObj = *(char**)(pArg + 8);
    if (pObj != 0)
    {
        float fX = *(float*)(pObj + 0x20);
        float fZ = *(float*)(pObj + 0x28);
        pThis[1] = fZ;
        pThis[0] = fX;
    }
    else
    {
        float fZero = g_af820722DC[0];
        pThis[1] = fZero;
        pThis[0] = fZero;
    }
}

// retail 823E97A0 (PROVISIONAL name; slot 1 of the map icon parameter block, vtable 820A83D0): true when the linked
// object's virtual 0x4E8 result (low byte) reaches the checkpoint index (+0x34 of the object at pThis+8) minus one.
bool RooftopRaceCheckPoint_IconReached_823E97A0(char* pThis)
{
    char* pGlobal = (char*)g_pUnknown82DE3F3C;
    if (pGlobal == 0 || *(int*)(pGlobal + 0x124) == 0 || *(int*)(pGlobal + 0x124) - 0x20 == 0)
        return false;
    int nLinked = *(int*)(pGlobal + 0x124);
    char* pLinked = (char*)(nLinked == 0 ? 0 : nLinked - 0x20);
    unsigned char nIndex = *(unsigned char*)(*(char**)(pThis + 8) + 0x34);
    unsigned char nCur = ((unsigned char (*)(void*))(*(void***)pLinked)[0x4E8 / 4])(pLinked);
    return !((int)nCur < (int)nIndex - 1);
}

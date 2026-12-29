// cMoveAndPrimaryFireAgent (evidenced by the RetName string "MoveAndPrimaryFireAgent"; agent base unmodelled)

// retail 8218A208 (no .pdata): RetName virtual of cMoveAndPrimaryFireAgent (PROVISIONAL free-function form)
const char* cMoveAndPrimaryFireAgent_RetName_8218A208(void* pThis)
{
    return "MoveAndPrimaryFireAgent";
}

#include "fundamental/cRandGen.h"

class cAiTargetInfo;
extern bool cAiTargetInfo_Unknown_821F1900(cAiTargetInfo* pThis, float fWindow);
extern bool cAiTargetInfo_Unknown_821F1A30(cAiTargetInfo* pThis);
extern void AI_cMoveAgentSub_Slot7_82192018(char* pThis);
extern char* sub_82A11B20(void* pHost, void* pKey);      // component lookup
extern void sub_8213E580(void* p);
extern char g_AIComponentKey_82DED2DC[];
extern int g_n8306BC3C;                                  // retail 8306BC3C (class id)
extern float g_f83071084;                                // retail 83071084 (game time)
extern char g_RandGen8306BC44[];                         // retail 8306BC44 (cRandGen)
extern float g_f82BAAE94;

// retail 82192660 (vtable slot 7) - PROVISIONAL name: cMoveAndPrimaryFire: cMoveAgent update, then paces primary
// fire bursts from a mounted weapon at the last look-at target.
void sub_82192660(char* pThis)
{
    AI_cMoveAgentSub_Slot7_82192018(pThis);
    unsigned char bFire = *(unsigned char*)(pThis + 0xED);
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    *(unsigned char*)(pThis + 0xD8) = *(unsigned char*)(pThis + 0xEC);
    if (!bFire)
        return;
    char* pVehicle = *(char**)(pEntity + 0x124) ? *(char**)(pEntity + 0x124) - 0x20 : 0;
    char* pWeapon = *(char**)(pVehicle + 0x18A0);
    if (!pWeapon)
        return;
    typedef bool (*tIsKindOf)(void*, int);
    if (!(*(tIsKindOf**)(pWeapon + 0x34))[1](pWeapon + 0x34, g_n8306BC3C))
        return;
    pVehicle = *(char**)(pEntity + 0x124) ? *(char**)(pEntity + 0x124) - 0x20 : 0;
    if (!(*(unsigned char*)(pVehicle + 0x1550) & 0x80))
        return;

    if (*(float*)(pEntity + 0x9F0) + *(float*)(pThis + 0xE4) < g_f83071084)
    {
        cRandGen* pRand = (cRandGen*)g_RandGen8306BC44;
        char* pData = *(char**)(pWeapon + 0x98);
        int nMin = *(int*)(pData + 0x2CC);
        *(int*)(pThis + 0xE8) = pRand->Rand(*(int*)(pData + 0x2D0) - nMin + 1) + nMin;
        pData = *(char**)(pWeapon + 0x98);
        float fMin = *(float*)(pData + 0x2BC);
        float fRange = *(float*)(pData + 0x2C0) - fMin;
        *(float*)(pThis + 0xE4) = pRand->FRand() * fRange + fMin;
        *(int*)(pEntity + 0x9F4) = 0;
    }

    char* pComp = sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), g_AIComponentKey_82DED2DC);
    if (*(unsigned int*)(pEntity + 0x9F4) < *(unsigned int*)(pThis + 0xE8))
    {
        char* pList = pEntity + 0x994;
        char** ppBegin = *(char***)(pList + 0x18);
        if (ppBegin)
        {
            char** ppEnd = *(char***)(pList + 0x1C);
            if (ppEnd - ppBegin != 0)
            {
                char* pTarget = ppEnd[-1];
                if (pTarget && cAiTargetInfo_Unknown_821F1900((cAiTargetInfo*)pTarget, *(float*)(pThis + 0xE0)))
                {
                    if (*(unsigned char*)(pTarget + 0x8B) && cAiTargetInfo_Unknown_821F1A30((cAiTargetInfo*)pTarget))
                    {
                        sub_8213E580(pComp + 0x10);
                        *(int*)(pComp + 0x9C) = 10;
                        *(unsigned char*)(pComp + 4) = 1;
                        *(float*)(pComp + 0x74) = g_f82BAAE94;
                        *(unsigned char*)(pThis + 0xD8) = 1;
                        return;
                    }
                    sub_8213E580(pComp + 0x10);
                    *(unsigned char*)(pComp + 4) = 1;
                    *(int*)(pComp + 0x9C) = 9;
                    *(unsigned char*)(pThis + 0xD8) = 1;
                    return;
                }
            }
        }
    }
    sub_8213E580(pComp + 0x10);
    *(unsigned char*)(pComp + 4) = 1;
    *(int*)(pComp + 0x9C) = 9;
}

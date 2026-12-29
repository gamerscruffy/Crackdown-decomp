// cFaceAndPrimaryFireAgent (evidenced by the RetName string "FaceAndPrimaryFireAgent"; agent base unmodelled)

// retail 8218DF50 (no .pdata): RetName virtual of cFaceAndPrimaryFireAgent (PROVISIONAL free-function form)
const char* cFaceAndPrimaryFireAgent_RetName_8218DF50(void* pThis)
{
    return "FaceAndPrimaryFireAgent";
}

#include "fundamental/cRandGen.h"
#include "player/cPlayer.h"

class cAiTargetInfo;
extern bool cAiTargetInfo_Unknown_821F1900(cAiTargetInfo* pThis, float fWindow);
extern bool cAiTargetInfo_Unknown_821F1A30(cAiTargetInfo* pThis);
extern void cFullBodyAnimateAgent_Slot7_8218DCD8(char* pThis);
extern char* sub_82A11B20(void* pHost, void* pKey);      // component lookup
extern void sub_8213E580(void* p);
extern char g_AIComponentKey_82DED2DC[];
extern int g_n8306BC3C;                                  // retail 8306BC3C (class id)
extern int g_n8306BC28;                                  // retail 8306BC28 (class id)
extern int g_n82E523F0;                                  // retail 82E523F0 (class id)
extern int g_n830A33AC;                                  // retail 830A33AC (class id)
extern float g_f83071084;                                // retail 83071084 (game time)
extern char g_RandGen8306BC44[];                         // retail 8306BC44 (cRandGen)
extern float g_f82BAAE94;

typedef bool (*tIsKindOf)(void*, int);
typedef char* (*tGetOwner)(void*);

// retail 8218E100 (vtable 8207D860 slot 7) - PROVISIONAL name: cFaceAndPrimaryFire: face update, then paces primary
// fire bursts at the last target unless that target is a player vehicle.
void cFaceAndPrimaryFireAgent_Slot7_8218E100(char* pThis)
{
    cFullBodyAnimateAgent_Slot7_8218DCD8(pThis);
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pVehicle = *(char**)(pEntity + 0x124) ? *(char**)(pEntity + 0x124) - 0x20 : 0;
    char* pWeapon = *(char**)(pVehicle + 0x18A0);
    if (!pWeapon)
        return;
    if (!(*(tIsKindOf**)(pWeapon + 0x34))[1](pWeapon + 0x34, g_n8306BC3C))
        return;
    pVehicle = *(char**)(pEntity + 0x124) ? *(char**)(pEntity + 0x124) - 0x20 : 0;
    if (!(*(unsigned char*)(pVehicle + 0x1550) & 0x80))
        return;

    if (*(float*)(pEntity + 0x9F0) + *(float*)(pThis + 0x7C) < g_f83071084)
    {
        cRandGen* pRand = (cRandGen*)g_RandGen8306BC44;
        char* pData = *(char**)(pWeapon + 0x98);
        int nMin = *(int*)(pData + 0x2CC);
        *(int*)(pThis + 0x80) = pRand->Rand(*(int*)(pData + 0x2D0) - nMin + 1) + nMin;
        pData = *(char**)(pWeapon + 0x98);
        float fMin = *(float*)(pData + 0x2BC);
        float fRange = *(float*)(pData + 0x2C0) - fMin;
        *(float*)(pThis + 0x7C) = pRand->FRand() * fRange + fMin;
        *(int*)(pEntity + 0x9F4) = 0;
    }

    char* pComp = sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), g_AIComponentKey_82DED2DC);
    bool bFire = false;
    if (*(unsigned int*)(pEntity + 0x9F4) < *(unsigned int*)(pThis + 0x80))
    {
        char* pList = pEntity + 0x994;
        char** ppBegin = *(char***)(pList + 0x18);
        if (ppBegin)
        {
            char** ppEnd = *(char***)(pList + 0x1C);
            if (ppEnd - ppBegin != 0)
            {
                char* pTarget = ppEnd[-1];
                if (pTarget && !(*(float*)(pThis + 0x6C) > *(float*)(pThis + 0x68)) &&
                    cAiTargetInfo_Unknown_821F1A30((cAiTargetInfo*)pTarget) &&
                    cAiTargetInfo_Unknown_821F1900((cAiTargetInfo*)pTarget, *(float*)(pThis + 0x78)))
                {
                    bFire = true;
                    pVehicle = *(char**)(pEntity + 0x124) ? *(char**)(pEntity + 0x124) - 0x20 : 0;
                    char* pGun = *(char**)(pVehicle + 0x18A0);
                    if (pGun && (*(tIsKindOf**)(pGun + 0x34))[1](pGun + 0x34, g_n8306BC28))
                    {
                        char* pOwner = (*(tGetOwner**)pTarget)[20](pTarget);
                        if (pOwner && (*(tIsKindOf**)(pOwner + 0x34))[1](pOwner + 0x34, g_n82E523F0) &&
                            *(char**)(pOwner + 0x141C))
                        {
                            char* pPlayer = *(char**)(pOwner + 0x141C) - 0x20;
                            if (pPlayer && (*(tIsKindOf**)(pPlayer + 0x34))[1](pPlayer + 0x34, g_n830A33AC) &&
                                ((cPlayer*)pPlayer)->Unknown824F4B80())
                                bFire = false;
                        }
                    }
                }
            }
        }
    }
    if (bFire)
    {
        sub_8213E580(pComp + 0x10);
        *(int*)(pComp + 0x9C) = 10;
        *(unsigned char*)(pComp + 4) = 1;
        *(float*)(pComp + 0x74) = g_f82BAAE94;
        return;
    }
    sub_8213E580(pComp + 0x10);
    *(unsigned char*)(pComp + 4) = 1;
    *(int*)(pComp + 0x9C) = 9;
}

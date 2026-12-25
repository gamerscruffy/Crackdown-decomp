// cCloseAttackAgent (evidenced by the RetName string "CloseAttackAgent"; agent base unmodelled)

// retail 8218B160 (no .pdata): RetName virtual of cCloseAttackAgent (PROVISIONAL free-function form)
const char* cCloseAttackAgent_RetName_8218B160(void* pThis)
{
    return "CloseAttackAgent";
}

#include "fundamental/Vector.h"
extern char* AI_cMoveAgentSub1_Construct_82191F60(char* pThis, int nOwner);
extern void sub_82213708(void* pThis);            // retail 82213708 (embedded member init)
extern char Vtbl_8207D6B0[];
extern float g_f82072F40;
extern float g_f82072200;
extern float Glob_820722CC;
extern float Glob_820722DC;
extern float g_f8207288C;
extern float g_f82BAB360;

// retail 8218B170 - PROVISIONAL name: cCloseAttackAgent constructor (vtable 8207D6B0; cMoveAgentSub1 base; four embedded members at +0xE4/+0x118/+0x14C/+0x180, float blocks from 82072F40/82072200).
char* AI_cCloseAttackAgent_Construct_8218B170(char* pThis, int nOwner)
{
    AI_cMoveAgentSub1_Construct_82191F60(pThis, nOwner);
    *(int*)(pThis + 0xE0) = 0;
    *(void**)pThis = Vtbl_8207D6B0;
    sub_82213708(pThis + 0xE4);
    sub_82213708(pThis + 0x118);
    sub_82213708(pThis + 0x14C);
    sub_82213708(pThis + 0x180);
    float f0 = g_f82072F40;
    float f1 = g_f82072200;
    *(float*)(pThis + 0x1B4) = f0;
    *(float*)(pThis + 0x1B8) = f0;
    *(float*)(pThis + 0x1BC) = f0;
    *(float*)(pThis + 0x1C0) = f0;
    *(float*)(pThis + 0x1C4) = f1;
    *(float*)(pThis + 0x1C8) = f1;
    *(float*)(pThis + 0x1CC) = f1;
    *(float*)(pThis + 0x1D0) = f1;
    *(float*)(pThis + 0x1D4) = g_f82BAB360;
    pThis[0x1D8] = 1;
    pThis[0x1D9] = 0;
    pThis[0x1DA] = 0;
    pThis[0x1DB] = 0;
    float fOne = Glob_820722CC;
    float fZero = Glob_820722DC;
    *(float*)(pThis + 0x1E0) = g_vZero8306F480.X();
    *(float*)(pThis + 0x1E4) = g_vZero8306F480.Y();
    *(float*)(pThis + 0x1E8) = g_vZero8306F480.Z();
    *(float*)(pThis + 0x1EC) = fOne;
    pThis[0x1F0] = 0;
    *(float*)(pThis + 0x1F4) = fZero;
    pThis[0x1F1] = 0;
    *(float*)(pThis + 0x1F8) = fZero;
    *(float*)(pThis + 0x1FC) = g_f8207288C;
    return pThis;
}

extern char* g_pUnknown82DE2674; // retail 82DE2674 (cGameManager instance)
extern float g_f820722D0;
extern void AI_cMoveAgent_Reset_82190820(char* pThis);

// retail 8218B588 - PROVISIONAL name: cCloseAttackAgent virtual (slot 9): sets the entity's animation mode field to 1, clears its +0xA81 and tail-calls cMoveAgent reset.
void AI_cCloseAttackAgent_StopAnimAndReset_8218B588(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pHost = *(char**)(pEntity + 0x124);
    unsigned char* pByte = (unsigned char*)((pHost ? pHost - 0x20 : (char*)0) + 0x1430 + 0x4A0);
    *pByte = (*pByte & 0x1F) | 0x20;
    pEntity[0xA81] = 0;
    AI_cMoveAgent_Reset_82190820(pThis);
}

// retail 8218B5C8 - PROVISIONAL name: cCloseAttackAgent virtual (slot 21): resets the attack state block (+0x1B4..+0x1FC) to its constructor defaults; +0x1F4 is a game-manager derived value.
void AI_cCloseAttackAgent_ResetState_8218B5C8(char* pThis)
{
    float fDefault = g_f82BAB360;
    *(float*)(pThis + 0x1B4) = fDefault;
    *(float*)(pThis + 0x1B8) = fDefault;
    *(float*)(pThis + 0x1BC) = fDefault;
    pThis[0x1D8] = 1;
    pThis[0x1D9] = 0;
    pThis[0x1F0] = 0;
    *(float*)(pThis + 0x1C0) = fDefault;
    float f1 = g_f82072200;
    *(float*)(pThis + 0x1C4) = f1;
    *(float*)(pThis + 0x1C8) = f1;
    *(float*)(pThis + 0x1CC) = f1;
    *(float*)(pThis + 0x1D0) = f1;
    *(float*)(pThis + 0x1E0) = g_vZero8306F480.X();
    *(float*)(pThis + 0x1E4) = g_vZero8306F480.Y();
    *(float*)(pThis + 0x1E8) = g_vZero8306F480.Z();
    *(float*)(pThis + 0x1EC) = Glob_820722CC;
    *(int*)(pThis + 0xE0) = 0;
    pThis[0x1F1] = 0;
    *(float*)(pThis + 0x1F8) = Glob_820722DC;
    *(float*)(pThis + 0x1FC) = g_f8207288C;
    int nValue = *(int*)(*(char**)(g_pUnknown82DE2674 + 0x274) + 0x20);
    *(float*)(pThis + 0x1F4) = (float)nValue * g_f820722D0;
}

// HUD skill strip set: five HUD_cSkill widgets stacked 48 units apart.
#include "fundamental/Memory.h"

extern void* sub_823D8778(void* pThis, int iSkill); // HUD_cSkill ctor
extern void sub_82400520(void* pVector, void** ppElement); // vector push_back
extern char Glob_820A8014[];
extern void* g_pHUDSkillSet_82DE281C;

// retail 823DC448
char* HUD_cSkillSet_Construct_823DC448(char* pThis) // PROVISIONAL name
{
    char* pList = pThis + 0x18;
    *(int*)(pList + 4) = 0;
    *(int*)(pList + 8) = 0;
    *(int*)(pList + 0xc) = 0;
    pThis[0xc] = 1;
    *(float*)(pThis + 4) = 0.0f;
    *(float*)(pThis + 8) = 0.0f;
    *(void**)pThis = Glob_820A8014;
    *(float*)(pThis + 0x10) = 1.0f;
    *(float*)(pThis + 0x14) = 0.0f;

    char** ppSlot = (char**)(pThis + 0x28);
    for (unsigned i = 0; i < 5; ++i)
    {
        char* pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cSkillSet.cpp", 0x1d) char[0x1168];
        char* pSkill = pMem ? (char*)sub_823D8778(pMem, i) : 0;
        *(float*)(pSkill + 4) = 0.0f;
        void* pElement = pSkill;
        ppSlot[i] = pSkill;
        *(float*)(pSkill + 8) = i * 48.0f;
        sub_82400520(pList, &pElement);
    }
    *(float*)(pThis + 4) = 60.0f;
    *(float*)(pThis + 8) = 90.0f;
    g_pHUDSkillSet_82DE281C = pThis;
    return pThis;
}

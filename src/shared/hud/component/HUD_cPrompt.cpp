// z:\rtw\depts\prog\libraries\shared\hud\Component/HUD_cPrompt.cpp (raw-offset pass; class not modelled)
#include <string>
#include "fundamental/Memory.h"
#include "hud/base/HUD_cTimer.h"

extern void cPlayer_ClearList(void* pList);
extern void* HUD_cPrompt_GetInstance_823224B0(int iPlayer);
extern void Linear_823D58C0(void* pThis, std::string* pStr);
extern float* sub_823D5990(void* pOut, void* pThis, int nWidth);
extern void* sub_823DF078(void* pMem, long long nArg);
extern void* sub_823DF300(void* pMem, long long nArg);
struct cHUDTimerOwnerBase;
struct sHUDTimerOwnerSlot;
extern sHUDTimerOwnerSlot* HUDTimerSetOwner_82405AB8(sHUDTimerOwnerSlot* pThis, cHUDTimerOwnerBase* pNew);
extern void sub_82400520(void* pList, void* pItem);
extern float g_f82C43340[2]; // 8-byte constant (two floats)
extern float g_f820722DC;
extern void sub_823E0230(char* pThis, float fArg);
extern void sub_823DE7F8(char* pThis, float fArg);

// retail 823DE630: PROVISIONAL name; (re)builds the prompt's layout from the player's prompt text
void HUD_cPrompt_Rebuild_823DE630(char* pThis)
{
    char* pList = pThis + 0x18;
    cPlayer_ClearList(pList);
    char* pInstance = (char*)HUD_cPrompt_GetInstance_823224B0(*(int*)(pThis + 0x28));
    std::string text;
    text.assign(*(std::string*)(**(char***)(pInstance + 0x20) + 0x10), 0, std::string::npos);
    char* pLayout = pThis + 0xA8;
    Linear_823D58C0(pLayout, &text);
    long long sizeOut;
    float* pSize = sub_823D5990(&sizeOut, pLayout, 0x280);
    *(float*)(pThis + 0x158) = pSize[0];
    *(float*)(pThis + 0x15C) = pSize[1];
    *(char*)(pLayout + 0x28) = 1;
    *(long long*)(pLayout + 0x2C) = *(long long*)(pThis + 0x158);

    void* pRaw = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cPrompt.cpp", 0x6E) char[0xCD0];
    void* pBackground = 0;
    if (pRaw)
        pBackground = sub_823DF078(pRaw, **(long long**)((*(void* (**)(void*))(*(char**)pLayout + 0x24))(pLayout)));
    HUDTimerSetOwner_82405AB8((sHUDTimerOwnerSlot*)(pThis + 0x98), (cHUDTimerOwnerBase*)pBackground);

    pRaw = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cPrompt.cpp", 0x6F) char[0xB60];
    void* pBox = 0;
    if (pRaw)
        pBox = sub_823DF300(pRaw, **(long long**)((*(void* (**)(void*))(*(char**)pLayout + 0x24))(pLayout)));
    HUDTimerSetOwner_82405AB8((sHUDTimerOwnerSlot*)(pThis + 0xA0), (cHUDTimerOwnerBase*)pBox);

    int tmp = *(int*)(pThis + 0x9C);
    sub_82400520(pList, &tmp);
    tmp = *(int*)(pThis + 0xA4);
    sub_82400520(pList, &tmp);
    tmp = (int)pLayout;
    sub_82400520(pList, &tmp);
    sub_823DE7F8(pThis, g_f820722DC);
}

// retail 823E0300: PROVISIONAL name; as 823DE630 but takes the text directly and pads the layout size
void HUD_cPrompt_RebuildFromText_823E0300(char* pThis, std::string* pText)
{
    char* pList = pThis + 0x18;
    cPlayer_ClearList(pList);
    char* pLayout = pThis + 0xC0;
    Linear_823D58C0(pLayout, pText);
    long long pad = *(long long*)g_f82C43340;
    long long sizeOut;
    long long* pSize = (long long*)sub_823D5990(&sizeOut, pLayout, 0x280);
    float fPadX = *(float*)&pad;
    float fPadY = *((float*)&pad + 1);
    long long size = *pSize;
    *(float*)(pThis + 0x16C) = fPadX + *(float*)&size;
    *(float*)(pThis + 0x170) = fPadY + *((float*)&size + 1);
    *(char*)(pLayout + 0x28) = 1;
    *(long long*)(pLayout + 0x2C) = *(long long*)(pThis + 0x16C);

    void* pRaw = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cPrompt.cpp", 0x361) char[0xCD0];
    void* pBackground = 0;
    if (pRaw)
        pBackground = sub_823DF078(pRaw, **(long long**)((*(void* (**)(void*))(*(char**)pLayout + 0x24))(pLayout)));
    HUDTimerSetOwner_82405AB8((sHUDTimerOwnerSlot*)(pThis + 0xB0), (cHUDTimerOwnerBase*)pBackground);

    pRaw = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cPrompt.cpp", 0x362) char[0xB60];
    void* pBox = 0;
    if (pRaw)
        pBox = sub_823DF300(pRaw, **(long long**)((*(void* (**)(void*))(*(char**)pLayout + 0x24))(pLayout)));
    HUDTimerSetOwner_82405AB8((sHUDTimerOwnerSlot*)(pThis + 0xB8), (cHUDTimerOwnerBase*)pBox);

    int tmp = *(int*)(pThis + 0xB4);
    sub_82400520(pList, &tmp);
    tmp = *(int*)(pThis + 0xBC);
    sub_82400520(pList, &tmp);
    tmp = (int)pLayout;
    sub_82400520(pList, &tmp);
    sub_823E0230(pThis, g_f820722DC);
}

// z:\rtw\depts\prog\libraries\shared\hud\Component/HUD_cPrompt.cpp (raw-offset pass; class not modelled)
#include <xtl.h>
#include <xboxmath.h>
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
extern float g_f82070DD8; // retail 82070DD8
extern float g_f8207047C; // retail 8207047C (0.5f)
extern float g_f82072DDC; // retail 82072DDC
extern float g_f820ED5EC; // retail 820ED5EC
extern float g_f820ED728; // retail 820ED728
extern float g_f820ED8D0; // retail 820ED8D0
extern float g_f820EE270; // retail 820EE270
extern float g_f820EE26C; // retail 820EE26C
extern float g_Unknown82C433A0[]; // retail 82C433A0 PROVISIONAL name: view-projection matrix
extern void sub_823E20A8(XMVECTOR* pOut, const void* pMatrix, const XMVECTOR* pIn); // retail 823E20A8, declared only

// retail 823F51C0 (PROVISIONAL name): projects a world position to the screen.
float* HUD_cPrompt_ProjectToScreen_823F51C0(void* pOut, const void* pIn)
{
    XMVECTOR v = XMLoadFloat3(static_cast<const XMFLOAT3*>(pIn));
    XMVECTOR vProjected;
    sub_823E20A8(&vProjected, g_Unknown82C433A0, &v);
    v = vProjected;
    float* pResult = static_cast<float*>(pOut);
    XMStoreFloat3(reinterpret_cast<XMFLOAT3*>(pResult), v);
    return pResult;
}
extern void sub_823DE7F8(char* pThis, float fArg);

extern void HUDTimerInit_82405C10(char* pThis, unsigned pOwner, int, int, void (*pFunc2)(), float f0);
extern void sub_823DE610();

// retail 823DE598: PROVISIONAL name; vtable 820FBC58 slot (HUD_cPrompt, same vtable as Rebuild); calls vcall slot 2 on the sub-object at +0x68, then (re)initialises the timer at +0x30
void HUD_cPrompt_InitTimer_823DE598(char* pThis)
{
    (*(void (**)(void*))(*(unsigned*)(pThis + 0x68) + 8))(pThis + 0x68);
    HUDTimerInit_82405C10(pThis + 0x30, (unsigned)pThis, 0x823F1C60, 0x823F1C68, (void (*)())sub_823DE610, g_f820722DC);
}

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

// retail 823DE7F8: PROVISIONAL name; positions the prompt (this+4/+8) from the player's prompt target (mode at +0x2C: 0 = screen pos at +0x40/+0x44,
// 1 = world pos at +0x30 projected via 823F51C0, hidden when behind; otherwise a fixed anchor), offset by the layout size (+0x158/+0x15C) and clamped.
void sub_823DE7F8(char* pThis, float fArg)
{
    if (*(unsigned char*)(pThis + 0x154) == 0 || *(unsigned char*)(pThis + 0x155) != 0)
        return;
    char* pInst = (char*)HUD_cPrompt_GetInstance_823224B0(*(int*)(pThis + 0x28));
    unsigned nMode = *(unsigned*)(**(char***)(pInst + 0x20) + 0x2C);
    float fX, fY;
    if (nMode < 1)
    {
        char* pObj1 = **(char***)((char*)HUD_cPrompt_GetInstance_823224B0(*(int*)(pThis + 0x28)) + 0x20);
        char* pObj2 = **(char***)((char*)HUD_cPrompt_GetInstance_823224B0(*(int*)(pThis + 0x28)) + 0x20);
        fY = *(float*)(pObj1 + 0x44);
        fX = *(float*)(pObj2 + 0x40);
    }
    else if (nMode == 1)
    {
        char* pObj = **(char***)((char*)HUD_cPrompt_GetInstance_823224B0(*(int*)(pThis + 0x28)) + 0x20);
        float vWorld[4];
        float vOut[4];
        vWorld[0] = *(float*)(pObj + 0x30);
        vWorld[1] = *(float*)(pObj + 0x34);
        vWorld[2] = *(float*)(pObj + 0x38);
        float* pScr = HUD_cPrompt_ProjectToScreen_823F51C0(vOut, vWorld);
        fX = pScr[0];
        fY = pScr[1];
        if (!(pScr[2] >= g_f820722DC))
        {
            *(unsigned char*)(pThis + 0xC) = 0;
            return;
        }
    }
    else
    {
        fX = g_f82070DD8;
        fY = g_f820ED5EC;
    }
    float fW = *(float*)(pThis + 0x158);
    float fH = *(float*)(pThis + 0x15C);
    float fMargin = g_f820ED728;
    float fPosX = fX - fW * g_f8207047C;
    float fPosY = fY - fH;
    *(unsigned char*)(pThis + 0xC) = 1;
    if (fPosX - fMargin < g_f82072DDC)
        fPosX = g_f820ED8D0;
    if (fPosY - fMargin < g_f82072DDC)
        fPosY = g_f820ED8D0;
    if (fW + fPosX + fMargin > g_f820EE270)
        fPosX = g_f820EE270 - (fW + fMargin);
    if (fH + fPosY + fMargin > g_f820EE26C)
        fPosY = g_f820EE26C - (fH + fMargin);
    *(float*)(pThis + 4) = fPosX;
    *(float*)(pThis + 8) = fPosY;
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

extern float g_f82C43348; // retail 82C43348
extern float g_f82C4334C; // retail 82C4334C

// retail 823E0230: PROVISIONAL name; positions the prompt box and keeps it inside the title-safe area.
void HUD_cPrompt_ClampPosition_823E0230(char* pThis)
{
    float fHeight = *(float*)(pThis + 0x170);
    float fWidth = *(float*)(pThis + 0x16C);
    float fY = g_f82C4334C - fHeight;
    float fX = g_f82C43348 - fWidth * 0.5f;
    *(pThis + 0xC) = 1;
    if (fX - 12.0f < 40.0f)
        fX = 52.0f;
    if (fY - 12.0f < 40.0f)
        fY = 52.0f;
    if (fWidth + fX + 12.0f > 1240.0f)
        fX = 1240.0f - (fWidth + 12.0f);
    if (fHeight + fY + 12.0f > 680.0f)
        fY = 680.0f - (fHeight + 12.0f);
    *(float*)(pThis + 4) = fX;
    *(float*)(pThis + 8) = fY;
}

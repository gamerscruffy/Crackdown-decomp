// z:\rtw\depts\prog\libraries\shared\ai\agents\cMoveToObjectAgent.cpp (part)
extern void AI_cMoveAgent_Reset_82190820(char* pThis);
extern void sub_82190688(void* pThis);       // retail 82190688 (cMoveAgent common init)
extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine); // operator new (file/line)
extern void sub_82321630(const char* pMsg);  // retail 82321630 (GDb::ConsoleOutputA)
extern bool sub_821904D8(void* pA, void* pB);                  // retail 821904D8 (callback passed to the path object's slot 6)
extern void (*g_pfnRelease_82BA2BFC)(void*); // retail 82BA2BFC (function pointer variable)

typedef void (*VFuncVoidPtr)(void* pThis, void* pArg);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

static const char s_cMoveToObjectAgent_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\agents\\cMoveToObjectAgent.cpp";

// retail 82192C98 - PROVISIONAL name: cMoveToObjectAgent restart (base init, clears path state, allocates 50 zeroed vec3 at +0x170 when +0x222 set).
void AI_cMoveToObjectAgent_Restart_82192C98(char* pThis)
{
    sub_82190688(pThis);
    *(float*)(*(char**)(*(char**)(pThis + 0x58) + 0x14) + 0x120) = 0.0f;
    pThis[0xA8] = 0;
    ((void (*)(void*))VSLOT(pThis, 0x60))(pThis);
    pThis[0x223] = 0;
    if (pThis[0x222] != 0)
    {
        float* p = (float*)sub_82381650(0x258, 0x26, s_cMoveToObjectAgent_File, 0x98);
        if (p != 0)
        {
            for (int i = 0; i < 0x32; i++)
            {
                p[i * 3] = 0.0f;
                p[i * 3 + 1] = 0.0f;
                p[i * 3 + 2] = 0.0f;
            }
        }
        *(float**)(pThis + 0x170) = p;
    }
}

// retail 82192D68 - PROVISIONAL name: cMoveToObjectAgent state reset (resets the base, clears the path state at +0x68, releases the object at +0x170).
void AI_cMoveToObjectAgent_Reset_82192D68(char* pThis)
{
    AI_cMoveAgent_Reset_82190820(pThis);
    int nState = *(int*)(pThis + 0x68);
    *(int*)(nState + 0x94) = 0;
    *(int*)(nState + 0x78) = 0;
    *(unsigned*)(*(int*)(*(int*)(pThis + 0x58) + 0x14) + 0x120) = 0x3DCCCCCDu;
    *(char*)(pThis + 0xA8) = 1;
    void* pPath = *(void**)(*(int*)(pThis + 0x68) + 0x1AC);
    ((VFuncVoidPtr)VSLOT(pPath, 0x18))(pPath, (void*)sub_821904D8);
    if (*(char*)(pThis + 0x222) != 0 && *(int*)(pThis + 0x170) != 0)
    {
        g_pfnRelease_82BA2BFC(*(void**)(pThis + 0x170));
        *(int*)(pThis + 0x170) = 0;
    }
}

// retail 821937C8 - PROVISIONAL name: cMoveToObjectAgent failure handler (+0x223 = bVanished; logs "Object vanished!" / "I can't find a way :(" when +0x178 debug flag set, then finishes via slot 0x48).
void AI_cMoveToObjectAgent_OnFail_821937C8(char* pThis, char bVanished)
{
    pThis[0x223] = bVanished;
    const char* pMsg;
    if (bVanished == 0)
    {
        if (pThis[0x178] == 0) goto finish;
        pMsg = "I can't find a way :(";
    }
    else
    {
        int nState = *(int*)(pThis + 0x1D0);
        if (nState != 0 && nState != 0x20)
        {
            pThis[0x9A] = 1;
            return;
        }
        if (pThis[0x178] == 0) goto finish;
        pMsg = "Object vanished!";
    }
    sub_82321630(pMsg);
finish:
    *(int*)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0xAA0) = *(int*)(*(char**)(pThis + 0x68) + 0x134);
    pThis[0x9A] = 1;
    ((void (*)(void*, int))VSLOT(pThis, 0x48))(pThis, 0);
}

// retail 821957D8 - PROVISIONAL name: cMoveToObjectAgent set-flag (+0x222); frees the +0x170 buffer when set, allocates 50 zeroed vec3 when cleared.
void AI_cMoveToObjectAgent_SetFlag_821957D8(char* pThis, char bFlag)
{
    pThis[0x222] = bFlag;
    if (bFlag != 0)
    {
        if (*(void**)(pThis + 0x170) != 0)
        {
            g_pfnRelease_82BA2BFC(*(void**)(pThis + 0x170));
            *(void**)(pThis + 0x170) = 0;
        }
        return;
    }
    float* p = (float*)sub_82381650(0x258, 0x26, s_cMoveToObjectAgent_File, 0x49F);
    if (p == 0)
    {
        *(void**)(pThis + 0x170) = 0;
        return;
    }
    for (int i = 0; i < 0x32; i++)
    {
        p[i * 3] = 0.0f;
        p[i * 3 + 1] = 0.0f;
        p[i * 3 + 2] = 0.0f;
    }
    *(float**)(pThis + 0x170) = p;
}

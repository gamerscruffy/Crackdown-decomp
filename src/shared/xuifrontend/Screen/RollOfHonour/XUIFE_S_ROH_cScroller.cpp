// XUIFE_S_ROH_cScroller.cpp - Roll of Honour scroller physics

extern "C" void sub_827438A0(long long* pCounter);
extern char* g_pUnknown835AA884;
extern float g_f82DE2670;
extern float g_f82BA8F38;
extern "C" void sub_8269B320(int pObj, float* pOut1, float* pOut2);

namespace XUIFE { namespace S { namespace ROH {

// 0x8264EA78
void cScroller_Update_8264EA78(char* pThis)
{
    long long counter;
    if (*(float*)(pThis + 0x30) < 0.0f) {
        sub_827438A0(&counter);
        *(float*)(pThis + 0x30) = (float)counter * g_f82DE2670;
        return;
    }
    sub_827438A0(&counter);
    float now = (float)counter * g_f82DE2670;
    float dt = now - *(float*)(pThis + 0x30);
    if (dt < 0.0001f)
        return;
    unsigned state = *(unsigned*)(pThis + 0x20);
    if (state < 1) {
        if (now >= *(float*)(pThis + 0x34))
            *(unsigned*)(pThis + 0x20) = 2;
    } else if (state == 1) {
        float vel = *(float*)(pThis + 0x2C) * dt + *(float*)(pThis + 0x28);
        *(float*)(pThis + 0x30) = now;
        *(float*)(pThis + 0x28) = vel;
        *(float*)(pThis + 0x24) = vel * dt + *(float*)(pThis + 0x24);
        return;
    } else if (state < 3) {
        float speed = *(float*)(g_pUnknown835AA884 + 0x108);
        float vel = (*(float*)(pThis + 0x28) < 0.0f) ? -speed : speed;
        *(float*)(pThis + 0x28) = vel;
        *(float*)(pThis + 0x30) = now;
        *(float*)(pThis + 0x24) = vel * dt + *(float*)(pThis + 0x24);
        return;
    }
    *(float*)(pThis + 0x30) = now;
}

// Owner evidence: same class as cScroller_Update_8264EA78 (state at +0x20, position +0x24, velocity +0x28/+0x2C, global 835AA884).
static unsigned cScroller_GetExtent(char* pThis)
{
    void* pObj = *(void**)(pThis + 0x1C);
    return ((unsigned (*)(void*))(*(void***)pObj)[5])(pObj);
}

// 0x8264EBC8
int cScroller_StartReverse_8264EBC8(char* pThis)
{
    if (g_pUnknown835AA884 != 0 && *(int*)(pThis + 0x20) != 1) {
        *(float*)(pThis + 0x28) = -*(float*)(g_pUnknown835AA884 + 0x10C);
        *(float*)(pThis + 0x2C) = -*(float*)(g_pUnknown835AA884 + 0x110);
        *(int*)(pThis + 0x20) = 1;
    }
    return 1;
}

// 0x8264EC10
int cScroller_StartForward_8264EC10(char* pThis)
{
    if (g_pUnknown835AA884 != 0 && *(int*)(pThis + 0x20) != 1) {
        *(float*)(pThis + 0x28) = *(float*)(g_pUnknown835AA884 + 0x10C);
        *(float*)(pThis + 0x2C) = *(float*)(g_pUnknown835AA884 + 0x110);
        *(int*)(pThis + 0x20) = 1;
    }
    return 1;
}

// 0x8264EC50
int cScroller_Stop_8264EC50(char* pThis)
{
    if (g_pUnknown835AA884 != 0 && *(int*)(pThis + 0x20) == 1) {
        long long counter;
        sub_827438A0(&counter);
        *(int*)(pThis + 0x20) = 0;
        *(float*)(pThis + 0x34) = (float)counter * g_f82DE2670 + *(float*)(g_pUnknown835AA884 + 0x104);
    }
    return 1;
}

// 0x8264EE98
float cScroller_GetOverscroll_8264EE98(char* pThis)
{
    return (float)cScroller_GetExtent(pThis) - *(float*)(pThis + 0x24);
}

// 0x8264EEF0
float cScroller_GetViewOffset_8264EEF0(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x1C);
    float fY, fX;
    sub_8269B320(*(int*)(*(int*)(pThis + 0xC) + 4), &fY, &fX);
    return (float)(int)fX - (float)((unsigned (*)(void*))(*(void***)pOwner)[5])(pOwner);
}

// 0x8264EF88
float cScroller_GetViewEnd_8264EF88(char* pThis)
{
    float fExtent = (float)cScroller_GetExtent(pThis);
    return cScroller_GetViewOffset_8264EEF0(pThis) + fExtent;
}

// 0x8264EFF0
float cScroller_GetViewCentre_8264EFF0(char* pThis)
{
    float fExtent = (float)cScroller_GetExtent(pThis);
    return cScroller_GetViewOffset_8264EEF0(pThis) * g_f82BA8F38 + fExtent;
}

}}}

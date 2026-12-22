// XUIFE_S_ROH_cScroller.cpp - Roll of Honour scroller physics

extern "C" void sub_827438A0(long long* pCounter);
extern char* g_pUnknown835AA884;
extern float g_f82DE2670;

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

}}}

// Kynapse (Kynogon) AI middleware: CPathFinder (retail class-key string; vtable 82054CC0). PROVISIONAL names.
#include <math.h>

extern void* sub_82A13D68(); // todo callee (retail 82A13D68), as declared in Agents.cpp
extern "C" void sub_82A13110(void* pObj, void* pArg, void* pWorld); // todo callee (retail 82A13110)
extern "C" void sub_82A12E80(void* pObj, void* pArg, void* pWorld); // todo callee (retail 82A12E80)
extern "C" float g_fKynapseNow;   // retail 82D1FF14
extern "C" float g_fKynapse82D1FF18;

#define KY_B(o) (*(unsigned char*)(p + (o)))
#define KY_I(o) (*(int*)(p + (o)))
#define KY_F(o) (*(float*)(p + (o)))

// retail 82A3A098 (slot 18)
extern "C" int CPathFinder_Slot18_82A3A098(char* p)
{
    if (KY_B(0xBA) || KY_B(0xBB))
        return 0;
    return (KY_B(0xB9) == 0) + 1;
}

struct KyListener82A39230
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(int nValue);
    int m_nValue;
};

// retail 82A39230 (slot 24)
extern "C" void CPathFinder_Slot24_82A39230(char* p, KyListener82A39230* pListener)
{
    if (!pListener)
        return;
    *(KyListener82A39230**)(p + 0x1C) = pListener;
    int nValue = KY_I(0x68);
    if (pListener->m_nValue != nValue)
        pListener->Slot2(nValue);
}

// retail 82A39398 (slot 27)
extern "C" bool CPathFinder_Slot27_82A39398(char* p)
{
    if ((KY_I(0x15C) || KY_I(0x160)) && (!KY_I(0x15C) || !KY_I(0x160)))
        return true;
    return false;
}

// retail 82A393D8 (slot 28)
extern "C" bool CPathFinder_Slot28_82A393D8(char* p)
{
    if ((KY_I(0x164) || KY_I(0x168)) && (!KY_I(0x164) || !KY_I(0x168)))
        return true;
    return false;
}

// retail 82A3AE80 (slot 30)
extern "C" bool CPathFinder_Slot30_82A3AE80(char* p)
{
    if (KY_I(0x9C) == (int)0x82A3A000 && KY_I(0x174) == 0)
        return false;
    return true;
}

// retail 82A3AB30 (slot 5)
extern "C" void CPathFinder_Slot5_82A3AB30(char* p)
{
    KY_B(0x1C4) = 0;
    void* pObj = sub_82A13D68();
    sub_82A13110(pObj, *(void**)(p + 0x17C), *(void**)(*(char**)(p + 4) + 0x14));
    if (KY_F(0xC0) != g_fKynapse82D1FF18)
    {
        (*(void (**)(void*))(*(char**)p + 0x54))(p);
        KY_F(0xC0) = g_fKynapseNow;
    }
}

// retail 82A396F0 (slot 34)
extern "C" void CPathFinder_Slot34_82A396F0(char* p)
{
    KY_F(0x194) = 0.0f;
    KY_F(0x198) = 0.0f;
    KY_B(0x18C) = 0;
    float x = KY_F(0xF4) - KY_F(0x10C);
    float y = KY_F(0xF8) - KY_F(0x110);
    float z = KY_F(0xFC) - KY_F(0x114);
    KY_F(0x1A4) = 0.0f;
    KY_F(0x1A0) = sqrtf(x * x + y * y + z * z);
    void* pObj = sub_82A13D68();
    sub_82A12E80(pObj, *(void**)(p + 0x180), *(void**)(*(char**)(p + 4) + 0x14));
}

extern "C" void* sub_82A3C288(void* pThis, void* pPoint); // todo callee (retail 82A3C288)
extern "C" bool sub_82A12DD8(void* pObj, void* pArg, void* pWorld); // todo callee (retail 82A12DD8)
extern "C" float g_fKynapse82D1FF24;

// retail 82A3C460 (slot 13)
extern "C" int CPathFinder_Slot13_82A3C460(char* p, void* pOut, void* pFrom, void* pTo)
{
    void* pA = sub_82A3C288(p, pFrom);
    void* pB = sub_82A3C288(p, pTo);
    if (!pA || !pB)
        return 0;
    void* pSolver = (*(void* (**)(void*))(*(char**)p + 0x64))(p);
    return (*(int (**)(void*, void*, void*, void*, void*))(*(char**)pSolver + 4))(
        pSolver, *(void**)(*(char**)(p + 4) + 0x14), pA, pB, pOut);
}

// retail 82A39630 (slot 35)
extern "C" void CPathFinder_Slot35_82A39630(char* p, const float* pStep)
{
    float z = KY_F(0x120) - KY_F(0x114);
    float x = KY_F(0x118) - KY_F(0x10C);
    float y = KY_F(0x11C) - KY_F(0x110);
    if (KY_F(0x19C) != 0.0f)
        KY_F(0x194) += sqrtf(x * x + y * y + z * z);
    sub_82A13D68();
    KY_F(0x19C) = *pStep * g_fKynapse82D1FF24;
    KY_F(0x1A4) = KY_F(0x19C) + KY_F(0x1A4);
    KY_F(0x198) = KY_F(0x19C) + KY_F(0x198);
}

// retail 82A39780 (slot 33)
extern "C" void CPathFinder_Slot33_82A39780(char* p)
{
    if (KY_B(0x18C))
        return;
    void* pObj = sub_82A13D68();
    if (!sub_82A12DD8(pObj, *(void**)(p + 0x180), *(void**)(*(char**)(p + 4) + 0x14)))
        return;
    float fRatio = KY_F(0x190);
    if (KY_F(0x194) < fRatio * KY_F(0x198) || KY_F(0x194) > 1.0f / fRatio * KY_F(0x198)
        || KY_F(0x1A4) > KY_F(0x1A0) * fRatio)
    {
        KY_B(0x18C) = 1;
        void* pNext = sub_82A13D68();
        sub_82A12E80(pNext, *(void**)(p + 0x180), *(void**)(*(char**)(p + 4) + 0x14));
    }
    KY_F(0x194) = 0.0f;
    KY_F(0x198) = 0.0f;
}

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

struct KyVec3Pf { float x, y, z; };

#define KY_V(o) (*(KyVec3Pf*)(p + (o)))

// retail 82A39268 (slot 21) - PROVISIONAL name: CPathFinder state reset from the owner's current position.
extern "C" void CPathFinder_Slot21_82A39268(char* p)
{
    KY_F(0x94) = 0.0f;
    KY_I(0x78) = 0;
    KY_B(0xB8) = 0;
    KY_B(0xBD) = 0;
    KY_B(0xB9) = 0;
    KY_B(0xBB) = 0;
    KY_B(0x1C4) = 0;
    KY_I(0x1C8) = 0;
    KY_I(0x130) = 0;
    KY_I(0x134) = 0;
    KY_I(0x138) = -1;
    KY_I(0x14C) = 0;
    KY_I(0x150) = 0;
    KY_B(0x1B1) = 1;
    KY_I(0x13C) = 0;
    KY_B(0x1B2) = 1;
    KY_B(0xBA) = 0;
    KY_B(0xBC) = 0;
    KY_V(0xF4) = *(KyVec3Pf*)(*(char**)(*(char**)(p + 4) + 0x14) + 0x30);
    KY_V(0xDC) = KY_V(0xF4);
    KY_V(0xC4) = KY_V(0xDC);
    KY_V(0xE8) = KY_V(0xC4);
    KY_V(0x100) = KY_V(0xE8);
    void* pFollower = *(void**)(p + 0x1AC);
    KY_F(0x1BC) = 0.0f;
    KY_I(0x1B4) = -1;
    KY_F(0x198) = 0.0f;
    KY_I(0x1B8) = -1;
    KY_F(0x194) = 0.0f;
    KY_B(0x18C) = 0;
    KY_F(0x19C) = 0.0f;
    KY_F(0x1A0) = 0.0f;
    KY_F(0x1A4) = 0.0f;
    if (pFollower)
        (*(void (**)(void*))(*(char**)pFollower + 0x14))(pFollower);
}

struct KyClassDesc { char m_Unknown0[0x10C]; KyClassDesc* m_pParent; };
extern "C" KyClassDesc g_KyClass82D24974; // retail 82D24974 (class descriptor tested by slot 15)

// retail 82A3ACF8 (slot 15) - PROVISIONAL name: accepts an object whose class derives from the 82D24974 one.
extern "C" int CPathFinder_Slot15_82A3ACF8(char* p, void* pObj)
{
    if (pObj)
    {
        KyClassDesc* pClass = (*(KyClassDesc* (**)(void*))(*(char**)pObj + 4))(pObj);
        bool bIs = false;
        for (; pClass; pClass = pClass->m_pParent)
        {
            if (pClass == &g_KyClass82D24974)
            {
                bIs = true;
                break;
            }
        }
        if (bIs)
        {
            *(void**)(p + 0xC) = pObj;
            void* pFollow = (*(void* (**)(void*))(*(char**)p + 0x38))(p);
            if (pFollow && *(int*)((char*)pFollow + 4) != KY_I(0x68))
                (*(void (**)(void*))(*(char**)pFollow + 0x10))(pFollow);
            return 1;
        }
    }
    return 0;
}

extern "C" int sub_82A19468(int nObj, unsigned nKey);      // todo callee: property lookup (retail 82A19468)
extern "C" void* sub_82A1D560();                            // todo callee (retail 82A1D560)
extern "C" float* g_pKynapseTimer;                          // retail 82D1FF2C (float at +0xC)

// retail 82A3D6E8 (slot 3) - PROVISIONAL name.
extern "C" void CPathFinder_Slot3_82A3D6E8(char* p)
{
    (*(void (**)(void*))(*(char**)p + 0x54))(p);
    char* pNode = *(char**)(p + 0x164);
    if (!pNode)
        pNode = *(char**)(p + 0x168);
    if (pNode)
    {
        pNode[4] = 1;
        *(int*)(pNode + 8) = 0;
    }
    pNode = *(char**)(p + 0x15C);
    if (!pNode)
        pNode = *(char**)(p + 0x160);
    if (pNode)
    {
        pNode[4] = 1;
        *(int*)(pNode + 8) = 0;
    }
    pNode = *(char**)(p + 0x16C);
    if (pNode)
    {
        *(int*)(pNode + 8) = 0;
        pNode[4] = 1;
    }
    int nRecord = sub_82A19468(*(int*)(*(char**)(p + 4) + 0x14), 0x82D1D5D8);
    float fValue;
    if (!nRecord)
        fValue = (g_pKynapseTimer ? g_pKynapseTimer[3] : 0.0f) * 2.0f;
    else
        fValue = *(float*)(nRecord + 4);
    KY_F(0x10) = fValue;
    for (int i = 0; i < *(int*)((char*)sub_82A1D560() + 0x400); ++i)
    {
        char* pEntry = *(char**)(p + 0x1A8) + i * 0x14;
        *(float*)(pEntry + 8) = 0.0005f;
        *(int*)(pEntry + 4) = 0;
        *(float*)(pEntry + 0xC) = 0.0f;
    }
}

extern int sub_82A15580(void* pObj, void* pKey);            // todo callee (retail 82A15580)
extern int sub_82A0E630(void* pManager, const char* pName); // retail 82A0E630, as declared in Agents.cpp
extern void* sub_82A207C0(void* pManager, int nGraph, void* pKey); // retail 82A207C0

static void CPathFinder_NotifyTarget(char* p)
{
    void* pSolver = (*(void* (**)(void*))(*(char**)p + 0x64))(p);
    if (pSolver)
    {
        pSolver = (*(void* (**)(void*))(*(char**)p + 0x64))(p);
        (*(void (**)(void*, int))(*(char**)pSolver + 8))(pSolver, KY_I(0x68));
    }
    void* pFollow = (*(void* (**)(void*))(*(char**)p + 0x38))(p);
    if (pFollow)
    {
        pFollow = (*(void* (**)(void*))(*(char**)p + 0x38))(p);
        (*(void (**)(void*, int))(*(char**)pFollow + 0x10))(pFollow, KY_I(0x68));
    }
}

// retail 82A3A290 (slot 23) - PROVISIONAL name: selects a graph by name.
extern "C" int CPathFinder_Slot23_82A3A290(char* p, const char* pName)
{
    void* pManager = (void*)sub_82A15580(g_pKynapseTimer, (void*)0x82D23DA0);
    if (!pManager)
        return 0;
    int nGraph = sub_82A0E630(pManager, pName);
    if (!nGraph)
        return 0;
    void* pSelector = *(void**)(p + 0x178);
    KY_I(0x68) = nGraph;
    if (!pSelector
        || !(*(char (**)(void*, const char*, int*))(*(char**)pSelector + 0x1C))(pSelector, pName, (int*)(p + 0x6C)))
        KY_I(0x6C) = -1;
    *(void**)(p + 0x170) = sub_82A207C0(pManager, nGraph, (void*)0x82D273A0);
    *(void**)(p + 0x174) = sub_82A207C0(pManager, nGraph, (void*)0x82D23EF4);
    CPathFinder_NotifyTarget(p);
    return 1;
}

// retail 82A3A3F0 (slot 22) - PROVISIONAL name: selects a graph by its handle (0 clears the selection).
extern "C" int CPathFinder_Slot22_82A3A3F0(char* p, int nGraph)
{
    if (!nGraph)
    {
        KY_I(0x170) = 0;
        KY_I(0x6C) = -1;
        KY_I(0x174) = 0;
        KY_I(0x68) = 0;
    }
    else
    {
        void* pManager = (void*)sub_82A15580(g_pKynapseTimer, (void*)0x82D23DA0);
        if (!pManager)
            return 0;
        void* pSelector = *(void**)(p + 0x178);
        KY_I(0x68) = nGraph;
        bool bSelected = false;
        if (pSelector)
        {
            unsigned nCount = *(unsigned*)((char*)pManager + 8);
            char** apGraphs = *(char***)((char*)pManager + 4);
            for (unsigned i = 0; i < nCount; ++i)
            {
                if (*(int*)(apGraphs[i] + 0x84) == nGraph)
                {
                    char* pName = apGraphs[i] + 4;
                    if (pName)
                    {
                        if (!(*(char (**)(void*, char*, int*))(*(char**)pSelector + 0x1C))(pSelector, pName, (int*)(p + 0x6C)))
                            KY_I(0x6C) = -1;
                        bSelected = true;
                    }
                    break;
                }
            }
        }
        if (!bSelected)
            KY_I(0x6C) = -1;
        *(void**)(p + 0x170) = sub_82A207C0(pManager, nGraph, (void*)0x82D273A0);
        *(void**)(p + 0x174) = sub_82A207C0(pManager, nGraph, (void*)0x82D23EF4);
    }
    CPathFinder_NotifyTarget(p);
    return 1;
}

static float CPathFinder_Dist(const float* a, const float* b)
{
    float x = a[0] - b[0];
    float y = a[1] - b[1];
    float z = a[2] - b[2];
    return sqrtf(z * z + y * y + x * x);
}

// retail 82A3A0D0 (slot 17) - PROVISIONAL name: remaining distance to the destination along the current path.
extern "C" float CPathFinder_Slot17_82A3A0D0(char* p)
{
    char cState = (*(char (**)(void*))(*(char**)p + 0x40))(p);
    const float* pPos = (const float*)(*(char**)(*(char**)(p + 4) + 0x14) + 0x30);
    float fDist;
    if (cState == 1)
    {
        fDist = CPathFinder_Dist(pPos, &KY_F(0xDC));
    }
    else
    {
        fDist = CPathFinder_Dist(pPos, &KY_F(0xF4));
        if (KY_F(0xF4) != KY_F(0xDC) || KY_F(0xF8) != KY_F(0xE0) || KY_F(0xFC) != KY_F(0xE4))
        {
            int nIndex = KY_I(0x138);
            if (nIndex != -1)
            {
                for (unsigned i = nIndex + 1; i < (unsigned)KY_I(0x78); ++i)
                {
                    const float* pPoint = (const float*)(*(char**)(p + 0x84) + (i - 1) * 0xC);
                    fDist += CPathFinder_Dist(pPoint + 3, pPoint);
                }
            }
            const float* pLast = (const float*)(*(char**)(p + 0x84) + KY_I(0x78) * 0xC - 0xC);
            fDist += CPathFinder_Dist(pLast, &KY_F(0xDC));
        }
    }
    return fDist;
}

extern "C" int sub_82A1E460(void* pState, unsigned nKey);       // todo callee (retail 82A1E460)
extern "C" void sub_82A1E478(void* pState, void* pExtra);       // todo callee (retail 82A1E478)

// retail 82A3CC70 (slot 8) - PROVISIONAL name: fills a path node record for a point.
extern "C" int CPathFinder_Slot8_82A3CC70(char* p, const float* pPoint, char* pOut)
{
    const float* pPos = (const float*)(*(char**)(*(char**)(p + 4) + 0x14) + 0x30);
    void* pFound;
    if (pPoint[0] == pPos[0] && pPoint[1] == pPos[1] && pPoint[2] == pPos[2])
    {
        int aBuffer[0x10];
        for (int i = 0; i < 0x10; ++i)
            aBuffer[i] = 0;
        pFound = sub_82A3C288(p, aBuffer);
    }
    else
    {
        float vOut[4];
        pFound = (*(void* (**)(void*, float*, int, int))(*(char**)p + 0x9C))(p, vOut, 0, 1);
    }
    if (!pFound)
    {
        const float* pCur = (const float*)(*(char**)(*(char**)(p + 4) + 0x14) + 0x30);
        *(KyVec3Pf*)(pOut + 4) = *(const KyVec3Pf*)pCur;
        for (int i = 0; i < 0x10; ++i)
            ((int*)(pOut + 0x10))[i] = 0;
        pOut[0x58] = 0;
        return 0;
    }
    *(KyVec3Pf*)(pOut + 4) = *(const KyVec3Pf*)((const char*)pFound + 4);
    pOut[0x58] = 0;
    int nRecord = sub_82A1E460(pOut + 0x10, 0x82D26F50);
    if (nRecord)
    {
        *(void**)(nRecord + 4) = pFound;
        *(int*)(nRecord + 8) = -1;
        sub_82A1E478(pOut + 0x10, (void*)nRecord);
    }
    void* pExtra = (void*)sub_82A1E460(pOut + 0x10, 0x82D23028);
    if (pExtra)
    {
        (*(void (**)(void*, void*))(*(char**)pExtra + 0x10))(pExtra, *(void**)(*(char**)(p + 4) + 0x14));
        sub_82A1E478(pOut + 0x10, pExtra);
    }
    return 1;
}

// retail 82A1D418: CPathFinder vtable 82054CC0 slot 12 (PROVISIONAL name): sets the refresh period and next-update time.
void CPathFinder_Slot12_82A1D418(char* pThis, float fPeriod, float fDelay)
{
    if (fPeriod < 0.0f)
        *(float*)(pThis + 0x14) = (g_pKynapseTimer ? g_pKynapseTimer[3] : 0.0f) * *(const float*)0x82000BAC;
    else
        *(float*)(pThis + 0x14) = fPeriod;
    float fStored = *(float*)(pThis + 0x14);
    if (fDelay < fStored)
        *(float*)(pThis + 0x18) = (g_pKynapseTimer ? g_pKynapseTimer[3] : 0.0f) * *(const float*)0x82000BAC + fStored;
    else
        *(float*)(pThis + 0x18) = fDelay;
}

// retail 82A3A070: vtable 82054CC0 slot 16 (PROVISIONAL name): CPathFinder: a finished path without error.
bool CPathFinder_Slot16_82A3A070(const char* pThis)
{
    return *(const unsigned char*)(pThis + 0xB8) == 1 && *(const unsigned char*)(pThis + 0xBA) == 0;
}

// retail 82A3A640: vtable 82054CC0 slot 19 (PROVISIONAL name): forwards the two points past their headers to slot 0x50.
void CPathFinder_Slot19_82A3A640(char* pThis, char* pFrom, char* pTo)
{
    (*(void (**)(char*, char*, char*))(*(char**)pThis + 0x50))(pThis, pFrom + 4, pTo + 4);
}

// retail 82A39418 (CPathFinder slot 29) - PROVISIONAL name: whether the word at +0x154 is set
extern "C" bool CPathFinder_Slot29_82A39418(char* pThis)
{
    return *(int*)(pThis + 0x154) != 0;
}

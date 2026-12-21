// z:\rtw\depts\prog\libraries\shared\physics\cUniqueStuntManager.cpp (part)
#include "fundamental/Memory.h"

extern char g_Unknown820B3780[];  // retail 820B3780 (vtable)
extern char* g_p82DE3FB4;         // retail 82DE3FB4
extern void* g_p82DE3F2C;         // retail 82DE3F2C
extern float g_Unknown82C626B0[]; // retail 82C626B0
extern void sub_821399A0(void* pOut, void* pList, const void* pDelegate); // retail 821399A0

// retail 824ED3E8: cUniqueStuntManager constructor.
void* sub_824ED3E8(void* pMem)
{
    struct sDelegate
    {
        int m_nType;
        void* m_pObject;
    };
    char* p = (char*)pMem;
    *(void**)p = g_Unknown820B3780;
    float* pVec = (float*)(p + 0x4C0);
    pVec[0] = 0.0f;
    pVec[1] = 0.0f;
    pVec[2] = 0.0f;
    memset(p + 0x4, 0, 0x190);
    for (int i = 0; i < 0xC8; ++i)
        ((int*)(p + 0x194))[i] = 0;
    *(int*)(p + 0x4B4) = 0;
    *(int*)(p + 0x4B8) = 0;
    *(__int64*)(p + 0x4D8) = 0;
    *(int*)(p + 0x4D4) = 0;
    sDelegate delegate;
    delegate.m_pObject = pMem;
    *(int*)(p + 0x4D8) = -20000;
    *(int*)(p + 0x4DC) = -20000;
    char* pManager = g_p82DE3FB4;
    pVec[0] = g_Unknown82C626B0[4];
    pVec[1] = g_Unknown82C626B0[4];
    pVec[2] = g_Unknown82C626B0[4];
    g_p82DE3F2C = pMem;
    *(float*)(p + 0x4D0) = -g_Unknown82C626B0[5];
    delegate.m_nType = 11;
    __declspec(align(16)) float aResult[4];
    sub_821399A0(aResult, pManager + 0x18, &delegate);
    delegate.m_nType = 11;
    delegate.m_pObject = pMem;
    sub_821399A0(aResult, g_p82DE3FB4 + 0x24, &delegate);
    return pMem;
}

void* g_pUniqueStuntManager; // retail 82DE3F2C

// retail 824ED380
void cUniqueStuntManager_Create()
{
    void* pMem = new((eMemType)5, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cUniqueStuntManager.cpp", 0x15) char[0x4E0];
    if (pMem)
        g_pUniqueStuntManager = sub_824ED3E8(pMem);
    else
        g_pUniqueStuntManager = 0;
}

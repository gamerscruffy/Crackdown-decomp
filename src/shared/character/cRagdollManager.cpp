// z:\rtw\depts\prog\libraries\shared\character\cRagdollManager.cpp (part)
#include "fundamental/Memory.h"

extern void* sub_822C8C30(void* pMem, int nType); // retail 822C8C30 (ragdoll ctor)

#define RAGDOLL_FILE "z:\\rtw\\depts\\prog\\libraries\\shared\\character\\cRagdollManager.cpp"

class cRagdollManager
{
public:
    void* m_pRagdolls[5][6]; // +0x00 (30 entries)
    int   m_nUsed[5][6];     // +0x78: per-type slot table (+0x78 = count, then 1..5)
    int   m_nUnknownF0[5];   // +0xF0

    static cRagdollManager* ms_pInstance; // retail 82DE2594

    static void Create();
    void Init();
};

cRagdollManager* cRagdollManager::ms_pInstance;

// retail 822D0B38
void cRagdollManager::Create()
{
    ms_pInstance = (cRagdollManager*)(new((eMemType)5, RAGDOLL_FILE, 0x26) char[0x104]);
    if (ms_pInstance == 0)
    {
        ms_pInstance = 0;
        return;
    }
    cRagdollManager* pThis = ms_pInstance;
    int* p = (int*)pThis;
    for (int i = 0x1E; i != 0; i--)
        *p++ = 0;
    int* pA = (int*)pThis + 0x3C;
    int* pB = (int*)pThis + 0x1F;
    for (int n = 5; n != 0; n--)
    {
        *pA = 0;
        pB[-1] = 0;
        pA++;
        pB[0] = 1;
        pB[1] = 2;
        pB[2] = 3;
        pB[3] = 4;
        pB[4] = 5;
        pB += 6;
    }
}

// retail 822D0CC8
void cRagdollManager::Init()
{
    void** pSlot = (void**)this;
    for (int nType = 0; nType < 5; nType++)
    {
        for (int n = 6; n != 0; n--)
        {
            void* pMem = new((eMemType)7, RAGDOLL_FILE, 0xB0) char[0x11C0];
            void* pObj = 0;
            if (pMem)
                pObj = sub_822C8C30(pMem, nType);
            *pSlot++ = pObj;
        }
    }
    int* pA = (int*)this + 0x3C;
    int* pB = (int*)this + 0x1F;
    for (int n = 5; n != 0; n--)
    {
        *pA = 0;
        pB[-1] = 0;
        pA++;
        pB[0] = 1;
        pB[1] = 2;
        pB[2] = 3;
        pB[3] = 4;
        pB[4] = 5;
        pB += 6;
    }
}

// cIdleAgent - raw-offset functional pass (brain state block at brain+0xA34..0xA7E)
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void sub_82157CC8(void* pBrain);
extern void sub_82157C08(void* pBrain);
extern char sub_822B7408(void* pBrain);
extern float g_f82BADF60; // retail 82BADF60 (default float stored at brain+0xA6C / +0xA38)

// retail 8218FAF8 - PROVISIONAL name: initialise the brain's idle-phase request block from pParams (+0 : id, +4/+8 : per-weapon-class targets)
void AI_cIdleAgent_StartPhase_8218FAF8(char* pThis, float fA, float fB, unsigned* pParams,
                                       unsigned char bA, unsigned char bB, unsigned char bC)
{
    int nTarget = 0;
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    *(unsigned*)(pBrain + 0xA68) = 0;
    float fDefault = g_f82BADF60;
    pBrain[0xA78] = 0;
    *(float*)(pBrain + 0xA70) = 0.25f;
    pBrain[0xA7B] = 0;
    *(float*)(pBrain + 0xA74) = 0.25f;
    pBrain[0xA7C] = 0;
    *(float*)(pBrain + 0xA6C) = fDefault;
    pBrain[0xA79] = 0;
    pBrain[0xA7A] = 0;
    pBrain[0xA7D] = 0;
    pBrain[0xA7E] = 0;
    unsigned nId = *pParams;
    *(float*)(pBrain + 0xA70) = fA;
    *(float*)(pBrain + 0xA74) = fB;
    pBrain[0xA78] = bA;
    pBrain[0xA7B] = bB;
    pBrain[0xA7C] = bC;
    *(unsigned*)(pBrain + 0xA68) = nId;
    sub_82157CC8(pBrain);
    if (sub_822B7408(pBrain) != 0)
    {
        *(int*)(pBrain + 0xA34) = nTarget;
        *(float*)(pBrain + 0xA38) = g_f82BADF60;
        pBrain[0xA45] = (char)nTarget;
        *(float*)(pBrain + 0xA3C) = fA;
        pBrain[0xA46] = (char)nTarget;
        *(float*)(pBrain + 0xA40) = fB;
        pBrain[0xA49] = (char)nTarget;
        pBrain[0xA4A] = (char)nTarget;
        pBrain[0xA44] = bA;
        pBrain[0xA47] = bB;
        pBrain[0xA48] = bC;
        char* pVeh = 0;
        if (*(int*)(pBrain + 0x124) != 0)
            pVeh = *(char**)(pBrain + 0x124) - 0x20;
        int nClass = ((int(*)(void*))VSLOT(*(void**)(pVeh + 0x18A0), 0x420))(*(void**)(pVeh + 0x18A0));
        nTarget = (nClass == 2) ? (int)pParams[2] : (int)pParams[1];
        if (nTarget != 0)
        {
            *(int*)(pBrain + 0xA34) = nTarget;
            sub_82157C08(pBrain);
        }
    }
}

// retail 82189998 (no .pdata): RetName virtual of cIdleAgent (PROVISIONAL free-function form; agent base unmodelled)
const char* cIdleAgent_RetName_82189998(void* pThis)
{
    return "IdleAgent";
}

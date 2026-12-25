// cWanderFleeAgent (evidenced by the RetName string "WanderFleeAgent"; agent base unmodelled)

// retail 8219ED18 (no .pdata): RetName virtual of cWanderFleeAgent (PROVISIONAL free-function form)
const char* cWanderFleeAgent_RetName_8219ED18(void* pThis)
{
    return "WanderFleeAgent";
}

extern char* AI_cPedestrianWanderAgent_Construct_82196A90(char* pThis, int nOwner);
extern char Vtbl_8207E230[];
extern char Vtbl_8207B734[];
extern float Glob_820722DC;
extern float g_f82BAB360;
extern int g_aGlueResults_82BAAE84[2]; // retail 82BAAE84 ([0] is the shared default int)

// retail 8219ED28 - PROVISIONAL name: cWanderFleeAgent constructor (vtable 8207E230; cPedestrianWanderAgent base, +0x1A0..+0x1C0 filled with the 82BAAE84 default).
char* AI_cWanderFleeAgent_Construct_8219ED28(char* pThis, int nOwner)
{
    AI_cPedestrianWanderAgent_Construct_82196A90(pThis, nOwner);
    float fZero = Glob_820722DC;
    *(void**)pThis = Vtbl_8207E230;
    *(int*)(pThis + 0x17C) = 0;
    *(void**)(pThis + 0x170) = Vtbl_8207B734;
    *(float*)(pThis + 0x180) = fZero;
    *(float*)(pThis + 0x184) = fZero;
    *(float*)(pThis + 0x188) = fZero;
    pThis[0x190] = 0;
    *(float*)(pThis + 0x194) = fZero;
    *(int*)(pThis + 0x198) = 0;
    pThis[0x19C] = 0;
    for (int nOff = 0x1A0; nOff <= 0x1C0; nOff += 4)
        *(int*)(pThis + nOff) = g_aGlueResults_82BAAE84[0];
    *(int*)(pThis + 0x1C4) = 0;
    *(int*)(pThis + 0x1C8) = 0;
    *(float*)(pThis + 0x1CC) = g_f82BAB360;
    *(float*)(pThis + 0x1D0) = g_f82BAB360;
    *(float*)(pThis + 0x1D4) = g_f82BAB360;
    return pThis;
}

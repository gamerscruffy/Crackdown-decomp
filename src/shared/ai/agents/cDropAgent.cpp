// cDropAgent (evidenced by the RetName string "DropAgent"; agent base unmodelled)

// retail 8218D330 (no .pdata): RetName virtual of cDropAgent (PROVISIONAL free-function form)
const char* cDropAgent_RetName_8218D330(void* pThis)
{
    return "DropAgent";
}

// retail 8218D350 - PROVISIONAL name: cDropAgent virtual that clears the owning brain's +0x7E flag.
void AI_cDropAgent_ClearBrainFlag_8218D350(char* pThis)
{
    *(*(char**)(pThis + 0x58) + 0x7E) = 0;
}

extern void cFullBodyAnimateAgent_Slot7_8218DCD8(char* pThis);
extern char* sub_82A11B20(void* pHost, void* pKey);           // component lookup
extern void sub_8213E580(void* pTarget);
extern char g_AIComponentKey_82DED2DC;

// retail 8218D340 (vtable slot 8) - PROVISIONAL name: cDropAgent init: clears the animation-playing flag.
void cDropAgent_Slot8_8218D340(char* pThis)
{
    pThis[0x78] = 0;
}

// retail 8218D360 (vtable slot 7) - PROVISIONAL name: cDropAgent update: runs the full body animation update, then queues action 0x16 once it has finished.
void cDropAgent_Slot7_8218D360(char* pThis)
{
    cFullBodyAnimateAgent_Slot7_8218DCD8(pThis);
    if (!pThis[0x78])
    {
        char* pComp = sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), &g_AIComponentKey_82DED2DC);
        sub_8213E580(pComp + 0x10);
        *(int*)(pComp + 0x9C) = 0x16;
        pComp[4] = 1;
    }
}

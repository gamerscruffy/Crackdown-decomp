// cBrakeAgent (evidenced by the RetName string "BrakeAgent"; agent base unmodelled)

// retail 821A9FD8 (no .pdata): RetName virtual of cBrakeAgent (PROVISIONAL free-function form)
const char* cBrakeAgent_RetName_821A9FD8(void* pThis)
{
    return "BrakeAgent";
}

// retail 821AA050 - PROVISIONAL name: cBrakeAgent per-tick accumulator (+0x4A += 3; double at +0x38 += +0x69 + +0x68 + float at +0x6C).
void AI_cBrakeAgent_Accumulate_821AA050(char* pThis)
{
    double dFlags69 = (double)(int)(unsigned char)pThis[0x69];
    double dFlags68 = (double)(int)(unsigned char)pThis[0x68];
    float fAdd = *(float*)(pThis + 0x6C);
    double dAcc = *(double*)(pThis + 0x38);
    *(unsigned short*)(pThis + 0x4A) = (unsigned short)(*(unsigned short*)(pThis + 0x4A) + 3);
    *(double*)(pThis + 0x38) = ((dFlags69 + dFlags68) + (double)fAdd) + dAcc;
}

// retail 821AA098 - PROVISIONAL name: cBrakeAgent virtual (slot 8) that clears the +0x69 flag.
void AI_cBrakeAgent_ClearFlag_821AA098(char* pThis)
{
    pThis[0x69] = 0;
}

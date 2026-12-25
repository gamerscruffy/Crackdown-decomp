// cCircleAgent (evidenced by the RetName string "CircleAgent"; agent base unmodelled)

// retail 8218AA48 (no .pdata): RetName virtual of cCircleAgent (PROVISIONAL free-function form)
const char* cCircleAgent_RetName_8218AA48(void* pThis)
{
    return "CircleAgent";
}

extern char* AI_cMoveAgentSub1_Hash_82191FC0(char* pThis); // retail 82191FC0 (cMoveAgentSub1 state-hash accumulate; returns pThis)

// retail 8218AA58 (no .pdata) - PROVISIONAL name: cCircleAgent state-hash accumulate (cMoveAgentSub1 base accumulate, +5 to the count at +0x4A;
// adds the bytes at +0xED/+0xEC (signed) and the floats at +0xE8/+0xE4/+0xE0 into the double at +0x38).
char* AI_cCircleAgent_Hash_8218AA58(char* pThis)
{
    char* p = AI_cMoveAgentSub1_Hash_82191FC0(pThis);
    *(unsigned short*)(p + 0x4A) += 5;
    *(double*)(p + 0x38) = (double)(unsigned char)p[0xED] + (double)(signed char)p[0xEC] + *(float*)(p + 0xE8) + *(float*)(p + 0xE4) + *(float*)(p + 0xE0) + *(double*)(p + 0x38);
    return p;
}

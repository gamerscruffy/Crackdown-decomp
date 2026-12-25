// cFollowAgent (evidenced by the RetName string "FollowAgent"; agent base unmodelled)

// retail 8218EB68 (no .pdata): RetName virtual of cFollowAgent (PROVISIONAL free-function form)
const char* cFollowAgent_RetName_8218EB68(void* pThis)
{
    return "FollowAgent";
}

extern char* sub_821903C0(char* pThis); // retail 821903C0 (cMoveAgent state-hash accumulate; returns pThis)

// retail 8218EBE0 (no .pdata) - PROVISIONAL name: cFollowAgent state-hash accumulate (cMoveAgent base accumulate, +5 to the count at +0x4A; adds the
// byte at +0xE0 and the floats at +0xDC/+0xD8/+0xD4/+0xD0 into the double at +0x38).
char* AI_cFollowAgent_Hash_8218EBE0(char* pThis)
{
    char* p = sub_821903C0(pThis);
    *(unsigned short*)(p + 0x4A) += 5;
    *(double*)(p + 0x38) = (double)(unsigned char)p[0xE0] + *(float*)(p + 0xDC) + *(float*)(p + 0xD8) + *(float*)(p + 0xD4) + *(float*)(p + 0xD0) + *(double*)(p + 0x38);
    return p;
}

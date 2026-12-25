// cUncrouchAgent (evidenced by the RetName string "UncrouchAgent"; agent base unmodelled)

// retail 8219AC28 (no .pdata): RetName virtual of cUncrouchAgent (PROVISIONAL free-function form)
const char* cUncrouchAgent_RetName_8219AC28(void* pThis)
{
    return "UncrouchAgent";
}

// retail 8219AD48 (no .pdata) - PROVISIONAL name: shared (folded) with cUpperBodyAnimateAndFaceAgent. Takes the brain's (+0x58 -> +0xC0) vehicle/body
// object at +0x124 (adjusted by -0x20, or null), rewrites bits 3..4 of the byte at +0x1430+0x4A0 to 0b01 and clears the byte at brain+0xA80.
void cUncrouchAgent_SetStance_8219AD48(char* pThis)
{
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pObj = *(char**)(pBrain + 0x124);
    pObj = pObj ? pObj - 0x20 : 0;
    char* pBits = pObj + 0x1430 + 0x4A0;
    *pBits = (char)((*pBits & 0xE7) | 0x8);
    pBrain[0xA80] = 0;
}

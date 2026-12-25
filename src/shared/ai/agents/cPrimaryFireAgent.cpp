// cPrimaryFireAgent (evidenced by the RetName string "PrimaryFireAgent"; agent base unmodelled)

// retail 82199A98 (no .pdata): RetName virtual of cPrimaryFireAgent (PROVISIONAL free-function form)
const char* cPrimaryFireAgent_RetName_82199A98(void* pThis)
{
    return "PrimaryFireAgent";
}

// retail 82199AA8 (no .pdata) - PROVISIONAL name: cPrimaryFireAgent state-checksum virtual (+4 to the count at +0x4A; adds the bytes at +0x78/+0x70 and
// the floats at +0x6C/+0x68 into the double at +0x38).
void cPrimaryFireAgent_Checksum_82199AA8(char* pThis)
{
    unsigned char b78 = (unsigned char)pThis[0x78];
    unsigned char b70 = (unsigned char)pThis[0x70];
    *(unsigned short*)(pThis + 0x4A) += 4;
    *(double*)(pThis + 0x38) = (double)b78 + (double)b70 + *(float*)(pThis + 0x6C) + *(float*)(pThis + 0x68) + *(double*)(pThis + 0x38);
}

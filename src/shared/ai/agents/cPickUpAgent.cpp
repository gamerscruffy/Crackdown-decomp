// cPickUpAgent (evidenced by the RetName string "PickUpAgent"; agent base unmodelled)

// retail 821993E8 (no .pdata): RetName virtual of cPickUpAgent (PROVISIONAL free-function form)
const char* cPickUpAgent_RetName_821993E8(void* pThis)
{
    return "PickUpAgent";
}

// retail 821993F8 (no .pdata) - PROVISIONAL name: cPickUpAgent state-checksum virtual (bumps the counter at +0x4A by 1 and adds the byte at +0x68
// into the double at +0x38).
void cPickUpAgent_Checksum_821993F8(char* pThis)
{
    unsigned char b68 = (unsigned char)pThis[0x68];
    *(unsigned short*)(pThis + 0x4A) = *(unsigned short*)(pThis + 0x4A) + 1;
    *(double*)(pThis + 0x38) = (double)b68 + *(double*)(pThis + 0x38);
}

// retail 82199428 - PROVISIONAL name: cPickUpAgent virtual that clears the agent's +0x68 flag and sets the owning brain's +0x7E flag.
void AI_cPickUpAgent_SetBrainFlag_82199428(char* pThis)
{
    char* pBrain = *(char**)(pThis + 0x58);
    pThis[0x68] = 0;
    pBrain[0x7E] = 1;
}

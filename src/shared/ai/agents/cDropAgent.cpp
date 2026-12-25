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

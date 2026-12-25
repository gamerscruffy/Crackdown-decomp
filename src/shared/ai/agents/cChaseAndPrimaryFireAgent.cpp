// cChaseAndPrimaryFireAgent (evidenced by the RetName string "ChaseAndPrimaryFireAgent"; agent base unmodelled)

// retail 8218A218 (no .pdata): RetName virtual of cChaseAndPrimaryFireAgent (PROVISIONAL free-function form)
const char* cChaseAndPrimaryFireAgent_RetName_8218A218(void* pThis)
{
    return "ChaseAndPrimaryFireAgent";
}

extern void sub_82192520(void* pThis); // retail 82192520 (cNavigationAgent.cpp)

// retail 8218A228 - PROVISIONAL name: cChaseAndPrimaryFireAgent virtual (slot 8) that tail-jumps to 82192520.
void AI_cChaseAndPrimaryFireAgent_ForwardSlot8_8218A228(void* pThis)
{
    sub_82192520(pThis);
}

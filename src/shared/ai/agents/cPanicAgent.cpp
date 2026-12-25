// cPanicAgent (evidenced by the RetName string "PanicAgent"; agent base unmodelled)

// retail 82196598 (no .pdata): RetName virtual of cPanicAgent (PROVISIONAL free-function form)
const char* cPanicAgent_RetName_82196598(void* pThis)
{
    return "PanicAgent";
}

// retail 82196A50 - PROVISIONAL name: cPanicAgent virtual that tail-calls its own vtable slot 0x34 (slot 13).
void AI_cPanicAgent_ForwardSlot34_82196A50(void* pThis)
{
    ((void (*)(void*))(*(void***)pThis)[0x34 / 4])(pThis);
}

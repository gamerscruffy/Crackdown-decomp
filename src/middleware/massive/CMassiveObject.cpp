// Massive ad client SDK (third-party); PROVISIONAL raw-offset model of the common base object (vtable, +0xC name string; base ctor 82A9B0C0).
extern void* Vtbl_8205FF70;
extern void (*g_f82BA37F0)(void* p); // SDK free hook

// retail 82A9AFD0 - PROVISIONAL name: base object destructor body (frees the name string at +0xC)
void AI_CMassiveObject_Destruct_82A9AFD0(char* pThis)
{
    *(void***)pThis = &Vtbl_8205FF70;
    if (*(void**)(pThis + 0xC) != 0)
    {
        g_f82BA37F0(*(void**)(pThis + 0xC));
        *(void**)(pThis + 0xC) = 0;
    }
}

// retail 82A9B1B8 - PROVISIONAL name: base object deleting destructor
void* AI_CMassiveObject_DeletingDtor_82A9B1B8(char* pThis, unsigned nFlags)
{
    AI_CMassiveObject_Destruct_82A9AFD0(pThis);
    if ((nFlags & 1) != 0 && pThis != 0)
    {
        g_f82BA37F0(pThis);
    }
    return pThis;
}

// Massive ad client SDK (third-party); PROVISIONAL raw-offset model. Class name from string near vtable 8206192C ("TransactionHTTP").
// Secondary CMassiveObject sub-object lives at +0x0C (vtable 82061928).
extern void AI_CMassiveObject_Destruct_82A9AFD0(char* pThis);
extern void (*g_f82BA37F0)(void* p); // SDK free hook
extern void* Vtbl_8206192C;
extern void* Vtbl_82061928;
extern void* Vtbl_820E58FC;

// retail 82AA3B08 - CTransactionHTTP destructor body (frees the buffer at +0x20)
void AI_CTransactionHTTP_Destruct_82AA3B08(char* pThis)
{
    *(void***)pThis = &Vtbl_8206192C;
    *(void***)(pThis + 0xC) = &Vtbl_82061928;
    if (*(int*)(pThis + 0x20) != 0)
        g_f82BA37F0(*(void**)(pThis + 0x20));
    AI_CMassiveObject_Destruct_82A9AFD0(pThis + 0xC);
    *(void***)pThis = &Vtbl_820E58FC;
}

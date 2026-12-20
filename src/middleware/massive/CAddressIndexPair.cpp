// Massive ad client SDK (third-party); PROVISIONAL raw-offset model. Base ctor 82A9B0C0(this, name).
extern void* sub_82A9B0C0(void* pThis, const char* pName);
extern unsigned sub_82AC3D40(const char* pStr);                   // strlen
extern void sub_82AB6918(void* pDst, const void* pSrc, unsigned n); // memcpy
extern void* (*g_f82BA37F4)(unsigned nSize);                       // SDK allocator hook
extern const char Glob_82060EEC[]; // "CAddressIndexPair"
extern void* Vtbl_82060EE8;

// retail 82AA0010 - CAddressIndexPair::CAddressIndexPair(const char* pAddress, unsigned char nIndex)
void AI_CAddressIndexPair_Construct_82AA0010(int* pThis, const char* pAddress, unsigned char nIndex)
{
    sub_82A9B0C0(pThis, Glob_82060EEC);
    *(unsigned char*)(pThis + 5) = nIndex;
    pThis[6] = 0;
    *(void***)pThis = &Vtbl_82060EE8;
    if (pAddress != 0)
    {
        unsigned nLen = sub_82AC3D40(pAddress);
        if (nLen != 0)
        {
            void* pCopy = g_f82BA37F4(nLen + 1);
            pThis[6] = (int)pCopy;
            if (pCopy != 0)
            {
                sub_82AB6918(pCopy, pAddress, nLen + 1);
            }
        }
    }
}

extern void (*g_f82BA37F0)(void* p);   // SDK free hook
extern void AI_CMassiveObject_Destruct_82A9AFD0(char* pThis);

// retail 82AA00A0 - CAddressIndexPair destructor body
void AI_CAddressIndexPair_Destruct_82AA00A0(int* pThis)
{
    *(void***)pThis = &Vtbl_82060EE8;
    if (pThis[6] != 0)
        g_f82BA37F0((void*)pThis[6]);
    *(unsigned char*)(pThis + 5) = 0;
    AI_CMassiveObject_Destruct_82A9AFD0((char*)pThis);
}

// Massive ad client SDK (third-party); PROVISIONAL raw-offset model. Class name from string at 8206186C.
extern void* sub_82A9B0C0(void* pThis, const char* pName);
extern void AI_CMassiveObject_Destruct_82A9AFD0(char* pThis);
extern void sub_82B672E4(void* pCritSect);                  // init the embedded critical section
extern unsigned sub_82AC3D40(const char* pStr);             // strlen
extern void* sub_82AB6918(void* pDst, const void* pSrc, unsigned nSize); // memcpy
extern void* (*g_f82BA37F4)(unsigned nSize);                // SDK alloc hook
extern void (*g_f82BA37F0)(void* p);                        // SDK free hook
extern const char Glob_8206186C[];                          // "MassiveCriticalSection"
extern void* Vtbl_82061868;

// retail 82AA32D0 - CMassiveCriticalSection constructor (pName: optional copied name stored at +0x30)
void AI_CMassiveCriticalSection_Construct_82AA32D0(char* pThis, const char* pName)
{
    sub_82A9B0C0(pThis, Glob_8206186C);
    *(void***)pThis = &Vtbl_82061868;
    sub_82B672E4(pThis + 0x14);
    if (pName != 0)
    {
        unsigned nLen = sub_82AC3D40(pName);
        if (nLen != 0)
        {
            void* pCopy = g_f82BA37F4(nLen + 1);
            *(void**)(pThis + 0x30) = pCopy;
            if (pCopy != 0)
                sub_82AB6918(pCopy, pName, nLen + 1);
        }
    }
}

// retail 82AA3358 - CMassiveCriticalSection destructor body (frees the name copy)
void AI_CMassiveCriticalSection_Destruct_82AA3358(char* pThis)
{
    *(void***)pThis = &Vtbl_82061868;
    if (*(int*)(pThis + 0x30) != 0)
    {
        g_f82BA37F0(*(void**)(pThis + 0x30));
        *(int*)(pThis + 0x30) = 0;
    }
    AI_CMassiveObject_Destruct_82A9AFD0(pThis);
}

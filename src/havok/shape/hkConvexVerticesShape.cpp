// hkConvexVerticesShape (Havok 4.x), raw-offset style. PROVISIONAL name from the "CvxVerts" string (82047A60).
// Layout: array0 (0x30-byte elements) data +0x30 / size +0x34 / cap|flags +0x38; array1 (0x10-byte elements)
// data +0x40 / size +0x44 / cap|flags +0x48. Top bit of cap|flags = static storage (not freed / not reported).

extern const char Glob_82047A60[]; // "CvxVerts"
extern const char Glob_82047A58[]; // array member name

class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool; // TLS slot 1 (offset 4)
extern char Vtbl_820E5958[]; // base shape vtable

typedef void (*PFN_CvArr)(void* pThis, const char* pName, int nFlag, void* pData, int nUsedBytes, int nCapBytes);

// retail 8295AED8: destructor body.
void hkConvexVerticesShape_Dtor_8295AED8(char* pThis)
{
    unsigned nCap1 = *(unsigned*)(pThis + 0x48);
    if (!(nCap1 & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x40), nCap1 << 4, 0x14);
    unsigned nCap0 = *(unsigned*)(pThis + 0x38);
    if (!(nCap0 & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x30), (nCap0 & 0x3FFFFFFF) * 0x30, 0x14);
    *(char**)pThis = Vtbl_820E5958;
}

// retail 8295B318: reports "CvxVerts", both arrays (unless static), then slot 5.
void hkConvexVerticesShape_Accept_8295B318(char* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_82047A60, 1, pThis);
    unsigned nCap0 = *(unsigned*)(pThis + 0x38);
    if (!(nCap0 & 0x80000000))
    {
        ((PFN_CvArr)(*(void***)pVisitor)[1])(pVisitor, Glob_82047A58, 1, *(void**)(pThis + 0x30),
            *(int*)(pThis + 0x34) * 0x30, (int)((nCap0 & 0x3FFFFFFF) * 0x30));
    }
    unsigned nCap1 = *(unsigned*)(pThis + 0x48);
    if (!(nCap1 & 0x80000000))
    {
        ((PFN_CvArr)(*(void***)pVisitor)[1])(pVisitor, Glob_82047A58, 1, *(void**)(pThis + 0x40),
            *(int*)(pThis + 0x44) << 4, (int)(nCap1 << 4));
    }
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

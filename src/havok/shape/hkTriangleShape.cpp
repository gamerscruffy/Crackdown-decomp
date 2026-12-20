// hkTriangleShape virtuals (Havok 4.x), raw-offset style. PROVISIONAL name: slot 0 of the shape table whose
// class-name string at 82047740 is "TriangleShp" (same visitor pattern as hkBoxShape slot 0).

extern const char Glob_82047740[]; // "TriangleShp"

typedef void (*PFN_TriVisit)(void* pThis, const char* pName, int nFlag, void* pOwner);
typedef void (*PFN_TriVoid)(void* pThis);

// retail 829575F0: reports the class name to the visitor, then calls slot 5 (+0x14) on it.
void hkTriangleShape_Accept_829575F0(void* pThis, char* pVisitor)
{
    void** pVtbl = *(void***)pVisitor;
    ((PFN_TriVisit)pVtbl[0])(pVisitor, Glob_82047740, 1, pThis);
    pVtbl = *(void***)pVisitor;
    ((PFN_TriVoid)pVtbl[5])(pVisitor);
}

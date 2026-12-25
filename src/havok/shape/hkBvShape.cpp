// hkBvShape serialization (Havok 4.x), raw-offset style. PROVISIONAL name from the "BvShape" string (820478D0).
// Same visitor pattern as hkConvexTransformShape: class name, child pointer at +0x10, then slot 5.

extern const char Glob_820478D0[]; // "BvShape"
extern const char Glob_820476E4[]; // child member name

// retail 829593C0
void hkBvShape_Accept_829593C0(char* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_820478D0, 1, pThis);
    ((void (*)(void*, const char*, int, int))(*(void***)pVisitor)[2])(pVisitor, Glob_820476E4, 1, *(int*)(pThis + 0x10));
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

// retail 829593B8 (PROVISIONAL name): returns the shape type id 0x16.
int hkBvShape_RetShapeType_829593B8(char* pThis)
{
    return 0x16;
}

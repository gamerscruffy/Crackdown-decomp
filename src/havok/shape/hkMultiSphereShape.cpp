// hkMultiSphereShape virtuals; owner evidenced by the "MultiSphere" string the visitor callback reports.

extern const char Glob_82047BE8[]; // "MultiSphere"

// retail 8295C1B8 (PROVISIONAL name): hkMultiSphereShape reports its class name to the visitor, then calls slot 5.
void hkMultiSphereShape_Accept_8295C1B8(void* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_82047BE8, 1, pThis);
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

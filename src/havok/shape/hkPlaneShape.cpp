// hkPlaneShape virtuals; owner evidenced by the "PlaneShape" string the visitor callback reports.

extern const char Glob_82047C70[]; // "PlaneShape"

// retail 8295C748 (PROVISIONAL name): hkPlaneShape reports its class name to the visitor, then calls slot 5.
void hkPlaneShape_Accept_8295C748(void* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_82047C70, 1, pThis);
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

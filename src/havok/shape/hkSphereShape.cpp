// hkSphereShape virtuals; owner evidenced by the "SphereShape" string the visitor callback reports.

extern const char Glob_820475EC[]; // "SphereShape"

// retail 82956390 (PROVISIONAL name): hkSphereShape reports its class name to the visitor, then calls slot 5.
void hkSphereShape_Accept_82956390(void* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_820475EC, 1, pThis);
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

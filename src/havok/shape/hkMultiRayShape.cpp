// hkMultiRayShape serialization (Havok 4.x), raw-offset style. PROVISIONAL name from the "MultiRay" string (82047BA8).
// Layout: ray array (0x20-byte elements) data +0x0C / size +0x10 / cap|flags +0x14 (top bit = static storage).

extern const char Glob_82047BA8[]; // "MultiRay"
extern const char Glob_82047BA0[]; // array member name

// retail 8295BD40
void hkMultiRayShape_Accept_8295BD40(char* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_82047BA8, 1, pThis);
    unsigned nCap = *(unsigned*)(pThis + 0x14);
    if (!(nCap & 0x80000000))
    {
        ((void (*)(void*, const char*, int, void*, int, int))(*(void***)pVisitor)[1])(pVisitor, Glob_82047BA0, 1,
            *(void**)(pThis + 0xC), *(int*)(pThis + 0x10) << 5, (int)(nCap << 5));
    }
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

// retail 8295BDE8 (PROVISIONAL name): returns the shape type id 0x11.
int hkMultiRayShape_RetShapeType_8295BDE8(char* pThis)
{
    return 0x11;
}

// hkTransformShape serialization (Havok 4.x), raw-offset style. Name from the "TransformShp" string (82047DF0).
#include <xtl.h>

extern const char Glob_82047DF0[]; // "TransformShp"
extern const char Glob_82047DE4[]; // "ChildShape"

// retail 8295E070
void hkTransformShape_Accept_8295E070(char* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_82047DF0, 1, pThis);
    ((void (*)(void*, const char*, int, int))(*(void***)pVisitor)[2])(pVisitor, Glob_82047DE4, 1, *(int*)(pThis + 0x0C));
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

extern void* sub_8294E030(void* dst, int val, unsigned n); // memset
extern void sub_8295E2A0(void* pThis, int arg);
extern char Vtbl_82047E00[];
extern char Vtbl_820E5958[];

// retail 8295E100
void hkTransformShape_Dtor_8295E100(char* pThis)
{
    *(void**)pThis = Vtbl_82047E00;
    char* child = *(char**)(pThis + 0xC);
    if (*(unsigned short*)(child + 4)) {
        short rc = (short)(*(short*)(child + 6) - 1);
        *(short*)(child + 6) = rc;
        if (rc == 0)
            ((void (*)(void*, int))(*(void***)child)[0])(child, 1);
    }
    *(void**)pThis = Vtbl_820E5958;
}

// retail 8295E2E8
char* hkTransformShape_Ctor_8295E2E8(char* pThis, char* pChild, int arg)
{
    *(char**)(pThis + 0xC) = pChild;
    *(void**)pThis = Vtbl_82047E00;
    *(short*)(pThis + 6) = 1;
    *(int*)(pThis + 8) = 0;
    sub_8294E030(pThis + 0x10, 0xFF, 0x10);
    sub_8294E030(pThis + 0x20, 0xFF, 0x30);
    sub_8294E030(pThis + 0x50, 0xFF, 0x10);
    sub_8295E2A0(pThis, arg);
    char* c = *(char**)(pThis + 0xC);
    if (*(unsigned short*)(c + 4))
        *(short*)(c + 6) = (short)(*(short*)(c + 6) + 1);
    return pThis;
}

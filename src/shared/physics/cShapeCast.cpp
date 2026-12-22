// cShapeCast.cpp - z:\rtw\depts\prog\libraries\shared\physics\cShapeCast.cpp
// Wrappers that build a temporary shape object (float arg) and forward to the cast routines.

extern int* g_pAllocator_82D1AEE8;
extern int* sub_82956410(float fRadius);
extern int sub_82496830(int a, int b, int c, int d, int e, int f, int* pShape);
extern int sub_82496AA8(int a, int b, int c, int d, int e, int f, int* pShape, int g);

// PROVISIONAL name
int ShapeCast_824966B8(int a, int b, int unused, int c, int d, int e, int f, float fRadius)
{
    // allocator vtable slot 4 (alloc size 0x10, tag 0x24); block is only tagged, not used further
    char* pBlock = ((char*(*)(int*, int, int))((int*)*g_pAllocator_82D1AEE8)[4])(g_pAllocator_82D1AEE8, 0x10, 0x24);
    *(short*)(pBlock + 4) = 0x10;
    int* pShape = sub_82956410(fRadius);
    int nResult = sub_82496830(a, b, c, d, e, f, pShape);
    if (pShape)
        ((void(*)(int*, int))((int*)*pShape)[0])(pShape, 1);
    return nResult;
}

// PROVISIONAL name
int ShapeCast_82496770(int a, int b, int unused, int c, int d, int e, int f, int g, float fRadius)
{
    char* pBlock = ((char*(*)(int*, int, int))((int*)*g_pAllocator_82D1AEE8)[4])(g_pAllocator_82D1AEE8, 0x10, 0x24);
    *(short*)(pBlock + 4) = 0x10;
    int* pShape = sub_82956410(fRadius);
    int nResult = sub_82496AA8(a, b, c, d, e, f, pShape, g);
    if (pShape)
        ((void(*)(int*, int))((int*)*pShape)[0])(pShape, 1);
    return nResult;
}

extern const float g_fOne_820722DC;
extern int* sub_829549B8(char* pBlock, int nArg, float fValue);
extern int sub_8248C580(int a, int* pShape, int c, int d, int e);

// retail 8248C3E0 - PROVISIONAL name: same temporary-shape pattern as above, with a 0x20-byte shape built from (block, arg, 1.0).
int ShapeCast_8248C3E0(int a, int nShapeArg, int c, int d, int e)
{
    char* pBlock = ((char*(*)(int*, int, int))((int*)*g_pAllocator_82D1AEE8)[4])(g_pAllocator_82D1AEE8, 0x20, 0x24);
    *(short*)(pBlock + 4) = 0x20;
    int* pShape = sub_829549B8(pBlock, nShapeArg, g_fOne_820722DC);
    int nResult = sub_8248C580(a, pShape, c, d, e);
    if (pShape)
        ((void(*)(int*, int))((int*)*pShape)[0])(pShape, 1);
    return nResult;
}

// hkutilities/serialize/display/hkSerializedDisplayMarker.cpp (owner evidenced by the class registration for vtable
// 8204EDD0).
extern void sub_8294E030(void* p, int c, int n); // retail 8294E030: memset wrapper

extern void* g_vtbl_8204EDD0[];
extern const float g_f820ED650;

// retail 829DCA38 (PROVISIONAL name): default constructor; poisons the transform with the NaN pattern
void* hkSerializedDisplayMarker_Ctor_829DCA38(char* pThis)
{
    float* pTransform = (float*)(pThis + 0x10);
    float* pLast = pTransform + 12;
    *(short*)(pThis + 6) = 1;
    *(void**)pThis = g_vtbl_8204EDD0;
    float f = g_f820ED650;
    pTransform[0] = f;
    pTransform[1] = f;
    pTransform[2] = f;
    pTransform[3] = f;
    pTransform[4] = f;
    pTransform[5] = f;
    pTransform[6] = f;
    pTransform[7] = f;
    pTransform[8] = f;
    pTransform[9] = f;
    pTransform[10] = f;
    pTransform[11] = f;
    pLast[0] = f;
    pLast[1] = f;
    pLast[2] = f;
    pLast[3] = f;
    sub_8294E030(pTransform, 0xFF, 0x30);
    sub_8294E030(pLast, 0xFF, 0x10);
    return pThis;
}

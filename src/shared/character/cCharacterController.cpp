// z:\rtw\depts\prog\libraries\shared\character\ccharactercontroller.cpp (path from the string at retail 822A8FA0)
// The class is not modelled yet: members are reached by raw offset (PROVISIONAL names).
#include "fundamental/Vector.h"
#include "character/cCharacterController.h"

extern Fun_Runtime::Vec3 g_vUnknown8306F4A0; // retail 8306F4A0 PROVISIONAL name

extern void sub_822A7970(void* pSub);  // retail 822A7970
extern void sub_82297D10(void* pSub);  // retail 82297D10

extern void sub_822A8BC8(void* pThis, int nFlag); // retail 822A8BC8 (base dtor body)
extern void sub_82987B38(void* pObj);             // retail 82987B38 (releases a member object)
extern char g_vtbl_8207B734[];                    // retail 8207B734 (empty list-node vtable)
extern char g_vtbl_820E5958[];                    // retail 820E5958 (pooled-object vtable)

// retail 822A7810 (PROVISIONAL name): controller dtor body - base dtor, releases the +0x3E0/+0x3E4 members, unlinks the +0x1C0 list node.
void sub_822A7810(char* p)
{
    sub_822A8BC8(p, 1);
    sub_82987B38(*(void**)(p + 0x3E0));
    sub_82987B38(*(void**)(p + 0x3E4));
    *(void**)(p + 0x1C0) = g_vtbl_8207B734;
    if (*(int*)(p + 0x1CC) != 0)
    {
        *(int*)(*(int*)(p + 0x1C8) + 4) = *(int*)(p + 0x1C4);
        *(int*)(*(int*)(p + 0x1C4) + 8) = *(int*)(p + 0x1C8);
    }
    *(void**)(p + 0x1C0) = g_vtbl_820E5958;
}

// retail 822A7890 (PROVISIONAL name): resets the controller state, storing the two arguments at +0x200/+0x204.
void sub_822A7890(char* p, int nUnused, int nA, int nB)
{
    sub_822A7970(p + 0x150);
    *(int*)(p + 0x200) = nA;
    *(int*)(p + 0x204) = nB;
    sub_82297D10(p + 0x150);
    *(unsigned char*)(p + 0x3EA) |= 6;
    *(unsigned char*)(p + 0x3EB) &= 0xE7;
    *(Fun_Runtime::Vec3*)((int)(p + 0x2B0) & ~0xF) = g_vUnknown8306F4A0;
    *(Fun_Runtime::Vec3*)((int)(p + 0x2C0) & ~0xF) = g_vUnknown8306F4A0;
    *(Fun_Runtime::Vec3*)((int)(p + 0x2D0) & ~0xF) = g_vUnknown8306F4A0;
    *(int*)(p + 0x2E0) = 0;
    *(int*)(p + 0x2E4) = 0;
    *(int*)(p + 0x2E8) = 0;
    *(int*)(p + 0x208) = 0;
    *(int*)(p + 0x20C) = 0;
    *(int*)(p + 0x2EC) = 0;
    *(unsigned char*)(p + 0x3E8) = 0;
    *(unsigned char*)(p + 0x71) = 1;
    *(unsigned char*)(p + 0x3EA) = (*(unsigned char*)(p + 0x3EA) & 6) | 8;
    *(unsigned char*)(p + 0x3EB) &= 0x1F;
    *(unsigned char*)(p + 0x70) = 0;
    *(unsigned char*)(p + 0x2F0) = 0;
    *(unsigned char*)(p + 0x3E9) &= 0x50;
}

// retail 822A9DA8 (PROVISIONAL name): initialises the controller's vector members to zero / the zero vector.
void sub_822A9DA8(char* p)
{
    const Fun_Runtime::Vec3 vZero = g_vZero8306F480;
    *(Fun_Runtime::Vec3*)((int)(p + 0x210) & ~0xF) = vZero;
    *(Fun_Runtime::Vec3*)((int)(p + 0x220) & ~0xF) = vZero;
    *(Fun_Runtime::Vec3*)((int)(p + 0x240) & ~0xF) = vZero;
    *(Fun_Runtime::Vec3*)((int)(p + 0x230) & ~0xF) = vZero;
    *(Fun_Runtime::Vec3*)((int)(p + 0x250) & ~0xF) = vZero;
    float* pZ = (float*)((int)(p + 0x160) & ~0xF);
    pZ[0] = pZ[1] = pZ[2] = pZ[3] = 0.0f;
    *(int*)(p + 0x260) = 0;
    *(Fun_Runtime::Vec3*)((int)(p + 0x270) & ~0xF) = vZero;
    *(int*)(p + 0x264) = 0;
    *(unsigned char*)(p + 0x82) = 0;
    *(unsigned char*)(p + 0x81) = 0;
    pZ = (float*)((int)(p + 0x90) & ~0xF);
    pZ[0] = pZ[1] = pZ[2] = pZ[3] = 0.0f;
    pZ = (float*)((int)(p + 0xA0) & ~0xF);
    pZ[0] = pZ[1] = pZ[2] = pZ[3] = 0.0f;
    *(unsigned char*)(p + 0x3EB) |= 8;
    *(Fun_Runtime::Vec3*)((int)(p + 0x280) & ~0xF) = vZero;
    *(int*)(p + 0x290) = 0;
}

// cChaseAgent (evidenced by the RetName string "ChaseAgent"; agent base unmodelled)

// retail 8218A060 (no .pdata): RetName virtual of cChaseAgent (PROVISIONAL free-function form)
const char* cChaseAgent_RetName_8218A060(void* pThis)
{
    return "ChaseAgent";
}

#include "fundamental/Vector.h"
extern char* AI_cMoveAgent_Construct_821901D0(char* pThis, int nOwner);
extern char Vtbl_8207D550[];
extern char Vtbl_8207B734[];
extern float Glob_820722CC;
extern float g_f82BAB360;

// retail 8218A070 - PROVISIONAL name: cChaseAgent constructor (vtable 8207D550, cMoveAgent base; embedded 8207B734 object at +0xD4, zero vector at +0xF0, 1.0 at +0xFC).
char* AI_cChaseAgent_Construct_8218A070(char* pThis, int nOwner)
{
    AI_cMoveAgent_Construct_821901D0(pThis, nOwner);
    float fOne = Glob_820722CC;
    pThis[0xD0] = 0;
    *(void**)pThis = Vtbl_8207D550;
    *(int*)(pThis + 0xE0) = 0;
    *(void**)(pThis + 0xD4) = Vtbl_8207B734;
    *(float*)(pThis + 0xF0) = g_vZero8306F480.X();
    *(float*)(pThis + 0xF4) = g_vZero8306F480.Y();
    *(float*)(pThis + 0xF8) = g_vZero8306F480.Z();
    *(float*)(pThis + 0xFC) = fOne;
    *(float*)(pThis + 0x100) = g_f82BAB360;
    return pThis;
}

// retail 82190E58: vtable 8207D550 slot 17 - copies the int at +0x134 of the object at +0x68 into the +0xAA0 slot of the structure at +0xC0 of the object at +0x58, sets the flag at +0x9A, then continues through virtual slot 0x12 (PROVISIONAL name)
void cChaseAgent_Slot17_82190E58(char* pThis)
{
    int nValue = *(int*)(*(char**)(pThis + 0x68) + 0x134);
    *(int*)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0xAA0) = nValue;
    pThis[0x9A] = 1;
    typedef void (*tFn)(void*);
    (*(tFn**)pThis)[0x48 / 4](pThis);
}

// retail 82191098: vtable 8207D550 slot 14 - tail-forwards to virtual slot 0xC (PROVISIONAL name)
void cChaseAgent_Slot14_82191098(char* pThis)
{
    typedef void (*tFn)(void*);
    (*(tFn**)pThis)[0x30 / 4](pThis);
}

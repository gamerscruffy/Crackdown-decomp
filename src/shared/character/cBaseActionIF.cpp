// cBaseActionIF (z:\rtw\depts\prog\libraries\shared\character\cBaseActionIF.h) - raw-offset functional pass.
// this+0x10 = owning character interface; character+0x104 = character object. Asserts (L"Character") compiled out.

#include "fundamental/Vector.h"
#include "character/cGenCharProfileGlobals.h"
#include "vfx/ParticleSystem/cParticleEffectManager.h"
using namespace Fun_Runtime;
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern char* g_p82DE3EA0; // retail 82DE3EA0

// retail 822DEE38: non-zero when the character can take input.
char sub_822DEE38(void* pThis)
{
    typedef char (*tQuery)(void*);
    char* p = (char*)pThis;
    char* pObj = *(char**)(*(char**)(p + 0x10) + 0x104);
    if (!*(int*)(pObj + 0xC4))
        return 1;
    int nMode = *(int*)(g_p82DE3EA0 + 0x14);
    if ((nMode == 2 || nMode == 3) && !(*(int*)(p + 0x20) & 0x20000000))
        return (*(tQuery**)pObj)[0xE4 / 4](pObj) != 0;
    char* pSub = pObj + 0x18;
    return (*(tQuery**)pSub)[0x8 / 4](pSub) != 0;
}

extern char Glob_82E52A22[];   // retail 82E52A22 (state marker)
extern void cActionManager_TrySendBodyRequest_822DBD88(char* pChar, char* pTarget, int nArg1, int nArg2);
extern void sub_82299000();    // retail 82299000 (default state data)

// retail 822DF2D8 - PROVISIONAL name: optionally switches the state machine to the 82E52A22 state, then sends the body request for the owner
void AI_cStateMachine2_TrySendBodyRequest_822DF2D8(char* pThis, char* pTarget, int nArg1, int nArg2, bool bSwitch)
{
    if (bSwitch && *(char**)(pThis + 4) != Glob_82E52A22)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A22;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
    }
    cActionManager_TrySendBodyRequest_822DBD88(*(char**)(pThis + 0x10), pTarget, nArg1, nArg2);
}

// retail 822DF360 - PROVISIONAL name: true unless the character is flagged and moving laterally slower than threshold
bool AI_cBaseActionIF_IsMovingOrNotFlagged_822DF360(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    char* pObj = *(char**)(pChar + 0x104);
    if ((pObj[0x53C] & 0x40) == 0 || (pChar[0x495] & 4) != 0)
        return true;
    char* pVec = ((char*(*)(void*))VSLOT(*(void**)(pChar + 0x104), 0xBC))(*(void**)(pChar + 0x104));
    float f = *(float*)(pVec + 4);
    if (f < 0.0f)
        f = -f;
    return 0.26f < f;
}

// retail 822DF3F0 - PROVISIONAL name: true when 822DEE38 holds and the character vector at +0x1360 has squared length > 0.0001
bool AI_cBaseActionIF_HasInput_822DF3F0(char* pThis)
{
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (sub_822DEE38(pThis) != 0)
    {
        const Vec3* pV = (const Vec3*)(((unsigned)pObj + 0x1360) & 0xFFFFFFF0);
        __vector4 vDot = XMVector3Dot(pV->m_Vector, pV->m_Vector);
        if (0.0001f < vDot.x)
            return true;
    }
    return false;
}

extern int sub_82303128(char* pThis, int* pEvent, int nCode, short nId);   // retail 82303128, declared only

// retail 822DFE20 - PROVISIONAL name: on event kind 1 / code 0x63 / id -1, queues request 2 or 3 (by virtual 0xC4 of the owner body) and runs virtual 0x1C; then forwards to 82303128
int AI_cStateMachine2_HandleEvent63_822DFE20(char* pThis, int* pEvent, int nCode, short nId)
{
    if (*pEvent == 1 && nCode == 0x63 && nId == -1)
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        bool bRes = ((char(*)(void*))(*(void***)pBody)[0xC4 / 4])(pBody) != 0;
        *(short*)(pThis + 0x1A) = bRes ? 3 : 2;
        ((void(*)(void*))VSLOT(pThis, 0x1C))(pThis);
        *pEvent = 0;
    }
    return sub_82303128(pThis, pEvent, nCode, nId);
}

// retail 822E14F0 - PROVISIONAL name: sets flag +0x6E and issues virtual 0x434 with (virtual 0x2C0 << 16 | this+0x24)
void AI_cBaseActionIF_Issue_822E14F0(char* pThis)
{
    pThis[0x6E] = 1;
    void* pObj = *(void**)(*(char**)(pThis + 0x10) + 0x104);
    int nHi = ((int(*)(void*))VSLOT(pObj, 0x2C0))(pObj);
    ((void(*)(void*, unsigned, int))VSLOT(pObj, 0x434))(pObj, (nHi << 16) | *(unsigned*)(pThis + 0x24), 1);
}

extern void sub_822E75D0(char* pThis);   // retail 822E75D0, declared only
extern void sub_822D9730(void* pChar); // retail 822D9730 (declared only)
extern void sub_822DEFD0(char* pThis); // retail 822DEFD0 (declared only)
extern void sub_822DB7E8(void* pObj);
extern void sub_822E1D20(char* pThis);                              // retail 822E1D20, declared only
extern void sub_822BA470(char* pBody);                              // retail 822BA470, declared only
extern void sub_822E1A28(char* pThis, int nArg1, int nArg2);        // retail 822E1A28, declared only

// retail 822E17B8 - PROVISIONAL name: dispatches the status byte (+0xA) of a message: 0xA runs 822E1A28 if the body flag +0xBB bit 0 is set, 0xB runs 822BA470 if the body has +0x934, 0xC runs 822E1D20; 0xA is cleared afterwards
void AI_cBaseActionIF_HandleStatusMsg_822E17B8(char* pThis, char* pMsg)
{
    unsigned char nStatus = *(unsigned char*)(pMsg + 0xA);
    if (nStatus == 0xA)
    {
        if (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xBB) & 1)
            sub_822E1A28(pThis, 0, 0);
        *(unsigned char*)(pMsg + 0xA) = 0;
    }
    else if (nStatus == 0xB)
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (*(int*)(pBody + 0x934) != 0)
            sub_822BA470(pBody);
        *(unsigned char*)(pMsg + 0xA) = 0;
    }
    else if (nStatus == 0xC)
    {
        sub_822E1D20(pThis);
        *(unsigned char*)(pMsg + 0xA) = 0;
    }
}

extern void sub_82257E20(int nA, int nB, float fA, int nC);   // retail 82257E20 (plays a UI sound/effect)

// retail 822E1E88 - PROVISIONAL name: plays effect 0x21 with the value when the body's +0x234B byte is < 3 and the value exceeds 0x18; clears *pOut when it exceeds 0x18
void AI_cBaseActionIF_CheckValue_822E1E88(char* pThis, int* pOut, int nUnused, short nValue)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (*(unsigned char*)(pBody + 0x234B) < 3)
    {
        if (nValue > 0x18)
        {
            sub_82257E20(*(int*)(pBody + 0x184), 0x21, (float)nValue, 0);
            *pOut = 0;
        }
    }
    else if (nValue > 0x18)
    {
        *pOut = 0;
    }
}

extern char sub_824D9A00(char* pObj, int nId);   // retail 824D9A00, declared only
extern char sub_824D9CE0(char* pObj, int nId);   // retail 824D9CE0, declared only
extern void sub_824D9FB0(char* pObj, int nId);   // retail 824D9FB0, declared only

// retail 822E6FE0 - PROVISIONAL name: for the owner's object at +0x19C, applies 824D9FB0 with the owner's id (+0x12E) when 824D9A00 or 824D9CE0 accepts it
void AI_cStateMachine2_ApplyOwnerObject_822E6FE0(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pObj = *(char**)(pOwner + 0x19C);
    if (pObj)
    {
        if (sub_824D9A00(pObj, *(unsigned char*)(pOwner + 0x12E)) == 0)
        {
            if (sub_824D9CE0(pObj, *(unsigned char*)(*(char**)(pThis + 0x10) + 0x12E)) == 0)
                return;
        }
        sub_824D9FB0(pObj, *(unsigned char*)(*(char**)(pThis + 0x10) + 0x12E));
    }
}

extern void sub_822E7068(char* pThis);   // retail 822E7068, declared only
extern void sub_822E6768(char* pThis);   // retail 822E6768, declared only

// retail 822E83D8 - PROVISIONAL name: sets the owner to state id 0x7E (pending short from +0x18), runs 822E7068, clears owner flag +0x121 bit 2, runs 822E6768
void AI_cStateMachine2_EnterState7E_822E83D8(char* pThis)
{
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    char* pChar = *(char**)(pThis + 0x10);
    pChar[0x49E] = 0x7E;
    *(unsigned short*)(pChar + 0x114) = nVal;
    sub_822E7068(pThis);
    pChar = *(char**)(pThis + 0x10);
    pChar[0x121] = pChar[0x121] & 0xFB;
    sub_822E6768(pThis);
}

extern int Glob_82D98EE4;   // retail 82D98EE4
extern int Glob_82DE3EA8;   // retail 82DE3EA8

// retail 822E8530 - PROVISIONAL name: like EnterState7E but state id 0x81; 822E7068 only runs unless both globals 82D98EE4 / 82DE3EA8 are set, and flag +0x121 is untouched
void AI_cStateMachine2_EnterState81_822E8530(char* pThis)
{
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    char* pChar = *(char**)(pThis + 0x10);
    pChar[0x49E] = 0x81;
    *(unsigned short*)(pChar + 0x114) = nVal;
    bool bBoth = Glob_82D98EE4 != 0 && Glob_82DE3EA8 != 0;
    if (!bBoth)
        sub_822E7068(pThis);
    sub_822E6768(pThis);
}

// retail 822E85B0 - PROVISIONAL name: identical to EnterState81 but state id 0x82
void AI_cStateMachine2_EnterState82_822E85B0(char* pThis)
{
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    char* pChar = *(char**)(pThis + 0x10);
    pChar[0x49E] = 0x82;
    *(unsigned short*)(pChar + 0x114) = nVal;
    bool bBoth = Glob_82D98EE4 != 0 && Glob_82DE3EA8 != 0;
    if (!bBoth)
        sub_822E7068(pThis);
    sub_822E6768(pThis);
}

extern void sub_822E74B8(char* pThis, int nArg1, int nArg2);   // retail 822E74B8, declared only

// retail 822E87C8 - PROVISIONAL name: sets the owner to state id 0x8A, runs 822E74B8, clears +0x5A and owner flag +0x121 bits 4 and 2, runs 822E6768
void AI_cStateMachine2_EnterState8A_822E87C8(char* pThis)
{
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    char* pChar = *(char**)(pThis + 0x10);
    pChar[0x49E] = 0x8A;
    *(unsigned short*)(pChar + 0x114) = nVal;
    sub_822E74B8(pThis, 0, 0);
    pThis[0x5A] = 0;
    pChar = *(char**)(pThis + 0x10);
    pChar[0x121] = pChar[0x121] & 0xEF;
    pChar = *(char**)(pThis + 0x10);
    pChar[0x121] = pChar[0x121] & 0xFB;
    sub_822E6768(pThis);
}

extern void sub_824D9E40(char* pObj, int nId, float fVal);   // retail 824D9E40, declared only
extern const float Glob_82D7AF6C;                            // retail 82D7AF6C

// retail 822E8338 - PROVISIONAL name: sets the owner to state id 0x7C; when it has an object at +0x19C and the 82D98EE4 / 82DE3EA8 globals are not both set, runs 824D9E40 with the owner id; then 822E6768
void AI_cStateMachine2_EnterState7C_822E8338(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    pChar[0x49E] = 0x7C;
    *(unsigned short*)(pChar + 0x114) = nVal;
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x19C);
    if (pObj)
    {
        bool bBoth = Glob_82D98EE4 != 0 && Glob_82DE3EA8 != 0;
        if (!bBoth)
            sub_824D9E40(pObj, *(unsigned char*)(*(char**)(pThis + 0x10) + 0x12E), Glob_82D7AF6C);
    }
    sub_822E6768(pThis);
}

extern void sub_822E7820(char* pThis);   // retail 822E7820, declared only

// retail 822E8450 - PROVISIONAL name: like EnterState7C but state id 0x80 and runs 822E7820 before the object check
void AI_cStateMachine2_EnterState80_822E8450(char* pThis)
{
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    char* pChar = *(char**)(pThis + 0x10);
    pChar[0x49E] = 0x80;
    *(unsigned short*)(pChar + 0x114) = nVal;
    sub_822E7820(pThis);
    pChar = *(char**)(pThis + 0x10);
    char* pObj = *(char**)(pChar + 0x19C);
    if (pObj)
    {
        bool bBoth = Glob_82D98EE4 != 0 && Glob_82DE3EA8 != 0;
        if (!bBoth)
            sub_824D9E40(pObj, *(unsigned char*)(pChar + 0x12E), Glob_82D7AF6C);
    }
    sub_822E6768(pThis);
}

extern const float Glob_82D7AF68;   // retail 82D7AF68

// retail 822E8630 - PROVISIONAL name: like EnterState7C but state id 0x83 and float 82D7AF68; then 822E74B8 with (byte +0x53 != 0x1B)
void AI_cStateMachine2_EnterState83_822E8630(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    pChar[0x49E] = 0x83;
    *(unsigned short*)(pChar + 0x114) = nVal;
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x19C);
    if (pObj)
    {
        bool bBoth = Glob_82D98EE4 != 0 && Glob_82DE3EA8 != 0;
        if (!bBoth)
            sub_824D9E40(pObj, *(unsigned char*)(*(char**)(pThis + 0x10) + 0x12E), Glob_82D7AF68);
    }
    sub_822E74B8(pThis, *(unsigned char*)(pThis + 0x53) != 0x1B, 0);
    sub_822E6768(pThis);
}

extern const float Glob_82D7AF64;   // retail 82D7AF64

// retail 822E8718 - PROVISIONAL name: like EnterState83 but state id 0x84, float 82D7AF64 and 822E74B8 with (0, 0)
void AI_cStateMachine2_EnterState84_822E8718(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    pChar[0x49E] = 0x84;
    *(unsigned short*)(pChar + 0x114) = nVal;
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x19C);
    if (pObj)
    {
        bool bBoth = Glob_82D98EE4 != 0 && Glob_82DE3EA8 != 0;
        if (!bBoth)
            sub_824D9E40(pObj, *(unsigned char*)(*(char**)(pThis + 0x10) + 0x12E), Glob_82D7AF64);
    }
    sub_822E74B8(pThis, 0, 0);
    sub_822E6768(pThis);
}

extern void sub_822E6D60(char* pThis);   // retail 822E6D60, declared only
extern void sub_822E6AD8(char* pThis);   // retail 822E6AD8, declared only

// retail 822E9560 - PROVISIONAL name: unless the body byte +0x234D has bit 7 set, runs 822E6D60 and virtual 0x5C (obj +0x19C, 0x29, id +0x12E); then 822E6AD8
void AI_cStateMachine2_Process_822E9560(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if ((*(unsigned char*)(pBody + 0x234D) & 0x80) == 0)
    {
        sub_822E6D60(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        ((void(*)(void*, void*, int, int))VSLOT(pThis, 0x5C))(pThis, *(void**)(pChar + 0x19C), 0x29, *(unsigned char*)(pChar + 0x12E));
    }
    sub_822E6AD8(pThis);
}

extern void sub_822E6C30(char* pThis);   // retail 822E6C30, declared only

// retail 822E95D0 - PROVISIONAL name: like Process_822E9560, but also runs 822E6C30 and only sends the virtual 0x5C request when byte +0x53 is zero
void AI_cStateMachine2_Process2_822E95D0(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if ((*(unsigned char*)(pBody + 0x234D) & 0x80) == 0)
    {
        sub_822E6D60(pThis);
        sub_822E6C30(pThis);
        if (*(unsigned char*)(pThis + 0x53) == 0)
        {
            char* pChar = *(char**)(pThis + 0x10);
            ((void(*)(void*, void*, int, int))VSLOT(pThis, 0x5C))(pThis, *(void**)(pChar + 0x19C), 0x29, *(unsigned char*)(pChar + 0x12E));
        }
    }
    sub_822E6AD8(pThis);
}

extern void sub_824D86B8(char* pObj, char* pBody, int nId, void* pVec);   // retail 824D86B8, declared only

// retail 822E9658 - PROVISIONAL name: sets +0x58, captures the body's sub-object vector (virtual 0xC), applies it to the object at +0x19C, enters state 0x90, then pushes the vector to the body (virtual 0xA4)
void AI_cStateMachine2_EnterState90_822E9658(char* pThis)
{
    __declspec(align(16)) char vec[16];
    pThis[0x58] = 1;
    char* pSub = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x20;
    ((void*(*)(void*, void*))(*(void***)pSub)[0xC / 4])(vec, pSub);
    char* pChar = *(char**)(pThis + 0x10);
    sub_824D86B8(*(char**)(pChar + 0x19C), *(char**)(pChar + 0x104), *(unsigned char*)(pChar + 0x12E), vec);
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    pChar = *(char**)(pThis + 0x10);
    pChar[0x49E] = 0x90;
    *(unsigned short*)(pChar + 0x114) = nVal;
    sub_822E74B8(pThis, 0, 0);
    sub_822E75D0(pThis);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void(*)(void*, void*))(*(void***)pBody)[0xA4 / 4])(pBody, vec);
    sub_822E6768(pThis);
}

// retail 822E9710 - PROVISIONAL name: like EnterState84 but state id 0x91, and sets +0x58 first
void AI_cStateMachine2_EnterState91_822E9710(char* pThis)
{
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    pThis[0x58] = 1;
    char* pChar = *(char**)(pThis + 0x10);
    pChar[0x49E] = 0x91;
    *(unsigned short*)(pChar + 0x114) = nVal;
    pChar = *(char**)(pThis + 0x10);
    char* pObj = *(char**)(pChar + 0x19C);
    if (pObj)
    {
        bool bBoth = Glob_82D98EE4 != 0 && Glob_82DE3EA8 != 0;
        if (!bBoth)
            sub_824D9E40(pObj, *(unsigned char*)(pChar + 0x12E), Glob_82D7AF64);
    }
    sub_822E74B8(pThis, 0, 0);
    sub_822E6768(pThis);
}

// retail 822E9C28 - PROVISIONAL name: on event kind 1 / code 0x15..0x16 / id -1, queues request 6, runs virtual 0x1C and consumes the event
void AI_cStateMachine2_HandleEvent15_822E9C28(char* pThis, int* pEvent, int nCode, short nId)
{
    if (*pEvent == 1 && nCode >= 0x15 && nCode <= 0x16 && nId == -1)
    {
        *(short*)(pThis + 0x1A) = 6;
        ((void(*)(void*))VSLOT(pThis, 0x1C))(pThis);
        *pEvent = 0;
    }
}

extern char Glob_82E52A44[];   // retail 82E52A44 (state marker)
extern void sub_822E9EC8(void* pThis);   // retail 822E9EC8, declared only (state handler)

// retail 822E9C98 - PROVISIONAL name: begin state 0x12 on the owning character and switch the state machine to the 82E52A44 state
char AI_cStateMachine2_EnterState12_822E9C98(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
    {
        sub_822DB7E8(*(void**)(pThis + 0x10));
    }
    if (*(char**)(pThis + 4) != Glob_82E52A44)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        *(char**)(pThis + 4) = Glob_82E52A44;
        *(void**)(pThis + 8) = (void*)sub_822E9EC8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x12;
        *(unsigned short*)(pChar + 0x114) = nVal;
        pThis[0x24] = (pThis[0x24] & 0x1F) | 0x80;
    }
    return 1;
}

extern char Glob_82E52A46[];   // retail 82E52A46 (state marker)
extern void sub_822EA020(void* pThis);   // retail 822EA020, declared only (state handler)

// retail 822E9D48 - PROVISIONAL name: like EnterState12 but state id 0x13, marker 82E52A46, handler 822EA020 and +0x24 high bits = 2
char AI_cStateMachine2_EnterState13_822E9D48(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
    {
        sub_822DB7E8(*(void**)(pThis + 0x10));
    }
    if (*(char**)(pThis + 4) != Glob_82E52A46)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        *(char**)(pThis + 4) = Glob_82E52A46;
        *(void**)(pThis + 8) = (void*)sub_822EA020;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x13;
        *(unsigned short*)(pChar + 0x114) = nVal;
        pThis[0x24] = (pThis[0x24] & 0x1F) | 0x40;
    }
    return 1;
}

extern char Glob_82E52A47[];   // retail 82E52A47 (state marker)
extern void sub_822EA180(void* pThis);   // retail 822EA180, declared only (state handler)

// retail 822E9DF8 - PROVISIONAL name: like EnterState12 but state id 0x16, marker 82E52A47, handler 822EA180 and +0x24 high bits = 1
char AI_cStateMachine2_EnterState16_822E9DF8(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
    {
        sub_822DB7E8(*(void**)(pThis + 0x10));
    }
    if (*(char**)(pThis + 4) != Glob_82E52A47)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        *(char**)(pThis + 4) = Glob_82E52A47;
        *(void**)(pThis + 8) = (void*)sub_822EA180;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x16;
        *(unsigned short*)(pChar + 0x114) = nVal;
        pThis[0x24] = (pThis[0x24] & 0x1F) | 0x20;
    }
    return 1;
}

extern char Glob_82E52A4A[];   // retail 82E52A4A (state marker)
extern void sub_822EB280(void* pThis);   // retail 822EB280, declared only (state handler)

// retail 822EAC48 - PROVISIONAL name: begin state 0x1F on the owning character and switch the state machine to the 82E52A4A state; when entering via flag 0x40000000 clear it first runs 822D9730 if the owner has +0x493 bit 7 and not +0x498 bit 6
char AI_cStateMachine2_EnterState1F_822EAC48(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        if ((pOwner[0x493] & 0x80) != 0 && (pOwner[0x498] & 0x40) == 0)
            sub_822D9730(pOwner);
        sub_822DB7E8(*(void**)(pThis + 0x10));
    }
    if (*(char**)(pThis + 4) != Glob_82E52A4A)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A4A;
        *(void**)(pThis + 8) = (void*)sub_822EB280;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x1F;
        *(unsigned short*)(pChar + 0x114) = nVal;
    }
    return 1;
}

// retail 822EB4F0 - PROVISIONAL name: handles a message whose +0x1C is 9 or 0xA: when virtual 0x60 accepts, queues request 1 (9) or 2 (0xA), runs virtual 0x1C and clears the message
void AI_cStateMachine2_HandleMsg9A_822EB4F0(char* pThis, char* pMsg)
{
    int nKind = *(int*)(pMsg + 0x1C);
    int nReq;
    if (nKind == 9)
    {
        if (((char(*)(void*))VSLOT(pThis, 0x60))(pThis) == 0)
            return;
        nReq = 1;
    }
    else if (nKind == 0xA)
    {
        if (((char(*)(void*))VSLOT(pThis, 0x60))(pThis) == 0)
            return;
        nReq = 2;
    }
    else
        return;
    *(short*)(pThis + 0x1A) = (short)nReq;
    ((void(*)(void*))VSLOT(pThis, 0x1C))(pThis);
    *(unsigned char*)(pMsg + 0xA) = 0;
    *(int*)(pMsg + 0x1C) = 0;
}

// retail 822EBC58 - PROVISIONAL name: adds the two bytes +0x24 / +0x25 to the body's stat accumulator (double at +0x38 of body+0x40, counter short +0x4A), then 822DEFD0
void AI_cStateMachine2_AccumulateStats_822EBC58(char* pThis)
{
    char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    double dVal = (double)*(unsigned char*)(pThis + 0x24);
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    dVal = (double)*(unsigned char*)(pThis + 0x25);
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    sub_822DEFD0(pThis);
}

#include "character/cActionMsg.h"
extern void cActionManager_DispatchMsg_822D68A8(char* pThis, sActionMsg* pMsg);
extern const char Glob_82089DF0[];   // retail 82089DF0 (message type)
extern const float Glob_820722DC;

// retail 822EC738 - PROVISIONAL name: clears +0x26 and, when the owner has flag +0x120 bit 7 or 6 set and +0x493 bit 3 clear, dispatches a kind-8 (sub 2) message with status 1
void AI_cStateMachine2_SendKind8Msg_822EC738(char* pThis)
{
    pThis[0x26] = 0;
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char b = *(unsigned char*)(pOwner + 0x120);
    if (((b & 0x80) != 0 || (b & 0x40) != 0) && (*(unsigned char*)(pOwner + 0x493) & 0x08) == 0)
    {
        sActionMsg msg;
        msg.m_pType = Glob_82089DF0;
        msg.m_n04 = 0;
        msg.m_b10 = 0;
        msg.m_b08 = 8;
        msg.m_b0B &= 0x1F;
        msg.m_b09 = 2;
        *(float*)&msg.m_n0C = Glob_820722DC;
        msg.m_bStatus = 1;
        msg.m_b0B |= 0x40;
        cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
    }
}

// retail 822EC808 - PROVISIONAL name: sets the owner to state id 0x20, runs the body's virtual 0x170 and clears +0x24
void AI_cStateMachine2_EnterState20_822EC808(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    pChar[0x49E] = 0x20;
    *(unsigned short*)(pChar + 0x114) = nVal;
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void(*)(void*))(*(void***)pBody)[0x170 / 4])(pBody);
    pThis[0x24] = 0;
}

// retail 822EC8C8 - PROVISIONAL name: like EnterState20 but state id 0x22, then 822EC738
void AI_cStateMachine2_EnterState22_822EC8C8(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    pChar[0x49E] = 0x22;
    *(unsigned short*)(pChar + 0x114) = nVal;
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void(*)(void*))(*(void***)pBody)[0x170 / 4])(pBody);
    pThis[0x24] = 0;
    AI_cStateMachine2_SendKind8Msg_822EC738(pThis);
}

extern bool AI_cBaseActionIF_SendKind8_822ECDE0(char* pThis);

// retail 822ECAE0 - PROVISIONAL name: services pending request short +0x1A (1 = virtual 0x60, 2 = SendKind8), clears it on success, then fires one-shot callback +0x1C
void AI_cStateMachine2_RunPendingRequest_822ECAE0(char* pThis)
{
    char bDone = 0;
    short nReq = *(short*)(pThis + 0x1A);
    if (nReq == 1)
        bDone = ((char(*)(void*))(*(void***)pThis)[0x60 / 4])(pThis);
    else if (nReq == 2)
        bDone = AI_cBaseActionIF_SendKind8_822ECDE0(pThis);
    if (bDone)
        *(short*)(pThis + 0x1A) = 0;
    void (*pfn)(char*) = *(void(**)(char*))(pThis + 0x1C);
    if (pfn)
    {
        pfn(pThis);
        *(int*)(pThis + 0x1C) = 0;
    }
}

// retail 822ECBF8 - PROVISIONAL name: handles a message by its +0x1C kind: 1 clears byte +0x50, 2 queues request 2, 3 queues request 1 and runs virtual 0x1C when virtual 0x7C accepts
void AI_cStateMachine2_HandleMsg123_822ECBF8(char* pThis, char* pMsg)
{
    int nKind = *(int*)(pMsg + 0x1C);
    if (nKind == 1)
    {
        if ((*(unsigned*)(pThis + 0x20) >> 30) & 1)
            pThis[0x50] = 0;
    }
    else if (nKind == 2)
    {
        if ((*(unsigned*)(pThis + 0x20) >> 30) & 1)
        {
            unsigned short nReq = *(unsigned short*)(pThis + 0x1A);
            if (nReq == 0)
            {
                *(short*)(pThis + 0x1A) = 2;
                *(int*)(pMsg + 0x1C) = 0;
                pMsg[0xA] = 0;
            }
        }
    }
    else if (nKind == 3)
    {
        if (((char(*)(void*))(*(void***)pThis)[0x7C / 4])(pThis) != 0)
        {
            *(short*)(pThis + 0x1A) = 1;
            ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
            *(int*)(pMsg + 0x1C) = 0;
            pMsg[0xA] = 0;
        }
    }
}

// retail 822ECCD8 - PROVISIONAL name: on event (*pEvt==1, id 0x1C, param -1 or 2) sets request 2, calls virtual 0x1C and consumes the event
void AI_cStateMachine2_HandleEvent1C_822ECCD8(char* pThis, int* pEvt, int nId, short nParam)
{
    if (*pEvt == 1 && nId == 0x1C && (nParam == -1 || nParam == 2))
    {
        *(short*)(pThis + 0x1A) = 2;
        ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
        *pEvt = 0;
    }
}

extern char Glob_82E52A55[];   // retail 82E52A55 (state marker)
extern void sub_822ED5D0(void* pThis);   // retail 822ED5D0, declared only (state handler)

// retail 822ECD48 - PROVISIONAL name: releases the owner's held objects, switches to the 82E52A55 state and begins owner state 0x1C; always sets byte +0x50 and returns 1
char AI_cStateMachine2_EnterState1C_822ECD48(char* pThis)
{
    sub_822DB7E8(*(void**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A55)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A55;
        *(void**)(pThis + 8) = (void*)sub_822ED5D0;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x1C;
        *(unsigned short*)(pChar + 0x114) = nVal;
    }
    pThis[0x50] = 1;
    return 1;
}

extern void AI_cStateMachine2_ClearOrReset_822DF0F8(int* pThis);
extern void sub_822E7768(char* pThis);   // retail 822E7768, declared only

// retail 822E3320 - PROVISIONAL name: when flag 0x40000000 is set, runs 822E75D0 / 822E7768 for any of the bytes +0x5D / +0x5E that are clear; then ClearOrReset
void AI_cStateMachine2_Finish_822E3320(char* pThis)
{
    if ((*(unsigned*)(pThis + 0x20) >> 30) & 1)
    {
        if (*(unsigned char*)(pThis + 0x5D) == 0)
            sub_822E75D0(pThis);
        if (*(unsigned char*)(pThis + 0x5E) == 0)
            sub_822E7768(pThis);
    }
    AI_cStateMachine2_ClearOrReset_822DF0F8((int*)pThis);
}

// ---- cStateMachine2 (Fundamental/cStateMachine2.h) instance helpers used by the action classes ----
extern char Glob_82E52A21[];   // retail 82E52A21 (idle-state marker)
// retail 822DB7E8: releases the object at +0xF4 and any of the 21 entries at +0x1C still active.
void sub_822DB7E8(void* pObj)
{
    typedef void (*tVirtual)(void*);
    char* p = (char*)pObj;
    void* pItem = *(void**)(p + 0xF4);
    if (pItem)
    {
        (*(tVirtual**)pItem)[0x10 / 4](pItem);
        *(void**)(p + 0xF4) = 0;
    }
    char** ppEntry = (char**)(p + 0x1C);
    for (int i = 0; i < 21; ++i, ++ppEntry)
    {
        char* e = *ppEntry;
        if (!e)
            continue;
        bool bUsed = *(short*)(e + 0x1A) > 0 || *(int*)(e + 0x1C) != 0;
        if (bUsed || (*(unsigned int*)(e + 0x20) & 0x40000000))
            (*(tVirtual**)*ppEntry)[0x10 / 4](*ppEntry);
    }
}

// retail 822DB8B8 - PROVISIONAL name: drop the +0xF8 state, then call virtual 0x10 on every active state in the +0x70 array
void sub_822DB8B8(void* pObj)
{
    typedef void (*tVirtual)(void*);
    char* p = (char*)pObj;
    void* pState = *(void**)(p + 0xF8);
    if (pState != 0)
    {
        (*(tVirtual**)pState)[0x10 / 4](pState);
        *(void**)(p + 0xF8) = 0;
    }
    char** pIt = (char**)(p + 0x70);
    for (int i = 0; i < *(unsigned char*)(p + 0xA6); ++i, ++pIt)
    {
        char* q = *pIt;
        bool bActive = *(short*)(q + 0x1A) > 0 || *(int*)(q + 0x1C) != 0;
        if (bActive || (*(unsigned*)(q + 0x20) & 0x40000000) != 0)
            (*(tVirtual**)*pIt)[0x10 / 4](*pIt);
    }
}

// retail 822DFD78: default state callback; registers the state on its owner (+0x10) by kind (+0x14: 3 or 4)
void sub_822DFD78(int* pThis)
{
    if (pThis[5] == 3)
    {
        char* pObj = (char*)pThis[4];
        sub_822DB7E8(pObj);
        *(int**)(pObj + 0xF4) = pThis;
    }
    else if (pThis[5] == 4)
    {
        char* pObj = (char*)pThis[4];
        sub_822DB8B8(pObj);
        *(int**)(pObj + 0xF8) = pThis;
    }
    pThis[8] |= 0x40000000;
}

// retail 822DEF40 - PROVISIONAL name: reset the state machine to the idle state (if not there already) then call virtual 0x4C
void AI_cStateMachine2_ResetToIdle_822DEF40(int* pThis)
{
    if ((char*)pThis[1] != Glob_82E52A21)
    {
        ((void(*)())pThis[3])();
        pThis[1] = (int)Glob_82E52A21;
        pThis[3] = (int)sub_822DFD78;
        pThis[2] = (int)sub_82299000;
        pThis[8] = pThis[8] & 0xBFFFFFFF;
    }
    ((void(*)(void*))VSLOT(pThis, 0x4C))(pThis);
}

// retail 822DF0F8 - PROVISIONAL name: if flag bit30 is set, reset to idle and call virtual 0x4C; else clear short at +0x1A
void AI_cStateMachine2_ClearOrReset_822DF0F8(int* pThis)
{
    if (((unsigned)pThis[8] >> 0x1E & 1) == 0)
    {
        *(short*)((char*)pThis + 0x1A) = 0;
    }
    else
    {
        if ((char*)pThis[1] != Glob_82E52A21)
        {
            ((void(*)())pThis[3])();
            pThis[1] = (int)Glob_82E52A21;
            pThis[2] = (int)sub_82299000;
            pThis[3] = (int)sub_822DFD78;
            pThis[8] = pThis[8] & 0xBFFFFFFF;
        }
        ((void(*)(void*))VSLOT(pThis, 0x4C))(pThis);
    }
}

// retail 822F7E20 - PROVISIONAL name: clear flag +0x40 and issue virtual 0x434 with (virtual 0x2C0 & 0xFFFF) << 16 | (character flag bit7 ? 2 : 1)
void AI_cBaseActionIF_IssueStance_822F7E20(char* pThis)
{
    pThis[0x40] = 0;
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    unsigned char bFlags = (unsigned char)pObj[0x234D];
    unsigned nHi = ((unsigned(*)(void*))VSLOT(pObj, 0x2C0))(pObj);
    void* pObj2 = *(void**)(*(char**)(pThis + 0x10) + 0x104);
    ((void(*)(void*, unsigned, int))VSLOT(pObj2, 0x434))(pObj2, ((nHi & 0xFFFF) << 16) | (unsigned)(((bFlags & 0x80) == 0 ^ 1) + 1), 1);
}

extern void sub_822DB8B8(void* pChar);

#include "character/cActionMsg.h"
extern void cActionManager_SendMessage_822D67C0(char* pThis, sActionMsg* pMsg, int nKind);
extern const char Glob_8208B0FC[];
extern const float Glob_8206F394;

// retail 82311070 - PROVISIONAL name: send a kind-5 message (sub 7, status 4); when it succeeds, set the owner body's float at +0x598 via virtual 0x448
char AI_cBaseActionIF_SendKind5Body_82311070(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_8208B0FC;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 7;
    msg.m_bStatus = 4;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
    if (msg.m_bStatus == 0)
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pTarget = ((char*(*)(void*))VSLOT(pBody, 0x448))(pBody);
        *(float*)(pTarget + 0x598) = Glob_8206F394;
        return 1;
    }
    return 0;
}

extern char Glob_82E52AA5[];   // retail 82E52AA5 (state marker)
extern void sub_82311448();    // retail 82311448 (state handler)

// retail 82311138 - PROVISIONAL name: begin state 0x19 on the owning character and switch the state machine to the 82E52AA5 state
char AI_cStateMachine2_EnterState19_82311138(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
    {
        sub_822DB7E8(*(void**)(pThis + 0x10));
    }
    pThis[0x24] = 0;
    if (*(char**)(pThis + 4) != Glob_82E52AA5)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA5;
        *(void**)(pThis + 8) = (void*)sub_82311448;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x19;
        *(unsigned short*)(pChar + 0x114) = nVal;
    }
    return 1;
}

extern char Glob_82E52AA6[];   // retail 82E52AA6 (state marker)
extern void sub_82311470();    // retail 82311470 (state handler)

// retail 823111E0 - PROVISIONAL name: begin state 0x1A on the owning character and switch the state machine to the 82E52AA6 state
char AI_cStateMachine2_EnterState1A_823111E0(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
    {
        sub_822DB7E8(*(void**)(pThis + 0x10));
    }
    pThis[0x24] = 0;
    if (*(char**)(pThis + 4) != Glob_82E52AA6)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA6;
        *(void**)(pThis + 8) = (void*)sub_82311470;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x1A;
        *(unsigned short*)(pChar + 0x114) = nVal;
    }
    return 1;
}

extern char sub_822DF1F8(char* pThis, int nArg); // retail 822DF1F8 (declared only)

// retail 82311288 - PROVISIONAL name: true when the owner may start this action given body/character flags and the requested kind (+0x14: 3 or 4)
char AI_cBaseActionIF_CanStart_82311288(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(*(char**)(pChar + 0x104) + 0x53C) & 0x40) == 0 || (*(unsigned char*)(pChar + 0x49A) & 0x10) == 0)
        return 0;
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
        return sub_822DF1F8(pThis, 1);
    char bResult = sub_822DEE38(pThis) != 0;
    pChar = *(char**)(pThis + 0x10);
    bool bOk = true;
    if ((*(unsigned char*)(pChar + 0x496) & 2) != 0 || (*(unsigned char*)(pChar + 0x497) & 0x80) != 0 ||
        (*(unsigned char*)(pChar + 0x496) & 0x10) != 0)
        bOk = false;
    if (!bOk)
        bResult = 0;
    unsigned char bBit;
    if (*(int*)(pThis + 0x14) == 3)
        bBit = *(unsigned char*)(pChar + 0x49D) & 0x80;
    else
    {
        if (*(int*)(pThis + 0x14) != 4)
            return bResult;
        bBit = *(unsigned char*)(pChar + 0x49C) & 1;
    }
    if (bBit == 0)
        bResult = 0;
    return bResult;
}

extern char sub_822B2DA0(char* pThis, int nArg); // retail 822B2DA0 (declared only)

// retail 823113A0 - PROVISIONAL name: true when active and the body's sub-object (+0x540) check passes, unless idle in state 82E52AA5 with +0x24 clear
char AI_cBaseActionIF_IsActiveNotIdle_823113A0(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0 ||
        sub_822B2DA0(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x540, 0) == 0)
        return 0;
    if (*(char**)(pThis + 4) != Glob_82E52AA5 || pThis[0x24] != 0)
        return 1;
    return 0;
}

extern char sub_82311730(char* pThis); // retail 82311730 (declared only)
extern char sub_82311828(char* pThis); // retail 82311828 (declared only)
extern char sub_82311920(char* pThis); // retail 82311920 (declared only)
extern const char Glob_82089DA8[];
extern const float Glob_820722DC;

// retail 823114C8 - PROVISIONAL name: per-frame pending-request dispatch (short at +0x1A selects 1..4), then fire and clear the callback at +0x1C
void AI_cBaseActionIF_UpdateRequest_823114C8(char* pThis)
{
    char bDone;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        bDone = sub_82311730(pThis);
        break;
    case 2:
        bDone = sub_82311828(pThis);
        break;
    case 3:
        bDone = sub_82311920(pThis);
        break;
    case 4:
    {
        sActionMsg msg;
        msg.m_pType = Glob_82089DA8;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 2;
        msg.m_bStatus = 1;
        msg.m_n0C = 1;
        msg.m_b10 = 0;
        msg.m_f14 = Glob_820722DC;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
        bDone = 0;
        break;
    }
    default:
        goto lblCallback;
    }
    if (bDone != 0)
        *(short*)(pThis + 0x1A) = 0;
lblCallback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

// retail 82311658 - PROVISIONAL name: on a status-5 message, if virtual 0x60 succeeds run 82311730 and clear the status
void AI_cBaseActionIF_HandleStatus5Msg_82311658(char* pThis, char* pMsg)
{
    if ((unsigned char)pMsg[0xA] == 5 && ((char(*)(void*))VSLOT(pThis, 0x60))(pThis) != 0)
    {
        sub_82311730(pThis);
        pMsg[0xA] = 0;
    }
}

// retail 823116C8 - PROVISIONAL name: on key event (state 1, code 0x17, value -1) set request 4, call virtual 0x1C and consume the event
void AI_cBaseActionIF_HandleKeyEvent_823116C8(char* pThis, int* pEvent, int nCode, short nValue)
{
    if (*pEvent == 1 && nCode == 0x17 && nValue == -1)
    {
        void* pFn = (*(void***)pThis)[0x1C / 4];
        *(short*)(pThis + 0x1A) = 4;
        ((void(*)(void*))pFn)(pThis);
        *pEvent = 0;
    }
}

// retail 82311A60 - PROVISIONAL name: choose the pending request from input state and the body's stick magnitudes (3 when input present, else 4)
void AI_cBaseActionIF_SelectRequest_82311A60(char* pThis)
{
    char bInput = AI_cBaseActionIF_HasInput_822DF3F0(pThis);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    short nReq;
    if (bInput == 0)
    {
        if (fabsf(*(float*)(pBody + 0x1048)) <= 0.001f)
            return;
        nReq = 4;
    }
    else
    {
        if (*(float*)(pBody + 0x530) <= 0.26f && fabsf(*(float*)(pBody + 0x1048)) <= 0.001f)
            return;
        nReq = 3;
    }
    *(short*)(pThis + 0x1A) = nReq;
}

extern char Vtbl_8208BF88[];   // PROVISIONAL: vtable of the state-machine class constructed by 82311B20
extern void sub_82213708(char* pObj); // retail 82213708 (declared only)
extern void sub_822DFD78(int* pThis);

// retail 82311B20 - PROVISIONAL name: construct the idle state machine (marker 82E52A21, default handlers, flags cleared then bit31 set)
char* AI_cStateMachine2_Construct_82311B20(char* pThis)
{
    *(char**)(pThis + 4) = Glob_82E52A21;
    *(char**)pThis = Vtbl_8208BF88;
    *(int*)(pThis + 0x10) = 0;
    *(int*)(pThis + 0x14) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
    *(short*)(pThis + 0x18) = (short)0xFFFF;
    *(void**)(pThis + 8) = (void*)sub_82299000;
    *(void**)(pThis + 0xC) = (void*)sub_822DFD78;
    *(unsigned*)(pThis + 0x20) &= 0x1FFFFFFF;
    sub_82213708(pThis + 0x24);
    *(unsigned*)(pThis + 0x20) |= 0x80000000;
    return pThis;
}


// retail 82311C88 - PROVISIONAL name: fold the action's request fields into the owner body's running checksum (double at +0x78, count at +0x8A)
void AI_cBaseActionIF_AccumulateChecksum_82311C88(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    #define ACCUM(expr) { char* pB = *(char**)(pOwner + 0x104); *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1; *(double*)(pB + 0x78) = (double)(expr) + *(double*)(pB + 0x78); }
    ACCUM(*(unsigned char*)(pThis + 0x58));
    ACCUM(*(unsigned char*)(pThis + 0x59));
    ACCUM(*(int*)(pThis + 0x40));
    ACCUM(*(unsigned char*)(pThis + 0x50));
    ACCUM(*(unsigned char*)(pThis + 0x52));
    ACCUM(*(unsigned char*)(pThis + 0x53));
    ACCUM(*(unsigned char*)(pThis + 0x54));
    ACCUM(*(float*)(pThis + 0x44));
    ACCUM(*(float*)(pThis + 0x48));
    ACCUM(*(float*)(pThis + 0x4C));
    #undef ACCUM
    sub_822DEFD0(pThis);
}

extern char sub_82312640(char* pThis, int nArg); // retail 82312640 (declared only)
extern char AI_cStateMachine2_EnterState7A_82312548(char* pThis);

// retail 82311EF0 - PROVISIONAL name: run the pending state request (short at +0x1A: 1 -> state 0x7A, 2 -> 82312640) and clear it on success
void AI_cStateMachine2_RunPendingRequest_82311EF0(char* pThis)
{
    char bDone;
    if (*(short*)(pThis + 0x1A) == 1)
    {
        bDone = AI_cStateMachine2_EnterState7A_82312548(pThis);
    }
    else
    {
        if (*(short*)(pThis + 0x1A) != 2)
            return;
        bDone = sub_82312640(pThis, 1);
    }
    if (bDone != 0)
        *(short*)(pThis + 0x1A) = 0;
}

extern void AI_cStateMachine2_EnterState7AWithRequest_823124D0(char* pThis, char* pReq, char bFlag);

// retail 823120D0 - PROVISIONAL name: handle a state-request message (kind at +0xC: 1/2 start state 0x7A via virtual 0x60, 3 cancel)
void AI_cStateMachine2_HandleRequestMsg_823120D0(char* pThis, char* pMsg)
{
    int nKind = *(int*)(pMsg + 0xC);
    char bFlag;
    if (nKind == 1)
    {
        char bOk = ((char(*)(void*, int, int))VSLOT(pThis, 0x60))(pThis, 1, 0);
        if (bOk == 0 && ((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
            return;
        bFlag = 0;
    }
    else
    {
        if (nKind != 2)
        {
            if (nKind != 3)
                return;
            if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) != 0)
                sub_82312640(pThis, 1);
            pMsg[0xA] = 0;
            return;
        }
        char bOk = ((char(*)(void*, int, int))VSLOT(pThis, 0x60))(pThis, 1, 1);
        if (bOk == 0)
        {
            if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
                return;
            if (pThis[0x5C] == 0 && *(int*)(*(char**)(pMsg + 0x10) + 0x1C) == *(int*)(pThis + 0x40))
            {
                pMsg[0xA] = 0;
                return;
            }
        }
        bFlag = 1;
    }
    AI_cStateMachine2_EnterState7AWithRequest_823124D0(pThis, *(char**)(pMsg + 0x10), bFlag);
    pMsg[0xA] = 0;
}

extern char Glob_82E52AA9[];   // retail 82E52AA9 (state marker)
#include "character/cActionMsg.h"
extern const char Glob_8208B0FC[];
extern void cActionManager_DispatchMsg_822D68A8(char* pThis, sActionMsg* pMsg);

// retail 82312548 - PROVISIONAL name: begin state 0x7A on the owning character (optionally clearing its flag bit1 and
// sending a kind-0x58 message), then force the state machine to the 82E52AA9 state and set flags
char AI_cStateMachine2_EnterState7A_82312548(char* pThis)
{
    if (((unsigned)*(int*)(pThis + 0x20) >> 0x1E & 1) == 0)
    {
        sub_822DB7E8(*(void**)(pThis + 0x10));
    }
    if (pThis[0x58] != 0)
    {
        char* pChar = *(char**)(pThis + 0x10);
        sActionMsg msg;
        msg.m_pType = Glob_8208B0FC;
        pChar[0x120] &= 0xFD;
        msg.m_n04 = 0;
        msg.m_b08 = 1;
        msg.m_b09 = 0;
        msg.m_bStatus = 1;
        msg.m_b0B &= 0x1F;
        cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    }
    char* pChar2 = *(char**)(pThis + 0x10);
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    pChar2[0x49E] = 0x7A;
    *(unsigned short*)(pChar2 + 0x114) = nVal;
    pThis[0x59] = 1;
    pThis[0x5A] = 1;
    pThis[0x5C] = 0;
    if (*(char**)(pThis + 4) != Glob_82E52AA9)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52AA9;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
    }
    return 1;
}

// retail 823124D0 - PROVISIONAL name: enter state 0x7A, then copy the request fields from pReq into the action
void AI_cStateMachine2_EnterState7AWithRequest_823124D0(char* pThis, char* pReq, char bFlag)
{
    AI_cStateMachine2_EnterState7A_82312548(pThis);
    pThis[0x58] = bFlag;
    *(int*)(pThis + 0x40) = *(int*)(pReq + 0x1C);
    pThis[0x50] = pReq[0x2C];
    pThis[0x51] = pReq[0x2D];
    pThis[0x52] = pReq[0x2E];
    pThis[0x53] = pReq[0x2F];
    pThis[0x54] = pReq[0x30];
    *(int*)(pThis + 0x44) = *(int*)(pReq + 0x20);
    *(int*)(pThis + 0x48) = *(int*)(pReq + 0x24);
    *(int*)(pThis + 0x4C) = *(int*)(pReq + 0x28);
    pThis[0x56] = pReq[0x32];
}

// retail 82312B40 - PROVISIONAL name: if the body accepts (virtual 0xC4) and the owner's flags allow it, call 822DF1F8(nArg) unless bSkip and the owner is in a skip state
void AI_cBaseActionIF_TryStart_82312B40(char* pThis, int nArg, char bSkip)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (((char(*)(void*))VSLOT(pBody, 0xC4))(pBody) == 0)
        return;
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pOwner + 0x49A) & 2) == 0)
        return;
    unsigned char bFlags = *(unsigned char*)(pOwner + 0x496);
    if ((bFlags & 2) != 0 || (bFlags & 1) != 0 || (bFlags & 0x20) != 0 || (*(unsigned char*)(pOwner + 0x497) & 0x80) != 0)
        return;
    if (bSkip != 0)
    {
        bool bState = false;
        if ((*(unsigned char*)(pOwner + 0x493) & 0x20) != 0 || (*(unsigned char*)(pOwner + 0x492) & 0x20) != 0)
            bState = true;
        if (bState)
            return;
    }
    sub_822DF1F8(pThis, nArg);
}

// retail 82312CF8 - PROVISIONAL name: fold the action's request fields into the owner body's running checksum (double at +0x78, count at +0x8A)
void AI_cBaseActionIF_AccumulateChecksum_82312CF8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    #define ACCUM(expr) { char* pB = *(char**)(pOwner + 0x104); *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1; *(double*)(pB + 0x78) = (double)(expr) + *(double*)(pB + 0x78); }
    ACCUM(*(unsigned char*)(pThis + 0x58));
    ACCUM(*(int*)(pThis + 0x40));
    ACCUM(*(unsigned char*)(pThis + 0x50));
    ACCUM(*(unsigned char*)(pThis + 0x52));
    ACCUM(*(unsigned char*)(pThis + 0x53));
    ACCUM(*(unsigned char*)(pThis + 0x54));
    ACCUM(*(float*)(pThis + 0x44));
    ACCUM(*(float*)(pThis + 0x48));
    ACCUM(*(float*)(pThis + 0x4C));
    #undef ACCUM
    sub_822DEFD0(pThis);
}

extern char sub_82313608(char* pThis, int nArg);   // retail 82313608 (declared only)
extern void AI_cStateMachine2_EnterState1BWithRequest_823134C8(char* pThis, char* pReq);
extern char AI_cStateMachine2_EnterState1B_82313550(char* pThis);

// retail 82312F30 - PROVISIONAL name: pending-request dispatch for the state-0x1B family (1 -> enter, 2 -> 82313608 then reset), then fire and clear the callback at +0x1C
void AI_cStateMachine2_UpdateRequest1B_82312F30(char* pThis)
{
    if (*(short*)(pThis + 0x1A) == 1)
    {
        if (AI_cStateMachine2_EnterState1B_82313550(pThis) != 0)
            *(short*)(pThis + 0x1A) = 0;
    }
    else if (*(short*)(pThis + 0x1A) == 2 && sub_82313608(pThis, 1) != 0)
    {
        *(short*)(pThis + 0x1A) = 0;
        AI_cStateMachine2_ClearOrReset_822DF0F8((int*)pThis);
    }
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

// retail 823130E8 - PROVISIONAL name: handle a state-request message (kind at +0xC: 4 start via virtual 0x54, 5 cancel)
void AI_cStateMachine2_HandleRequestMsg1B_823130E8(char* pThis, char* pMsg)
{
    if (*(int*)(pMsg + 0xC) == 4)
    {
        char bOk = ((char(*)(void*, int))VSLOT(pThis, 0x54))(pThis, 1);
        if (bOk == 0 && ((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
            return;
        AI_cStateMachine2_EnterState1BWithRequest_823134C8(pThis, *(char**)(pMsg + 0x10));
    }
    else
    {
        if (*(int*)(pMsg + 0xC) != 5)
            return;
        if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) != 0)
            sub_82313608(pThis, 1);
    }
    pMsg[0xA] = 0;
}

// retail 82313450 - PROVISIONAL name: request cancel (+0x5A, request 2) when the message state isn't 2 and flags +0x59/+0x52 say so, or when virtual 0xC4 on the body fails
void AI_cStateMachine2_CheckCancel_82313450(char* pThis, char* pMsg)
{
    if (*(int*)(pMsg + 0x78) != 2 && pThis[0x59] != 0 && pThis[0x52] == 0)
    {
        pThis[0x5A] = 1;
        *(short*)(pThis + 0x1A) = 2;
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (((char(*)(void*))VSLOT(pBody, 0xC4))(pBody) == 0)
    {
        pThis[0x5A] = 1;
        *(short*)(pThis + 0x1A) = 2;
    }
}

// retail 823134C8 - PROVISIONAL name: enter state 0x1B, then copy the request fields from pReq into the action
void AI_cStateMachine2_EnterState1BWithRequest_823134C8(char* pThis, char* pReq)
{
    AI_cStateMachine2_EnterState1B_82313550(pThis);
    *(int*)(pThis + 0x40) = *(int*)(pReq + 0x1C);
    pThis[0x50] = pReq[0x2C];
    pThis[0x51] = pReq[0x2D];
    pThis[0x52] = pReq[0x2E];
    pThis[0x53] = pReq[0x2F];
    pThis[0x54] = pReq[0x30];
    *(int*)(pThis + 0x44) = *(int*)(pReq + 0x20);
    *(int*)(pThis + 0x48) = *(int*)(pReq + 0x24);
    *(int*)(pThis + 0x4C) = *(int*)(pReq + 0x28);
    pThis[0x56] = pReq[0x32];
}

// retail 82313550 - PROVISIONAL name: begin state 0x1B on the owning character, then force the state machine to idle and set flags
char AI_cStateMachine2_EnterState1B_82313550(char* pThis)
{
    if (((unsigned)*(int*)(pThis + 0x20) >> 0x1E & 1) == 0)
    {
        sub_822DB8B8(*(void**)(pThis + 0x10));
    }
    char* pChar = *(char**)(pThis + 0x10);
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    pChar[0x49F] = 0x1B;
    *(unsigned short*)(pChar + 0x116) = nVal;
    if (*(char**)(pThis + 4) != Glob_82E52A21)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A21;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
    }
    pThis[0x58] = 1;
    pThis[0x59] = 1;
    pThis[0x5B] = 0;
    return 1;
}

// retail 82313878 - PROVISIONAL name: like 82312B40 but requires the idle-state bit (0x49A bit0) and refuses when the owner is in a skip state
char AI_cBaseActionIF_TryStartIdle_82313878(char* pThis, int nArg)
{
    char* pOwner = *(char**)(pThis + 0x10);
    bool bState = false;
    if ((*(unsigned char*)(pOwner + 0x493) & 0x20) != 0 || (*(unsigned char*)(pOwner + 0x492) & 0x20) != 0)
        bState = true;
    if (bState)
        return 0;
    char* pBody = *(char**)(pOwner + 0x104);
    if (((char(*)(void*))VSLOT(pBody, 0xC4))(pBody) == 0)
        return 0;
    pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pOwner + 0x49A) & 1) == 0)
        return 0;
    unsigned char bFlags = *(unsigned char*)(pOwner + 0x496);
    if ((bFlags & 2) != 0 || (bFlags & 1) != 0 || (bFlags & 0x20) != 0 || (*(unsigned char*)(pOwner + 0x497) & 0x80) != 0)
        return 0;
    return sub_822DF1F8(pThis, nArg);
}

// retail 823147D8 - PROVISIONAL name: on a kind-1 message, if virtual 0x60 succeeds (or message flag 0x40 is set) request state 1, call virtual 0x1C and consume the message
void AI_cBaseActionIF_HandleKind1Msg_823147D8(char* pThis, char* pMsg)
{
    if (*(int*)(pMsg + 0xC) == 1)
    {
        char bOk = ((char(*)(void*))VSLOT(pThis, 0x60))(pThis);
        if (bOk != 0 || (*(unsigned char*)(pMsg + 0xB) & 0x40) != 0)
        {
            void* pFn = (*(void***)pThis)[0x1C / 4];
            *(short*)(pThis + 0x1A) = 1;
            ((void(*)(void*))pFn)(pThis);
            *(int*)(pMsg + 0xC) = 0;
            pMsg[0xA] = 0;
        }
    }
}

extern char Glob_82E52AAB[];   // retail 82E52AAB (state marker)
extern void AI_cStateMachine2_Update2AB_82314C28(char* pThis); // retail 82314C28 (state handler)
extern void AI_cStateMachine2_Begin2D_82314BA8(char* pThis);

extern char sub_82314998(char* pThis); // retail 82314998 (declared only)
extern char AI_cBaseActionIF_SendKind5Hud_82314A98(char* pThis);
extern char AI_cStateMachine2_Enter82E52AAB_823148F8(char* pThis);

// retail 82314568 - PROVISIONAL name: per-frame pending-request dispatch for the 82E52AAB state family (1..5), then fire and clear the callback at +0x1C
void AI_cBaseActionIF_UpdateRequest2_82314568(char* pThis)
{
    char bDone;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        float fLimit = *(float*)(pBody + 0x534);
        float fValue = ((float(*)(void*))VSLOT(pBody, 0x4A0))(pBody);
        if (fLimit <= fValue)
            bDone = AI_cStateMachine2_Enter82E52AAB_823148F8(pThis);
        else
            bDone = sub_82314998(pThis);
        break;
    }
    case 2:
        bDone = AI_cStateMachine2_Enter82E52AAB_823148F8(pThis);
        break;
    case 3:
        bDone = sub_82314998(pThis);
        break;
    case 4:
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pTarget = ((char*(*)(void*))VSLOT(pBody, 0x448))(pBody);
        *(float*)(pTarget + 0xA30) = 0.4f;
        *(unsigned char*)(pTarget + 0xA4C) |= 0x40;
        sActionMsg msg;
        msg.m_pType = Glob_82089DA8;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 2;
        msg.m_bStatus = 1;
        msg.m_n0C = 1;
        msg.m_b10 = 0;
        msg.m_f14 = Glob_820722DC;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
        bDone = 0;
        break;
    }
    case 5:
        bDone = AI_cBaseActionIF_SendKind5Hud_82314A98(pThis);
        break;
    default:
        goto lblCallback;
    }
    if (bDone != 0)
        *(short*)(pThis + 0x1A) = 0;
lblCallback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

extern char Glob_82E52AAC[];   // retail 82E52AAC (state marker)

// retail 82314D28 - PROVISIONAL name: when the body float (+0x534) is below virtual 0x4A0 or flag 0x929 bit2 is set, switch to state 0x2E (marker 82E52AAC)
void AI_cStateMachine2_Update2AD_82314D28(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fLimit = *(float*)(pBody + 0x534);
    float fValue = ((float(*)(void*))VSLOT(pBody, 0x4A0))(pBody);
    if ((fLimit < fValue || (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x929) & 4) != 0) &&
        *(char**)(pThis + 4) != Glob_82E52AAC)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AAC;
        *(void**)(pThis + 8) = (void*)AI_cStateMachine2_Update2AB_82314C28;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x2E;
        *(unsigned short*)(pChar + 0x114) = nVal;
    }
}

// retail 82314870 - PROVISIONAL name: on key event (state 1, code 0x2E, value -1) switch to the 82E52AAB state and consume the event
void AI_cBaseActionIF_HandleKeyEvent2E_82314870(char* pThis, int* pEvent, int nCode, short nValue)
{
    if (*pEvent == 1 && nCode == 0x2E && nValue == -1)
    {
        if (*(char**)(pThis + 4) != Glob_82E52AAB)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52AAB;
            *(void**)(pThis + 8) = (void*)AI_cStateMachine2_Update2AB_82314C28;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cStateMachine2_Begin2D_82314BA8(pThis);
        }
        *pEvent = 0;
    }
}


// retail 823148F8 - PROVISIONAL name: release the owner, run 822D9730, then switch to the 82E52AAB state
char AI_cStateMachine2_Enter82E52AAB_823148F8(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
    {
        sub_822DB7E8(*(void**)(pThis + 0x10));
    }
    sub_822D9730(*(void**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52AAB)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52AAB;
        *(void**)(pThis + 8) = (void*)AI_cStateMachine2_Update2AB_82314C28;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        AI_cStateMachine2_Begin2D_82314BA8(pThis);
    }
    return 1;
}

#include "hud/cHud.h"
extern cHud* g_pHud_82DE40A8;       // retail 82DE40A8 (PROVISIONAL name)
extern char* g_pUnknown82DE3F3C;

// retail 82314A98 - PROVISIONAL name: send a kind-5 message (sub 7, status 4) and, when the owner body is the linked one (82DE3F3C+0x124-0x20), post HUD message 0x3C; true when the message was accepted
char AI_cBaseActionIF_SendKind5Hud_82314A98(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_8208B0FC;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 7;
    msg.m_bStatus = 4;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLinked = 0;
    if (g_pUnknown82DE3F3C != 0 && *(int*)(g_pUnknown82DE3F3C + 0x124) != 0)
        pLinked = *(char**)(g_pUnknown82DE3F3C + 0x124) - 0x20;
    if (pBody == pLinked)
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x3C;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
    }
    return msg.m_bStatus == 0;
}

// retail 82314BA8 - PROVISIONAL name: begin state 0x2D on the owning character (setting body float +0xA30 to 0.4 and flag 0x40 when owner flag 0x490 bit2 is set)
void AI_cStateMachine2_Begin2D_82314BA8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pOwner + 0x490) & 4) != 0)
    {
        char* pBody = *(char**)(pOwner + 0x104);
        char* pTarget = ((char*(*)(void*))VSLOT(pBody, 0x448))(pBody);
        *(float*)(pTarget + 0xA30) = 0.4f;
        *(unsigned char*)(pTarget + 0xA4C) |= 0x40;
    }
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    char* pChar = *(char**)(pThis + 0x10);
    pChar[0x49E] = 0x2D;
    *(unsigned short*)(pChar + 0x114) = nVal;
}

extern char Glob_82E52AAD[];   // retail 82E52AAD (state marker)
extern void AI_cStateMachine2_Update2AD_82314D28(char* pThis); // retail 82314D28 (state handler)

// retail 82314C28 - PROVISIONAL name: when the body float (+0x534) exceeds virtual 0x4A0 and flag 0x929 bit2 is clear, begin state 0x2F and set body float +0xA30 to 0.5
void AI_cStateMachine2_Update2AB_82314C28(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fLimit = *(float*)(pBody + 0x534);
    float fValue = ((float(*)(void*))VSLOT(pBody, 0x4A0))(pBody);
    if (fValue < fLimit && (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x929) & 4) == 0)
    {
        if (*(char**)(pThis + 4) != Glob_82E52AAD)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nVal = *(unsigned short*)(pThis + 0x18);
            char* pChar = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52AAD;
            *(void**)(pThis + 8) = (void*)AI_cStateMachine2_Update2AD_82314D28;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            pChar[0x49E] = 0x2F;
            *(unsigned short*)(pChar + 0x114) = nVal;
        }
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pTarget = ((char*(*)(void*))VSLOT(pBody, 0x448))(pBody);
        *(float*)(pTarget + 0xA30) = 0.5f;
        *(unsigned char*)(pTarget + 0xA4C) |= 0x40;
    }
}

// Stack message dispatched through sub_822D67C0 (layout from the two senders below).
#include "character/cActionMsg.h"
extern void cActionManager_SendMessage_822D67C0(char* pThis, sActionMsg* pMsg, int nKind);
extern const char Glob_8208B0FC[];
extern const char Glob_82089DA8[];
extern const float Glob_820722DC;

#include <string.h>
#include <math.h>
extern int sub_8248C698(void* pArg, int nHandle, int nA, int nB, int nC);

extern const char Glob_82089D9C[];
extern float g_afUnknown82BAE734[];
extern void sub_822ECED0(char* pThis, float* pA, float* pB, float* pC, char* pD); // retail 822ECED0, declared only

// retail 822ECDE0 - PROVISIONAL name: builds a kind-8 move message from sub_822ECED0 outputs, true when it reports status 0
// (kind-8 message layout differs from sActionMsg: 0x20 bytes with three floats at +0x0C)
bool AI_cBaseActionIF_SendKind8_822ECDE0(char* pThis)
{
    struct sMsg8
    {
        const void* m_pType;
        unsigned m_n04;
        unsigned char m_b08, m_b09, m_bStatus, m_b0B;
        float m_f0C, m_f10, m_f14;
        unsigned char m_b18, m_b19, m_b1A;
        unsigned m_n1C;
    } msg;
    char bD = 0;
    float fA = g_afUnknown82BAE734[4];
    float fB = g_afUnknown82BAE734[5];
    float fC = fA;
    sub_822ECED0(pThis, &fC, &fA, &fB, &bD);
    msg.m_pType = Glob_82089D9C;
    msg.m_n04 = 0;
    msg.m_b08 = 3;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b0B &= 0x1F;
    msg.m_f0C = fB;
    msg.m_f10 = fC;
    msg.m_f14 = fA;
    msg.m_b18 = bD;
    msg.m_b19 = *(unsigned char*)(pThis + 0x50);
    msg.m_b1A = 0;
    msg.m_n1C = 4;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), (sActionMsg*)&msg, 8);
    return msg.m_bStatus == 0;
}

// retail 822FA7C8 - PROVISIONAL name: queries the owner body (+0x104) with a 0x30-byte 0xFF-filled request buffer; true when
// the query returns 0
bool AI_cBaseActionIF_QueryBody_822FA7C8(char* pThis)
{
    char aRequest[0x30];
    char aScratch[0x10];
    char aOut[0x10];
    memset(aRequest, 0xFF, 0x30);
    memset(aScratch, 0xFF, 0x10);
    void* pOwner = *(void**)(*(char**)(pThis + 0x10) + 0x104);
    void* pSub = *(void**)((char*)pOwner + 0x20);
    ((void (*)(void*, void*))(*(void***)pSub)[0xC / 4])(pSub, aOut);
    int nHandle = ((int (*)(void*))(*(void***)pOwner)[0x1A0 / 4])(pOwner);
    return (char)sub_8248C698(aRequest, *(int*)(pThis + 0x30), 0x28701, nHandle, 0) == 0;
}

// retail 82300AD8 - PROVISIONAL name: send kind-5 message, true when it reports status 0
bool AI_cBaseActionIF_SendKind5_82300AD8(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_8208B0FC;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 7;
    msg.m_bStatus = 4;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
    return msg.m_bStatus == 0;
}

extern bool AI_cBaseActionIF_SendKind2_82315518(char* pThis);

// retail 82315430 - PROVISIONAL name: raises the character's flag 0x20 (after a vtbl+0x4C0 call when the owner reports vtbl+0x4E4),
// then sends kind 2 when the +0x121 bit 2 is clear and the +0x530 value is <= 0.26, otherwise kind 5
void AI_cBaseActionIF_SendKind2Or5_82315430(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    void** pOwnerVtbl = *(void***)(*(char**)(pChar + 0x104));
    if (((char (*)(void*))pOwnerVtbl[0x4E4 / 4])(*(void**)(pChar + 0x104)) != 0)
    {
        void* pOwner = *(void**)(*(char**)(pThis + 0x10) + 0x104);
        ((void (*)(void*, int, int))(*(void***)pOwner)[0x4C0 / 4])(pOwner, 1, 1);
    }
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 0x20;
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 2) == 0
        && *(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530) <= 0.26f)
    {
        AI_cBaseActionIF_SendKind2_82315518(pThis);
        return;
    }
    AI_cBaseActionIF_SendKind5_82300AD8(pThis);
}

// retail 82315518 - PROVISIONAL name: send kind-2 message, true when it reports status 0
bool AI_cBaseActionIF_SendKind2_82315518(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DA8;
    msg.m_bStatus = 1;
    msg.m_b0B &= 0x1F;
    msg.m_f14 = Glob_820722DC;
    msg.m_n0C = 1;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b10 = 0;
    msg.m_b08 = 2;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
    return msg.m_bStatus == 0;
}

// retail 82314EA0 - PROVISIONAL name: on a kind-1 event with id 0x30/0x31 and request -1 or 2, queue request 2 and invoke virtual slot 0x1C
void AI_cStateMachine2_HandleEvent2_82314EA0(char* pThis, int* pEvent, int nId, short nReq)
{
    if (*pEvent == 1 && nId > 0x2F && nId < 0x32 && (nReq == -1 || nReq == 2))
    {
        *(unsigned short*)(pThis + 0x1A) = 2;
        ((void(*)(void*))VSLOT(pThis, 0x1C))(pThis);
        *pEvent = 0;
    }
}

extern char Glob_82E52AAE[];   // retail 82E52AAE (state marker)
extern void AI_cStateMachine2_Update2AF_82315100(char* pThis); // retail 82315100

// retail 82314F18 - PROVISIONAL name: release the owner, set flag +0x50, enter marker 82E52AAE and post HUD messages 0x3A/0x3C when the owner's body is the linked one
char AI_cStateMachine2_EnterState2F_82314F18(char* pThis)
{
    sub_822DB7E8(*(void**)(pThis + 0x10));
    *(unsigned char*)(pThis + 0x50) = 1;
    if (*(char**)(pThis + 4) != Glob_82E52AAE)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52AAE;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        AI_cStateMachine2_Update2AF_82315100(pThis);
    }
    *(unsigned short*)(pThis + 0x1A) = 2;
    char* pLinked = 0;
    if (g_pUnknown82DE3F3C != 0 && *(int*)(g_pUnknown82DE3F3C + 0x124) != 0)
        pLinked = *(char**)(g_pUnknown82DE3F3C + 0x124) - 0x20;
    if (*(char**)(*(char**)(pThis + 0x10) + 0x104) == pLinked)
    {
        sHudMessage m1;
        m1.nID = 0x3A;
        m1.nParam = 0;
        g_pHud_82DE40A8->PostMessage(m1);
        sHudMessage m2;
        m2.nID = 0x3C;
        m2.nParam = 0;
        g_pHud_82DE40A8->PostMessage(m2);
    }
    return 1;
}

// retail 82315100 - PROVISIONAL name: select state 0x31 when body float (+0x534) > virtual 0x4A0 result, else 0x30
void AI_cStateMachine2_Update2AF_82315100(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fLimit = *(float*)(pBody + 0x534);
    float fValue = ((float(*)(void*))VSLOT(pBody, 0x4A0))(pBody);
    char* pChar = *(char**)(pThis + 0x10);
    *(unsigned short*)(pChar + 0x114) = *(unsigned short*)(pThis + 0x18);
    pChar[0x49E] = (fLimit > fValue) ? 0x31 : 0x30;
}

// retail 823151C8 - PROVISIONAL name: run the pending request (1 = 82315430, 2 = 82315518, 3 = 82300AD8), then fire and clear the +0x1C callback
void AI_cStateMachine2_RunPendingRequest2_823151C8(char* pThis)
{
    short sReq = *(short*)(pThis + 0x1A);
    if (sReq == 1)
    {
        AI_cBaseActionIF_SendKind2Or5_82315430(pThis);
    }
    else if (sReq == 2)
    {
        if (AI_cBaseActionIF_SendKind2_82315518(pThis))
            *(unsigned short*)(pThis + 0x1A) = 0;
    }
    else if (sReq == 3 && AI_cBaseActionIF_SendKind5_82300AD8(pThis))
    {
        *(unsigned short*)(pThis + 0x1A) = 0;
    }
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)(void*))*(void**)(pThis + 0x1C))(pThis);
        *(void**)(pThis + 0x1C) = 0;
    }
}

extern char Glob_82E52AAF[];   // retail 82E52AAF (state marker)
extern void sub_82315700(char* pThis);   // retail 82315700 (state handler, declared only)
extern void AI_cStateMachine2_Begin9B_82315678(char* pThis);   // retail 82315678

// retail 823152C8 - PROVISIONAL name: on a kind-9 message when virtual 0x60 reports true, release the owner and enter marker 82E52AAF
void AI_cStateMachine2_HandleKind9Msg_823152C8(char* pThis, sActionMsg* pMsg)
{
    if (*((unsigned char*)pMsg + 0xA) == 9 && ((char(*)(void*))VSLOT(pThis, 0x60))(pThis) != 0)
    {
        sub_822DB7E8(*(void**)(pThis + 0x10));
        sub_822D9730(*(void**)(pThis + 0x10));
        if (*(char**)(pThis + 4) != Glob_82E52AAF)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52AAF;
            *(void**)(pThis + 8) = (void*)sub_82315700;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cStateMachine2_Begin9B_82315678(pThis);
        }
        *((unsigned char*)pMsg + 0xA) = 0;
    }
}

// retail 82315370 - PROVISIONAL name: handle kind-1 event 0x9B: request -1 sends kind 2/5, request 2 sets byte +0x24, request 0xD calls body virtual 0x4C0(1,1)
void AI_cStateMachine2_HandleEvent9B_82315370(char* pThis, int* pEvent, int nId, short nReq)
{
    if (*pEvent == 1 && nId == 0x9B)
    {
        if (nReq == -1)
        {
            AI_cBaseActionIF_SendKind2Or5_82315430(pThis);
            *pEvent = 0;
        }
        else
        {
            if (nReq == 2)
            {
                *(unsigned char*)(pThis + 0x24) = 1;
                *pEvent = 0;
                return;
            }
            if (nReq == 0xD)
            {
                char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
                ((void(*)(void*, int, int))VSLOT(pBody, 0x4C0))(pBody, 1, 1);
            }
        }
    }
}

// retail 823155A0 - PROVISIONAL name: when the owner's flags allow it (0x49C bit1, body 0x53C bit6, 0x495/0x121/0x496 clear) and body virtual 0xC4 is true, run 822DF1F8(this, 1)
char AI_cStateMachine2_TryAction_823155A0(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pChar + 0x49C) & 2) != 0)
    {
        char* pBody = *(char**)(pChar + 0x104);
        if ((*(unsigned char*)(pBody + 0x53C) & 0x40) != 0 &&
            (*(unsigned char*)(pChar + 0x495) & 8) == 0 &&
            (*(unsigned char*)(pChar + 0x121) & 0x10) == 0)
        {
            unsigned char b = *(unsigned char*)(pChar + 0x496);
            if ((b & 0x20) == 0 && (b & 2) == 0 && (b & 1) == 0 &&
                ((char(*)(void*))VSLOT(pBody, 0xC4))(pBody) != 0)
            {
                return sub_822DF1F8(pThis, 1);
            }
        }
    }
    return 0;
}

extern float Glob_83198410;   // retail 83198410

// retail 82315678 - PROVISIONAL name: enter character state 0x9B, attach effect g_nGenChar82D7AE50 to the body and play effect 0x1F on its +0x184 object
void AI_cStateMachine2_Begin9B_82315678(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    pChar[0x49E] = (char)0x9B;
    *(unsigned short*)(pChar + 0x114) = *(unsigned short*)(pThis + 0x18);
    ((VFX::cUnknownEffectTarget*)*(char**)(*(char**)(pThis + 0x10) + 0x104))->Unknown822A5190(g_nGenChar82D7AE50, Glob_83198410, true, 0);
    sub_82257E20(*(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x184), 0x1F, Glob_820722DC, 0);
}

extern float g_f8207047C;   // retail 8207047C (0.5f)
extern float g_f820722CC;   // retail 820722CC
extern char sub_82492B18(float* pVec, float fA, float fB, int nC, int nD, void* pBody);   // retail 82492B18, declared only

// retail 822F2938 - PROVISIONAL name: builds a point from pPos (y raised by half the body's virtual 0x198 value) and hands it to 82492B18 with the body
char AI_cStateMachine2_Raise_822F2938(char* pThis, float* pPos)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fHalf = ((float(*)(void*))(*(void***)pBody)[0x198 / 4])(pBody) * g_f8207047C;
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fB = ((float(*)(void*))(*(void***)pBody)[0x19C / 4])(pBody);
    float v[4];
    v[0] = pPos[0];
    v[2] = pPos[2];
    v[1] = pPos[1] + fHalf;
    v[3] = g_f820722CC;
    return sub_82492B18(v, fHalf, fB, 0, -1, *(void**)(*(char**)(pThis + 0x10) + 0x104));
}

extern char Glob_82E52A5A[];   // retail 82E52A5A (state marker)
extern void sub_822F8CF8(void* pThis);   // retail 822F8CF8, declared only (state handler)
extern char sub_822F5860(char* pThis);   // retail 822F5860, declared only
extern void sub_822F5AC8(char* pThis);   // retail 822F5AC8, declared only

// retail 822F2590 - PROVISIONAL name: virtual 0x170 on the body, then if 822F5860 says so clears +0x5D4 and (unless already in the 82E52A5A state) switches to it via 822F5AC8; otherwise begins owner state 0x3C
void AI_cStateMachine2_Update_822F2590(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    char* pBody = *(char**)(pChar + 0x104);
    ((void(*)(void*))(*(void***)pBody)[0x170 / 4])(pBody);
    char bRes = sub_822F5860(pThis);
    pChar = *(char**)(pThis + 0x10);
    if (bRes)
    {
        pThis[0x5D4] = 0;
        pBody = *(char**)(pChar + 0x104);
        ((float(*)(void*))(*(void***)pBody)[0x198 / 4])(pBody);
        if (*(char**)(pThis + 4) != Glob_82E52A5A)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A5A;
            *(void**)(pThis + 8) = (void*)sub_822F8CF8;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            sub_822F5AC8(pThis);
            pThis[0x146C] = 0;
        }
    }
    else
    {
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        pThis[0x146C] = 0;
        pChar[0x49E] = 0x3C;
        *(unsigned short*)(pChar + 0x114) = nVal;
    }
}

extern float g_f820708BC;   // retail 820708BC
extern float g_f82072200;   // retail 82072200
extern float g_f820EDDB4;   // retail 820EDDB4

// retail 822F29E0 - PROVISIONAL name: like Raise_822F2938 but scales the body's 0x198/0x19C values by constants and also stores the built point at +0x260
char AI_cStateMachine2_RaiseStore_822F29E0(char* pThis, float* pPos)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fA = ((float(*)(void*))(*(void***)pBody)[0x198 / 4])(pBody) * g_f820708BC;
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fRaw = ((float(*)(void*))(*(void***)pBody)[0x19C / 4])(pBody);
    float v[4];
    v[0] = pPos[0];
    v[3] = g_f820722CC;
    v[2] = pPos[2];
    float fY = pPos[1];
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fB = fRaw * g_f820EDDB4;
    float fH = ((float(*)(void*))(*(void***)pBody)[0x198 / 4])(pBody);
    v[1] = fH * g_f82072200 + fY;
    *(float*)(pThis + 0x260) = v[0];
    *(float*)(pThis + 0x264) = v[1];
    *(float*)(pThis + 0x268) = v[2];
    *(float*)(pThis + 0x26C) = v[3];
    return sub_82492B18(v, fA, fB, 0, -1, *(void**)(*(char**)(pThis + 0x10) + 0x104));
}

// retail 822F2AD8 - PROVISIONAL name: like RaiseStore_822F29E0 but raises by the unscaled 0x198 value and stores the point at +0x250
char AI_cStateMachine2_RaiseStore2_822F2AD8(char* pThis, float* pPos)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fA = ((float(*)(void*))(*(void***)pBody)[0x198 / 4])(pBody);
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fRaw = ((float(*)(void*))(*(void***)pBody)[0x19C / 4])(pBody);
    float v[4];
    v[0] = pPos[0];
    v[1] = pPos[1] + fA;
    v[3] = g_f820722CC;
    v[2] = pPos[2];
    *(float*)(pThis + 0x250) = v[0];
    *(float*)(pThis + 0x254) = v[1];
    *(float*)(pThis + 0x258) = v[2];
    *(float*)(pThis + 0x25C) = v[3];
    return sub_82492B18(v, fA, fRaw * g_f820EDDB4, 0, -1, *(void**)(*(char**)(pThis + 0x10) + 0x104));
}

// retail 822F8B50 - PROVISIONAL name: runs RaiseStore2 with the point at +0x460; on success begins owner state 0x43; always clears +0x146C
void AI_cStateMachine2_TryBeginState43_822F8B50(char* pThis)
{
    if (AI_cStateMachine2_RaiseStore2_822F2AD8(pThis, (float*)(pThis + 0x460)))
    {
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        pChar[0x49E] = 0x43;
        *(unsigned short*)(pChar + 0x114) = nVal;
        pThis[0x146C] = 0;
    }
    else
        pThis[0x146C] = 0;
}

extern char sub_822F3B80(char* pThis);   // retail 822F3B80, declared only
extern char sub_822F2D10(char* pThis);   // retail 822F2D10, declared only

// retail 822F4C08 - PROVISIONAL name: returns 1 when 822F3B80 succeeds; otherwise passes +0x30 to body virtual 0x424, copies the 0x40-byte matrix from body virtual 0x150 to +0x60 and returns 822F2D10
char AI_cStateMachine2_Refresh_822F4C08(char* pThis)
{
    if (sub_822F3B80(pThis))
        return 1;
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void(*)(void*, void*))(*(void***)pBody)[0x424 / 4])(pBody, pThis + 0x30);
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    int* pSrc = ((int*(*)(void*))(*(void***)pBody)[0x150 / 4])(pBody);
    int* pDst = (int*)(pThis + 0x60);
    for (int i = 0; i < 16; i++)
        pDst[i] = pSrc[i];
    return sub_822F2D10(pThis);
}

extern void sub_822BAF90(void* pBody, void* pVec);   // retail 822BAF90, declared only

// retail 822F7EB0 - PROVISIONAL name: copies the 0x40-byte matrix at +0x470 to +0x1120, runs body virtual 0xAC, then passes the 16-byte vector at +0x490 to 822BAF90
void AI_cStateMachine2_ApplyTransform_822F7EB0(char* pThis)
{
    int* pSrc = (int*)(pThis + 0x470);
    int* pDst = (int*)(pThis + 0x1120);
    for (int i = 0; i < 16; i++)
        pDst[i] = pSrc[i];
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void(*)(void*))(*(void***)pBody)[0xAC / 4])(pBody);
    float vec[4];
    float* pV = (float*)(pThis + 0x490);
    vec[0] = pV[0];
    vec[1] = pV[1];
    vec[2] = pV[2];
    vec[3] = pV[3];
    sub_822BAF90(*(void**)(*(char**)(pThis + 0x10) + 0x104), vec);
}

extern void sub_822F5D60(char* pThis, void* pArg, int nFlag);   // retail 822F5D60, declared only
extern void sub_822F6DC0(char* pThis, void* pArg);   // retail 822F6DC0, declared only
extern float g_f820709BC;   // retail 820709BC

// retail 822F7A50 - PROVISIONAL name: runs 822F5D60 up to four times (stopping once byte +0x1014 clears), toggling bytes +0x290/+0x291, then 822F6DC0
void AI_cStateMachine2_RunPasses_822F7A50(char* pThis, void* pArg)
{
    char bWas0 = (pThis[0x290] == 0);
    pThis[0x1110] = 0;
    pThis[0x291] = 0;
    pThis[0x5D8] = 1;
    pThis[0x1014] = 1;
    sub_822F5D60(pThis, pArg, 0);
    if (pThis[0x1014] != 0)
        return;
    if (bWas0)
    {
        sub_822F5D60(pThis, pArg, 1);
        if (pThis[0x1014] != 0)
            return;
        pThis[0x290] = 1;
        sub_822F5D60(pThis, pArg, 0);
    }
    if (pThis[0x1014] != 0)
        return;
    pThis[0x291] = 1;
    *(float*)(pThis + 0x1080) = g_f820709BC;
    sub_822F5D60(pThis, pArg, 0);
    if (pThis[0x1014] != 0)
        return;
    sub_822F6DC0(pThis, pArg);
}

// retail 822F9A18 - PROVISIONAL name: accumulates bytes +0x60, +0x61 and +0x50 into the owner body's stat record (+0x40), then 822DEFD0
void AI_cStateMachine2_AccumulateStats3_822F9A18(char* pThis)
{
    char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    double dVal = (double)*(unsigned char*)(pThis + 0x60);
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    dVal = (double)*(unsigned char*)(pThis + 0x61);
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    dVal = (double)*(unsigned char*)(pThis + 0x50);
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    sub_822DEFD0(pThis);
}

// retail 822F9B28 - PROVISIONAL name: like HandleEvent1C but for event ids 0x35..0x36
void AI_cStateMachine2_HandleEvent35_822F9B28(char* pThis, int* pEvt, int nId, short nParam)
{
    if (*pEvt == 1 && nId >= 0x35 && nId <= 0x36 && (nParam == -1 || nParam == 2))
    {
        *(short*)(pThis + 0x1A) = 2;
        ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
        *pEvt = 0;
    }
}

// retail 822F9DB0 - PROVISIONAL name: resets floats +0x28/+0x38, bytes +0x24/+0x25, +0x2C = -1, releases the ref-counted object at +0x30 and clears the pending request and callback
void AI_cStateMachine2_Reset_822F9DB0(char* pThis)
{
    float fInit = Glob_820722DC;
    char* pObj = *(char**)(pThis + 0x30);
    *(float*)(pThis + 0x28) = fInit;
    *(float*)(pThis + 0x38) = fInit;
    pThis[0x24] = 0;
    pThis[0x25] = 0;
    *(int*)(pThis + 0x34) = 0;
    *(int*)(pThis + 0x2C) = -1;
    if (pObj)
    {
        if (*(unsigned short*)(pObj + 4) != 0)
        {
            short nRef = *(short*)(pObj + 6) - 1;
            *(short*)(pObj + 6) = nRef;
            if (nRef == 0)
                ((void(*)(void*, int))(**(void***)pObj))(pObj, 1);
        }
        *(int*)(pThis + 0x30) = 0;
    }
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 822F9FF0 - PROVISIONAL name: for event kind 2 with param -1: id 0x15 clears +0x24 and queues request 1, id 0x13 queues request 3; both run virtual 0x1C and consume the event
void AI_cStateMachine2_HandleEvent13_822F9FF0(char* pThis, int* pEvt, int nId, short nParam)
{
    if (*pEvt != 2)
        return;
    if (nId == 0x13)
    {
        if (nParam != -1)
            return;
        *(short*)(pThis + 0x1A) = 3;
        ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
        *pEvt = 0;
    }
    else if (nId == 0x15)
    {
        if (nParam != -1)
            return;
        pThis[0x24] = 0;
        *(short*)(pThis + 0x1A) = 1;
        ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
        *pEvt = 0;
    }
}

extern char AI_cStateMachine2_EnterStateB12_822FAAD8(char* pThis);
extern char AI_cStateMachine2_EnterStateB13_822FAB90(char* pThis);
extern char AI_cStateMachine2_EnterStateB14_822FAC48(char* pThis);
extern char AI_cStateMachine2_EnterStateB15_822FAD00(char* pThis);

// retail 822FA0A0 - PROVISIONAL name: runs the handler for pending request 1..4 (822FAAD8/AB90/AC48/AD00) and clears the request when it reports done
void AI_cStateMachine2_RunRequest_822FA0A0(char* pThis)
{
    char bDone;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1: bDone = AI_cStateMachine2_EnterStateB12_822FAAD8(pThis); break;
    case 2: bDone = AI_cStateMachine2_EnterStateB13_822FAB90(pThis); break;
    case 3: bDone = AI_cStateMachine2_EnterStateB14_822FAC48(pThis); break;
    case 4: bDone = AI_cStateMachine2_EnterStateB15_822FAD00(pThis); break;
    default: return;
    }
    if (bDone)
        *(short*)(pThis + 0x1A) = 0;
}

extern void sub_822DB8B8(void* pChar);   // retail 822DB8B8 (cBaseActionIF_ActivateStates)
extern char Glob_82E52A5E[];   // retail 82E52A5E (state marker)
extern char Glob_82E52A5F[];   // retail 82E52A5F (state marker)
extern char Glob_82E52A60[];   // retail 82E52A60 (state marker)
extern char Glob_82E52A61[];   // retail 82E52A61 (state marker)
extern void sub_822FAE50(void* pThis);   // retail 822FAE50, declared only (state handler)
extern void sub_822FAF28(void* pThis);   // retail 822FAF28, declared only (state handler)
extern void sub_822FAF90(void* pThis);   // retail 822FAF90, declared only (state handler)
extern float g_f82071FE0;   // retail 82071FE0

// retail 822FAAD8 - PROVISIONAL name: when the owner has +0x1A4 set, activates states (unless flag 0x40000000) and switches to the 82E52A5E state with owner state-B 0x12
char AI_cStateMachine2_EnterStateB12_822FAAD8(char* pThis)
{
    if (*(int*)(*(char**)(pThis + 0x10) + 0x1A4) == 0)
        return 0;
    if (((*(unsigned*)(pThis + 0x20) >> 30) & 1) == 0)
        sub_822DB8B8(*(void**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A5E)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A5E;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49F] = 0x12;
        *(unsigned short*)(pChar + 0x116) = nVal;
    }
    return 1;
}

// retail 822FAB90 - PROVISIONAL name: like EnterStateB12 but sets +0x24, +0x34 = 1, +0x38 = float and switches to the 82E52A5F state with state-B 0x13
char AI_cStateMachine2_EnterStateB13_822FAB90(char* pThis)
{
    if (*(int*)(*(char**)(pThis + 0x10) + 0x1A4) == 0)
        return 0;
    if (((*(unsigned*)(pThis + 0x20) >> 30) & 1) == 0)
        sub_822DB8B8(*(void**)(pThis + 0x10));
    pThis[0x24] = 1;
    if (*(char**)(pThis + 4) != Glob_82E52A5F)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A5F;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(int*)(pThis + 0x34) = 1;
        *(float*)(pThis + 0x38) = g_f82071FE0;
        *(void**)(pThis + 0xC) = (void*)sub_822FAE50;
        pChar[0x49F] = 0x13;
        *(unsigned short*)(pChar + 0x116) = nVal;
    }
    return 1;
}

// retail 822FAC48 - PROVISIONAL name: like EnterStateB12 for the 82E52A60 state with state-B 0x14
char AI_cStateMachine2_EnterStateB14_822FAC48(char* pThis)
{
    if (*(int*)(*(char**)(pThis + 0x10) + 0x1A4) == 0)
        return 0;
    if (((*(unsigned*)(pThis + 0x20) >> 30) & 1) == 0)
        sub_822DB8B8(*(void**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A60)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A60;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49F] = 0x14;
        *(unsigned short*)(pChar + 0x116) = nVal;
    }
    return 1;
}

// retail 822FAD00 - PROVISIONAL name: like EnterStateB12 for the 82E52A61 state with state-B 0x15 and handlers 822FAF28 / 822FAF90
char AI_cStateMachine2_EnterStateB15_822FAD00(char* pThis)
{
    if (*(int*)(*(char**)(pThis + 0x10) + 0x1A4) == 0)
        return 0;
    if (((*(unsigned*)(pThis + 0x20) >> 30) & 1) == 0)
        sub_822DB8B8(*(void**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A61)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A61;
        *(void**)(pThis + 8) = (void*)sub_822FAF28;
        *(void**)(pThis + 0xC) = (void*)sub_822FAF90;
        pChar[0x49F] = 0x15;
        *(unsigned short*)(pChar + 0x116) = nVal;
    }
    return 1;
}

extern const char Glob_82089DCC[];   // retail 82089DCC (message type)

// retail 822FADB8 - PROVISIONAL name: dispatches a kind-9 message (status 5, float 820722DC) to the owner; returns 1
char AI_cStateMachine2_SendKind9Msg_822FADB8(char* pThis)
{
    sActionMsg msg;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_pType = Glob_82089DCC;
    *(float*)&msg.m_n0C = Glob_820722DC;
    msg.m_b08 = 9;
    msg.m_bStatus = 5;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0x80;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    return 1;
}

// retail 822FAF28 - PROVISIONAL name: when moving/not flagged or the body query succeeds, resets float +0x28, clears +0x34 and queues request 3
void AI_cStateMachine2_QueueRequest3_822FAF28(char* pThis)
{
    if (AI_cBaseActionIF_IsMovingOrNotFlagged_822DF360(pThis) || AI_cBaseActionIF_QueryBody_822FA7C8(pThis))
    {
        *(float*)(pThis + 0x28) = g_f82071FE0;
        *(int*)(pThis + 0x34) = 0;
        *(short*)(pThis + 0x1A) = 3;
    }
}

// retail 822FAFB8 - PROVISIONAL name: 822DEFD0, then accumulates bytes +0x24 and +0x25 into the owner body's stat record (+0x40)
void AI_cStateMachine2_AccumulateStats4_822FAFB8(char* pThis)
{
    sub_822DEFD0(pThis);
    char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    double dVal = (double)*(unsigned char*)(pThis + 0x24);
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    dVal = (double)*(unsigned char*)(pThis + 0x25);
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
}

// retail 822FB2C8 - PROVISIONAL name: on a message whose status byte +0xA is 5, when virtual 0x60 accepts queues request 1, runs virtual 0x1C and clears the status
void AI_cStateMachine2_HandleStatus5_822FB2C8(char* pThis, char* pMsg)
{
    if (*(unsigned char*)(pMsg + 0xA) == 5)
    {
        if (((char(*)(void*))(*(void***)pThis)[0x60 / 4])(pThis) != 0)
        {
            *(short*)(pThis + 0x1A) = 1;
            ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
            pMsg[0xA] = 0;
        }
    }
}

// retail 822FB348 - PROVISIONAL name: for event kind 2, id 0x19: param 2 sets +0x24; param 1 queues request 2 and param -1 request 3 (both run virtual 0x1C); consumes the event
void AI_cStateMachine2_HandleEvent19_822FB348(char* pThis, int* pEvt, int nId, short nParam)
{
    if (*pEvt != 2 || nId != 0x19)
        return;
    int nReq;
    if (nParam == 2)
    {
        pThis[0x24] = 1;
        *pEvt = 0;
        return;
    }
    else if (nParam == 1)
        nReq = 2;
    else if (nParam == -1)
        nReq = 3;
    else
        return;
    *(short*)(pThis + 0x1A) = (short)nReq;
    ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    *pEvt = 0;
}

// retail 822FBDF0 - PROVISIONAL name: 822DEFD0, then accumulates bytes +0x25 and +0x26 into the owner body's stat record (+0x40)
void AI_cStateMachine2_AccumulateStats5_822FBDF0(char* pThis)
{
    sub_822DEFD0(pThis);
    char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    double dVal = (double)*(unsigned char*)(pThis + 0x25);
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    dVal = (double)*(unsigned char*)(pThis + 0x26);
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
}

extern char sub_822FB5D0(char* pThis);   // retail 822FB5D0, declared only
extern bool AI_cStateMachine2_SendKind1Msg_822FE988(char* pThis);

// retail 822FBBC8 - PROVISIONAL name: first call runs 822FB5D0 and sets +0x25; sets owner flag +0x120 bit 5 if already set (ORIGINAL BUG-looking no-op), runs 822FE988 and calls virtual 0x118(3,5,3) on the sub-object at body+0x141C
char AI_cStateMachine2_Activate_822FBBC8(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x25) == 0)
    {
        sub_822FB5D0(pThis);
        pThis[0x25] = 1;
    }
    char* pOwner = *(char**)(pThis + 0x10);
    if ((pOwner[0x120] & 0x20) != 0)
        pOwner[0x120] = pOwner[0x120] | 0x20;
    AI_cStateMachine2_SendKind1Msg_822FE988(pThis);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pSub = *(char**)(pBody + 0x141C);
    if (pSub != 0 && (pSub - 0x20) != 0)
    {
        char* pObj = *(char**)(pBody + 0x141C);
        pObj = pObj ? pObj - 0x20 : 0;
        ((void(*)(void*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 3, 5, 3);
    }
    return 1;
}

#include "ai/cSpatialQuery.h"
extern char sub_822D7B78(char* pOwner, void* pObj, void* pVec);   // retail 822D7B78, declared only

// retail 822FC428 - PROVISIONAL name: picks pending request from the owner's target (+0x1A4): none -> 6; carriable and 822D7B78 accepts (and +0x24 clear) -> 2; else 3
void AI_cStateMachine2_PickRequest_822FC428(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    cGameBase* pTarget = *(cGameBase**)(pOwner + 0x1A4);
    if (pTarget == 0)
    {
        *(short*)(pThis + 0x1A) = 6;
        return;
    }
    char bOk = 0;
    if (reinterpret_cast<cCarryChecker*>(pOwner)->CanCarry(pTarget))
    {
        char* pOwner2 = *(char**)(pThis + 0x10);
        char* pSub = *(char**)(pOwner2 + 0x104) + 0x20;
        char vec[16];
        void* pRet = ((void*(*)(void*, void*))(*(void***)pSub)[0xC / 4])(vec, pSub);
        bOk = sub_822D7B78(pOwner2, pTarget, pRet) != 0;
    }
    if (bOk && *(unsigned char*)(pThis + 0x24) == 0)
        *(short*)(pThis + 0x1A) = 2;
    else
        *(short*)(pThis + 0x1A) = 3;
}

extern void cActionManager_SendMessage_822D67C0(char* pThis, sActionMsg* pMsg, int nKind);
extern const char Glob_82089DA8[];   // retail 82089DA8 (message type)

// retail 822FCC78 - PROVISIONAL name: sends a kind-2 message (status 1, +0xC = 1) to the owner and sets its +0x120 bits 4 and 5; returns 1
char AI_cStateMachine2_SendKind2Msg_822FCC78(char* pThis)
{
    sActionMsg msg;
    msg.m_b0B &= 0x1F;
    msg.m_f14 = Glob_820722DC;
    msg.m_bStatus = 1;
    msg.m_n0C = 1;
    msg.m_pType = Glob_82089DA8;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b10 = 0;
    msg.m_b08 = 2;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
    char* pOwner = *(char**)(pThis + 0x10);
    pOwner[0x120] = pOwner[0x120] | 0x10;
    pOwner = *(char**)(pThis + 0x10);
    pOwner[0x120] = pOwner[0x120] | 0x20;
    return 1;
}

// retail 822FCD20 - PROVISIONAL name: sends the same kind-2 message as SendKind2Msg_822FCC78 without touching the owner's +0x120 bits; returns 1
char AI_cStateMachine2_SendKind2MsgOnly_822FCD20(char* pThis)
{
    sActionMsg msg;
    msg.m_b0B &= 0x1F;
    msg.m_f14 = Glob_820722DC;
    msg.m_bStatus = 1;
    msg.m_n0C = 1;
    msg.m_pType = Glob_82089DA8;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b10 = 0;
    msg.m_b08 = 2;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
    return 1;
}

extern void sub_822FD4A0(char* pThis, int nArg);   // retail 822FD4A0, declared only

// retail 822FD338 - PROVISIONAL name: on a message with status 6 or 0xB, when virtual 0x60 accepts the +4 value runs 822FD4A0 with it and clears the status
void AI_cStateMachine2_HandleStatus6B_822FD338(char* pThis, char* pMsg)
{
    unsigned char bStatus = *(unsigned char*)(pMsg + 0xA);
    if (bStatus == 6 || bStatus == 0xB)
    {
        if (((char(*)(void*, int))(*(void***)pThis)[0x60 / 4])(pThis, *(int*)(pMsg + 4)) != 0)
        {
            sub_822FD4A0(pThis, *(int*)(pMsg + 4));
            pMsg[0xA] = 0;
        }
    }
}

// retail 822FD3B8 - PROVISIONAL name: with flag 0x40000000 set, for event kind 2 id 0x11: param 2 sets +0x24, param 0 queues request 3, param -1 request 4 (both run virtual 0x1C); consumes the event
void AI_cStateMachine2_HandleEvent11_822FD3B8(char* pThis, int* pEvt, int nId, short nParam)
{
    if (((*(unsigned*)(pThis + 0x20) >> 30) & 1) == 0)
        return;
    if (*pEvt != 2 || nId != 0x11)
        return;
    int nReq;
    if (nParam == 2)
    {
        pThis[0x24] = 1;
        *pEvt = 0;
        return;
    }
    else if (nParam == 0)
        nReq = 3;
    else if (nParam == -1)
        nReq = 4;
    else
        return;
    *(short*)(pThis + 0x1A) = (short)nReq;
    ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    *pEvt = 0;
}

extern void sub_822B8DF0(void* pBody, int nA, int nB);   // retail 822B8DF0, declared only

// retail 822FDF10 - PROVISIONAL name: when +0x30 is set and the body's byte +0x234D has bit 7 clear, calls 822B8DF0(body, 0, +0x30 == 1) and clears +0x30
void AI_cStateMachine2_ClearPending30_822FDF10(char* pThis)
{
    int nVal = *(int*)(pThis + 0x30);
    if (nVal == 0)
        return;
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x234D) & 0x80) != 0)
        return;
    sub_822B8DF0(*(void**)(pOwner + 0x104), 0, nVal == 1 ? 1 : 0);
    *(int*)(pThis + 0x30) = 0;
}

extern const char Glob_8208B0FC[];   // retail 8208B0FC (message type)

// retail 822FE988 - PROVISIONAL name: dispatches a kind-1 message (status 1) to the owner; true when the handlers cleared the status
bool AI_cStateMachine2_SendKind1Msg_822FE988(char* pThis)
{
    sActionMsg msg;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_pType = Glob_8208B0FC;
    msg.m_b08 = 1;
    msg.m_bStatus = 1;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    return msg.m_bStatus == 0;
}

// retail 822FEE40 - PROVISIONAL name: on a message whose +0xC is 1, when virtual 0x60 accepts queues request 1, runs virtual 0x1C and clears +0xC and the status
void AI_cStateMachine2_HandleMsgC1_822FEE40(char* pThis, char* pMsg)
{
    if (*(int*)(pMsg + 0xC) == 1)
    {
        if (((char(*)(void*))(*(void***)pThis)[0x60 / 4])(pThis) != 0)
        {
            *(short*)(pThis + 0x1A) = 1;
            ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
            *(int*)(pMsg + 0xC) = 0;
            pMsg[0xA] = 0;
        }
    }
}

// retail 822FEEC8 - PROVISIONAL name: for event kind 2 id 0x1A: param 6 / 8 set / clear byte +0x16A, param 2 sets +0x169, param -1 clears +0x16A and queues request 2 (runs virtual 0x1C); always consumes the event
void AI_cStateMachine2_HandleEvent1A_822FEEC8(char* pThis, int* pEvt, int nId, short nParam)
{
    if (*pEvt != 2 || nId != 0x1A)
        return;
    if (nParam == 6)
        pThis[0x16A] = 1;
    else if (nParam == 8)
        pThis[0x16A] = 0;
    else if (nParam == 2)
        pThis[0x169] = 1;
    else if (nParam == -1)
    {
        pThis[0x16A] = 0;
        *(short*)(pThis + 0x1A) = 2;
        ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    }
    *pEvt = 0;
}

extern char Glob_82E52A69[];   // retail 82E52A69 (state marker)
extern void sub_822FFC88(void* pThis);   // retail 822FFC88, declared only (state handler)

// retail 822FF770 - PROVISIONAL name: activates the owner's states and switches to the 82E52A69 state with state-B 0x1A; returns 1
char AI_cStateMachine2_EnterStateB1A_822FF770(char* pThis)
{
    sub_822DB8B8(*(void**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A69)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A69;
        *(void**)(pThis + 8) = (void*)sub_822FFC88;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49F] = 0x1A;
        *(unsigned short*)(pChar + 0x116) = nVal;
    }
    return 1;
}

extern char Glob_82E52A6F[];   // retail 82E52A6F (state marker)
extern void sub_82302808(void* pThis);   // retail 82302808, declared only (state handler)

// retail 823007B8 - PROVISIONAL name: switches to the 82E52A6F state and begins owner state 0x97; returns 1
char AI_cStateMachine2_EnterState97_823007B8(char* pThis)
{
    if (*(char**)(pThis + 4) != Glob_82E52A6F)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A6F;
        *(void**)(pThis + 8) = (void*)sub_82302808;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = (char)0x97;
        *(unsigned short*)(pChar + 0x114) = nVal;
    }
    return 1;
}

extern void sub_82301E88(char* pThis);   // retail 82301E88, declared only
extern void sub_82301B10(char* pThis, float fDt, int nFlag);   // retail 82301B10, declared only
extern float g_f82071E28;   // retail 82071E28

// retail 82302588 - PROVISIONAL name: per-frame update: 82301E88 when +0x180 is set and counter +0x38 < 0x14, then 82301B10(dt, 1); with +0x17F set and no input, queues request 8 when body float +0x530 > threshold
void AI_cStateMachine2_Update_82302588(char* pThis, float fDt)
{
    if (*(unsigned char*)(pThis + 0x180) != 0 && *(unsigned*)(pThis + 0x38) < 0x14)
        sub_82301E88(pThis);
    sub_82301B10(pThis, fDt, 1);
    if (*(unsigned char*)(pThis + 0x17F) != 0)
    {
        if (!AI_cBaseActionIF_HasInput_822DF3F0(pThis))
        {
            char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            if (!(*(float*)(pBody + 0x530) > g_f82071E28))
                return;
        }
        *(short*)(pThis + 0x1A) = 8;
    }
}

// retail 82302640 - PROVISIONAL name: identical to Update_82302588 but calls 82301B10 with flag 2
void AI_cStateMachine2_Update2_82302640(char* pThis, float fDt)
{
    if (*(unsigned char*)(pThis + 0x180) != 0 && *(unsigned*)(pThis + 0x38) < 0x14)
        sub_82301E88(pThis);
    sub_82301B10(pThis, fDt, 2);
    if (*(unsigned char*)(pThis + 0x17F) != 0)
    {
        if (!AI_cBaseActionIF_HasInput_822DF3F0(pThis))
        {
            char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            if (!(*(float*)(pBody + 0x530) > g_f82071E28))
                return;
        }
        *(short*)(pThis + 0x1A) = 8;
    }
}

// retail 823026F8 - PROVISIONAL name: like Update_82302588 with flag 3; then queues request 8 when +0x17F is set, and always clears +0x17D
void AI_cStateMachine2_Update3_823026F8(char* pThis, float fDt)
{
    if (*(unsigned char*)(pThis + 0x180) != 0 && *(unsigned*)(pThis + 0x38) < 0x14)
        sub_82301E88(pThis);
    sub_82301B10(pThis, fDt, 3);
    if (*(unsigned char*)(pThis + 0x17F) != 0)
        *(short*)(pThis + 0x1A) = 8;
    pThis[0x17D] = 0;
}

// retail 82302780 - PROVISIONAL name: identical to Update3_823026F8 but calls 82301B10 with flag 4
void AI_cStateMachine2_Update4_82302780(char* pThis, float fDt)
{
    if (*(unsigned char*)(pThis + 0x180) != 0 && *(unsigned*)(pThis + 0x38) < 0x14)
        sub_82301E88(pThis);
    sub_82301B10(pThis, fDt, 4);
    if (*(unsigned char*)(pThis + 0x17F) != 0)
        *(short*)(pThis + 0x1A) = 8;
    pThis[0x17D] = 0;
}

extern void sub_82303D28(char* pThis);   // retail 82303D28, declared only

// retail 823030D8 - PROVISIONAL name: for a message whose +0xC is 1 or 2 (2 also stores 2 at +0x2C) runs 82303D28 and clears the status
void AI_cStateMachine2_HandleMsgC12_823030D8(char* pThis, char* pMsg)
{
    int nVal = *(int*)(pMsg + 0xC);
    if (nVal != 1)
    {
        if (nVal != 2)
            return;
        *(int*)(pThis + 0x2C) = nVal;
    }
    sub_82303D28(pThis);
    pMsg[0xA] = 0;
}

extern const char Glob_82089DC0[];   // retail 82089DC0 (message type)

// retail 82304CE0 - PROVISIONAL name: sends a kind-6 message (status 1, +0xC = 10 or 11 from bFlag) to the owner with send-kind 0x11
void AI_cStateMachine2_SendKind6Msg_82304CE0(char* pThis, unsigned char bFlag)
{
    sActionMsg msg;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0x80;
    msg.m_pType = Glob_82089DC0;
    msg.m_b08 = 6;
    msg.m_bStatus = 1;
    msg.m_n0C = (bFlag != 0) + 10;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 0x11);
}

// retail 82304D60 - PROVISIONAL name: sends a kind-6 message (status 1, +0xC = 5) to the owner with send-kind 0x12
void AI_cStateMachine2_SendKind6Msg5_82304D60(char* pThis)
{
    sActionMsg msg;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_pType = Glob_82089DC0;
    msg.m_bStatus = 1;
    msg.m_b08 = 6;
    msg.m_n0C = 5;
    msg.m_b0B &= 0x1F;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 0x12);
}

// retail 82304DC8 - PROVISIONAL name: sends a kind-6 message (status 1, +0xC = 6) to the owner with send-kind 0x12
void AI_cStateMachine2_SendKind6Msg6_82304DC8(char* pThis)
{
    sActionMsg msg;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_pType = Glob_82089DC0;
    msg.m_bStatus = 1;
    msg.m_b08 = 6;
    msg.m_n0C = 6;
    msg.m_b0B &= 0x1F;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 0x12);
}

extern float g_f82072F70;   // retail 82072F70 (clamp upper bound)

// retail 82304E30 - PROVISIONAL name: stores +0x44 divided by the negated body virtual 0x350 value, clamped to [820709BC, 82072F70], at +0x70 and begins owner state 0x5C
void AI_cStateMachine2_EnterState5C_82304E30(char* pThis)
{
    float fNum = *(float*)(pThis + 0x44);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fDen = -((float(*)(void*))(*(void***)pBody)[0x350 / 4])(pBody);
    float fHi = g_f82072F70;
    float fLo = g_f820709BC;
    float fVal = fNum / fDen;
    float fRes;
    if (fVal > fHi)
        fRes = fHi;
    else if (fVal < fLo)
        fRes = fLo;
    else
        fRes = fVal;
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    char* pChar = *(char**)(pThis + 0x10);
    *(float*)(pThis + 0x70) = fRes;
    pChar[0x49E] = 0x5C;
    *(unsigned short*)(pChar + 0x114) = nVal;
}

extern unsigned int g_nUnknown8307107C;   // retail 8307107C (game time)
extern unsigned int sub_822C8BC8(int nArg);   // retail 822C8BC8, declared only

// retail 823051C8 - PROVISIONAL name: when the body's byte +0x234D has bit 7 set, stores game time + 822C8BC8(body+0x4D4) at owner +0x128
void AI_cStateMachine2_UpdateTimer_823051C8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pBody = *(char**)(pOwner + 0x104);
    if ((*(unsigned char*)(pBody + 0x234D) & 0x80) != 0)
    {
        unsigned int nAdd = sub_822C8BC8(*(int*)(pBody + 0x4D4));
        *(unsigned int*)(*(char**)(pThis + 0x10) + 0x128) = g_nUnknown8307107C + nAdd;
    }
}

extern float g_f82071F00;   // retail 82071F00
extern void sub_823075C8(char* pThis, float* pVec, float fA, float fB);   // retail 823075C8, declared only

// retail 82307558 - PROVISIONAL name: runs 823075C8 on a copy of the vector at pObj+0x30 with the constants 820709BC / 82071F00 and writes x, y, z back
void AI_cStateMachine2_AdjustVector_82307558(char* pThis, char* pObj)
{
    float v[4];
    float* pSrc = (float*)(pObj + 0x30);
    v[0] = pSrc[0];
    v[1] = pSrc[1];
    v[2] = pSrc[2];
    v[3] = pSrc[3];
    sub_823075C8(pThis, v, g_f820709BC, g_f82071F00);
    pSrc[0] = v[0];
    pSrc[1] = v[1];
    pSrc[2] = v[2];
}

// retail 823087C0 - PROVISIONAL name: 822DEFD0, then accumulates the int at +0x28 into the owner body's stat record (+0x40)
void AI_cStateMachine2_AccumulateStats6_823087C0(char* pThis)
{
    sub_822DEFD0(pThis);
    char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    double dVal = (double)*(int*)(pThis + 0x28);
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
}

// retail 82309D30 - PROVISIONAL name: like AccumulateStats6 but for the int at +0x2C
void AI_cStateMachine2_AccumulateStats7_82309D30(char* pThis)
{
    sub_822DEFD0(pThis);
    char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    double dVal = (double)*(int*)(pThis + 0x2C);
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
}

// retail 823085E0 - PROVISIONAL name: calls virtual 0x118(5,0x13,1) on the sub-object at body+0x141C (when set), begins owner state 0x71 and sets owner +0x120 bit 5
void AI_cStateMachine2_EnterState71_823085E0(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pSub = *(char**)(pBody + 0x141C);
    if (pSub != 0 && (pSub - 0x20) != 0)
    {
        char* pObj = *(char**)(pBody + 0x141C);
        pObj = pObj ? pObj - 0x20 : 0;
        ((void(*)(void*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 5, 0x13, 1);
    }
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    char* pChar = *(char**)(pThis + 0x10);
    *(unsigned short*)(pChar + 0x114) = nVal;
    pChar[0x49E] = 0x71;
    pChar = *(char**)(pThis + 0x10);
    pChar[0x120] = pChar[0x120] | 0x20;
}

extern float sub_822A25E8(void* pBody);   // retail 822A25E8, declared only

// retail 823096B8 - PROVISIONAL name: begins owner state 0x0A; sets +0x2D from the body's bytes +0x232C bit 2 / +0x107D and +0x28 to 1 or 2 by comparing 822A25E8(body) with the 82BAE734[4] threshold
void AI_cStateMachine2_EnterState0A_823096B8(char* pThis)
{
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    char* pChar = *(char**)(pThis + 0x10);
    pChar[0x49E] = 0x0A;
    *(unsigned short*)(pChar + 0x114) = nVal;
    pChar = *(char**)(pThis + 0x10);
    char* pBody = *(char**)(pChar + 0x104);
    char bVal;
    if ((*(unsigned char*)(pBody + 0x232C) & 4) != 0 || *(unsigned char*)(pBody + 0x107D) == 0)
        bVal = 0;
    else
        bVal = 1;
    pThis[0x2D] = bVal;
    float f = sub_822A25E8(*(void**)(pChar + 0x104));
    *(int*)(pThis + 0x28) = (f < g_afUnknown82BAE734[4]) ? 1 : 2;
}

// retail 8230B670 - PROVISIONAL name: dispatches a kind-8 message (sub 5, status 0xB) to the owner; returns 1
char AI_cStateMachine2_SendKind8Msg5_8230B670(char* pThis)
{
    sActionMsg msg;
    msg.m_n04 = 0;
    msg.m_b10 = 0;
    msg.m_b0B &= 0x1F;
    *(float*)&msg.m_n0C = Glob_820722DC;
    msg.m_pType = Glob_82089DF0;
    msg.m_b08 = 8;
    msg.m_b09 = 5;
    msg.m_bStatus = 0xB;
    msg.m_b0B |= 0x40;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    return 1;
}

extern char Glob_82E52A96[];   // retail 82E52A96 (state marker)

// retail 8230B6E8 - PROVISIONAL name: while in the 82E52A96 state, adds dt to float +0x28 unless the object at body+0x1420 reports true (virtual 0x0C), in which case +0x28 becomes the 82BAE734[4] constant
void AI_cStateMachine2_UpdateTimer2_8230B6E8(char* pThis, float fDt)
{
    if (*(char**)(pThis + 4) == Glob_82E52A96)
    {
        void* pObj = *(void**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x1420);
        float fNew;
        if (((char(*)(void*))(*(void***)pObj)[0xC / 4])(pObj) == 0)
            fNew = *(float*)(pThis + 0x28) + fDt;
        else
            fNew = g_afUnknown82BAE734[4];
        *(float*)(pThis + 0x28) = fNew;
    }
}

extern const char Glob_82089DD8[];   // retail 82089DD8 (message type)

// retail 8230B888 - PROVISIONAL name: sends a kind-0xE message (status 1, +0xC = 2) to the owner with send-kind 0x14; true when the handlers cleared the status
bool AI_cStateMachine2_SendKindEMsg_8230B888(char* pThis)
{
    sActionMsg msg;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0x80;
    msg.m_pType = Glob_82089DD8;
    msg.m_bStatus = 1;
    msg.m_b08 = 0xE;
    msg.m_n0C = 2;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 0x14);
    return msg.m_bStatus == 0;
}

// retail 8230BE10 - PROVISIONAL name: when flag 0x40000000 is set and owner +0x120 bit 4 is set, runs virtual 0x70; then ClearOrReset
void AI_cStateMachine2_Finish2_8230BE10(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 30) & 1) && (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x10) == 0x10)
        ((void(*)(void*))(*(void***)pThis)[0x70 / 4])(pThis);
    AI_cStateMachine2_ClearOrReset_822DF0F8((int*)pThis);
}

// retail 8230C110 - PROVISIONAL name: dispatches a kind-8 message (sub 3, status 2) to the owner with +0xB bit 7 set and bit 6 from nFlag; true when the handlers cleared the status
bool AI_cStateMachine2_SendKind8Msg3_8230C110(char* pThis, int nFlag)
{
    sActionMsg msg;
    unsigned char bHi = (unsigned char)(0x80 | ((nFlag << 6) & 0x40));
    *(float*)&msg.m_n0C = Glob_820722DC;
    msg.m_b0B = bHi | (msg.m_b0B & 0x1F);
    msg.m_pType = Glob_82089DF0;
    msg.m_n04 = 0;
    msg.m_b10 = 0;
    msg.m_b08 = 8;
    msg.m_b09 = 3;
    msg.m_bStatus = 2;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    return msg.m_bStatus == 0;
}

// retail 8230C1A0 - PROVISIONAL name: dispatches a kind-8 message (sub 4, status 4) to the owner with +0xB bit 7 set; true when the handlers cleared the status
bool AI_cStateMachine2_SendKind8Msg4_8230C1A0(char* pThis)
{
    sActionMsg msg;
    msg.m_n04 = 0;
    msg.m_b10 = 0;
    msg.m_b0B &= 0x1F;
    *(float*)&msg.m_n0C = Glob_820722DC;
    msg.m_pType = Glob_82089DF0;
    msg.m_b08 = 8;
    msg.m_b09 = 4;
    msg.m_bStatus = 4;
    msg.m_b0B |= 0x80;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    return msg.m_bStatus == 0;
}

// retail 8230C220 - PROVISIONAL name: for each of the owner's two objects at +0x470 / +0x474 (when set) calls virtual 0x424(2) and stores (obj+0x4B0 == 3) into owner byte +0x120 bit 7 / bit 6
void AI_cStateMachine2_SyncHandFlags_8230C220(char* pThis)
{
    char* pA = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x474);
    if (pA != 0)
    {
        ((void(*)(void*, int))(*(void***)pA)[0x424 / 4])(pA, 2);
        unsigned char bFlag = (*(int*)(pA + 0x4B0) == 3);
        char* pOwner = *(char**)(pThis + 0x10);
        pOwner[0x120] = (pOwner[0x120] & 0x7F) | (bFlag << 7);
    }
    if (pB != 0)
    {
        ((void(*)(void*, int))(*(void***)pB)[0x424 / 4])(pB, 2);
        unsigned char bFlag = (*(int*)(pB + 0x4B0) == 3);
        char* pOwner = *(char**)(pThis + 0x10);
        pOwner[0x120] = (pOwner[0x120] & 0xBF) | (bFlag << 6);
    }
}

// retail 8230C890 - PROVISIONAL name: runs virtual 0x60 then clears owner +0x120 bits 4 and 5
void AI_cStateMachine2_ClearOwnerBits_8230C890(char* pThis)
{
    ((void(*)(void*))(*(void***)pThis)[0x60 / 4])(pThis);
    char* pOwner = *(char**)(pThis + 0x10);
    pOwner[0x120] = pOwner[0x120] & 0xEF;
    pOwner = *(char**)(pThis + 0x10);
    pOwner[0x120] = pOwner[0x120] & 0xDF;
}

// retail 8230C800 - PROVISIONAL name: on a message with status 1, when virtual 0x80(msg+0x10, 0) accepts or msg byte +0xB bit 6 is set, runs virtual 0x78 and clears the status
void AI_cStateMachine2_HandleStatus1_8230C800(char* pThis, char* pMsg)
{
    if (*(unsigned char*)(pMsg + 0xA) == 1)
    {
        if (((char(*)(void*, int, int))(*(void***)pThis)[0x80 / 4])(pThis, *(unsigned char*)(pMsg + 0x10), 0) != 0
            || (*(unsigned char*)(pMsg + 0xB) & 0x40) != 0)
        {
            ((void(*)(void*))(*(void***)pThis)[0x78 / 4])(pThis);
            pMsg[0xA] = 0;
        }
    }
}

// retail 8230CAC8 - PROVISIONAL name: true when the flag at +0x2C is set, the owner has bits 0x20/0x40 in +0x49B/+0x49C and virtual 0xC of the body object at +0x1420 returns nonzero
bool AI_cStateMachine2_QueryBodyVirtual_8230CAC8(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x2C) != 0)
    {
        char* pChar = *(char**)(pThis + 0x10);
        if ((*(unsigned char*)(pChar + 0x49B) & 0x20) != 0 && (*(unsigned char*)(pChar + 0x49C) & 0x40) != 0)
        {
            char* pBody = *(char**)(pChar + 0x104);
            void* pObj = *(void**)(pBody + 0x1420);
            return ((unsigned char(*)(void*))(*(void***)pObj)[0xC / 4])(pObj) != 0;
        }
    }
    return false;
}

// retail 8230CFF0 - PROVISIONAL name: calls virtual 0x118(2, 0xE, 3) on the secondary-base object stored at body+0x141C (adjusted by -0x20); always returns 1
int AI_cStateMachine2_NotifyBodyObject_8230CFF0(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    int nObj = *(int*)(pBody + 0x141C);
    if (nObj != 0 && nObj - 0x20 != 0)
    {
        void* pObj = (void*)(nObj != 0 ? nObj - 0x20 : 0);
        ((void(*)(void*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 2, 0xE, 3);
    }
    return 1;
}

// retail 8230D088 - PROVISIONAL name: accumulates the short at +0x28 and the byte at +0x24 into the body stat block, then runs the common helper
void AI_cStateMachine2_AccumulateStats8_8230D088(char* pThis)
{
    double dVal = (double)*(unsigned short*)(pThis + 0x28);
    char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    double dVal2 = (double)*(unsigned char*)(pThis + 0x24);
    pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal2 + *(double*)(pStat + 0x38);
    sub_822DEFD0(pThis);
}

#include "gameobjectmanager/cNonGameBase.h"
extern int sub_823577A0(void* pObj);

// retail 8230DDA8 - PROVISIONAL name: clears the shorts at +0x28/+0x2A, releases the owner's held object at owner+0x1AC (virtual 0x21C when the check at owner+0x1C0 fails, then SetOwner(0)) and clears the byte +0x24, pending short +0x1A and callback +0x1C
void AI_cStateMachine2_ReleaseHeld_8230DDA8(char* pThis)
{
    *(short*)(pThis + 0x2A) = 0;
    char* pFlags = *(char**)(pThis + 0x10) + 0x120;
    *(short*)(pThis + 0x28) = 0;
    char* pHeld = *(char**)(pFlags + 0x8C);
    if (pHeld != 0)
    {
        if ((unsigned char)sub_823577A0(pFlags + 0xA0) == 0)
        {
            void* pObj = *(void**)(pFlags + 0x8C);
            ((void(*)(void*, int))(*(void***)pObj)[0x21C / 4])(pObj, 0);
            reinterpret_cast<cNonGameBase*>(*(void**)(pFlags + 0x8C))->SetOwner(0);
        }
        *(int*)(pFlags + 0x8C) = 0;
    }
    *(unsigned char*)(pThis + 0x24) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 8230E2C0 - PROVISIONAL name: on a message with status 4, when virtual 0x54(1) accepts, runs virtual 0x78 with msg byte +0xB bit 5 and clears the status
void AI_cStateMachine2_HandleStatus4_8230E2C0(char* pThis, char* pMsg)
{
    if (*(unsigned char*)(pMsg + 0xA) == 4)
    {
        if ((unsigned char)((char(*)(void*, int))(*(void***)pThis)[0x54 / 4])(pThis, 1) != 0)
        {
            ((void(*)(void*, int))(*(void***)pThis)[0x78 / 4])(pThis, (*(unsigned char*)(pMsg + 0xB) >> 5) & 1);
            pMsg[0xA] = 0;
        }
    }
}

// retail 8230E458 - PROVISIONAL name: with a zero arg and owner +0x495 bit 6 clear, queues request 3 (flag +0x29) and calls virtual 0x1C; otherwise calls virtuals 0x7C, 0x80, 0x84
void AI_cStateMachine2_Request3OrFinish_8230E458(char* pThis, unsigned char bArg)
{
    void** pVtbl = *(void***)pThis;
    if (bArg == 0 && (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x495) & 0x40) == 0)
    {
        *(short*)(pThis + 0x1A) = 3;
        *(unsigned char*)(pThis + 0x29) = 1;
        ((void(*)(void*))pVtbl[0x1C / 4])(pThis);
    }
    else
    {
        ((void(*)(void*))pVtbl[0x7C / 4])(pThis);
        ((void(*)(void*))(*(void***)pThis)[0x80 / 4])(pThis);
        ((void(*)(void*))(*(void***)pThis)[0x84 / 4])(pThis);
    }
}

// retail 82310B20 - PROVISIONAL name: runs the common helper, then accumulates the byte at +0x24 into the body stat block
void AI_cStateMachine2_AccumulateStats9_82310B20(char* pThis)
{
    sub_822DEFD0(pThis);
    char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    double dVal = (double)*(unsigned char*)(pThis + 0x24);
    *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
}

extern char Glob_82E52AA3[];   // retail 82E52AA3 (state marker)

// retail 82310F20 - PROVISIONAL name: begin state 0x18 on the owning character and switch the state machine to the 82E52AA3 state
char AI_cStateMachine2_EnterState18_82310F20(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
    {
        sub_822DB7E8(*(void**)(pThis + 0x10));
    }
    pThis[0x24] = 0;
    if (*(char**)(pThis + 4) != Glob_82E52AA3)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA3;
        *(void**)(pThis + 8) = (void*)sub_82311448;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x18;
        *(unsigned short*)(pChar + 0x114) = nVal;
    }
    return 1;
}

extern char Glob_82E52AA4[];   // retail 82E52AA4 (state marker)
extern void sub_82311498();    // retail 82311498 (state handler)

// retail 82310FC8 - PROVISIONAL name: begin state 0x1B on the owning character and switch the state machine to the 82E52AA4 state
char AI_cStateMachine2_EnterState1B_82310FC8(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
    {
        sub_822DB7E8(*(void**)(pThis + 0x10));
    }
    pThis[0x24] = 0;
    if (*(char**)(pThis + 4) != Glob_82E52AA4)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA4;
        *(void**)(pThis + 8) = (void*)sub_82311498;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x1B;
        *(unsigned short*)(pChar + 0x114) = nVal;
    }
    return 1;
}

// retail 823119F8 - PROVISIONAL name: picks pending request 2 when there is no input, or 3 when the body float at +0x530 is below the limit at (body+0x4D0)+0x128
void AI_cStateMachine2_PickRequest2_823119F8(char* pThis)
{
    if (!AI_cBaseActionIF_HasInput_822DF3F0(pThis))
    {
        *(short*)(pThis + 0x1A) = 2;
    }
    else
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        float fLimit = *(float*)(*(char**)(pBody + 0x4D0) + 0x128);
        if (*(float*)(pBody + 0x530) < fLimit)
        {
            *(short*)(pThis + 0x1A) = 3;
        }
    }
}

// retail 822DF1F8 - PROVISIONAL name: input gate; true when 822DEE38 holds and the owner is not flagged (+0x20 bit 0x40000000), with the mode at +0x14 (3/4) additionally requiring owner bits +0x49D 0x80 / +0x49C 0x01
char AI_cBaseActionIF_CanTrigger_822DF1F8(char* pThis, unsigned char bArg)
{
    char bResult = 0;
    if (sub_822DEE38(pThis) != 0 && ((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
    {
        bResult = 1;
    }
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char b496 = *(unsigned char*)(pOwner + 0x496);
    bool bBlocked = (b496 & 2) != 0 || (*(unsigned char*)(pOwner + 0x497) & 0x80) != 0 || (b496 & 0x10) != 0;
    if (bBlocked && bArg != 0)
    {
        bResult = 0;
    }
    int nMode = *(int*)(pThis + 0x14);
    if (nMode == 3)
    {
        if ((*(unsigned char*)(pOwner + 0x49D) & 0x80) == 0)
            return 0;
    }
    else if (nMode == 4)
    {
        if ((*(unsigned char*)(pOwner + 0x49C) & 1) == 0)
            return 0;
    }
    return bResult;
}

// retail 822E1850 - PROVISIONAL name: handles event ids 0x14..0x17 (two 822E1A28 variants, a body-flag trigger and 822E1D20) and clears the event type
void AI_cStateMachine2_HandleEvent14_822E1850(char* pThis, int* pEvent, int nCode, short nId)
{
    if (*pEvent != 0)
    {
        switch (nId)
        {
        case 0x14:
            sub_822E1A28(pThis, 1, 0);
            break;
        case 0x15:
            sub_822E1A28(pThis, 1, 1);
            break;
        case 0x16:
        {
            char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            if (*(int*)(pBody + 0x934) != 0)
                sub_822BA470(pBody);
            break;
        }
        case 0x17:
            sub_822E1D20(pThis);
            break;
        default:
            return;
        }
        *pEvent = 0;
    }
}

extern char sub_822CB7F0(char* pObj);                         // retail 822CB7F0, declared only
extern void sub_822A8FA0(char* pObj, int nArg1, int nArg2);   // retail 822A8FA0, declared only
extern void sub_822CB9A0(char* pObj, void* pOut, int nArg);   // retail 822CB9A0, declared only

// retail 822E1D20 - PROVISIONAL name: when the body's linked object (+0x934) has flag +0x524 set and +0x525 clear, picks owner +0x125 (3 or 4 from 822CB7F0), triggers 822A8FA0 on body+0x540, marks the object (+0x52D), runs 822CB9A0 and stores g_fGenChar82D7AF4C at +0x8B8
void AI_cStateMachine2_StartLinked_822E1D20(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pObj = *(char**)(*(char**)(pOwner + 0x104) + 0x934);
    if (pObj != 0 && *(unsigned char*)(pObj + 0x524) != 0 && *(unsigned char*)(pObj + 0x525) == 0)
    {
        pOwner[0x125] = sub_822CB7F0(pObj) != 0 ? 3 : 4;
        sub_822A8FA0(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x540, 1, 0);
        char aBuf[0x20];
        *(unsigned char*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x934) + 0x52D) = 1;
        sub_822CB9A0(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x934), aBuf, 1);
        *(float*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x934) + 0x8B8) = g_fGenChar82D7AF4C;
    }
}

extern char Glob_82E52A3D[];   // retail 82E52A3D (state marker)
extern char Glob_82E52A3E[];   // retail 82E52A3E (state marker)
extern char Glob_82E52A42[];   // retail 82E52A42 (state marker)

// retail 822E5F30 - PROVISIONAL name: when the machine is in the 82E52A3D/82E52A3E states, begin state 0x92 on the owner, switch to the 82E52A42 state and run 822E6768
char AI_cStateMachine2_EnterState92_822E5F30(char* pThis)
{
    char* pMarker = *(char**)(pThis + 4);
    if (pMarker == Glob_82E52A3E || pMarker == Glob_82E52A3D)
    {
        if (pMarker != Glob_82E52A42)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nVal = *(unsigned short*)(pThis + 0x18);
            char* pChar = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A42;
            *(void**)(pThis + 8) = (void*)sub_82299000;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            pChar[0x49E] = (char)0x92;
            *(unsigned short*)(pChar + 0x114) = nVal;
            sub_822E6768(pThis);
        }
    }
    return 1;
}

extern char Glob_82E52A2F[];   // retail 82E52A2F (state marker)
extern char Glob_82E52A32[];   // retail 82E52A32 (state marker)
extern char Glob_82E52A33[];   // retail 82E52A33 (state marker)
extern int sub_824DA028(void* pBody, int nSeat);   // retail 824DA028
extern void sub_824D9F20(void* pObj, int nArg, float fVal);   // retail 824D9F20, declared only

// retail 822E7068 - PROVISIONAL name: forwards the owner's linked object (+0x19C) and byte +0x12E to 824D9F20 with a float picked from the current state marker (82E52A2F/A32/A33; A33 first remaps the byte through 824DA028)
void AI_cStateMachine2_UpdateLinked_822E7068(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    void* pObj = *(void**)(pOwner + 0x19C);
    if (pObj != 0)
    {
        char* pMarker = *(char**)(pThis + 4);
        unsigned char bVal = *(unsigned char*)(pOwner + 0x12E);
        float fVal = g_f820709BC;
        if (pMarker == Glob_82E52A2F)
        {
            fVal = *(float*)&g_nGenChar82D7AF60;
        }
        else if (pMarker == Glob_82E52A32)
        {
            fVal = *(float*)&g_nGenChar82D7AF5C;
        }
        else if (pMarker == Glob_82E52A33)
        {
            fVal = *(float*)&g_nGenChar82D7AF5C;
            bVal = (unsigned char)sub_824DA028(pObj, bVal);
        }
        sub_824D9F20(pObj, bVal, fVal);
    }
}

// retail 822E7768 - PROVISIONAL name: applies the owner object, calls virtual 0x5C(obj +0x19C, 0x2C, byte +0x12E), then virtual 0x118(4,0x11,3) on the sub-object at body+0x141C, sets owner +0x121 bit 2 and flag +0x5E
void AI_cStateMachine2_ApplyAndNotify_822E7768(char* pThis)
{
    AI_cStateMachine2_ApplyOwnerObject_822E6FE0(pThis);
    char* pOwner = *(char**)(pThis + 0x10);
    ((void(*)(void*, void*, int, int))(*(void***)pThis)[0x5C / 4])(pThis, *(void**)(pOwner + 0x19C), 0x2C, *(unsigned char*)(pOwner + 0x12E));
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pSub = *(char**)(pBody + 0x141C);
    if (pSub != 0 && (pSub - 0x20) != 0)
    {
        char* pObj = *(char**)(pBody + 0x141C);
        pObj = pObj ? pObj - 0x20 : 0;
        ((void(*)(void*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 4, 0x11, 3);
    }
    char* pChar = *(char**)(pThis + 0x10);
    *(unsigned char*)(pChar + 0x121) |= 4;
    *(unsigned char*)(pThis + 0x5E) = 1;
}

extern void sub_822A8BC8(void* pObj, int nArg);               // retail 822A8BC8, declared only
extern void sub_8213E580(void* p);                            // retail 8213E580
extern void sub_824DFB30(void* pSlot, void* pTarget);         // retail 824DFB30

// retail 822E7820 - PROVISIONAL name: sets flag +0x5A and owner +0x121 bit 4, resets body+0x540 and body+0x1360, then hands the seat occupant (linked object +0x19C, seat byte +0x12E) and the sub-object at body+0x141C to 824DFB30; sets flag +0x59
void AI_cStateMachine2_ResetAndAttach_822E7820(char* pThis)
{
    pThis[0x5A] = 1;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) |= 0x10;
    sub_822A8BC8(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x540, 1);
    sub_8213E580(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x1360);
    char* pOwner = *(char**)(pThis + 0x10);
    char* pLinked = *(char**)(pOwner + 0x19C);
    void* pOcc = 0;
    if (pLinked != 0)
    {
        int nSeat = *(unsigned char*)(pOwner + 0x12E);
        int nCount = (*(int*)(pLinked + 0xC30) - (int)(pLinked + 0xC30) - 0x10) >> 2;
        if (nCount > nSeat)
            pOcc = *(void**)(pLinked + 0xC40 + nSeat * 4);
    }
    int nSub = *(int*)(*(char**)(pOwner + 0x104) + 0x141C);
    sub_824DFB30(pOcc, nSub != 0 ? (void*)(nSub - 0x20) : 0);
    pThis[0x59] = 1;
}

// retail 822E97C8 - PROVISIONAL name: runs the common helper, then accumulates bits 7, 6 and 5 of the byte at +0x24 into the body stat block
void AI_cStateMachine2_AccumulateStats10_822E97C8(char* pThis)
{
    sub_822DEFD0(pThis);
    {
        double dVal = (double)((*(unsigned char*)(pThis + 0x24) >> 7) & 1);
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)((*(unsigned char*)(pThis + 0x24) >> 6) & 1);
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)((*(unsigned char*)(pThis + 0x24) >> 5) & 1);
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
}

extern char Glob_82E52A48[];   // retail 82E52A48 (state marker)
extern char sub_822EAF10(char* pThis);   // retail 822EAF10, declared only

// retail 822EA938 - PROVISIONAL name: tracks the owner's max height (+0x1B0) from the Y of the body's position vector (virtual 0x150, +0x30), requests 2 in the 82E52A48 state when 822EAF10 holds, then calls virtual 0x50
void AI_cStateMachine2_UpdateHeight_822EA938(char* pThis, int nArg)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pPos = ((char*(*)(void*))(*(void***)pBody)[0x150 / 4])(pBody) + 0x30;
    float aVec[4];
    aVec[0] = ((float*)pPos)[0];
    aVec[1] = ((float*)pPos)[1];
    aVec[2] = ((float*)pPos)[2];
    aVec[3] = ((float*)pPos)[3];
    float fY = aVec[1];
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(unsigned char*)(pThis + 0x30) != 0)
    {
        if (!(*(float*)(pOwner + 0x1B0) >= fY))
            *(float*)(pOwner + 0x1B0) = fY;
    }
    else
    {
        *(unsigned char*)(pOwner + 0x122) &= 0xEF;
        pThis[0x30] = 1;
        *(float*)(*(char**)(pThis + 0x10) + 0x1B0) = fY;
    }
    if (*(char**)(pThis + 4) == Glob_82E52A48)
    {
        if (sub_822EAF10(pThis) != 0)
            *(short*)(pThis + 0x1A) = 2;
    }
    ((void(*)(void*, int))(*(void***)pThis)[0x50 / 4])(pThis, nArg);
}

extern float g_f82070428;   // retail 82070428

// retail 822EAB70 - PROVISIONAL name: event 0x1D (id -1) requests 2 or 3 depending on the body's vector Y / flag +0x53C bit 6, event 0x1E (id -1) requests 3; then calls virtual 0x1C and clears the event
void AI_cStateMachine2_HandleEvent1D_822EAB70(char* pThis, int* pEvent, int nCode, short nId)
{
    if (*pEvent != 1)
        return;
    short nRequest;
    if (nCode == 0x1D)
    {
        if (nId != -1)
            return;
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        float* pVec = ((float*(*)(void*))(*(void***)pBody)[0xBC / 4])(pBody);
        if (pVec[1] > g_f82070428)
        {
            if ((*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x53C) & 0x40) == 0)
            {
                *pEvent = 0;
                return;
            }
        }
        nRequest = 2;
    }
    else if (nCode == 0x1E)
    {
        if (nId != -1)
            return;
        nRequest = 3;
    }
    else
    {
        return;
    }
    *(short*)(pThis + 0x1A) = nRequest;
    ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    *pEvent = 0;
}

struct sActionMsgExt : sActionMsg
{
    unsigned char m_b18;        // +0x18
    unsigned char m_b19;        // +0x19
    unsigned char m_b1A;        // +0x1A
    unsigned m_n1C;             // +0x1C
};

// retail 822EAD10 - PROVISIONAL name: sends a kind-9 (or 0xA when the body float +0x530 exceeds the limit at (body+0x4D0)+0x1C8) message built from the 82BAE734 float table, flagging +0x33 consumed; true when the handlers cleared the status
bool AI_cStateMachine2_SendKind9Msg2_822EAD10(char* pThis)
{
    sActionMsgExt msg;
    int nKind = 9;
    msg.m_pType = Glob_82089D9C;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b08 = 3;
    msg.m_bStatus = 1;
    msg.m_b0B &= 0x1F;
    *(float*)&msg.m_n0C = g_afUnknown82BAE734[5];
    *(float*)&msg.m_b10 = g_afUnknown82BAE734[4];
    msg.m_f14 = g_afUnknown82BAE734[4];
    msg.m_b18 = 0;
    msg.m_b19 = 0;
    msg.m_b1A = 0;
    msg.m_n1C = 0;
    if (*(unsigned char*)(pThis + 0x33) != 0)
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        float fLimit = *(float*)(*(char**)(pBody + 0x4D0) + 0x1C8);
        if (*(float*)(pBody + 0x530) > fLimit)
        {
            msg.m_n1C = 9;
            nKind = 0xA;
            msg.m_b0B |= 0x80;
        }
        else
        {
            msg.m_n1C = 6;
            msg.m_b0B |= 0x80;
        }
    }
    else
    {
        msg.m_n1C = 6;
    }
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, nKind);
    pThis[0x33] = 0;
    return msg.m_bStatus == 0;
}

extern const char Glob_82089DC0[];   // retail 82089DC0 (message type)

// retail 822EAE38 - PROVISIONAL name: sets owner +0x125 = 4 and +0x124 = 0, then sends a kind-0x11 (0x12 when body virtual 0xC4 holds) message; true when the handlers cleared the status
bool AI_cStateMachine2_SendKind11Msg_822EAE38(char* pThis)
{
    sActionMsg msg;
    int nKind = 0x11;
    msg.m_b0B &= 0x1F;
    msg.m_pType = Glob_82089DC0;
    msg.m_b08 = 6;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x125) = 4;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x124) = 0;
    msg.m_b09 = 0;
    msg.m_n04 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_bStatus = 1;
    msg.m_n0C = 3;
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (((char(*)(void*))(*(void***)pBody)[0xC4 / 4])(pBody) != 0)
        nKind = 0x12;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, nKind);
    return msg.m_bStatus == 0;
}

extern char Glob_82E52A4B[];   // retail 82E52A4B (state marker)
extern void sub_822EBBE0();    // retail 822EBBE0 (state handler)
extern void sub_822D9730(char* pThis);   // retail 822D9730, declared only

// retail 822EB6D0 - PROVISIONAL name: releases the owner, begins state 0x28 and switches to the 82E52A4B state, runs 822D9730 when owner +0x121 bit 6 is set and calls virtual 0x118(5,1,3) on the sub-object at body+0x141C
char AI_cStateMachine2_EnterState28_822EB6D0(char* pThis)
{
    sub_822DB7E8(*(void**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A4B)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A4B;
        *(void**)(pThis + 8) = (void*)sub_822EBBE0;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x28;
        *(unsigned short*)(pChar + 0x114) = nVal;
    }
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 0x40) != 0)
        sub_822D9730(*(char**)(pThis + 0x10));
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pSub = *(char**)(pBody + 0x141C);
    if (pSub != 0 && (pSub - 0x20) != 0)
    {
        char* pObj = *(char**)(pBody + 0x141C);
        pObj = pObj ? pObj - 0x20 : 0;
        ((void(*)(void*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 5, 1, 3);
    }
    return 1;
}

extern char Glob_82E52A4C[];   // retail 82E52A4C (state marker)
extern void sub_822EBC28();    // retail 822EBC28 (state handler)

// retail 822EB7C8 - PROVISIONAL name: releases the owner, begins state 0x2C and switches to the 82E52A4C state, runs 822D9730 when owner +0x121 bit 6 is set and calls virtual 0x118(5,1,3) on the sub-object at body+0x141C
char AI_cStateMachine2_EnterState2C_822EB7C8(char* pThis)
{
    sub_822DB7E8(*(void**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A4C)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A4C;
        *(void**)(pThis + 8) = (void*)sub_822EBC28;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x2C;
        *(unsigned short*)(pChar + 0x114) = nVal;
    }
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 0x40) != 0)
        sub_822D9730(*(char**)(pThis + 0x10));
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pSub = *(char**)(pBody + 0x141C);
    if (pSub != 0 && (pSub - 0x20) != 0)
    {
        char* pObj = *(char**)(pBody + 0x141C);
        pObj = pObj ? pObj - 0x20 : 0;
        ((void(*)(void*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 5, 1, 3);
    }
    return 1;
}

// retail 822EB8C0 - PROVISIONAL name: resets body+0x750 to the zero vector unless the linked object (+0x934) has flag +0x524 set and +0x525 clear, then sends a kind-2 message; true when the handlers cleared the status
bool AI_cStateMachine2_SendKind2Msg3_822EB8C0(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pObj = *(char**)(pBody + 0x934);
    bool bLinked = pObj != 0 && *(unsigned char*)(pObj + 0x524) != 0 && *(unsigned char*)(pObj + 0x525) == 0;
    if (!bLinked)
    {
        memcpy(pBody + 0x750, &g_vZero8306F480, 16);
    }
    sActionMsg msg;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b10 = 0;
    msg.m_f14 = Glob_820722DC;
    msg.m_n0C = 1;
    msg.m_b0B &= 0x1F;
    msg.m_pType = Glob_82089DA8;
    msg.m_b08 = 2;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
    return msg.m_bStatus == 0;
}

// retail 822EBF28 - PROVISIONAL name: on a message whose +0xC is 6/7/8, when virtual 0x60 accepts queues request 1/2/3, runs virtual 0x1C and clears +0xC and the status
void AI_cStateMachine2_HandleMsgC678_822EBF28(char* pThis, char* pMsg)
{
    int nCode = *(int*)(pMsg + 0xC);
    short nRequest;
    if (nCode == 6)
        nRequest = 1;
    else if (nCode == 7)
        nRequest = 2;
    else if (nCode == 8)
        nRequest = 3;
    else
        return;
    if (((char(*)(void*))(*(void***)pThis)[0x60 / 4])(pThis) != 0)
    {
        *(short*)(pThis + 0x1A) = nRequest;
        ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
        *(int*)(pMsg + 0xC) = 0;
        pMsg[0xA] = 0;
    }
}

extern char sub_822DEE38(void*);
extern void cActionManager_ClearAttachedObject_822DCD50(char*);

void AI_cStateMachine2_ReleaseInput_822FB040(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    if (((*(unsigned int*)(pThis + 0x20) >> 30) & 1) != 0 && pThis[0x25] != 0 && *(int*)(pChar + 0x1A4) != 0)
    {
        if (sub_822DEE38(pThis) != 0)
            ((void(*)(void*, int, int, int))(*(void***)pThis)[0x5C / 4])(pThis, *(int*)(pChar + 0x1A4), 2, 0);
        pChar = *(char**)(pThis + 0x10);
        *(int*)(pChar + 0x1A0) = 0;
        cActionManager_ClearAttachedObject_822DCD50(*(char**)(pThis + 0x10) + 0x120);
        pChar = *(char**)(pThis + 0x10);
        pChar[0x121] &= 0xDF;
        pChar = *(char**)(pThis + 0x10);
        pChar[0x121] &= 0xBF;
    }
    AI_cStateMachine2_ClearOrReset_822DF0F8((int*)pThis);
}

// retail 822FBC88 - PROVISIONAL name: dispatches an 82089DF0 message (kind 8/5/0xE, flags 0xA0) and sets the 0x20 flag plus a float on the object returned by body virtual 0x448
bool AI_cStateMachine2_SendMsgSetFlag_822FBC88(char* pThis)
{
    sActionMsg msg;
    msg.m_b0B &= 0x1F;
    msg.m_n04 = 0;
    *(float*)&msg.m_n0C = Glob_820722DC;
    msg.m_b10 = 1;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0xA0;
    msg.m_pType = Glob_82089DF0;
    msg.m_b08 = 8;
    msg.m_b09 = 5;
    msg.m_bStatus = 0xE;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pObj = (char*)((void*(*)(void*))(*(void***)pBody)[0x448 / 4])(pBody) + 0xC0;
    *(float*)(pObj + 0x974) = Glob_820722DC;
    pObj[0x98C] |= 0x20;
    return msg.m_bStatus == 0;
}

extern void sub_822FC808(char* pThis, int n);   // retail 822FC808, declared only

// retail 822FBE78 - PROVISIONAL name: variant of ReleaseInput that checks flag +0x26 / +0x27 and calls 822FC808(this, 0)
void AI_cStateMachine2_ReleaseInput2_822FBE78(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    if (((*(unsigned int*)(pThis + 0x20) >> 30) & 1) != 0 && *(int*)(pChar + 0x1A4) != 0)
    {
        if (pThis[0x26] != 0)
        {
            if (pThis[0x27] == 0)
                sub_822FC808(pThis, 0);
        }
        else
        {
            if (sub_822DEE38(pThis) != 0)
                ((void(*)(void*, int, int, int))(*(void***)pThis)[0x5C / 4])(pThis, *(int*)(pChar + 0x1A4), 2, 0);
            pChar = *(char**)(pThis + 0x10);
            pChar[0x121] &= 0xDF;
            pChar = *(char**)(pThis + 0x10);
            pChar[0x121] &= 0xBF;
            pChar = *(char**)(pThis + 0x10);
            *(int*)(pChar + 0x1A0) = 0;
            cActionManager_ClearAttachedObject_822DCD50(*(char**)(pThis + 0x10) + 0x120);
        }
    }
    AI_cStateMachine2_ClearOrReset_822DF0F8((int*)pThis);
}

extern void sub_822DB298(void* pOwner, int nArg, int nFlag);   // retail 822DB298, declared only
extern void cNetPlayerSession_SendPeerRecord98_82473DB8(char* pThis, char* pArg);
extern void sub_822FCB70(char* pThis, int n);   // retail 822FCB70, declared only

// retail 822FC808 - PROVISIONAL name: marks the input held (+0x27), registers the held object on the owner, notifies the net session, runs 822FCB70 and calls virtual 0x118(3,4,3) on the body+0x141C sub-object
bool AI_cStateMachine2_HoldInput_822FC808(char* pThis, int nArg)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char bHeld = pThis[0x26];
    pThis[0x27] = 1;
    char* pHeld = *(char**)(pOwner + 0x1A4);
    if (bHeld == 0)
    {
        sub_822DB298(pOwner, (int)pHeld, 1);
        char* pChar = *(char**)(pThis + 0x10);
        pChar[0x121] |= 0x20;
        pThis[0x26] = 1;
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (*(int*)(pBody + 0xC4) != 0 && sub_822DEE38(pThis) != 0)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        cNetPlayerSession_SendPeerRecord98_82473DB8(*(char**)(pBody + 0xC4), pHeld);
    }
    sub_822FCB70(pThis, nArg);
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pSub = *(char**)(pBody + 0x141C);
    if (pSub != 0 && (pSub - 0x20) != 0)
    {
        pSub = *(char**)(pBody + 0x141C);
        char* pObj = pSub - 0x20;
        if (pSub == 0)
            pObj = 0;
        ((void(*)(void*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 3, 4, 3);
    }
    return true;
}

// retail 822FCB70 - PROVISIONAL name: optionally sends a kind-2 82089DA8 message, then dispatches an 82089DCC message (kind 9)
bool AI_cStateMachine2_SendHoldMsgs_822FCB70(char* pThis, char bSendFirst)
{
    sActionMsgExt msg1;
    sActionMsg msg2;
    if (bSendFirst != 0)
    {
        msg1.m_b0B &= 0x1F;
        *(float*)&msg1.m_f14 = Glob_820722DC;
        msg1.m_n04 = 0;
        msg1.m_b09 = 0;
        msg1.m_bStatus = 1;
        msg1.m_b10 = 0;
        msg1.m_pType = Glob_82089DA8;
        msg1.m_b0B &= 0x1F;
        msg1.m_n0C = 1;
        msg1.m_b08 = 2;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg1, 2);
        msg1.m_pType = Glob_8208B0FC;
    }
    msg2.m_b0B &= 0x1F;
    *(float*)&msg2.m_n0C = Glob_820722DC;
    msg2.m_n04 = 0;
    msg2.m_b09 = 0;
    msg2.m_bStatus = 1;
    msg2.m_pType = Glob_82089DCC;
    msg2.m_b0B &= 0x1F;
    msg2.m_b08 = 9;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg2);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pObj = (char*)((void*(*)(void*))(*(void***)pBody)[0x448 / 4])(pBody) + 0xC0;
    *(float*)(pObj + 0x974) = Glob_820722DC;
    pObj[0x98C] |= 0x20;
    return msg2.m_bStatus == 0;
}

// retail 822FD688 - PROVISIONAL name: registers the held object (+0x25 flag), notifies the net session, sends request 6 and clears +0x25, then calls virtual 0x118(3,4,3) on the body+0x141C sub-object
int AI_cStateMachine2_HoldAndRequest6_822FD688(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char bHeld = pThis[0x25];
    char* pHeld = *(char**)(pOwner + 0x1A4);
    if (bHeld == 0)
    {
        sub_822DB298(pOwner, (int)pHeld, 1);
        char* pChar = *(char**)(pThis + 0x10);
        pChar[0x121] |= 0x20;
        pThis[0x25] = 1;
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (*(int*)(pBody + 0xC4) != 0 && sub_822DEE38(pThis) != 0)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        cNetPlayerSession_SendPeerRecord98_82473DB8(*(char**)(pBody + 0xC4), pHeld);
    }
    *(short*)(pThis + 0x1A) = 6;
    ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    pThis[0x25] = 0;
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pSub = *(char**)(pBody + 0x141C);
    if (pSub != 0 && (pSub - 0x20) != 0)
    {
        pSub = *(char**)(pBody + 0x141C);
        char* pObj = pSub - 0x20;
        if (pSub == 0)
            pObj = 0;
        ((void(*)(void*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 3, 4, 3);
    }
    return 0;
}

// retail 822FDC78 - PROVISIONAL name: ReleaseInput variant gated on flag +0x2E
void AI_cStateMachine2_ReleaseInput3_822FDC78(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    if (((*(unsigned int*)(pThis + 0x20) >> 30) & 1) != 0 && pThis[0x2E] != 0 && *(int*)(pChar + 0x1A4) != 0)
    {
        if (sub_822DEE38(pThis) != 0)
            ((void(*)(void*, int, int, int))(*(void***)pThis)[0x5C / 4])(pThis, *(int*)(pChar + 0x1A4), 2, 0);
        pChar = *(char**)(pThis + 0x10);
        pChar[0x121] &= 0xDF;
        pChar = *(char**)(pThis + 0x10);
        pChar[0x121] &= 0xBF;
        pChar = *(char**)(pThis + 0x10);
        *(int*)(pChar + 0x1A0) = 0;
        cActionManager_ClearAttachedObject_822DCD50(*(char**)(pThis + 0x10) + 0x120);
    }
    AI_cStateMachine2_ClearOrReset_822DF0F8((int*)pThis);
}

// retail 822FE140 - PROVISIONAL name: handles event type 2 ids 0x16/0x18, consuming the event when handled
void AI_cStateMachine2_HandleEvent16_18_822FE140(char* pThis, int* pEvent, int nId, short nVal)
{
    if (*pEvent != 2)
        return;
    if (nId == 0x16)
    {
        if (nVal != -1)
            return;
        char* pChar = *(char**)(pThis + 0x10);
        char nState = 0x17;
        *(short*)(pChar + 0x116) = *(short*)(pThis + 0x18);
        if (pThis[0x2D] == 0)
            nState = 0x18;
        pChar[0x49F] = nState;
    }
    else if (nId == 0x18)
    {
        if (nVal == 2)
        {
            pThis[0x2C] = 1;
            *pEvent = 0;
            return;
        }
        else if (nVal == 1)
        {
            *(short*)(pThis + 0x1A) = 2;
            ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
        }
        else if (nVal == -1)
        {
            *(short*)(pThis + 0x1A) = 3;
            ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
        }
        else
            return;
    }
    else
        return;
    *pEvent = 0;
}

extern char sub_822FE448(char* pThis);   // retail 822FE448, declared only

// retail 822FE800 - PROVISIONAL name: first call runs 822FE448 and sets +0x2E; copies owner +0x120 bit 4 to bit 5 (ORIGINAL BUG-looking), runs 822FE988 and calls virtual 0x118(3,0xD,3) on the body+0x141C sub-object
bool AI_cStateMachine2_Begin2E_822FE800(char* pThis)
{
    if (pThis[0x2E] == 0)
    {
        sub_822FE448(pThis);
        pThis[0x2E] = 1;
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pSub = *(char**)(pBody + 0x141C);
    if (pSub != 0 && (pSub - 0x20) != 0)
    {
        pSub = *(char**)(pBody + 0x141C);
        char* pObj = pSub - 0x20;
        if (pSub == 0)
            pObj = 0;
        ((void(*)(void*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 3, 0xD, 3);
    }
    char* pChar = *(char**)(pThis + 0x10);
    if ((pChar[0x120] & 0x10) != 0)
        pChar[0x120] |= 0x20;   // ORIGINAL BUG: tests bit 4 but sets bit 5
    AI_cStateMachine2_SendKind1Msg_822FE988(pThis);
    return true;
}

// retail 822FE8C0 - PROVISIONAL name: dispatches an 82089DF0 message (kind 8/5/0xE, flags 0xA0) and sets the 0x20 flag plus a float on the object returned by body virtual 0x448
bool AI_cStateMachine2_SendMsgSetFlag2_822FE8C0(char* pThis)
{
    sActionMsg msg;
    msg.m_b0B &= 0x1F;
    msg.m_n04 = 0;
    *(float*)&msg.m_n0C = Glob_820722DC;
    msg.m_b10 = 1;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0xA0;
    msg.m_pType = Glob_82089DF0;
    msg.m_b08 = 8;
    msg.m_b09 = 5;
    msg.m_bStatus = 0xE;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pObj = (char*)((void*(*)(void*))(*(void***)pBody)[0x448 / 4])(pBody) + 0xC0;
    *(float*)(pObj + 0x974) = Glob_820722DC;
    pObj[0x98C] |= 0x20;
    return msg.m_bStatus == 0;
}

// retail 822FEC00 - PROVISIONAL name: accumulates the bytes at +0x169/+0x16A and the word at +0x24 into the body stat block, then runs the common helper
void AI_cStateMachine2_AccumulateStats11_822FEC00(char* pThis)
{
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x169));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x16A));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned int*)(pThis + 0x24));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    sub_822DEFD0(pThis);
}

extern char sub_822FF800(char* pThis);   // retail 822FF800, declared only
extern char sub_822FF8D0(char* pThis);   // retail 822FF8D0, declared only

// retail 822FECC0 - PROVISIONAL name: processes the pending request (+0x1A, 1..4), then fires and clears the callback at +0x1C
void AI_cStateMachine2_ProcessRequestB1A_822FECC0(char* pThis)
{
    char bDone = 0;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        if ((*(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xBB) & 1) != 0)
        {
            bDone = AI_cStateMachine2_EnterStateB1A_822FF770(pThis);
            break;
        }
        AI_cStateMachine2_EnterStateB1A_822FF770(pThis);
        sub_822FF800(pThis);
        ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
        *(short*)(pThis + 0x1A) = 0;
        goto callback;
    case 2:
        bDone = sub_822FF800(pThis);
        break;
    case 3:
        *(short*)(pThis + 0x1A) = (sub_822FF8D0(pThis) == 0);
        goto callback;
    case 4:
        bDone = AI_cStateMachine2_SendKind1Msg_822FE988(pThis);
        break;
    default:
        goto callback;
    }
    if (bDone != 0)
        *(short*)(pThis + 0x1A) = 0;
callback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())(*(void**)(pThis + 0x1C)))();
        *(int*)(pThis + 0x1C) = 0;
    }
}

// retail 822FF8D0 - PROVISIONAL name: dispatches an 82089DF0 message (kind 8, flags 0xC0); ids 2/1 when owner +0x49B bit 6 is set, else 5/0xD
char AI_cStateMachine2_SendMsg8_822FF8D0(char* pThis)
{
    sActionMsg msg;
    char* pOwner = *(char**)(pThis + 0x10);
    msg.m_b0B &= 0x1F;
    msg.m_pType = Glob_82089DF0;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b10 = 0;
    *(float*)&msg.m_n0C = Glob_820722DC;
    msg.m_bStatus = 1;
    msg.m_b08 = 8;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0xC0;
    if ((pOwner[0x49B] & 0x40) != 0)
    {
        msg.m_bStatus = 1;
        msg.m_b09 = 2;
    }
    else
    {
        msg.m_b09 = 5;
        msg.m_bStatus = 0xD;
    }
    cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
    return (char)(msg.m_bStatus == 0);
}

// retail 822FF800 - PROVISIONAL name: runs 822FF8D0 when the owner flags (+0x120 bits 7/6, +0x49B bit 6) allow, else 822FE988, then calls virtual 0x118(3,0x12,3) on the body+0x141C sub-object
char AI_cStateMachine2_Dispatch8Or1_822FF800(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char bRes;
    if (((pOwner[0x120] & 0x80) != 0 || (pOwner[0x120] & 0x40) != 0) && (pOwner[0x49B] & 0x40) != 0)
        bRes = AI_cStateMachine2_SendMsg8_822FF8D0(pThis);
    else
        bRes = AI_cStateMachine2_SendKind1Msg_822FE988(pThis);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pSub = *(char**)(pBody + 0x141C);
    if (pSub != 0 && (pSub - 0x20) != 0)
    {
        pSub = *(char**)(pBody + 0x141C);
        char* pObj = pSub - 0x20;
        if (pSub == 0)
            pObj = 0;
        ((void(*)(void*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 3, 0x12, 3);
    }
    return bRes;
}

// retail 822FFA60 - PROVISIONAL name: copies and clears the byte at +0x168 into the out block, then stores 0/1/2 at out+0x1C from the owner object (+0x470 or +0x474) virtual 0x420 depending on body byte +0x1550 bits 7/6
void AI_cStateMachine2_QueryOut_822FFA60(char* pThis, char* pOut)
{
    char* pOwner;
    char* pObj;
    unsigned char nFlags;
    pOut[9] = pThis[0x168];
    pOwner = *(char**)(pThis + 0x10);
    pThis[0x168] = 0;
    nFlags = *(*(char**)(pOwner + 0x104) + 0x1550);
    if ((nFlags & 0x80) != 0)
        pObj = *(char**)(pOwner + 0x470);
    else if ((nFlags & 0x40) != 0)
        pObj = *(char**)(pOwner + 0x474);
    else
    {
        *(int*)(pOut + 0x1C) = 0;
        return;
    }
    if (pObj == 0)
        return;
    if (((int(*)(void*))(*(void***)pObj)[0x420 / 4])(pObj) == 1)
    {
        *(int*)(pOut + 0x1C) = 1;
        return;
    }
    if (((int(*)(void*))(*(void***)pObj)[0x420 / 4])(pObj) == 2)
        *(int*)(pOut + 0x1C) = 2;
}

// retail 822FFB58 - PROVISIONAL name: true when the body virtual 0xC4 holds, owner flags allow it, the linked object at owner+0x50 is not in the blocking state and CanTrigger(1) succeeds
char AI_cStateMachine2_CanStart_822FFB58(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (((char(*)(void*))(*(void***)pBody)[0xC4 / 4])(pBody) == 0)
        return 0;
    char* pOwner = *(char**)(pThis + 0x10);
    if ((pOwner[0x49B] & 0x80) == 0)
        return 0;
    unsigned char nFlags121 = pOwner[0x121];
    if ((nFlags121 & 0x10) != 0)
        return 0;
    char* pLinked = *(char**)(pOwner + 0x50);
    char bBlock;
    if (pLinked != 0)
    {
        char* pLinkedOwner = *(char**)(pLinked + 0x10);
        if (((*(unsigned int*)(pLinked + 0x20) >> 30) & 1) != 0)
            bBlock = (pLinkedOwner[0x49E] == 0x45);
        else
            bBlock = (*(int*)(pLinkedOwner + 0x110) != 0);
        bBlock = (char)(bBlock ^ 1);
        if (bBlock != 0)
            return 0;
    }
    if ((pOwner[0x493] & 0x20) != 0 && (pOwner[0x494] & 0x40) == 0)
        return 0;
    if ((nFlags121 & 0x20) != 0)
        return 0;
    if ((pOwner[0x492] & 0x20) != 0)
        return 0;
    return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
}

extern char Glob_82E52A6E[];   // retail 82E52A6E (state marker)
extern void sub_82300470(char* pThis);   // retail 82300470, declared only
extern void sub_82301D60(char* pThis, int n);   // retail 82301D60, declared only

// retail 823006E8 - PROVISIONAL name: when not already in the 82E52A6F state, runs 82300470, releases the owner, runs 82301D60(5) and switches to the 82E52A6E state (state id 0x96); otherwise defers to EnterState97
char AI_cStateMachine2_EnterState96_823006E8(char* pThis)
{
    if (*(char**)(pThis + 4) == Glob_82E52A6F)
        return AI_cStateMachine2_EnterState97_823007B8(pThis);
    sub_82300470(pThis);
    sub_822DB7E8(*(void**)(pThis + 0x10));
    sub_82301D60(pThis, 5);
    if (*(char**)(pThis + 4) != Glob_82E52A6E)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A6E;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(int*)(pThis + 0x34) = 0;
        pChar[0x49E] = 0x96;
        *(unsigned short*)(pChar + 0x114) = nVal;
    }
    return 1;
}

extern const float g_f82070DD0;   // retail 82070DD0

// retail 82300A08 - PROVISIONAL name: sends a kind-2 82089DA8 message (id 2, value 1) then sets float 82070DD0 and the 0x40 flag on the object returned by body virtual 0x448
bool AI_cStateMachine2_SendKind2Msg4_82300A08(char* pThis)
{
    sActionMsgExt msg;
    msg.m_bStatus = 1;
    msg.m_b0B &= 0x1F;
    msg.m_f14 = Glob_820722DC;
    msg.m_pType = Glob_82089DA8;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b10 = 0;
    msg.m_n0C = 1;
    msg.m_b08 = 2;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pObj = (char*)((void*(*)(void*))(*(void***)pBody)[0x448 / 4])(pBody) + 0xC0;
    *(float*)(pObj + 0x970) = g_f82070DD0;
    pObj[0x98C] |= 0x40;
    return msg.m_bStatus == 0;
}

extern char Glob_82E52A74[];   // retail 82E52A74 (state marker)
extern void sub_82305140();    // retail 82305140 (state handler)
extern void sub_82304B68(char* pThis);   // retail 82304B68, declared only
extern void sub_823038D8(char* pThis);   // retail 823038D8, declared only

// retail 82304A98 - PROVISIONAL name: runs 82304B68 when bA and +0x88 are set; when bB and +0x87 are set enters the 82E52A74 state (id 0x62) and runs 823038D8; runs 82304B68 again when bC and +0x89 are set
void AI_cStateMachine2_Update62_82304A98(char* pThis, unsigned char bA, unsigned char bB, unsigned char bC)
{
    if (bA != 0 && pThis[0x88] != 0)
        sub_82304B68(pThis);
    if (bB != 0 && pThis[0x87] != 0 && *(char**)(pThis + 4) != Glob_82E52A74)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A74;
        *(void**)(pThis + 8) = (void*)sub_82305140;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x62;
        *(unsigned short*)(pChar + 0x114) = nVal;
        sub_823038D8(pThis);
    }
    if (bC != 0 && pThis[0x89] != 0)
        sub_82304B68(pThis);
}

// retail 82305818 - PROVISIONAL name: handles event type 1 ids 0x75..0x79 with value -1 by posting request 4, 2/6 or 5/6 (body +0x53C bit 6 selects) and consuming the event
void AI_cStateMachine2_HandleEvent75_82305818(char* pThis, int* pEvent, int nId, short nVal)
{
    short nRequest;
    if (*pEvent != 1)
        return;
    switch (nId)
    {
    case 0x75:
    case 0x76:
        if (nVal != -1)
            return;
        nRequest = 4;
        break;
    case 0x77:
    case 0x79:
        if (nVal != -1)
            return;
        nRequest = 2;
        if ((*(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x53C) & 0x40) == 0)
            nRequest = 6;
        break;
    case 0x78:
        if (nVal != -1)
            return;
        nRequest = 5;
        if ((*(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x53C) & 0x40) == 0)
            nRequest = 6;
        break;
    default:
        return;
    }
    *(short*)(pThis + 0x1A) = nRequest;
    ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    *pEvent = 0;
}

// retail 82305A98 - PROVISIONAL name: when +0x24 is set and owner byte +0x125 is 1 or 2, copies the 16-byte vector from body virtual 0x150 and passes it to 822BAF90; always clears +0x24
void AI_cStateMachine2_ApplyVec_82305A98(char* pThis)
{
    if (pThis[0x24] != 0)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        unsigned char nMode = pOwner[0x125];
        if (nMode == 1 || nMode == 2)
        {
            char* pBody = *(char**)(pOwner + 0x104);
            char vec[16];
            memcpy(vec, ((void*(*)(void*))(*(void***)pBody)[0x150 / 4])(pBody), 16);
            sub_822BAF90(*(void**)(*(char**)(pThis + 0x10) + 0x104), vec);
        }
        pThis[0x24] = 0;
    }
}

extern void sub_82305920(char* pThis);   // retail 82305920, declared only

// retail 82305BB0 - PROVISIONAL name: picks state id 0x78/0x79 from the body float at +0x530 vs virtual 0x48C, the moving check and body virtual 0x430, stores it on the owner and runs 82305920
void AI_cStateMachine2_SelectState78_82305BB0(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fLimit = ((float(*)(void*))(*(void***)pBody)[0x48C / 4])(pBody);
    char nState = 0x79;
    bool bCheck;
    if (*(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530) > fLimit)
        bCheck = true;
    else
        bCheck = AI_cBaseActionIF_IsMovingOrNotFlagged_822DF360(pThis);
    if (!bCheck)
        nState = 0x78;
    else
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (((char(*)(void*))(*(void***)pBody)[0x430 / 4])(pBody) != 0)
            nState = 0x78;
    }
    char* pChar = *(char**)(pThis + 0x10);
    *(short*)(pChar + 0x114) = *(short*)(pThis + 0x18);
    pChar[0x49E] = nState;
    sub_82305920(pThis);
}

extern char Glob_82E52A82[];   // retail 82E52A82 (state marker)
extern char Glob_82E52A84[];   // retail 82E52A84 (state marker)
extern char Glob_82E52A86[];   // retail 82E52A86 (state marker)
extern void sub_82307048(char* pThis);   // retail 82307048, declared only
extern void sub_82307100(char* pThis);   // retail 82307100, declared only

// retail 82306AA0 - PROVISIONAL name: unless in the 82E52A84/82E52A82 states (or 82E52A86 with +0x4E clear), releases the owner, runs 822D9730 and 82307048, and enters the 82E52A82 state (id 0x6C) followed by 82307100
void AI_cStateMachine2_EnterState6C_82306AA0(char* pThis)
{
    char* pMarker = *(char**)(pThis + 4);
    if (pMarker == Glob_82E52A86 && pThis[0x4E] == 0)
        goto check;
    if (pMarker == Glob_82E52A86)
        goto go;
check:
    if (*(char**)(pThis + 4) == Glob_82E52A84)
        return;
    if (*(char**)(pThis + 4) == Glob_82E52A82)
        return;
go:
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
        sub_822DB7E8(*(void**)(pThis + 0x10));
    sub_822D9730(*(char**)(pThis + 0x10));
    sub_82307048(pThis);
    if (*(char**)(pThis + 4) != Glob_82E52A82)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A82;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x6C;
        *(unsigned short*)(pChar + 0x114) = nVal;
        sub_82307100(pThis);
    }
}

extern char Glob_82E52A83[];   // retail 82E52A83 (state marker)
extern void sub_82307BD8();    // retail 82307BD8 (state handler)

// retail 82306BB8 - PROVISIONAL name: releases the owner, runs 822D9730 and 82307048, caches the float at body+0x4D0->+0x238 in +0x44 and enters the 82E52A83 state (id 0x68) followed by 82307100
char AI_cStateMachine2_EnterState68_82306BB8(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
        sub_822DB7E8(*(void**)(pThis + 0x10));
    sub_822D9730(*(char**)(pThis + 0x10));
    sub_82307048(pThis);
    *(float*)(pThis + 0x44) = *(float*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x4D0) + 0x238);
    if (*(char**)(pThis + 4) != Glob_82E52A83)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A83;
        *(void**)(pThis + 8) = (void*)sub_82307BD8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x68;
        *(unsigned short*)(pChar + 0x114) = nVal;
        sub_82307100(pThis);
    }
    return 1;
}

// retail 82306C88 - PROVISIONAL name: releases the owner, runs 822D9730 and 82307048, caches the float at body+0x4D0->+0x238 in +0x44 and enters the 82E52A84 state (id 0x69) followed by 82307100
char AI_cStateMachine2_EnterState69_82306C88(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
        sub_822DB7E8(*(void**)(pThis + 0x10));
    sub_822D9730(*(char**)(pThis + 0x10));
    sub_82307048(pThis);
    *(float*)(pThis + 0x44) = *(float*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x4D0) + 0x238);
    if (*(char**)(pThis + 4) != Glob_82E52A84)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A84;
        *(void**)(pThis + 8) = (void*)sub_82307BD8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x69;
        *(unsigned short*)(pChar + 0x114) = nVal;
        sub_82307100(pThis);
    }
    return 1;
}

// retail 822FC230 - PROVISIONAL name: handles a message by status 6..10: ids 6/9/8 run virtual 0x64(arg) then virtual 0x60(arg) (8 also sets +0x24), ids 7/10 run HoldInput when held; the status is cleared when handled
void AI_cStateMachine2_HandleMsgStatus_822FC230(char* pThis, char* pMsg)
{
    switch ((unsigned char)pMsg[0xA])
    {
    case 6:
    case 9:
        if (((char(*)(void*, int))(*(void***)pThis)[0x64 / 4])(pThis, *(int*)(pMsg + 4)) == 0)
            return;
        ((void(*)(void*, int))(*(void***)pThis)[0x60 / 4])(pThis, *(int*)(pMsg + 4));
        break;
    case 8:
        if (((char(*)(void*, int))(*(void***)pThis)[0x64 / 4])(pThis, *(int*)(pMsg + 4)) == 0)
            return;
        pThis[0x24] = 1;
        ((void(*)(void*, int))(*(void***)pThis)[0x60 / 4])(pThis, *(int*)(pMsg + 4));
        break;
    case 7:
    case 10:
        if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
            return;
        if (pThis[0x26] == 0)
            return;
        AI_cStateMachine2_HoldInput_822FC808(pThis, 1);
        break;
    default:
        return;
    }
    pMsg[0xA] = 0;
}

extern void sub_822FC910(char* pThis);   // retail 822FC910, declared only

// retail 822FC358 - PROVISIONAL name: handles event type 1 ids 0x33/0x34, posting requests 4/5/6 (or setting +0x25 / running 822FC910) and consuming the event
void AI_cStateMachine2_HandleEvent33_822FC358(char* pThis, int* pEvent, int nId, short nVal)
{
    short nRequest;
    if (*pEvent != 1)
        return;
    if (nId == 0x33)
    {
        if (nVal == 2)
        {
            pThis[0x25] = 1;
            *pEvent = 0;
            return;
        }
        else if (nVal == 0)
            nRequest = 4;
        else if (nVal == -1)
            nRequest = 5;
        else
            return;
    }
    else if (nId == 0x34)
    {
        if (nVal == 3)
        {
            sub_822FC910(pThis);
            *pEvent = 0;
            return;
        }
        else if (nVal == -1)
            nRequest = 6;
        else
            return;
    }
    else
        return;
    *(short*)(pThis + 0x1A) = nRequest;
    ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    *pEvent = 0;
}

// retail 822EB5A8 - PROVISIONAL name: handles event type 1 ids 0x28..0x2C: -1 on 0x28/0x2B switches the owner to state 0x2A/0x2C, 0x29 posts request 3/4, -2 on 0x2A/0x2C bumps the counter at +0x24
void AI_cStateMachine2_HandleEvent28_822EB5A8(char* pThis, int* pEvent, int nId, short nVal)
{
    if (*pEvent != 1)
        return;
    switch (nId)
    {
    case 0x28:
        if (nVal != -1)
            return;
        {
            char* pChar = *(char**)(pThis + 0x10);
            pChar[0x49E] = 0x2A;
            *(short*)(pChar + 0x114) = *(short*)(pThis + 0x18);
            *pEvent = 0;
        }
        return;
    case 0x2A:
    case 0x2C:
        if (nVal != -2)
            return;
        *(int*)(pThis + 0x24) = *(int*)(pThis + 0x24) + 1;
        return;
    case 0x29:
        if (nVal != -1 && nVal != 2)
            return;
        {
            bool bInput = AI_cBaseActionIF_HasInput_822DF3F0(pThis);
            short nRequest = 3;
            if (!bInput)
                nRequest = 4;
            *(short*)(pThis + 0x1A) = nRequest;
            ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
            *pEvent = 0;
        }
        return;
    case 0x2B:
        if (nVal != -1)
            return;
        {
            char* pChar = *(char**)(pThis + 0x10);
            pChar[0x49E] = 0x2C;
            *(short*)(pChar + 0x114) = *(short*)(pThis + 0x18);
            *pEvent = 0;
        }
        return;
    default:
        return;
    }
}

// retail 822EC010 - PROVISIONAL name: handles event type 1 ids 0x20..0x27: value 9 sets +0x26, value 2 on 0x20..0x22 also sets +0x25, -1 (or 2 on 0x23..0x27) posts request 4 (0x20..0x22) or 5
void AI_cStateMachine2_HandleEvent20_822EC010(char* pThis, int* pEvent, int nId, short nVal)
{
    short nRequest;
    if (*pEvent != 1)
        return;
    if (nId < 0x20 || nId > 0x27)
        return;
    if (nId <= 0x22)
    {
        if (nVal == 9)
        {
            pThis[0x26] = 1;
            *pEvent = 0;
            return;
        }
        if (nVal == 2)
        {
            pThis[0x26] = 1;
            pThis[0x25] = 1;
            *pEvent = 0;
            return;
        }
        if (nVal != -1)
            return;
        nRequest = 4;
    }
    else
    {
        if (nVal == 9)
        {
            pThis[0x26] = 1;
            *pEvent = 0;
            return;
        }
        if (nVal != -1 && nVal != 2)
            return;
        nRequest = 5;
    }
    *(short*)(pThis + 0x1A) = nRequest;
    ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    *pEvent = 0;
}

extern void sub_822F9448(char* pThis);   // retail 822F9448, declared only

// retail 822F1240 - PROVISIONAL name: when not yet active, checks owner/body flags and the body float at +0x534 against 82071E28 and the limit at body+0x4D0->+0x25C, and starts 822F9448 if CanTrigger(1) holds
void AI_cStateMachine2_TryStart_822F1240(char* pThis)
{
    char bOk;
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) != 0)
        return;
    char* pOwner = *(char**)(pThis + 0x10);
    char* pBody = *(char**)(pOwner + 0x104);
    if ((pOwner[0x49A] & 4) == 0)
        bOk = 0;
    else if ((pOwner[0x495] & 0x20) != 0)
        bOk = 0;
    else if (*(float*)(pBody + 0x534) < g_f82071E28)
        bOk = 0;
    else if (*(float*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x4D0) + 0x25C) < *(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x534))
        bOk = 0;
    else
    {
        bool bBlock = false;
        if ((pBody[0x232C] & 4) == 0)
            bBlock = pBody[0x107D] != 0;
        if (bBlock)
            bOk = 0;
        else if ((pBody[0x92A] & 0x80) != 0)
            bOk = 0;
        else
            bOk = AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
    }
    if (bOk != 0)
        sub_822F9448(pThis);
}

extern char Glob_82E52A5D[];   // retail 82E52A5D (state marker)

// retail 822F9BA0 - PROVISIONAL name: caches owner byte +0x496 bit 6 (+0x60) and the linked object's byte +0x1D1 (+0x61), releases the owner and enters the 82E52A5D state (id 0x36 or 0x35)
char AI_cStateMachine2_EnterState35_822F9BA0(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    pThis[0x60] = (char)((pOwner[0x496] >> 6) & 1);
    char* pLinked = *(char**)(pOwner + 0x50);
    pThis[0x61] = (pLinked != 0) ? pLinked[0x1D1] : 0;
    sub_822DB7E8(pOwner);
    pThis[0x50] = 1;
    if (*(char**)(pThis + 4) != Glob_82E52A5D)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char bFlag = pThis[0x60];
        *(char**)(pThis + 4) = Glob_82E52A5D;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        char* pChar = *(char**)(pThis + 0x10);
        *(unsigned short*)(pChar + 0x114) = *(unsigned short*)(pThis + 0x18);
        pChar[0x49E] = (bFlag != 0) ? 0x36 : 0x35;
    }
    return 1;
}

// retail 82307048 - PROVISIONAL name: when the owner flags (+0x120 bit 7, or bit 6 with +0x470 set) allow and +0x493 bit 3 / +0x120 bit 4 are clear, dispatches an 82089DF0 message (kind 8/2/1, flags 0xC0)
void AI_cStateMachine2_SendMsg8Id2_82307048(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char nFlags = pOwner[0x120];
    if ((nFlags & 0x80) == 0)
    {
        if ((nFlags & 0x40) == 0)
            return;
        if (*(int*)(pOwner + 0x470) == 0)
            return;
    }
    if ((pOwner[0x493] & 8) != 0)
        return;
    if ((nFlags & 0x10) != 0)
        return;
    sActionMsg msg;
    msg.m_n04 = 0;
    msg.m_b10 = 0;
    *(float*)&msg.m_n0C = Glob_820722DC;
    msg.m_pType = Glob_82089DF0;
    msg.m_b08 = 8;
    msg.m_b09 = 2;
    msg.m_bStatus = 1;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0xC0;
    cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
}

// retail 82307278 - PROVISIONAL name: ApplyVec variant gated on flag +0x4F
void AI_cStateMachine2_ApplyVec2_82307278(char* pThis)
{
    if (pThis[0x4F] != 0)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        unsigned char nMode = pOwner[0x125];
        if (nMode == 1 || nMode == 2)
        {
            char* pBody = *(char**)(pOwner + 0x104);
            char vec[16];
            memcpy(vec, ((void*(*)(void*))(*(void***)pBody)[0x150 / 4])(pBody), 16);
            sub_822BAF90(*(void**)(*(char**)(pThis + 0x10) + 0x104), vec);
        }
        pThis[0x4F] = 0;
    }
}

extern sActionMsg Glob_82BAE87C;
extern void cActionManager_OfferToHandlers_822DB978(char* pThis);

// retail 82307C08 - PROVISIONAL name: begins state 0x6E on the owner (flag +0x120 bit 5), calls virtual 0x118(5,0x13,1) on the body+0x141C sub-object and offers a status-0xC message to the handlers when body byte +0x370 is set
void AI_cStateMachine2_BeginState6E_82307C08(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pSub = *(char**)(pBody + 0x141C);
    if (pSub != 0 && (pSub - 0x20) != 0)
    {
        pSub = *(char**)(pBody + 0x141C);
        char* pObj = pSub - 0x20;
        if (pSub == 0)
            pObj = 0;
        ((void(*)(void*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 5, 0x13, 1);
    }
    char* pChar = *(char**)(pThis + 0x10);
    *(short*)(pChar + 0x114) = *(short*)(pThis + 0x18);
    pChar[0x49E] = 0x6E;
    pChar = *(char**)(pThis + 0x10);
    pChar[0x120] |= 0x20;
    if (*(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x370) != 0)
    {
        Glob_82BAE87C.m_b09 = 0;
        Glob_82BAE87C.m_b0B &= 0x1F;
        Glob_82BAE87C.m_n04 = 0;
        Glob_82BAE87C.m_bStatus = 0xC;
        cActionManager_OfferToHandlers_822DB978(*(char**)(pThis + 0x10));
    }
}

// retail 82308680 - PROVISIONAL name: begins state 0x6F on the owner (flag +0x120 bit 5), calls virtual 0x118(5,0x13,1) on the body+0x141C sub-object and offers a status-0xC message to the handlers when body byte +0x370 is set
void AI_cStateMachine2_BeginState6F_82308680(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pSub = *(char**)(pBody + 0x141C);
    if (pSub != 0 && (pSub - 0x20) != 0)
    {
        pSub = *(char**)(pBody + 0x141C);
        char* pObj = pSub - 0x20;
        if (pSub == 0)
            pObj = 0;
        ((void(*)(void*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 5, 0x13, 1);
    }
    char* pChar = *(char**)(pThis + 0x10);
    *(short*)(pChar + 0x114) = *(short*)(pThis + 0x18);
    pChar[0x49E] = 0x6F;
    pChar = *(char**)(pThis + 0x10);
    pChar[0x120] |= 0x20;
    if (*(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x370) != 0)
    {
        Glob_82BAE87C.m_b09 = 0;
        Glob_82BAE87C.m_b0B &= 0x1F;
        Glob_82BAE87C.m_n04 = 0;
        Glob_82BAE87C.m_bStatus = 0xC;
        cActionManager_OfferToHandlers_822DB978(*(char**)(pThis + 0x10));
    }
}

extern char Glob_82E52A89[];   // retail 82E52A89 (state marker)
extern void sub_823092C8();    // retail 823092C8 (state handler)

// retail 82308EF0 - PROVISIONAL name: releases the owner (or, when already active, sets float 82070DD0 and the 0x40 flag on the body object), enters the 82E52A89 state (id 1 or 2 from body byte +0x234D bit 7) and clears owner +0x1B4
char AI_cStateMachine2_EnterState1Or2_82308EF0(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
        sub_822DB7E8(*(void**)(pThis + 0x10));
    else
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = (char*)((void*(*)(void*))(*(void***)pBody)[0x448 / 4])(pBody) + 0xC0;
        *(float*)(pObj + 0x970) = g_f82070DD0;
        pObj[0x98C] |= 0x40;
    }
    if (*(char**)(pThis + 4) != Glob_82E52A89)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A89;
        *(void**)(pThis + 8) = (void*)sub_823092C8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        char nState = 1;
        if ((*(*(char**)(pChar + 0x104) + 0x234D) & 0x80) == 0)
            nState = 2;
        *(unsigned short*)(pChar + 0x114) = *(unsigned short*)(pThis + 0x18);
        pChar[0x49E] = nState;
        *(int*)(*(char**)(pThis + 0x10) + 0x1B4) = -1;
    }
    return 1;
}

extern const float g_f820EDB08;   // retail 820EDB08
extern char Glob_82E52A91[];   // retail 82E52A91 (state marker)
extern void sub_82309748();    // retail 82309748 (state handler)

// retail 82309C48 - PROVISIONAL name: without owner +0x493 bit 1 posts request 3; otherwise enters the 82E52A91 state (then EnterState0A) when |body float +0x1048| exceeds 820EDB08, else acknowledges owner +0x1B4 == 2 by clearing it and setting +0x2E
void AI_cStateMachine2_Update0A_82309C48(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if ((pOwner[0x493] & 2) == 0)
    {
        *(short*)(pThis + 0x1A) = 3;
        return;
    }
    if (fabsf(*(float*)(*(char**)(pOwner + 0x104) + 0x1048)) > g_f820EDB08)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A91)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A91;
            *(void**)(pThis + 8) = (void*)sub_82309748;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cStateMachine2_EnterState0A_823096B8(pThis);
        }
    }
    else if (*(int*)(pOwner + 0x1B4) == 2)
    {
        *(int*)(pOwner + 0x1B4) = -1;
        pThis[0x2E] = 1;
    }
}

// retail 8230A038 - PROVISIONAL name: handles a message with code 2 or 3 when virtual 0x54(1) or msg byte +0x10 allows, posting request 2/4, caching the msg float +0x14 and the body virtual 0x2A0 float, then clears the message
void AI_cStateMachine2_HandleMsgCode_8230A038(char* pThis, char* pMsg)
{
    short nRequest;
    int nCode = *(int*)(pMsg + 0xC);
    if (nCode == 2)
    {
        if (((char(*)(void*, int))(*(void***)pThis)[0x54 / 4])(pThis, 1) == 0 && pMsg[0x10] == 0)
            return;
        nRequest = 2;
    }
    else if (nCode == 3)
    {
        if (((char(*)(void*, int))(*(void***)pThis)[0x54 / 4])(pThis, 1) == 0 && pMsg[0x10] == 0)
            return;
        nRequest = 4;
    }
    else
        return;
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(short*)(pThis + 0x1A) = nRequest;
    *(float*)(pThis + 0x24) = *(float*)(pMsg + 0x14);
    *(float*)(pThis + 0x28) = ((float(*)(void*))(*(void***)pBody)[0x2A0 / 4])(pBody);
    ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    pMsg[0xA] = 0;
    *(int*)(pMsg + 0xC) = 0;
}

// retail 8230A130 - PROVISIONAL name: handles event type 1 ids 0x0B..0x0E: value -1 posts request 3/1/5/6 respectively, value 2 on 0x0E sets +0x31; handled events are consumed
void AI_cStateMachine2_HandleEvent0B_8230A130(char* pThis, int* pEvent, int nId, short nVal)
{
    short nRequest;
    if (*pEvent != 1)
        return;
    switch (nId)
    {
    case 0xB:
        if (nVal != -1)
            return;
        nRequest = 3;
        break;
    case 0xC:
        if (nVal != -1)
            return;
        nRequest = 1;
        break;
    case 0xD:
        if (nVal != -1)
            return;
        nRequest = 5;
        break;
    case 0xE:
        if (nVal == 2)
        {
            pThis[0x31] = 1;
            *pEvent = 0;
            return;
        }
        if (nVal != -1)
            return;
        nRequest = 6;
        break;
    default:
        return;
    }
    *(short*)(pThis + 0x1A) = nRequest;
    ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    *pEvent = 0;
}

extern char Glob_82E52A92[];   // retail 82E52A92 (state marker)
extern void sub_8230A6B8();    // retail 8230A6B8 (state handler)
extern float sub_82185E90(float a, float b);   // retail 82185E90, declared only

// retail 8230A230 - PROVISIONAL name: releases the owner (calling body virtual 0x170) when not active, sets +0x2C to 1 or 2 from 82185E90(+0x28,+0x24) against the 82BAE734[4] threshold and enters the 82E52A92 state (id 0x0B)
char AI_cStateMachine2_EnterState0B_8230A230(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
    {
        sub_822DB7E8(*(void**)(pThis + 0x10));
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        ((void(*)(void*))(*(void***)pBody)[0x170 / 4])(pBody);
    }
    float f = sub_82185E90(*(float*)(pThis + 0x28), *(float*)(pThis + 0x24));
    *(int*)(pThis + 0x2C) = (f > g_afUnknown82BAE734[4]) ? 1 : 2;
    if (*(char**)(pThis + 4) != Glob_82E52A92)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A92;
        *(void**)(pThis + 8) = (void*)sub_8230A6B8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0xB;
        *(unsigned short*)(pChar + 0x114) = *(unsigned short*)(pThis + 0x18);
    }
    return 1;
}

extern char Glob_82E52A95[];   // retail 82E52A95 (state marker)
extern void sub_8230A700();    // retail 8230A700 (state handler)

// retail 8230A318 - PROVISIONAL name: like EnterState0B without the body virtual; enters the 82E52A95 state (id 0x0D)
char AI_cStateMachine2_EnterState0D_8230A318(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
        sub_822DB7E8(*(void**)(pThis + 0x10));
    float f = sub_82185E90(*(float*)(pThis + 0x28), *(float*)(pThis + 0x24));
    *(int*)(pThis + 0x2C) = (f > g_afUnknown82BAE734[4]) ? 1 : 2;
    if (*(char**)(pThis + 4) != Glob_82E52A95)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A95;
        *(void**)(pThis + 8) = (void*)sub_8230A700;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0xD;
        *(unsigned short*)(pChar + 0x114) = *(unsigned short*)(pThis + 0x18);
    }
    return 1;
}

extern float sub_8221A848(char* p, int n);   // retail 8221A848, declared only
extern void sub_822BB0D8(char* body, float f);   // retail 822BB0D8, declared only
extern float Glob_82BAAE94;   // retail 82BAAE94 (lower wrap bound)
extern float Glob_82BAAEB4;   // retail 82BAAEB4 (wrap period)

// retail 8230A5C0 - PROVISIONAL name: sets body heading (wrapped) from owner object when its id matches, then calls body virtual 0x170
void AI_cStateMachine2_ApplyHeading_8230A5C0(char* pThis, int nId)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pBody = *(char**)(pOwner + 0x104);
    char* pObj = ((char*(*)(char*))(*(void***)pBody)[0x448 / 4])(pBody);
    float f;
    if (*(unsigned char*)(pObj + 0xB0) == nId)
    {
        float f31 = *(float*)(pThis + 0x28);
        float fa = sub_82185E90(f31, *(float*)(pThis + 0x24));
        pObj = ((char*(*)(char*))(*(void***)pBody)[0x448 / 4])(pBody);
        f = fa * sub_8221A848(pObj + 0xC0, 0) + f31;
        if (f < Glob_82BAAE94)
            f = Glob_82BAAEB4 + f;
        if (f > Glob_82BAAEB4)
            f = f - Glob_82BAAEB4;
        pOwner = *(char**)(pThis + 0x10);
        pBody = *(char**)(pOwner + 0x104);
    }
    else
    {
        f = *(float*)(pBody + 0x1044);
    }
    sub_822BB0D8(pBody, f);
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void(*)(char*))(*(void***)pBody)[0x170 / 4])(pBody);
}

// retail 8230AE90 - PROVISIONAL name: handles msg status 2/3 via virtual 0xA0, then virtual 0x78/0x7C
void AI_cStateMachine2_HandleMsgStatus_8230AE90(char* pThis, sActionMsg* pMsg)
{
    void** vt = *(void***)pThis;
    if (pMsg->m_bStatus == 2)
    {
        if (((char(*)(char*, int, int))vt[0xA0 / 4])(pThis, 0, (pMsg->m_b0B >> 6) & 1))
        {
            ((void(*)(char*))(*(void***)pThis)[0x78 / 4])(pThis);
            pMsg->m_bStatus = 0;
        }
        else
            *(float*)(pThis + 0x28) = g_afUnknown82BAE734[4];
    }
    else if (pMsg->m_bStatus == 3)
    {
        if (((char(*)(char*, int, int))vt[0xA0 / 4])(pThis, 1, (pMsg->m_b0B >> 6) & 1))
        {
            ((void(*)(char*))(*(void***)pThis)[0x7C / 4])(pThis);
            pMsg->m_bStatus = 0;
        }
    }
}

extern void sub_8230BDD8();   // retail 8230BDD8 (state handler)

// retail 8230B238 - PROVISIONAL name: activates states, sets owner flag from sub-object, enters 82E52A96 state (id 5)
char AI_cStateMachine2_EnterState05_8230B238(char* pThis)
{
    sub_822DB8B8(*(void**)(pThis + 0x10));
    char* pSub = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    ((void(*)(char*, int))(*(void***)pSub)[0x424 / 4])(pSub, 3);
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char bFlag = (*(int*)(pSub + 0x4B0) == 3) ? 1 : 0;
    pOwner[0x120] = (pOwner[0x120] & 0x7F) | (bFlag << 7);
    if (*(char**)(pThis + 4) != Glob_82E52A96)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A96;
        *(void**)(pThis + 8) = (void*)sub_8230BDD8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49F] = 5;
        *(unsigned short*)(pChar + 0x116) = *(unsigned short*)(pThis + 0x18);
        *(float*)(pThis + 0x28) = g_afUnknown82BAE734[4];
    }
    return 1;
}

extern int Glob_8306BC78;   // retail 8306BC78 (class id for the +0x34 type test)

// retail 8230B780 - PROVISIONAL name: if the owner's +0x470 object passes the 8306BC78 type test, calls its virtuals 0x428/0x490, sets +0x2E and posts HUD message 0x3D when the owner body is the linked one
char AI_cStateMachine2_NotifyHud3D_8230B780(char* pThis)
{
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pObj != 0)
    {
        if (((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BC78))
            pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        else
            pObj = 0;
    }
    if (pObj != 0)
    {
        ((void(*)(char*))(*(void***)pObj)[0x428 / 4])(pObj);
        ((void(*)(char*))(*(void***)pObj)[0x490 / 4])(pObj);
        pThis[0x2E] = 1;
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pLinked = 0;
        if (g_pUnknown82DE3F3C != 0 && *(int*)(g_pUnknown82DE3F3C + 0x124) != 0)
            pLinked = *(char**)(g_pUnknown82DE3F3C + 0x124) - 0x20;
        if (pBody == pLinked)
        {
            sHudMessage hudMsg;
            hudMsg.nID = 0x3D;
            hudMsg.nParam = 0;
            g_pHud_82DE40A8->PostMessage(hudMsg);
        }
    }
    return 1;
}

extern char Glob_82E52A98[];   // retail 82E52A98 (state marker)

// retail 8230BA40 - PROVISIONAL name: enters the 82E52A98 state (id 0x0B, handler = default) when the owner's +0x470 object passes the 8306BC78 type test
char AI_cStateMachine2_EnterState0B2_8230BA40(char* pThis)
{
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pObj != 0
        && ((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BC78)
        && *(int*)(*(char**)(pThis + 0x10) + 0x470) != 0
        && *(char**)(pThis + 4) != Glob_82E52A98)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A98;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49F] = 0xB;
        *(unsigned short*)(pChar + 0x116) = *(unsigned short*)(pThis + 0x18);
    }
    return 1;
}

extern void sub_8230C2F8(char* pThis, char* pMsg);   // retail 8230C2F8, declared only

// retail 8230BB40 - PROVISIONAL name: fills msg (+0x24 float from owner +0x470 object virtual 0x4D0, +0x40 from this+0x2D), clears +0x2D and forwards to 8230C2F8
void AI_cStateMachine2_FillMsg_8230BB40(char* pThis, char* pMsg)
{
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pObj != 0)
    {
        if (((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BC78))
            pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        else
            pObj = 0;
    }
    if (pObj != 0)
    {
        *(float*)(pMsg + 0x24) = ((float(*)(char*))(*(void***)pObj)[0x4D0 / 4])(pObj);
        pMsg[0x40] = pThis[0x2D];
    }
    pThis[0x2D] = 0;
    sub_8230C2F8(pThis, pMsg);
}

// retail 8230C018 - PROVISIONAL name: sends a kind-8 message when the owner +0x470 object exists and owner[0x49B] bit 6 is set; else forwards to virtual 0x6C
char AI_cStateMachine2_SendKind8Flag_8230C018(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(int*)(pOwner + 0x470) == 0 || (*(unsigned char*)(pOwner + 0x49B) & 0x40) == 0)
        return ((char(*)(char*))(*(void***)pThis)[0x6C / 4])(pThis);
    sActionMsg msg;
    msg.m_pType = Glob_82089DF0;
    msg.m_n04 = 0;
    msg.m_b10 = 0;
    msg.m_b08 = 8;
    msg.m_b0B &= 0x1F;
    msg.m_b09 = 2;
    *(float*)&msg.m_n0C = Glob_820722DC;
    msg.m_bStatus = 1;
    int nFlag = 0;
    if ((*(unsigned char*)(pOwner + 0x49C) & 1) == 0 || (*(unsigned char*)(pOwner + 0x494) & 1) != 0)
        nFlag = 1;
    msg.m_b10 = pThis[0x24];
    msg.m_b0B = (msg.m_b0B & 0xBF) | (nFlag << 6);
    cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
    return msg.m_bStatus == 0;
}

extern const double g_d820ED510;   // retail 820ED510
extern const double g_d820ED708;   // retail 820ED708
extern char Glob_82E52A9A[];   // retail 82E52A9A (state marker)

// retail 8230C450 - PROVISIONAL name: adds a marker-dependent constant plus the bytes at +0x2C/+0x24 into the body stat block, then runs the common helper
void AI_cStateMachine2_AccumulateStatsMarker_8230C450(char* pThis)
{
    char* pMarker = *(char**)(pThis + 4);
    if (pMarker == Glob_82E52A21)
    {
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = *(double*)(pStat + 0x38) + g_d820ED510;
    }
    else if (pMarker == Glob_82E52A9A)
    {
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = *(double*)(pStat + 0x38) + g_d820ED708;
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x2C));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x24));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    sub_822DEFD0(pThis);
}

// retail 8230C560 - PROVISIONAL name: processes pending request +0x1A (1/2/4) via virtuals 0x64/0x60/0x68 when owner[0x49B] bit 6 is set, then fires the +0x1C callback
void AI_cStateMachine2_ProcessRequest_8230C560(char* pThis)
{
    if (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49B) & 0x40)
    {
        short nReq = *(short*)(pThis + 0x1A);
        if (nReq == 1)
        {
            ((void(*)(char*, int))(*(void***)pThis)[0x64 / 4])(pThis, 0);
            *(short*)(pThis + 0x1A) = 0;
        }
        else if (nReq == 2)
        {
            if (((char(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis))
                *(short*)(pThis + 0x1A) = 0;
        }
        else if (nReq == 4)
        {
            ((void(*)(char*))(*(void***)pThis)[0x68 / 4])(pThis);
            *(short*)(pThis + 0x1A) = 0;
        }
    }
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

extern char sub_8230C3D8(char* pThis);   // retail 8230C3D8, declared only
extern bool cActionManager_IsHeldItemUsable_822D8F00(char* pThis);
extern char Glob_82E52A9B[];   // retail 82E52A9B (state marker)
extern void sub_8230CCB8();   // retail 8230CCB8 (state handler)

// retail 8230CBD8 - PROVISIONAL name: enters the 82E52A9B state (id 4) when 8230C3D8 passes, else picks pending request 1 or 4
void AI_cStateMachine2_TryEnterState04_8230CBD8(char* pThis)
{
    if (sub_8230C3D8(pThis))
    {
        if (*(char**)(pThis + 4) != Glob_82E52A9B)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            char* pChar = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A9B;
            *(void**)(pThis + 8) = (void*)sub_8230CCB8;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            pChar[0x49F] = 4;
            *(unsigned short*)(pChar + 0x116) = *(unsigned short*)(pThis + 0x18);
        }
    }
    else
    {
        short nReq;
        if (((char(*)(char*))(*(void***)pThis)[0x7C / 4])(pThis))
            nReq = 1;
        else if (cActionManager_IsHeldItemUsable_822D8F00(*(char**)(pThis + 0x10)))
            nReq = 4;
        else
            return;
        *(short*)(pThis + 0x1A) = nReq;
    }
}

// retail 8230CCB8 - PROVISIONAL name: state update; below the 82070428 threshold requests 1/2 and sets the body object's 0x974/0x98C fields, else tries pending request 4
void AI_cStateMachine2_Update04_8230CCB8(char* pThis)
{
    if (*(float*)(pThis + 0x28) < g_f82070428)
    {
        short nReq = 1;
        if (!((char(*)(char*))(*(void***)pThis)[0x7C / 4])(pThis))
            nReq = 2;
        *(short*)(pThis + 0x1A) = nReq;
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = (char*)((void*(*)(void*))(*(void***)pBody)[0x448 / 4])(pBody) + 0xC0;
        *(float*)(pObj + 0x974) = g_f8207047C;
        pObj[0x98C] |= 0x20;
    }
    else if (cActionManager_IsHeldItemUsable_822D8F00(*(char**)(pThis + 0x10)))
    {
        *(short*)(pThis + 0x1A) = 4;
    }
}

// retail 8230CD80 - PROVISIONAL name: on msg status 6 calls the 0x141C subobject's virtual 0x118(2, 0xE, 1), then virtual 0x78 when virtual 0x84 or msg bit 6 is set
void AI_cStateMachine2_HandleMsg6_8230CD80(char* pThis, sActionMsg* pMsg)
{
    if (pMsg->m_bStatus == 6)
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (*(char**)(pBody + 0x141C) != 0 && *(char**)(pBody + 0x141C) - 0x20 != 0)
        {
            char* pSub = *(char**)(pBody + 0x141C) - 0x20;
            ((void(*)(char*, int, int, int))(*(void***)pSub)[0x118 / 4])(pSub, 2, 0xE, 1);
        }
        if (((char(*)(char*))(*(void***)pThis)[0x84 / 4])(pThis) || (pMsg->m_b0B & 0x40))
        {
            ((void(*)(char*))(*(void***)pThis)[0x78 / 4])(pThis);
            pMsg->m_bStatus = 0;
        }
    }
}

// retail 8230D110 - PROVISIONAL name: when flag bit 30 and +0x2A are set and owner[0x120] bit 6 is set, calls virtual 0x424 on the +0x474/+0x470 objects (2/3), updates owner[0x120] flags, then finishes
void AI_cStateMachine2_Finish3_8230D110(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) && *(unsigned short*)(pThis + 0x2A) != 0
        && (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x40))
    {
        char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x474);
        if (pObj != 0)
            ((void(*)(char*, int))(*(void***)pObj)[0x424 / 4])(pObj, 2);
        *(*(char**)(pThis + 0x10) + 0x120) &= 0xBF;
        pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        if (pObj != 0)
        {
            ((void(*)(char*, int))(*(void***)pObj)[0x424 / 4])(pObj, 3);
            *(*(char**)(pThis + 0x10) + 0x120) |= 0x80;
        }
    }
    AI_cStateMachine2_Finish2_8230BE10(pThis);
}

extern char sub_8230D9C0(char* pThis);   // retail 8230D9C0, declared only
extern void sub_8230D858(char* pThis);   // retail 8230D858, declared only
extern char sub_8230D6F0(char* pThis);   // retail 8230D6F0, declared only

// retail 8230D1D8 - PROVISIONAL name: processes pending request +0x1A (2..6) when owner[0x49B] bit 6 is set, then fires the +0x1C callback
void AI_cStateMachine2_ProcessRequest2_8230D1D8(char* pThis)
{
    if (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49B) & 0x40)
    {
        short nReq = *(short*)(pThis + 0x1A);
        char bRes;
        switch (nReq)
        {
        case 2:
            bRes = ((char(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis);
            if (bRes) *(short*)(pThis + 0x1A) = 0;
            break;
        case 3:
            bRes = sub_8230D9C0(pThis);
            if (bRes) *(short*)(pThis + 0x1A) = 0;
            break;
        case 4:
            sub_8230D858(pThis);
            *(short*)(pThis + 0x1A) = 0;
            break;
        case 5:
            bRes = sub_8230D6F0(pThis);
            *(short*)(pThis + 0x1A) = bRes ? 0 : 3;
            break;
        case 6:
            bRes = ((char(*)(char*))(*(void***)pThis)[0x6C / 4])(pThis);
            if (bRes) *(short*)(pThis + 0x1A) = 0;
            break;
        }
    }
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

extern void sub_8230D490(char* pThis, int n);   // retail 8230D490, declared only
extern char Glob_82E52A9D[];   // retail 82E52A9D (state marker)

// retail 8230D320 - PROVISIONAL name: on msg status 5, when virtual 0x78(msg+4) accepts, activates states and enters the 82E52A9D state (id 2)
void AI_cStateMachine2_HandleMsg5_8230D320(char* pThis, sActionMsg* pMsg)
{
    if (pMsg->m_bStatus == 5)
    {
        if (((char(*)(char*, int))(*(void***)pThis)[0x78 / 4])(pThis, pMsg->m_n04))
        {
            int n = pMsg->m_n04;
            sub_822DB8B8(*(void**)(pThis + 0x10));
            sub_8230D490(pThis, n);
            if (*(char**)(pThis + 4) != Glob_82E52A9D)
            {
                ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
                char* pChar = *(char**)(pThis + 0x10);
                *(char**)(pThis + 4) = Glob_82E52A9D;
                *(void**)(pThis + 8) = (void*)sub_82299000;
                *(void**)(pThis + 0xC) = (void*)sub_82299000;
                pChar[0x49F] = 2;
                *(unsigned short*)(pChar + 0x116) = *(unsigned short*)(pThis + 0x18);
            }
            pMsg->m_bStatus = 0;
        }
    }
}

// retail 8230D3E0 - PROVISIONAL name: event type 2, id 2: val 0 requests 4 then 5 (when owner +0x1AC is set), val -1 requests 3; clears the event
void AI_cStateMachine2_HandleEvent2_8230D3E0(char* pThis, int* pEvent, int nId, short nVal)
{
    if (*pEvent == 2 && nId == 2)
    {
        short nReq;
        if (nVal == 0)
        {
            if (*(int*)(*(char**)(pThis + 0x10) + 0x1AC) != 0)
            {
                *(short*)(pThis + 0x1A) = 4;
                ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
                nReq = 5;
                *(short*)(pThis + 0x1A) = nReq;
                ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
            }
        }
        else if (nVal == -1)
        {
            nReq = 3;
            *(short*)(pThis + 0x1A) = nReq;
            ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
        }
        else
            return;
        *pEvent = 0;
    }
}

// retail 8230DF80 - PROVISIONAL name: accumulates the bytes at +0x28/+0x29/+0x24 into the body stat block, then runs the common helper
void AI_cStateMachine2_AccumulateStats3_8230DF80(char* pThis)
{
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x28));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x29));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x24));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    sub_822DEFD0(pThis);
}

// retail 8230E040 - PROVISIONAL name: when flag bit 30 is set, +0x28 is 0 and owner[0x120] bit 3 is set, calls virtuals 0x4E8/0x4EC on the type-tested +0x470 object, then finishes
void AI_cStateMachine2_Finish4_8230E040(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) && *(unsigned char*)(pThis + 0x28) == 0
        && (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x08))
    {
        char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        if (pObj != 0)
        {
            if (((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BC78))
                pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
            else
                pObj = 0;
        }
        if (pObj != 0)
        {
            ((void(*)(char*))(*(void***)pObj)[0x4E8 / 4])(pObj);
            ((void(*)(char*))(*(void***)pObj)[0x4EC / 4])(pObj);
        }
    }
    AI_cStateMachine2_Finish2_8230BE10(pThis);
}

// retail 8230E348 - PROVISIONAL name: event type 2, ids 0xC..0xD: val 5 requests 4, val -1 requests 5, val 2 sets +0x29 and pokes the 0x141C subobject (virtual 0x118), val 0xA sets owner +0x1B4 = 3; clears the event
void AI_cStateMachine2_HandleEvent2C_8230E348(char* pThis, int* pEvent, int nId, short nVal)
{
    if (*pEvent != 2 || nId < 0xC || nId > 0xD)
        return;
    if (nVal == 5)
    {
        *(short*)(pThis + 0x1A) = 4;
        ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
    }
    else if (nVal == -1)
    {
        *(short*)(pThis + 0x1A) = 5;
        ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
    }
    else if (nVal == 2)
    {
        pThis[0x29] = 1;
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (*(char**)(pBody + 0x141C) != 0 && *(char**)(pBody + 0x141C) - 0x20 != 0)
        {
            char* pSub = *(char**)(pBody + 0x141C) - 0x20;
            ((void(*)(char*, int, int, int))(*(void***)pSub)[0x118 / 4])(pSub, 2, 0xC, 3);
        }
    }
    else if (nVal == 0xA)
    {
        *(int*)(*(char**)(pThis + 0x10) + 0x1B4) = 3;
    }
    *pEvent = 0;
}

extern char Glob_82E52A9E[];   // retail 82E52A9E (state marker)

// retail 8230E4F8 - PROVISIONAL name: clears +0x28, activates states, sets owner[0x120] bit 7, calls virtuals 0x424(3)/0x42C on the +0x470 object and enters the 82E52A9E state (id 0xC/0xD by body[0x929] bits)
char AI_cStateMachine2_EnterStateC_8230E4F8(char* pThis)
{
    pThis[0x28] = 0;
    sub_822DB8B8(*(void**)(pThis + 0x10));
    *(*(char**)(pThis + 0x10) + 0x120) |= 0x80;
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    ((void(*)(char*, int))(*(void***)pObj)[0x424 / 4])(pObj, 3);
    ((void(*)(char*))(*(void***)pObj)[0x42C / 4])(pObj);
    if (*(char**)(pThis + 4) != Glob_82E52A9E)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A9E;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        unsigned char b = *(unsigned char*)(*(char**)(pChar + 0x104) + 0x929);
        char nId = 0xC;
        if ((b & 0x04) || (b & 0x02))
            nId = 0xD;
        pChar[0x49F] = nId;
        *(unsigned short*)(pChar + 0x116) = *(unsigned short*)(pThis + 0x18);
    }
    return 1;
}

// retail 8230E5F8 - PROVISIONAL name: sets +0x28 and calls virtuals 0x4E8/0x4EC on the type-tested +0x470 object
char AI_cStateMachine2_Begin4E8_8230E5F8(char* pThis)
{
    pThis[0x28] = 1;
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pObj != 0)
    {
        if (((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BC78))
            pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        else
            pObj = 0;
    }
    if (pObj != 0)
    {
        ((void(*)(char*))(*(void***)pObj)[0x4E8 / 4])(pObj);
        ((void(*)(char*))(*(void***)pObj)[0x4EC / 4])(pObj);
    }
    return 1;
}

// retail 8230E7E0 - PROVISIONAL name: fills msg +0x20 from virtual 0x50C of the type-tested +0x470 object, clamps it to the 82070428 minimum and forwards to 8230C2F8
void AI_cStateMachine2_FillMsgClamp_8230E7E0(char* pThis, char* pMsg)
{
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pObj != 0)
    {
        if (((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BC78))
            pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        else
            pObj = 0;
    }
    if (pObj != 0)
        *(float*)(pMsg + 0x20) = ((float(*)(char*))(*(void***)pObj)[0x50C / 4])(pObj);
    if (*(float*)(pMsg + 0x20) < g_f82070428)
        *(float*)(pMsg + 0x20) = g_f82070428;
    sub_8230C2F8(pThis, pMsg);
}

#include "character/cCharacterInterface.h"
extern char* sub_82357B10(char* pInv);   // retail 82357B10, declared only

// retail 8230F548 - PROVISIONAL name: picks the next usable (or fallback) item from the owner's inventory (owner+0x1C0), sets it current, calls virtual 0x424 on the +0x470 object and the item, sets +0x2E
char AI_cStateMachine2_SelectNextItem_8230F548(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pItem = ((cEquipmentInventory*)(pOwner + 0x1C0))->Unknown823578E8();
    if (pItem == 0)
        pItem = sub_82357B10(pOwner + 0x1C0);
    if (pItem != 0)
    {
        char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        ((void(*)(char*, int))(*(void***)pObj)[0x424 / 4])(pObj, 2);
        ((cEquipmentInventory*)(*(char**)(pThis + 0x10) + 0x1C0))->Unknown82357890(*(int*)(pItem + 0x98));
        ((void(*)(char*, int))(*(void***)pItem)[0x424 / 4])(pItem, 3);
    }
    pThis[0x2E] = 1;
    return 1;
}

// retail 8230F860 - PROVISIONAL name: pokes the 0x141C subobject (virtual 0x118: 2, 7, 3), sets the body object's 0x974/0x98C fields when +0x2C is set, then tail-calls virtual 0x6C
char AI_cStateMachine2_Finish6C_8230F860(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (*(char**)(pBody + 0x141C) != 0 && *(char**)(pBody + 0x141C) - 0x20 != 0)
    {
        char* pSub = *(char**)(pBody + 0x141C) - 0x20;
        ((void(*)(char*, int, int, int))(*(void***)pSub)[0x118 / 4])(pSub, 2, 7, 3);
    }
    if (pThis[0x2C] != 0)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = (char*)((void*(*)(void*))(*(void***)pBody)[0x448 / 4])(pBody) + 0xC0;
        *(float*)(pObj + 0x974) = Glob_820722DC;
        pObj[0x98C] |= 0x20;
    }
    return ((char(*)(char*))(*(void***)pThis)[0x6C / 4])(pThis);
}

// retail 82310880 - PROVISIONAL name: with a +0x470 object calls its virtual 0x424(3), sets owner[0x120] bit 7 and virtual 0x60, else virtual 0x6C; then pokes the 0x141C subobject (virtual 0x118: 2, 0xD, 3)
char AI_cStateMachine2_Begin60Or6C_82310880(char* pThis)
{
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pObj != 0)
    {
        ((void(*)(char*, int))(*(void***)pObj)[0x424 / 4])(pObj, 3);
        *(*(char**)(pThis + 0x10) + 0x120) |= 0x80;
        ((void(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis);
    }
    else
    {
        ((void(*)(char*))(*(void***)pThis)[0x6C / 4])(pThis);
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (*(char**)(pBody + 0x141C) != 0 && *(char**)(pBody + 0x141C) - 0x20 != 0)
    {
        char* pSub = *(char**)(pBody + 0x141C) - 0x20;
        ((void(*)(char*, int, int, int))(*(void***)pSub)[0x118 / 4])(pSub, 2, 0xD, 3);
    }
    return 1;
}

extern int Glob_8306BC4C;   // retail 8306BC4C (class id for the +0x34 type test)

// retail 823109D8 - PROVISIONAL name: true when the owner's +0x474 object passes the 8306BC4C type test and owner[0x49B] allows; falls back to CanTrigger(1)
char AI_cStateMachine2_CanUse474_823109D8(char* pThis, char bArg)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pObj = *(char**)(pOwner + 0x474);
    if (pObj == 0 || !((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BC4C))
        return 0;
    pOwner = *(char**)(pThis + 0x10);
    unsigned char b = *(unsigned char*)(pOwner + 0x49B);
    if ((b & 0x40) == 0)
        return 0;
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) && bArg != 0)
        return 1;
    if ((b & 0x20) == 0 || (b & 0x04) == 0)
        return 0;
    if (*(unsigned char*)(pOwner + 0x121) & 0x20)
        return 0;
    return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
}

// retail 82311920 - PROVISIONAL name: send a kind-5 message (sub 7, status 4) and post HUD message 0x2F when the owner body is the linked one; true when the message was accepted
char AI_cStateMachine2_SendKind5Hud2F_82311920(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_8208B0FC;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 7;
    msg.m_bStatus = 4;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLinked = 0;
    if (g_pUnknown82DE3F3C != 0 && *(int*)(g_pUnknown82DE3F3C + 0x124) != 0)
        pLinked = *(char**)(g_pUnknown82DE3F3C + 0x124) - 0x20;
    if (pBody == pLinked)
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x2F;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
    }
    return msg.m_bStatus == 0;
}

extern char Glob_82E52AA8[];   // retail 82E52AA8 (state marker)
extern void sub_82311A60();   // retail 82311A60 (state handler)

// retail 82311828 - PROVISIONAL name: enters the 82E52AA8 state (id 0x17) and posts HUD message 0x2F when the owner body is the linked one
char AI_cStateMachine2_EnterState17_82311828(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
        sub_822DB7E8(*(void**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52AA8)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA8;
        *(void**)(pThis + 8) = (void*)sub_82311A60;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x17;
        *(unsigned short*)(pChar + 0x114) = *(unsigned short*)(pThis + 0x18);
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLinked = 0;
    if (g_pUnknown82DE3F3C != 0 && *(int*)(g_pUnknown82DE3F3C + 0x124) != 0)
        pLinked = *(char**)(g_pUnknown82DE3F3C + 0x124) - 0x20;
    if (pBody == pLinked)
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x2F;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
    }
    return 1;
}

extern char Glob_82E52AA7[];   // retail 82E52AA7 (state marker)
extern void sub_823119F8();   // retail 823119F8 (state handler)

// retail 82311730 - PROVISIONAL name: enters the 82E52AA7 state (id 0x14) and posts HUD message 0x2E when the owner body is the linked one
char AI_cStateMachine2_EnterState14_82311730(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
        sub_822DB7E8(*(void**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52AA7)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA7;
        *(void**)(pThis + 8) = (void*)sub_823119F8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x14;
        *(unsigned short*)(pChar + 0x114) = *(unsigned short*)(pThis + 0x18);
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLinked = 0;
    if (g_pUnknown82DE3F3C != 0 && *(int*)(g_pUnknown82DE3F3C + 0x124) != 0)
        pLinked = *(char**)(g_pUnknown82DE3F3C + 0x124) - 0x20;
    if (pBody == pLinked)
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x2E;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
    }
    return 1;
}

// retail 823101F0 - PROVISIONAL name: event type 2; id 0xE val -1 sets owner state id 0xF/0x10 (by +0x33); id 0x10 val 2 sets +0x30, val 1/-1 request 2/3; clears the event
void AI_cStateMachine2_HandleEvent2E_823101F0(char* pThis, int* pEvent, int nId, short nVal)
{
    if (*pEvent != 2)
        return;
    if (nId == 0xE)
    {
        if (nVal != -1)
            return;
        char* pChar = *(char**)(pThis + 0x10);
        unsigned short nShort = *(unsigned short*)(pThis + 0x18);
        unsigned char b33 = *(unsigned char*)(pThis + 0x33);
        *(unsigned short*)(pChar + 0x116) = nShort;
        char nState = 0xF;
        if (b33 != 0)
            nState = 0x10;
        pChar[0x49F] = nState;
    }
    else if (nId == 0x10)
    {
        if (nVal == 2)
        {
            pThis[0x30] = 1;
        }
        else if (nVal == 1)
        {
            *(short*)(pThis + 0x1A) = 2;
            ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
        }
        else if (nVal == -1)
        {
            *(short*)(pThis + 0x1A) = 3;
            ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
        }
        else
            return;
    }
    else
        return;
    *pEvent = 0;
}

// retail 8230F0D8 - PROVISIONAL name: event type 2, ids 6/7/8: val 0 requests (2/8/5), val -1 or 2 requests (3/9/6); calls virtual 0x1C and clears the event
void AI_cStateMachine2_HandleEvent2F_8230F0D8(char* pThis, int* pEvent, int nId, short nVal)
{
    if (*pEvent != 2)
        return;
    short nReq;
    if (nId == 6)
    {
        if (nVal == -1 || nVal == 2) nReq = 3;
        else if (nVal == 0) nReq = 2;
        else return;
    }
    else if (nId == 7)
    {
        if (nVal == -1 || nVal == 2) nReq = 9;
        else if (nVal == 0) nReq = 8;
        else return;
    }
    else if (nId == 8)
    {
        if (nVal == -1 || nVal == 2) nReq = 6;
        else if (nVal == 0) nReq = 5;
        else return;
    }
    else
        return;
    *(short*)(pThis + 0x1A) = nReq;
    ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
    *pEvent = 0;
}

extern char Glob_82E52A9F[];   // retail 82E52A9F (state marker)

// retail 8230F440 - PROVISIONAL name: activates states, adjusts owner[0x120] flags, equips via the +0x470 object (virtual 0x424(3)), stores the current item's virtual 0x420 result at +0x28 and enters the 82E52A9F state (id 6)
char AI_cStateMachine2_EnterState06_8230F440(char* pThis)
{
    sub_822DB8B8(*(void**)(pThis + 0x10));
    pThis[0x2E] = 0;
    *(*(char**)(pThis + 0x10) + 0x120) |= 0x80;
    *(*(char**)(pThis + 0x10) + 0x120) &= 0xEF;
    *(*(char**)(pThis + 0x10) + 0x120) &= 0xDF;
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    ((void(*)(char*, int))(*(void***)pObj)[0x424 / 4])(pObj, 3);
    char* pItem = ((cEquipmentInventory*)(*(char**)(pThis + 0x10) + 0x1C0))->Unknown823578E8();
    *(int*)(pThis + 0x28) = ((int(*)(char*))(*(void***)pItem)[0x420 / 4])(pItem);
    if (*(char**)(pThis + 4) != Glob_82E52A9F)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A9F;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49F] = 6;
        *(unsigned short*)(pChar + 0x116) = *(unsigned short*)(pThis + 0x18);
    }
    return 1;
}

extern char Glob_82E52AA0[];   // retail 82E52AA0 (state marker)

// retail 8230F768 - PROVISIONAL name: like EnterState06 but uses the +0x470 object's own virtual 0x420 and enters the 82E52AA0 state (id 8)
char AI_cStateMachine2_EnterState08_8230F768(char* pThis)
{
    sub_822DB8B8(*(void**)(pThis + 0x10));
    *(*(char**)(pThis + 0x10) + 0x120) |= 0x80;
    *(*(char**)(pThis + 0x10) + 0x120) &= 0xEF;
    *(*(char**)(pThis + 0x10) + 0x120) &= 0xDF;
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    ((void(*)(char*, int))(*(void***)pObj)[0x424 / 4])(pObj, 3);
    *(int*)(pThis + 0x28) = ((int(*)(char*))(*(void***)pObj)[0x420 / 4])(pObj);
    if (*(char**)(pThis + 4) != Glob_82E52AA0)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA0;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49F] = 8;
        *(unsigned short*)(pChar + 0x116) = *(unsigned short*)(pThis + 0x18);
    }
    return 1;
}

extern char Glob_82E52AA1[];   // retail 82E52AA1 (state marker)

// retail 8230F930 - PROVISIONAL name: like EnterState08 with flags 0x7F/0xEF/0xDF cleared and 0x04 set, virtual 0x424(2), +0x2D = 1; enters the 82E52AA1 state (id 7)
char AI_cStateMachine2_EnterState07_8230F930(char* pThis)
{
    sub_822DB8B8(*(void**)(pThis + 0x10));
    pThis[0x2D] = 1;
    *(*(char**)(pThis + 0x10) + 0x120) &= 0x7F;
    *(*(char**)(pThis + 0x10) + 0x120) &= 0xEF;
    *(*(char**)(pThis + 0x10) + 0x120) &= 0xDF;
    *(*(char**)(pThis + 0x10) + 0x120) |= 0x04;
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    ((void(*)(char*, int))(*(void***)pObj)[0x424 / 4])(pObj, 2);
    *(int*)(pThis + 0x28) = ((int(*)(char*))(*(void***)pObj)[0x420 / 4])(pObj);
    if (*(char**)(pThis + 4) != Glob_82E52AA1)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA1;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49F] = 7;
        *(unsigned short*)(pChar + 0x116) = *(unsigned short*)(pThis + 0x18);
    }
    return 1;
}

// retail 8230FD98 - PROVISIONAL name: when flag bit 30 is set, releases the +0x474 object (virtual 0x424(2)) unless +0x32, clears owner[0x120] bit 6 and sets bit 4 when the +0x470 object exists and bit 7 is clear; then clears/resets
void AI_cStateMachine2_Release474_8230FD98(char* pThis)
{
    if ((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1)
    {
        if (*(unsigned char*)(pThis + 0x32) == 0)
        {
            char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x474);
            if (pObj != 0)
            {
                if (((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BC4C))
                    pObj = *(char**)(*(char**)(pThis + 0x10) + 0x474);
                else
                    pObj = 0;
            }
            if (pObj != 0)
                ((void(*)(char*, int))(*(void***)pObj)[0x424 / 4])(pObj, 2);
        }
        char* pOwner = *(char**)(pThis + 0x10);
        pOwner[0x120] &= 0xBF;
        pOwner = *(char**)(pThis + 0x10);
        if (*(int*)(pOwner + 0x470) != 0 && (*(unsigned char*)(pOwner + 0x120) & 0x80) == 0)
            pOwner[0x120] |= 0x10;
    }
    AI_cStateMachine2_ClearOrReset_822DF0F8((int*)pThis);
}

extern char sub_823102E8(char* pThis);   // retail 823102E8, declared only
extern char sub_82310458(char* pThis);   // retail 82310458, declared only

// retail 8230FE88 - PROVISIONAL name: processes pending request +0x1A (1..5), then fires the +0x1C callback
void AI_cStateMachine2_ProcessRequest3_8230FE88(char* pThis)
{
    char bRes = 0;
    bool bClear;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        if (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xBB) & 1)
        {
            bRes = sub_823102E8(pThis);
            bClear = bRes != 0;
        }
        else
        {
            sub_823102E8(pThis);
            sub_82310458(pThis);
            AI_cStateMachine2_Begin60Or6C_82310880(pThis);
            bClear = true;
        }
        break;
    case 2:
        bClear = sub_82310458(pThis) != 0;
        break;
    case 3:
        bClear = AI_cStateMachine2_Begin60Or6C_82310880(pThis) != 0;
        break;
    case 4:
        bClear = ((char(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis) != 0;
        break;
    case 5:
        bClear = ((char(*)(char*))(*(void***)pThis)[0x6C / 4])(pThis) != 0;
        break;
    default:
        bClear = false;
        break;
    }
    if (bClear)
        *(short*)(pThis + 0x1A) = 0;
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

extern char sub_82307768(char* pThis, char* pObj, float f, char* pOut);   // retail 82307768, declared only
extern void sub_82306D58(char* pThis);   // retail 82306D58, declared only
extern void sub_82307D30(char* pThis);   // retail 82307D30, declared only
extern void sub_82307D88();   // retail 82307D88 (state handler)
extern char Glob_82E52A87[];   // retail 82E52A87 (state marker)
extern const float g_f8207288C;   // retail 8207288C

// retail 82306E30 - PROVISIONAL name: tries 82307768 against the body's +0x20 subobject; on success enters the 82E52A87 state, else runs 82306D58
char AI_cStateMachine2_TryEnter87_82306E30(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pSubObj = pBody + 0x20;
    char* pRes = ((char*(*)(char*))(*(void***)pSubObj)[0xC / 4])(pSubObj);
    if (!sub_82307768(pThis, pRes, g_f8207288C, pThis + 0x30))
    {
        sub_82306D58(pThis);
    }
    else
    {
        if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
            sub_822DB7E8(*(void**)(pThis + 0x10));
        sub_822D9730(*(char**)(pThis + 0x10));
        AI_cStateMachine2_SendMsg8Id2_82307048(pThis);
        if (*(char**)(pThis + 4) != Glob_82E52A87)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A87;
            *(void**)(pThis + 8) = (void*)sub_82307D88;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            sub_82307D30(pThis);
        }
    }
    return 1;
}

extern void sub_822D92D0(char* pChar);   // retail 822D92D0, declared only
extern char Glob_82E52A88[];   // retail 82E52A88 (state marker)

// retail 82306F38 - PROVISIONAL name: stamps owner+0x10C with the game time plus the body's 0x4D4 object field, then sends a kind-2 message (type 82089DA8) flagged when in the 82E52A88 state
char AI_cStateMachine2_SendKind2Msg2_82306F38(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pBody = *(char**)(pOwner + 0x104);
    *(unsigned*)(pOwner + 0x10C) = *(unsigned*)(*(char**)(pBody + 0x4D4) + 0x36C) + g_nUnknown8307107C;
    if (*(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x934) != 0)
        sub_822D92D0(*(char**)(pThis + 0x10));
    *(*(char**)(pThis + 0x10) + 0x120) |= 0x20;
    sActionMsg msg;
    msg.m_pType = Glob_82089DA8;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_n0C = 1;
    *(float*)&msg.m_f14 = Glob_820722DC;
    msg.m_b10 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 2;
    if (*(char**)(pThis + 4) == Glob_82E52A88)
        msg.m_b0B |= 0x40;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
    return msg.m_bStatus == 0;
}

extern char Glob_82E52A91[];   // retail 82E52A91 (state marker)
extern void sub_82309748();   // retail 82309748 (state handler)

// retail 82309478 - PROVISIONAL name: when the owner's 0x492/0x493/0x494 flags allow, switches to the 82E52A91 state if the body value at +0x1048 exceeds the threshold; otherwise requests 1
void AI_cStateMachine2_Update91_82309478(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    bool bA = (*(unsigned char*)(pOwner + 0x493) & 0x20) || (*(unsigned char*)(pOwner + 0x492) & 0x20);
    bool bB = bA && (*(unsigned char*)(pOwner + 0x493) & 0x80) == 0;
    if (bB && (*(unsigned char*)(pOwner + 0x494) & 0x02))
    {
        float f = *(float*)(*(char**)(pOwner + 0x104) + 0x1048);
        if (fabsf(f) > g_f820EDB08 && *(char**)(pThis + 4) != Glob_82E52A91)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A91;
            *(void**)(pThis + 8) = (void*)sub_82309748;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cStateMachine2_EnterState0A_823096B8(pThis);
        }
    }
    else
    {
        *(short*)(pThis + 0x1A) = 1;
    }
}

// retail 82309598 - PROVISIONAL name: same as Update91_82309478 but gated on owner[0x492] bit 1 instead of owner[0x494]
void AI_cStateMachine2_Update91B_82309598(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    bool bA = (*(unsigned char*)(pOwner + 0x493) & 0x20) || (*(unsigned char*)(pOwner + 0x492) & 0x20);
    bool bB = bA && (*(unsigned char*)(pOwner + 0x493) & 0x80) == 0;
    if (bB && (*(unsigned char*)(pOwner + 0x492) & 0x02))
    {
        float f = *(float*)(*(char**)(pOwner + 0x104) + 0x1048);
        if (fabsf(f) > g_f820EDB08 && *(char**)(pThis + 4) != Glob_82E52A91)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A91;
            *(void**)(pThis + 8) = (void*)sub_82309748;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cStateMachine2_EnterState0A_823096B8(pThis);
        }
    }
    else
    {
        *(short*)(pThis + 0x1A) = 1;
    }
}

extern const float g_f820722D0;   // retail 820722D0
extern char sub_82308E98(char* pThis);   // retail 82308E98, declared only
extern void sub_82309018(char* pThis);   // retail 82309018, declared only

// retail 82309748 - PROVISIONAL name: state update; records in +0x2D whether the body is idle, then (when |body[0x1048]| is small) either biases the body object and continues in 82309018 or enters state 1/2
void AI_cStateMachine2_Update91Handler_82309748(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pBody = *(char**)(pOwner + 0x104);
    int nBusy;
    if (*(unsigned char*)(pBody + 0x232C) & 0x04)
        nBusy = 0;
    else
        nBusy = *(unsigned char*)(pBody + 0x107D) != 0;
    pThis[0x2D] = nBusy == 0;
    pBody = *(char**)(pOwner + 0x104);
    if (!(fabsf(*(float*)(pBody + 0x1048)) > g_f820722D0))
    {
        if (sub_82308E98(pThis))
        {
            char* pObj = (char*)((void*(*)(void*))(*(void***)pBody)[0x448 / 4])(pBody) + 0xC0;
            *(float*)(pObj + 0x970) = g_f8207047C;
            pObj[0x98C] |= 0x40;
            if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
                sub_822DB7E8(*(void**)(pThis + 0x10));
            sub_82309018(pThis);
        }
        else
        {
            AI_cStateMachine2_EnterState1Or2_82308EF0(pThis);
        }
    }
}

// retail 82309858 - PROVISIONAL name: picks pending request 4/6/1 from owner flags when owner[0x494] bit 7 is clear; otherwise switches to the 82E52A91 state when |body[0x1048]| exceeds the threshold, else arms owner +0x1B4 = -1
void AI_cStateMachine2_Update91C_82309858(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char b494 = *(unsigned char*)(pOwner + 0x494);
    if ((b494 & 0x80) == 0)
    {
        if (*(unsigned char*)(pOwner + 0x493) & 0x04)
            *(short*)(pThis + 0x1A) = 4;
        else if (b494 & 0x40)
            *(short*)(pThis + 0x1A) = 6;
        else
            *(short*)(pThis + 0x1A) = 1;
        return;
    }
    if (fabsf(*(float*)(*(char**)(pOwner + 0x104) + 0x1048)) > g_f820EDB08)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A91)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A91;
            *(void**)(pThis + 8) = (void*)sub_82309748;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cStateMachine2_EnterState0A_823096B8(pThis);
        }
    }
    else if (*(int*)(pOwner + 0x1B4) == 0)
    {
        *(int*)(pOwner + 0x1B4) = -1;
        pThis[0x2E] = 1;
    }
}

extern float sub_82298430(char* pBody);   // retail 82298430, declared only
extern void sub_822BB838(char* pBody, int n, float f1, float f2, int a7, int a8, int a9);   // retail 822BB838, declared only

// retail 822E7AE8 - PROVISIONAL name: forwards the 82298430 result and body+0x6D0 to 822BB838 for the given argument
void AI_cStateMachine2_ApplyBodyParam_822E7AE8(char* pThis, int nArg)
{
    float f1 = sub_82298430(*(char**)(*(char**)(pThis + 0x10) + 0x104));
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    sub_822BB838(pBody, nArg, f1, *(float*)(pBody + 0x6D0), -1, (int)pBody, 0);
}

// retail 822E0758 - PROVISIONAL name: raises the point by 1.5x half the body's 0x198 value and queries 82492B18 with the reduced extents
char AI_cStateMachine2_RaiseQuery_822E0758(char* pThis, float* pPos)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fH = ((float(*)(void*))(*(void***)pBody)[0x198 / 4])(pBody);
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float f31 = fH * g_f8207047C;
    float fRaw = ((float(*)(void*))(*(void***)pBody)[0x19C / 4])(pBody);
    float f13 = f31 * g_f8207047C;
    float v[4];
    v[0] = pPos[0];
    v[2] = pPos[2];
    v[3] = g_f820722CC;
    v[1] = (pPos[1] + f31) + f13;
    return sub_82492B18(v, f31 - f13 * g_f8207047C, fRaw, 0, -1, *(void**)(*(char**)(pThis + 0x10) + 0x104));
}

extern void sub_822E5270(char* pThis);   // retail 822E5270, declared only

// retail 822E6AD8 - PROVISIONAL name: when owner object +0x19C is flagged (+0x370) and its half-height point drops below +0x36C, runs 822E5270
void AI_cStateMachine2_CheckHeight_822E6AD8(char* pThis)
{
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x19C);
    if (*(unsigned char*)(pObj + 0x370) != 0)
    {
        float fLimit = *(float*)(pObj + 0x36C);
        float fH = ((float(*)(char*))(*(void***)pObj)[0x198 / 4])(pObj);
        float v[3];
        v[0] = Glob_820722DC;
        v[1] = Glob_820722DC;
        v[2] = Glob_820722DC;
        ((void(*)(char*, float*))(*(void***)pObj)[0x154 / 4])(pObj, v);
        if (fH * g_f8207047C + v[1] < fLimit)
            sub_822E5270(pThis);
    }
}

extern void sub_822D9F68(char* pOwner, int nUnused, int nFlag, float fVal);   // retail 822D9F68, declared only

// retail 822EA478 - PROVISIONAL name: if flag bit 30 and byte +0x30 set, applies owner +0x1B0 minus body point Y, then clears and resets
void AI_cStateMachine2_ApplyHeightOffset_822EA478(char* pThis)
{
    if (((*(unsigned int*)(pThis + 0x20) >> 0x1E) & 1) != 0 && *(unsigned char*)(pThis + 0x30) != 0)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        char* pBody = *(char**)(pOwner + 0x104);
        char* pPt = ((char*(*)(char*))(*(void***)pBody)[0x150 / 4])(pBody) + 0x30;
        float v[4];
        *(long long*)((char*)v + 0) = *(long long*)(pPt + 0);
        *(long long*)((char*)v + 8) = *(long long*)(pPt + 8);
        sub_822D9F68(pOwner, 0, 0, *(float*)(pOwner + 0x1B0) - v[1]);
        *(unsigned char*)(pThis + 0x30) = 0;
    }
    AI_cStateMachine2_ClearOrReset_822DF0F8((int*)pThis);
}

extern void sub_822E5778(char* pThis, int nFlag, char bFlag);   // retail 822E5778, declared only
extern void sub_822E5D70(char* pThis);   // retail 822E5D70, declared only

// retail 822E6800 - PROVISIONAL name
void AI_cStateMachine2_ApplyOrStart_822E6800(char* pThis, char bFlag)
{
    if (*(unsigned char*)(pThis + 0x5A) != 0)
    {
        sub_822E5778(pThis, 1, bFlag);
        return;
    }
    if (*(unsigned char*)(pThis + 0x5D) == 0)
        sub_822E75D0(pThis);
    AI_cStateMachine2_ApplyAndNotify_822E7768(pThis);
    if (bFlag == 0)
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (((char(*)(char*))(*(void***)pBody)[0xC4 / 4])(pBody) != 0)
        {
            sActionMsg msg;
            msg.m_pType = Glob_82089DA8;
            msg.m_n04 = 0;
            msg.m_b08 = 2;
            msg.m_b09 = 0;
            msg.m_bStatus = 1;
            msg.m_b0B &= 0x1F;
            msg.m_n0C = 1;
            msg.m_b10 = 1;
            msg.m_f14 = Glob_820722DC;
            cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
        }
    }
    else
        sub_822E5D70(pThis);
}

// retail 822F18A0 - PROVISIONAL name (large cStateMachine2 subclass): copies two vec3s into owner +0x108 block, then pushes +0x1120 to the body
void AI_cStateMachine2_PushVectors_822F18A0(char* pThis)
{
    ((void(*)(char*))(*(void***)pThis)[0x50 / 4])(pThis);
    char* pDst = *(char**)(*(char**)(pThis + 0x10) + 0x108) + 0x1C;
    *(int*)(pDst + 0) = *(int*)(pThis + 0x145C);
    *(int*)(pDst + 4) = *(int*)(pThis + 0x1460);
    *(int*)(pDst + 8) = *(int*)(pThis + 0x1464);
    pDst = *(char**)(*(char**)(pThis + 0x10) + 0x108) + 0x10;
    *(int*)(pDst + 0) = *(int*)(pThis + 0x1450);
    *(int*)(pDst + 4) = *(int*)(pThis + 0x1454);
    *(int*)(pDst + 8) = *(int*)(pThis + 0x1458);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void(*)(char*, char*))(*(void***)pBody)[0xAC / 4])(pBody, pThis + 0x1120);
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void(*)(char*))(*(void***)pBody)[0x64 / 4])(pBody);
}

extern char Glob_82E52A58[];   // retail 82E52A58 (state marker)
extern void sub_822F4CD8(char* pThis);   // retail 822F4CD8, declared only
extern void sub_822F8A40(char* pThis);   // retail 822F8A40, declared only
extern void sub_822F8B48(char* pThis);   // retail 822F8B48, declared only

// retail 822F2488 - PROVISIONAL name (large cStateMachine2 subclass)
void AI_cStateMachine2_EnterState38_822F2488(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    pChar[0x49E] = 0x38;
    *(short*)(pChar + 0x114) = *(short*)(pThis + 0x18);
    sub_822F4CD8(pThis);
    AI_cBaseActionIF_IssueStance_822F7E20(pThis);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void(*)(char*))(*(void***)pBody)[0x170 / 4])(pBody);
    if (*(char**)(pThis + 4) != Glob_82E52A58)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A58;
        *(unsigned char*)(pThis + 0x146C) = 0;
        *(void**)(pThis + 8) = (void*)sub_822F8A40;
        *(void**)(pThis + 0xC) = (void*)sub_822F8B48;
    }
    *(unsigned char*)(pThis + 0x292) = 0;
    *(float*)(pThis + 0x410) = Glob_820722DC;
    *(unsigned char*)(pThis + 0x116D) = 1;
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLinked = 0;
    if (g_pUnknown82DE3F3C != 0 && *(int*)(g_pUnknown82DE3F3C + 0x124) != 0)
        pLinked = *(char**)(g_pUnknown82DE3F3C + 0x124) - 0x20;
    if (pBody == pLinked)
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x25;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
        *(unsigned char*)(g_pUnknown82DE3F3C + 0x151C) = 1;
    }
}

// retail 822FCF98 - PROVISIONAL name
void AI_cStateMachine2_Update34_822FCF98(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    pChar[0x49E] = 0x34;
    *(short*)(pChar + 0x114) = *(short*)(pThis + 0x18);
    sub_822FC910(pThis);
    if (*(unsigned char*)(pThis + 0x25) == 0)
        return;
    bool bCond = false;
    if (*(unsigned char*)(pThis + 0x26) != 0)
        bCond = *(int*)(*(char**)(pThis + 0x10) + 0x1A4) != 0;
    if (!bCond)
        return;
    pChar = *(char**)(pThis + 0x10);
    if ((pChar[0x121] & 2) != 0 || (pChar[0x49C] & 0x20) == 0)
        *(short*)(pThis + 0x1A) = 6;
}

extern void cActionManager_NotifyDynamicBody_822DB5C8(char* pThis, char* pObj);

// retail 822E74B8 - PROVISIONAL name
void AI_cStateMachine2_ReleaseBodyLink_822E74B8(char* pThis, char bA, char bB)
{
    char* pOwner = *(char**)(pThis + 0x10);
    bool bCond = false;
    if ((pOwner[0x121] & 0x10) != 0)
        bCond = *(unsigned char*)(pOwner + 0x12E) == 0;
    if (bCond && bA != 0)
    {
        char* pObj = *(char**)(pOwner + 0x19C);
        ((void(*)(char*))(*(void***)pObj)[0x470 / 4])(pObj);
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if ((*(unsigned char*)(pBody + 0xBB) & 1) != 0)
    {
        sub_822A8FA0(pBody + 0x540, 1, 0);
        pOwner = *(char**)(pThis + 0x10);
        char* pObj = *(char**)(pOwner + 0x19C);
        if (((char(*)(char*))(*(void***)pObj)[0x214 / 4])(pObj) != 0)
        {
            char* pObj2 = *(char**)(pOwner + 0x19C);
            char* pArg = ((char*(*)(char*))(*(void***)pObj2)[0x218 / 4])(pObj2);
            cActionManager_NotifyDynamicBody_822DB5C8(pOwner, pArg);
        }
        else if (bB != 0)
        {
            pOwner = *(char**)(pThis + 0x10);
            cActionManager_NotifyDynamicBody_822DB5C8(pOwner, *(char**)(pOwner + 0x19C));
        }
    }
    *(unsigned char*)(pThis + 0x59) = 0;
    char* pSub = *(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x170);
    *(unsigned char*)(pSub + 0x6CB) = 0;
}

extern void sub_822E7B48(char* pThis);   // retail 822E7B48, declared only

// retail 822E5778 - PROVISIONAL name
char AI_cStateMachine2_StartRelease_822E5778(char* pThis, int nUnused, char bFlag)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(int*)(pOwner + 0x19C) == 0)
        return 0;
    if (*(int*)(*(char**)(pOwner + 0x104) + 0x934) != 0)
        sub_822D92D0(pOwner);
    AI_cStateMachine2_ReleaseBodyLink_822E74B8(pThis, 1, 0);
    sub_822E7B48(pThis);
    sub_822E75D0(pThis);
    AI_cStateMachine2_ApplyAndNotify_822E7768(pThis);
    if (bFlag == 0)
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (((char(*)(char*))(*(void***)pBody)[0xC4 / 4])(pBody) != 0)
        {
            sActionMsg msg;
            msg.m_pType = Glob_82089DA8;
            msg.m_n04 = 0;
            msg.m_b08 = 2;
            msg.m_b09 = 0;
            msg.m_bStatus = 1;
            msg.m_b0B &= 0x1F;
            msg.m_n0C = 1;
            msg.m_b10 = 1;
            msg.m_f14 = Glob_820722DC;
            cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
            return 1;
        }
    }
    sub_822E5D70(pThis);
    return 1;
}

extern void cNetPlayerSession_SendLinkRecord_82473F58(char* pThis, char* pArg, unsigned char bMark);

// retail 822E75D0 - PROVISIONAL name
void AI_cStateMachine2_LinkBody_822E75D0(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if ((*(unsigned char*)(pBody + 0xBB) & 1) != 0)
        sub_822A8FA0(pBody + 0x540, 1, 0);
    char* pOwner = *(char**)(pThis + 0x10);
    *(unsigned char*)(pThis + 0x5A) = 0;
    pOwner[0x121] &= 0xEF;
    pOwner = *(char**)(pThis + 0x10);
    ((void(*)(char*, char*, int, int))(*(void***)pThis)[0x5C / 4])(pThis, *(char**)(pOwner + 0x19C), 0x1C, *(unsigned char*)(pOwner + 0x12E));
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    int nSub = *(int*)(pBody + 0x141C);
    if (nSub != 0 && nSub - 0x20 != 0)
    {
        char* pSub = (*(int*)(pBody + 0x141C) != 0) ? (char*)(*(int*)(pBody + 0x141C) - 0x20) : 0;
        ((void(*)(char*, int, int, int))(*(void***)pSub)[0x118 / 4])(pSub, 4, 0x10, 3);
    }
    pOwner = *(char**)(pThis + 0x10);
    pBody = *(char**)(pOwner + 0x104);
    if (*(int*)(pBody + 0xC4) != 0)
    {
        unsigned char bMark = 0;
        if ((pOwner[0x121] & 0x10) != 0)
            bMark = *(unsigned char*)(pOwner + 0x12E) == 0;
        cNetPlayerSession_SendLinkRecord_82473F58(*(char**)(pBody + 0xC4), *(char**)(pOwner + 0x19C), bMark);
    }
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLinked = 0;
    if (g_pUnknown82DE3F3C != 0 && *(int*)(g_pUnknown82DE3F3C + 0x124) != 0)
        pLinked = *(char**)(g_pUnknown82DE3F3C + 0x124) - 0x20;
    if (pBody == pLinked)
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x6E;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
    }
    *(unsigned char*)(pThis + 0x5D) = 1;
}

// retail 822E6C30 - PROVISIONAL name
char AI_cStateMachine2_TryStartAction23_822E6C30(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(unsigned char*)(pOwner + 0x12E) != 1)
        return 0;
    if (*(unsigned char*)(pThis + 0x58) != 0)
        return 0;
    char* pObj = *(char**)(pOwner + 0x19C);
    int nSpan = (int)((*(int*)(pObj + 0xC30) - (int)(pObj + 0xC30) - 0x10) & ~3);
    if (nSpan > 0)
    {
        int nLink = *(int*)(*(char**)(pObj + 0xC40) + 0xBC);
        if (nLink != 0 && nLink - 0x20 != 0)
            return 0;
    }
    char* pBody = *(char**)(pOwner + 0x104);
    char* pQ = ((char*(*)(char*))(*(void***)pBody)[0x448 / 4])(pBody);
    if (*(unsigned char*)(pQ + 0xB0) != 0x8E)
        return 0;
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    pQ = ((char*(*)(char*))(*(void***)pBody)[0x448 / 4])(pBody);
    int nKind = *(int*)(pQ + 0x590);
    if (nKind == 1 || nKind == 6)
        return 0;
    pOwner = *(char**)(pThis + 0x10);
    *(unsigned char*)(pThis + 0x55) = 1;
    ((void(*)(char*, char*, int, int, int))(*(void***)pThis)[0x58 / 4])(pThis, *(char**)(pOwner + 0x19C), 0x23, *(unsigned char*)(pOwner + 0x12E), 1);
    return 1;
}

// retail 822E9AE0 - PROVISIONAL name: dispatches a message status 1..4 to EnterState12/13/16 once virtual 0x54 accepts
void AI_cStateMachine2_HandleMsgStatus2_822E9AE0(char* pThis, sActionMsg* pMsg)
{
    switch (pMsg->m_bStatus)
    {
    case 1:
        if (((char(*)(char*, int))(*(void***)pThis)[0x54 / 4])(pThis, 1) != 0)
        {
            AI_cStateMachine2_EnterState12_822E9C98(pThis);
            pMsg->m_bStatus = 0;
        }
        break;
    case 2:
        if (((char(*)(char*, int))(*(void***)pThis)[0x54 / 4])(pThis, 1) != 0)
        {
            AI_cStateMachine2_EnterState13_822E9D48(pThis);
            pMsg->m_bStatus = 0;
        }
        break;
    case 3:
        if (((char(*)(char*, int))(*(void***)pThis)[0x54 / 4])(pThis, 1) != 0)
        {
            AI_cStateMachine2_EnterState16_822E9DF8(pThis);
            pMsg->m_bStatus = 0;
        }
        break;
    case 4:
        if (((char(*)(char*, int))(*(void***)pThis)[0x54 / 4])(pThis, 1) != 0)
        {
            char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            if (*(float*)(pBody + 0x534) > *(float*)(*(char**)(pBody + 0x4D0) + 0x110))
                AI_cStateMachine2_EnterState13_822E9D48(pThis);
            else
                AI_cStateMachine2_EnterState12_822E9C98(pThis);
            pMsg->m_bStatus = 0;
        }
        break;
    }
}

// retail 822EA338 - PROVISIONAL name
void AI_cStateMachine2_AccumulateStats6_822EA338(char* pThis)
{
    {
        double dVal = (double)(*(float*)(pThis + 0x28));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(float*)(pThis + 0x2C));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x30));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x31));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x32));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x33));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    sub_822DEFD0(pThis);
}

extern char sub_822EAF10(char* pThis);   // retail 822EAF10, declared only

// retail 822EAA30 - PROVISIONAL name: handles a message by kind (+0x1C) 1/4/5
void AI_cStateMachine2_HandleKindMsg_822EAA30(char* pThis, char* pMsg)
{
    int nKind = *(int*)(pMsg + 0x1C);
    if (nKind == 1)
    {
        if (((*(unsigned int*)(pThis + 0x20) >> 0x1E) & 1) != 0)
            *(unsigned char*)(pThis + 0x31) = 0;
    }
    else if (nKind == 4)
    {
        if (((char(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis) != 0)
        {
            *(unsigned char*)(pThis + 0x31) = *(unsigned char*)(pMsg + 0x19);
            *(unsigned char*)(pThis + 0x32) = *(unsigned char*)(pMsg + 0x18);
            *(unsigned char*)(pThis + 0x33) = *(unsigned char*)(pMsg + 0x1A);
            *(float*)(pThis + 0x28) = *(float*)(pMsg + 0x10);
            *(float*)(pThis + 0x2C) = *(float*)(pMsg + 0x14);
            *(float*)(pThis + 0x24) = *(float*)(pMsg + 0xC);
            char bRes = sub_822EAF10(pThis);
            *(short*)(pThis + 0x1A) = (bRes != 0) ? 2 : 1;
            ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
            *(int*)(pMsg + 0x1C) = 0;
            *(unsigned char*)(pMsg + 0xA) = 0;
        }
    }
    else if (nKind == 5)
    {
        if (((char(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis) != 0)
        {
            unsigned char bVal = *(unsigned char*)(pMsg + 0x1A);
            *(short*)(pThis + 0x1A) = 3;
            ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
            *(unsigned char*)(pThis + 0x33) = bVal;
            *(int*)(pMsg + 0x1C) = 0;
            *(unsigned char*)(pMsg + 0xA) = 0;
        }
    }
}

// retail 822EAF10 - PROVISIONAL name
char AI_cStateMachine2_CheckThreshold_822EAF10(char* pThis)
{
    char bResult = 0;
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pPt = ((char*(*)(char*))(*(void***)pBody)[0x150 / 4])(pBody) + 0x30;
    float v[4];
    *(long long*)((char*)v + 0) = *(long long*)(pPt + 0);
    *(long long*)((char*)v + 8) = *(long long*)(pPt + 8);
    float fLimit;
    if (*(unsigned char*)(pThis + 0x31) == 0 && *(unsigned char*)(pThis + 0x32) == 0)
        fLimit = *(float*)(pThis + 0x2C);
    else
        fLimit = *(float*)(pThis + 0x28);
    if (!(v[1] < fLimit))
        bResult = 1;
    char* pOwner = *(char**)(pThis + 0x10);
    pBody = *(char**)(pOwner + 0x104);
    char* pOther = *(char**)(pBody + 0x934);
    float fVal;
    if (pOther != 0 && *(unsigned char*)(pOther + 0x524) != 0 && *(unsigned char*)(pOther + 0x525) != 0)
        fVal = g_afUnknown82BAE734[4];
    else
        fVal = *(float*)(pBody + 0x754);
    if (fVal < g_f82070428)
    {
        char* pQ = ((char*(*)(char*))(*(void***)pBody)[0xBC / 4])(pBody);
        if (*(float*)(pQ + 4) < g_f82070428)
        {
            if ((*(unsigned char*)(pOwner + 0x495) & 2) != 0)
                return 1;
            pBody = *(char**)(pOwner + 0x104);
            if ((*(unsigned char*)(pBody + 0x53C) & 0x40) != 0)
                return 1;
            if ((*(unsigned char*)(pBody + 0x92A) & 4) != 0)
                return 1;
            if (*(unsigned char*)(pBody + 0x370) != 0)
                return 1;
        }
    }
    return bResult;
}

// retail 822EB098 - PROVISIONAL name
void AI_cStateMachine2_UpdateLanding_822EB098(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pBody = *(char**)(pOwner + 0x104);
    if ((*(unsigned char*)(pBody + 0x53C) & 0x40) != 0)
    {
        if (*(unsigned char*)(pThis + 0x30) == 0)
        {
            *(short*)(pThis + 0x1A) = 4;
            return;
        }
        char* pParams = *(char**)(pBody + 0x4D0);
        char* pPt = ((char*(*)(char*))(*(void***)pBody)[0x150 / 4])(pBody) + 0x30;
        float v[4];
        *(long long*)((char*)v + 0) = *(long long*)(pPt + 0);
        *(long long*)((char*)v + 8) = *(long long*)(pPt + 8);
        float fDelta = *(float*)(pOwner + 0x1B0) - v[1];
        sub_822D9F68(pOwner, 0, 1, fDelta);
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (((char(*)(char*))(*(void***)pBody)[0xC4 / 4])(pBody) == 0)
            *(short*)(pThis + 0x1A) = 7;
        else if (fDelta > *(float*)(pParams + 0x1BC))
            *(short*)(pThis + 0x1A) = 6;
        else
            *(short*)(pThis + 0x1A) = (fDelta > *(float*)(pParams + 0x1B8)) ? 5 : 4;
        *(unsigned char*)(pThis + 0x30) = 0;
    }
    else if ((*(unsigned char*)(pBody + 0x92A) & 4) != 0 && *(unsigned char*)(pThis + 0x30) != 0)
    {
        char* pParams = *(char**)(pBody + 0x4D0);
        char* pPt = ((char*(*)(char*))(*(void***)pBody)[0x150 / 4])(pBody) + 0x30;
        float v[4];
        *(long long*)((char*)v + 0) = *(long long*)(pPt + 0);
        *(long long*)((char*)v + 8) = *(long long*)(pPt + 8);
        float fDelta = *(float*)(pOwner + 0x1B0) - v[1];
        if (fDelta > *(float*)(pParams + 0x1C0))
        {
            *(short*)(pThis + 0x1A) = 7;
            sub_822D9F68(pOwner, 0, 1, fDelta);
            *(unsigned char*)(pThis + 0x30) = 0;
        }
    }
}

extern char sub_822EC138(char* pThis);   // retail 822EC138, declared only
extern char sub_822EC2D8(char* pThis);   // retail 822EC2D8, declared only
extern char sub_822EC4E0(char* pThis);   // retail 822EC4E0, declared only

// retail 822EBCE0 - PROVISIONAL name
void AI_cStateMachine2_ProcessRequest4_822EBCE0(char* pThis)
{
    char bOk = 0;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        bOk = sub_822EC138(pThis);
        break;
    case 2:
        bOk = sub_822EC2D8(pThis);
        break;
    case 3:
        bOk = sub_822EC4E0(pThis);
        break;
    case 4:
    {
        sActionMsg msg;
        msg.m_pType = Glob_82089DA8;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b10 = 0;
        msg.m_f14 = Glob_820722DC;
        msg.m_b0B &= 0x1F;
        msg.m_bStatus = 1;
        msg.m_b08 = 2;
        msg.m_n0C = 1;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
        bOk = msg.m_bStatus == 0;
        break;
    }
    case 5:
    {
        sActionMsg msg;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_pType = Glob_8208B0FC;
        msg.m_b08 = 7;
        msg.m_bStatus = 4;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
        bOk = msg.m_bStatus == 0;
        break;
    }
    case 6:
    {
        sActionMsg msg;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_pType = Glob_8208B0FC;
        msg.m_b08 = 7;
        msg.m_bStatus = 3;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
        bOk = msg.m_bStatus == 0;
        break;
    }
    }
    if (bOk != 0)
        *(short*)(pThis + 0x1A) = 0;
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

extern char Glob_82E52A50[];   // retail 82E52A50 (state marker)
extern char Glob_82E52A4D[];   // retail 82E52A4D (state marker)
extern void sub_822EC980();    // retail 822EC980, declared only
extern void sub_822EC930();    // retail 822EC930, declared only

// retail 822EC138 - PROVISIONAL name
char AI_cStateMachine2_EnterState23Or20_822EC138(char* pThis)
{
    sub_822DB7E8(*(void**)(pThis + 0x10));
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fVal = *(float*)(pBody + 0x530);
    bool bFirst = !(fVal > *(float*)(*(char**)(pBody + 0x4D0) + 0x110));
    bool bSecond = false;
    if (!bFirst)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (*(float*)(pBody + 0x530) < *(float*)(*(char**)(pBody + 0x4D0) + 0x118))
            bSecond = !AI_cBaseActionIF_HasInput_822DF3F0(pThis);
    }
    if (bFirst || bSecond)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A4D)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A4D;
            *(void**)(pThis + 8) = (void*)sub_822EC930;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cStateMachine2_EnterState20_822EC808(pThis);
        }
    }
    else if (*(char**)(pThis + 4) != Glob_82E52A50)
    {
        char* pChar;
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A50;
        *(void**)(pThis + 8) = (void*)sub_822EC980;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x23;
        *(short*)(pChar + 0x114) = *(short*)(pThis + 0x18);
    }
    int nSub = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
    if (nSub != 0 && nSub - 0x20 != 0)
    {
        char* pObj = (char*)(nSub - 0x20);
        ((void(*)(char*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 5, 1, 3);
    }
    return 1;
}

extern char Glob_82E52A53[];   // retail 82E52A53 (state marker)
extern char Glob_82E52A51[];   // retail 82E52A51 (state marker)
extern char Glob_82E52A4E[];   // retail 82E52A4E (state marker)
extern void ApplyStateToOwner(char* p);   // retail 822EC868 (HandSmall13.cpp)

// retail 822EC2D8 - PROVISIONAL name
char AI_cStateMachine2_EnterState26Or24Or21_822EC2D8(char* pThis)
{
    sub_822DB7E8(*(void**)(pThis + 0x10));
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fVal = *(float*)(pBody + 0x530);
    bool bFirst = !(fVal > *(float*)(*(char**)(pBody + 0x4D0) + 0x110));
    bool bSecond = false;
    if (!bFirst)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (*(float*)(pBody + 0x530) < *(float*)(*(char**)(pBody + 0x4D0) + 0x118))
            bSecond = !AI_cBaseActionIF_HasInput_822DF3F0(pThis);
    }
    if (bFirst || bSecond)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A4E)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A4E;
            *(void**)(pThis + 8) = (void*)sub_822EC930;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            ApplyStateToOwner(pThis);
        }
    }
    else
    {
        char* pMarker = ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x498) & 1) != 0) ? Glob_82E52A53 : Glob_82E52A51;
        if (*(char**)(pThis + 4) != pMarker)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            char* pChar = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = pMarker;
            *(void**)(pThis + 8) = (void*)sub_822EC980;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            pChar[0x49E] = (pMarker == Glob_82E52A53) ? 0x26 : 0x24;
            *(short*)(pChar + 0x114) = *(short*)(pThis + 0x18);
        }
    }
    int nSub = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
    if (nSub != 0 && nSub - 0x20 != 0)
    {
        char* pObj = (char*)(nSub - 0x20);
        ((void(*)(char*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 5, 1, 3);
    }
    return 1;
}

extern char Glob_82E52A52[];   // retail 82E52A52 (state marker)
extern char Glob_82E52A4F[];   // retail 82E52A4F (state marker)

// retail 822EC4E0 - PROVISIONAL name
char AI_cStateMachine2_EnterState26Or25Or22_822EC4E0(char* pThis)
{
    sub_822DB7E8(*(void**)(pThis + 0x10));
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fVal = *(float*)(pBody + 0x530);
    bool bFirst = !(fVal > *(float*)(*(char**)(pBody + 0x4D0) + 0x110));
    bool bSecond = false;
    if (!bFirst)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (*(float*)(pBody + 0x530) < *(float*)(*(char**)(pBody + 0x4D0) + 0x118))
            bSecond = !AI_cBaseActionIF_HasInput_822DF3F0(pThis);
    }
    if (bFirst || bSecond)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A4F)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A4F;
            *(void**)(pThis + 8) = (void*)sub_822EC930;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cStateMachine2_EnterState22_822EC8C8(pThis);
        }
    }
    else
    {
        char* pMarker = ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x498) & 1) != 0) ? Glob_82E52A53 : Glob_82E52A52;
        if (*(char**)(pThis + 4) != pMarker)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            char* pChar = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = pMarker;
            *(void**)(pThis + 8) = (void*)sub_822EC980;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            pChar[0x49E] = (pMarker == Glob_82E52A53) ? 0x26 : 0x25;
            *(short*)(pChar + 0x114) = *(short*)(pThis + 0x18);
        }
    }
    int nSub = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
    if (nSub != 0 && nSub - 0x20 != 0)
    {
        char* pObj = (char*)(nSub - 0x20);
        ((void(*)(char*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 5, 1, 3);
    }
    return 1;
}

extern char* g_pUnknown82DE2674;   // retail 82DE2674 (PROVISIONAL name; object whose +0x274 -> +0x20 holds a time value)

// retail 822F7F58 - PROVISIONAL name: calls body virtual 0x170, sends a kind-8 message built from the 82BAE734 float table, stamps +0x3F0 with time+500, sets owner +0x110 = 300 and posts HUD message 0x27 when the body is the 82DE3F3C-linked one
void AI_cStateMachine2_StartKind8_822F7F58(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pBody = *(char**)(pOwner + 0x104);
    ((void(*)(char*))(*(void***)pBody)[0x170 / 4])(pBody);
    sActionMsgExt msg;
    msg.m_pType = Glob_82089D9C;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b08 = 3;
    msg.m_b0B &= 0x1F;
    *(float*)&msg.m_n0C = g_afUnknown82BAE734[5];
    *(float*)&msg.m_b10 = g_afUnknown82BAE734[4];
    msg.m_f14 = g_afUnknown82BAE734[4];
    msg.m_b18 = 0;
    msg.m_b19 = 0;
    msg.m_b1A = 0;
    msg.m_n1C = 5;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 8);
    int nTime = 0;
    if (g_pUnknown82DE2674 != 0)
        nTime = *(int*)(*(char**)(g_pUnknown82DE2674 + 0x274) + 0x20);
    *(int*)(pThis + 0x3F0) = nTime + 0x1F4;
    *(int*)(*(char**)(pThis + 0x10) + 0x110) = 0x12C;
    char* pBody2 = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLinked = 0;
    if (g_pUnknown82DE3F3C != 0 && *(int*)(g_pUnknown82DE3F3C + 0x124) != 0)
        pLinked = *(char**)(g_pUnknown82DE3F3C + 0x124) - 0x20;
    if (pBody2 == pLinked)
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x27;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
        *(unsigned char*)(g_pUnknown82DE3F3C + 0x151C) = 0;
    }
}

extern void sub_822F4900(char* pThis);   // retail 822F4900, declared only

// retail 822F8BC8 - PROVISIONAL name: per-frame update; when body +0x13E8 == 0x10 and the timer at +0x1164/+0x1168 has expired restarts via StartKind8, otherwise (state id 0x3B) enters the 82E52A58 state and re-stamps +0x1164, then refreshes/applies the transform
void AI_cStateMachine2_Update3_822F8BC8(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    bool bRestart = false;
    if (*(int*)(*(char**)(pChar + 0x104) + 0x13E8) == 0x10)
    {
        int nTime = 0;
        if (g_pUnknown82DE2674 != 0)
            nTime = *(int*)(*(char**)(g_pUnknown82DE2674 + 0x274) + 0x20);
        if (nTime > *(int*)(pThis + 0x1168) + *(int*)(pThis + 0x1164))
            bRestart = true;
    }
    else
    {
        if (*(unsigned char*)(pChar + 0x49E) == 0x3B)
        {
            if (*(char**)(pThis + 4) != Glob_82E52A58)
            {
                ((void(*)(char*))*(void**)(pThis + 0xC))(pThis);
                *(char**)(pThis + 4) = Glob_82E52A58;
                *(void**)(pThis + 0xC) = (void*)sub_822F8B48;
                *(void**)(pThis + 8) = (void*)sub_822F8A40;
                *(unsigned char*)(pThis + 0x146C) = 0;
            }
            *(unsigned char*)(pThis + 0x146C) = 1;
        }
        int nTime = 0;
        if (g_pUnknown82DE2674 != 0)
            nTime = *(int*)(*(char**)(g_pUnknown82DE2674 + 0x274) + 0x20);
        *(int*)(pThis + 0x1164) = nTime;
    }
    if (!bRestart)
    {
        if (AI_cStateMachine2_Refresh_822F4C08(pThis) != 0)
        {
            sub_822F4900(pThis);
            AI_cStateMachine2_ApplyTransform_822F7EB0(pThis);
            sub_822F4CD8(pThis);
            return;
        }
    }
    AI_cStateMachine2_StartKind8_822F7F58(pThis);
}

extern void sub_822F2678(char* pThis);          // retail 822F2678, declared only
extern char sub_822F7B28(char* pThis, int n);   // retail 822F7B28, declared only

// retail 822F88D0 - PROVISIONAL name: decrements the +0x1160/+0x1161 counters, then dispatches on body +0x13E8 (0x10/0x11/0x12/0x13) while the +0x146C flag is set; true when handled
char AI_cStateMachine2_Update4_822F88D0(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x1161) != 0)
        *(unsigned char*)(pThis + 0x1161) = *(unsigned char*)(pThis + 0x1161) - 1;
    if (*(unsigned char*)(pThis + 0x1160) != 0)
        *(unsigned char*)(pThis + 0x1160) = *(unsigned char*)(pThis + 0x1160) - 1;
    char* pChar = *(char**)(pThis + 0x10);
    if (*(unsigned char*)(pThis + 0x146C) != 0)
    {
        int nMode = *(int*)(*(char**)(pChar + 0x104) + 0x13E8);
        if (nMode == 0x10)
        {
            *(unsigned char*)(pThis + 0x1160) = 0;
            *(unsigned char*)(pThis + 0x1161) = 0;
            sub_822F2678(pThis);
            return 1;
        }
        if (nMode == 0x11)
        {
            *(unsigned char*)(pThis + 0x1160) = 0;
            *(unsigned char*)(pThis + 0x1161) = 0;
            if (*(unsigned char*)(pThis + 0x5D4) != 0 || sub_822F5860(pThis) != 0)
            {
                AI_cStateMachine2_Update_822F2590(pThis);
                return 1;
            }
        }
        else
        {
            if (*(unsigned char*)(pThis + 0x5D4) == 0)
            {
                pChar[0x49E] = 0x39;
                *(short*)(pChar + 0x114) = *(short*)(pThis + 0x18);
            }
            else if (nMode == 0x12)
            {
                return sub_822F7B28(pThis, 1);
            }
            else if (nMode == 0x13)
            {
                return sub_822F7B28(pThis, 0);
            }
            else
            {
                *(unsigned char*)(pThis + 0x1095) = 0;
            }
        }
    }
    return 0;
}

// retail 822F9E58 - PROVISIONAL name: accumulates the +0x24..+0x38 values into the owner body's stat block, then calls 822DEFD0
void AI_cStateMachine2_AccumulateStats7_822F9E58(char* pThis)
{
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x24));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x25));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(float*)(pThis + 0x28));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(int*)(pThis + 0x2C));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(int*)(pThis + 0x34));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(float*)(pThis + 0x38));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    sub_822DEFD0(pThis);
}

extern char sub_822FA4A0(char* pThis);   // retail 822FA4A0, declared only

// retail 822FA148 - PROVISIONAL name: per-frame timer update; counts +0x38 down by dt, on expiry sends kind-9 and clears +0x34/+0x24; mode 3 releases the +0x30 object via 822B8DF0, modes 1/2 apply it through 822FA4A0
void AI_cStateMachine2_UpdateTimer_822FA148(char* pThis, float fDt)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if ((*(unsigned char*)(pBody + 0x234D) & 0x80) != 0)
        return;
    int nMode = *(int*)(pThis + 0x34);
    if (nMode == 0 && *(unsigned char*)(pThis + 0x24) == 0)
        return;
    if (*(float*)(pThis + 0x38) >= Glob_820722DC)
    {
        *(float*)(pThis + 0x38) = *(float*)(pThis + 0x38) - fDt;
    }
    else if (nMode != 0)
    {
        *(float*)(pThis + 0x38) = Glob_820722DC;
        *(int*)(pThis + 0x34) = 0;
        *(unsigned char*)(pThis + 0x24) = 0;
        AI_cStateMachine2_SendKind9Msg_822FADB8(pThis);
    }
    nMode = *(int*)(pThis + 0x34);
    if (nMode == 1 || nMode == 2)
    {
        if (sub_822FA4A0(pThis) == 0)
        {
            int nFlag = 0;
            if (*(int*)(pThis + 0x34) == 1)
                nFlag = 1;
            else if (*(int*)(pThis + 0x34) != 2)
                return;
            char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            sub_822B8DF0(pB, *(unsigned char*)(pB + 0x234D) >> 7, nFlag);
            *(float*)(pThis + 0x38) = Glob_820722DC;
            *(int*)(pThis + 0x34) = 0;
        }
    }
    else if (nMode == 3)
    {
        if (AI_cBaseActionIF_IsMovingOrNotFlagged_822DF360(pThis) || AI_cBaseActionIF_QueryBody_822FA7C8(pThis))
        {
            *(float*)(pThis + 0x28) = g_f82071FE0;
            *(int*)(pThis + 0x34) = 0;
            *(short*)(pThis + 0x1A) = 3;
        }
        else
        {
            char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            sub_822B8DF0(pB, *(unsigned char*)(pB + 0x234D) >> 7, 0);
            char* pRef = *(char**)(pThis + 0x30);
            *(float*)(pThis + 0x38) = Glob_820722DC;
            *(int*)(pThis + 0x34) = 0;
            if (*(unsigned short*)(pRef + 4) != 0)
            {
                short nRef = (short)(*(short*)(pRef + 6) - 1);
                *(short*)(pRef + 6) = nRef;
                if (nRef == 0)
                    ((void(*)(char*, int))(*(void***)pRef)[0])(pRef, 1);
            }
            *(int*)(pThis + 0x30) = 0;
        }
    }
}

extern const float g_f82072F40;   // retail 82072F40 (820722DC + 0xC64)
extern char sub_822FA5D0(char* pThis);   // retail 822FA5D0, declared only

// retail 822FA308 - PROVISIONAL name: handler tick; when the +0x1A4 object's virtual 0x36C reports 3, steps the 82E52A5E / 82E52A60 states (timer at +0x28) via 822FA5D0/822FA4A0, then calls the +8 handler with dt
void AI_cStateMachine2_Tick_822FA308(char* pThis, float fDt)
{
    char* pChar = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(*(char**)(pChar + 0x104) + 0x234D) & 0x80) == 0)
    {
        char* pObj = *(char**)(pChar + 0x1A4);
        if (((int(*)(char*))(*(void***)pObj)[0x36C / 4])(pObj) == 3)
        {
            char bA = sub_822FA5D0(pThis);
            char bB = sub_822FA4A0(pThis);
            if (*(char**)(pThis + 4) == Glob_82E52A5E)
            {
                if (bA != 0)
                {
                    if (bB == 0)
                    {
                        *(float*)(pThis + 0x28) = g_f82072F40;
                        AI_cStateMachine2_EnterStateB13_822FAB90(pThis);
                    }
                    else
                    {
                        AI_cStateMachine2_SendKind9Msg_822FADB8(pThis);
                    }
                }
            }
            else if (*(char**)(pThis + 4) == Glob_82E52A60)
            {
                float fTimer = *(float*)(pThis + 0x28);
                if (fTimer > Glob_820722DC && bB == 0)
                {
                    fTimer = fTimer - fDt;
                    *(float*)(pThis + 0x28) = fTimer;
                    if (!(fTimer > Glob_820722DC))
                    {
                        if (bA != 0 || AI_cBaseActionIF_IsMovingOrNotFlagged_822DF360(pThis) || AI_cBaseActionIF_QueryBody_822FA7C8(pThis))
                        {
                            *(float*)(pThis + 0x28) = g_f82072F40;
                        }
                        else
                        {
                            *(float*)(pThis + 0x28) = Glob_820722DC;
                            AI_cStateMachine2_EnterStateB15_822FAD00(pThis);
                        }
                    }
                }
                else if (bB != 0)
                {
                    AI_cStateMachine2_SendKind9Msg_822FADB8(pThis);
                }
            }
        }
    }
    ((void(*)(char*, float))*(void**)(pThis + 8))(pThis, fDt);
}

extern char sub_822FB3F0(char* pThis);   // retail 822FB3F0, declared only

// retail 822FB108 - PROVISIONAL name: ProcessRequest; dispatches the pending request (+0x1A, 1..5) to 822FB3F0/822FB5D0/Activate/SendMsgSetFlag/SendKind1Msg, clears it when handled, then fires and clears the +0x1C callback
void AI_cStateMachine2_ProcessRequest5_822FB108(char* pThis)
{
    char bOk = 0;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        if ((*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xBB) & 1) != 0)
        {
            bOk = sub_822FB3F0(pThis);
            break;
        }
        sub_822FB3F0(pThis);
        sub_822FB5D0(pThis);
        AI_cStateMachine2_Activate_822FBBC8(pThis);
        ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
        *(short*)(pThis + 0x1A) = 0;
        goto callback;
    case 2:
        bOk = sub_822FB5D0(pThis);
        break;
    case 3:
        bOk = AI_cStateMachine2_Activate_822FBBC8(pThis);
        break;
    case 4:
        *(short*)(pThis + 0x1A) = AI_cStateMachine2_SendMsgSetFlag_822FBC88(pThis) ? 2 : 5;
        goto callback;
    case 5:
        bOk = AI_cStateMachine2_SendKind1Msg_822FE988(pThis);
        break;
    default:
        goto callback;
    }
    if (bOk != 0)
        *(short*)(pThis + 0x1A) = 0;
callback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(int*)(pThis + 0x1C) = 0;
    }
}

extern char AI_cStateMachine2_EnterStateB12_822FAAD8(char* pThis);
extern char AI_cStateMachine2_EnterStateB14_822FAC48(char* pThis);

// retail 822FA968 - PROVISIONAL name: handles an action message; status 1..4 enter state B12..B15 when virtual 0x54(1) holds or message flag 0x40 is set, then clears the status
void AI_cStateMachine2_HandleMsgStatus3_822FA968(char* pThis, sActionMsg* pMsg)
{
    int nStatus = pMsg->m_bStatus;
    if (nStatus < 1 || nStatus > 4)
        return;
    if (!((char(*)(char*, int))(*(void***)pThis)[0x54 / 4])(pThis, 1) && (pMsg->m_b0B & 0x40) == 0)
        return;
    switch (nStatus)
    {
    case 1: AI_cStateMachine2_EnterStateB12_822FAAD8(pThis); break;
    case 2: AI_cStateMachine2_EnterStateB13_822FAB90(pThis); break;
    case 3: AI_cStateMachine2_EnterStateB14_822FAC48(pThis); break;
    case 4: AI_cStateMachine2_EnterStateB15_822FAD00(pThis); break;
    }
    pMsg->m_bStatus = 0;
}

extern int Glob_83098230;   // retail 83098230 (class id for the +0x34 type test)
extern int Glob_8306BBFC;   // retail 8306BBFC (class id for the +0x34 type test)

// retail 822FCDB8 - PROVISIONAL name: true when the target object (type 83098230, virtual 0x36C != 2, +0xC8 clear, virtual 0x214 false) is usable and the owner's state flags allow the action (not type 8306BBFC, +0x492 bit 5 clear), via CanTrigger
char AI_cStateMachine2_CanUseTarget_822FCDB8(char* pThis, char* pObj)
{
    if (pObj == 0)
        return 0;
    if (!((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_83098230))
        return 0;
    if (((int(*)(char*))(*(void***)pObj)[0x36C / 4])(pObj) == 2)
        return 0;
    if (*(int*)(pObj + 0xC8) != 0)
        return 0;
    if (((char(*)(char*))(*(void***)pObj)[0x214 / 4])(pObj))
        return 0;
    char* pChar = *(char**)(pThis + 0x10);
    if ((pChar[0x499] & 0x40) == 0)
        return 0;
    if ((pChar[0x49A] & 0x20) == 0)
        return 0;
    if ((pChar[0x49C] & 0x20) == 0)
        return 0;
    if ((pChar[0x121] & 0x20) != 0)
        return 0;
    if ((pChar[0x121] & 0x40) != 0)
        return 0;
    if (*(int*)(pChar + 0x1A4) != 0)
        return 0;
    if ((pChar[0x121] & 0x20) != 0 && *(int*)(pChar + 0x1A4) != 0)
        return 0;
    if (((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BBFC))
        return 0;
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x492) & 0x20) != 0)
        return 0;
    return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
}

// retail 822FD7B0 - PROVISIONAL name: releases the held target: optionally calls virtual 0x5C(target,2,0), clears owner flags +0x121 bits 5/6, the attached object and +0x1A0/+0x25, notifies the body+0x141C sub-object (virtual 0x118 3,4,2), then requests 7 (or 8) and fires virtual 0x1C; returns 0
char AI_cStateMachine2_ReleaseTarget_822FD7B0(char* pThis)
{
    if (sub_822DEE38(pThis))
    {
        char* pTarget = *(char**)(*(char**)(pThis + 0x10) + 0x1A4);
        ((void(*)(char*, char*, int, int))(*(void***)pThis)[0x5C / 4])(pThis, pTarget, 2, 0);
    }
    char* pOwner = *(char**)(pThis + 0x10);
    pOwner[0x121] = pOwner[0x121] & 0xDF;
    pOwner = *(char**)(pThis + 0x10);
    pOwner[0x121] = pOwner[0x121] & 0xBF;
    cActionManager_ClearAttachedObject_822DCD50(*(char**)(pThis + 0x10) + 0x120);
    *(int*)(*(char**)(pThis + 0x10) + 0x1A0) = 0;
    pOwner = *(char**)(pThis + 0x10);
    pThis[0x25] = 0;
    char* pBody = *(char**)(pOwner + 0x104);
    char* pSub = *(char**)(pBody + 0x141C);
    if (pSub != 0 && (pSub - 0x20) != 0)
    {
        char* pObj = *(char**)(pBody + 0x141C);
        pObj = pObj ? pObj - 0x20 : 0;
        ((void(*)(void*, int, int, int))(*(void***)pObj)[0x118 / 4])(pObj, 3, 4, 2);
    }
    pOwner = *(char**)(pThis + 0x10);
    int nReq = 8;
    if (*(int*)(pOwner + 0x470) != 0)
    {
        unsigned char bFlags = *(unsigned char*)(pOwner + 0x120);
        if ((bFlags & 0x80) == 0 && (bFlags & 0x10) != 0)
            nReq = 7;
    }
    *(short*)(pThis + 0x1A) = (short)nReq;
    ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
    return 0;
}

// retail 822FD910 - PROVISIONAL name: true when the target object (type 83098230, virtual 0x36C == 2, +0xC8 clear, virtual 0x214 false) is usable and the owner's state flags allow the action (not type 8306BBFC, +0x492 bit 5 clear), via CanTrigger
char AI_cStateMachine2_CanUseTarget2_822FD910(char* pThis, char* pObj)
{
    if (pObj == 0)
        return 0;
    if (!((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_83098230))
        return 0;
    if (((int(*)(char*))(*(void***)pObj)[0x36C / 4])(pObj) != 2)
        return 0;
    if (*(int*)(pObj + 0xC8) != 0)
        return 0;
    if (((char(*)(char*))(*(void***)pObj)[0x214 / 4])(pObj))
        return 0;
    char* pChar = *(char**)(pThis + 0x10);
    if ((pChar[0x499] & 0x40) == 0)
        return 0;
    if ((pChar[0x49A] & 0x20) == 0)
        return 0;
    if ((pChar[0x49C] & 0x20) == 0)
        return 0;
    if ((pChar[0x121] & 0x20) != 0)
        return 0;
    if ((pChar[0x121] & 0x40) != 0)
        return 0;
    if (*(int*)(pChar + 0x1A4) != 0)
        return 0;
    if ((pChar[0x121] & 0x20) != 0 && *(int*)(pChar + 0x1A4) != 0)
        return 0;
    if (((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BBFC))
        return 0;
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x492) & 0x20) != 0)
        return 0;
    return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
}

extern char sub_822FE238(char* pThis);   // retail 822FE238, declared only

// retail 822FDD40 - PROVISIONAL name: ProcessRequest (822FB108 sibling for the 0x2E family); dispatches the pending request (+0x1A, 1..5), clears it when handled, then fires and clears the +0x1C callback
void AI_cStateMachine2_ProcessRequest6_822FDD40(char* pThis)
{
    char bOk = 0;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        if ((*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xBB) & 1) != 0)
        {
            bOk = sub_822FE238(pThis);
            break;
        }
        sub_822FE238(pThis);
        sub_822FE448(pThis);
        AI_cStateMachine2_Begin2E_822FE800(pThis);
        ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
        *(short*)(pThis + 0x1A) = 0;
        goto callback;
    case 2:
        bOk = sub_822FE448(pThis);
        break;
    case 3:
        bOk = AI_cStateMachine2_Begin2E_822FE800(pThis);
        break;
    case 4:
        *(short*)(pThis + 0x1A) = AI_cStateMachine2_SendMsgSetFlag2_822FE8C0(pThis) ? 2 : 5;
        goto callback;
    case 5:
        bOk = AI_cStateMachine2_SendKind1Msg_822FE988(pThis);
        break;
    default:
        goto callback;
    }
    if (bOk != 0)
        *(short*)(pThis + 0x1A) = 0;
callback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(int*)(pThis + 0x1C) = 0;
    }
}

// retail 822FDAF0 - PROVISIONAL name: accumulates the +0x24..+0x34 values into the owner body's stat block, then calls 822DEFD0
void AI_cStateMachine2_AccumulateStats8_822FDAF0(char* pThis)
{
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x2C));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x2D));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x2E));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(float*)(pThis + 0x24));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(int*)(pThis + 0x28));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(int*)(pThis + 0x30));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x34));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    sub_822DEFD0(pThis);
}

// retail 822FDFC0 - PROVISIONAL name: handles action messages with status 0xD..0x10 (set/clear +0x2D and the +0x24 float, request 1 or 3 then virtual 0x1C), clearing the status when consumed
void AI_cStateMachine2_HandleMsgStatus4_822FDFC0(char* pThis, sActionMsg* pMsg)
{
    switch (pMsg->m_bStatus)
    {
    case 0xD:
        if (!((char(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis))
            return;
        *(float*)(pThis + 0x24) = *(float*)&pMsg->m_n0C;
        pThis[0x2D] = 0;
        *(short*)(pThis + 0x1A) = 1;
        ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
        pMsg->m_bStatus = 0;
        return;
    case 0xE:
        if (!((char(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis))
            return;
        pThis[0x2D] = 1;
        *(float*)(pThis + 0x24) = g_afUnknown82BAE734[4];
        *(short*)(pThis + 0x1A) = 1;
        ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
        pMsg->m_bStatus = 0;
        return;
    case 0xF:
        if (((*(unsigned*)(pThis + 0x20) >> 30) & 1) == 0)
            return;
        if (pThis[0x2D] == 0)
            return;
        *(float*)(pThis + 0x24) = *(float*)&pMsg->m_n0C;
        pThis[0x2D] = 0;
        pMsg->m_bStatus = 0;
        return;
    case 0x10:
        if (((*(unsigned*)(pThis + 0x20) >> 30) & 1) == 0)
            return;
        if (pThis[0x2C] == 0 || pThis[0x2E] == 0)
            return;
        if (*(unsigned short*)(pThis + 0x1A) == 3)
            return;
        *(short*)(pThis + 0x1A) = 3;
        ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
        pMsg->m_bStatus = 0;
        return;
    }
}

extern void cActionManager_SetAttachedObject_822DCCF0(char* pThis, cNonGameBase* pObj, cNonGameBase* pOwner);
extern char Glob_82E52A66[];   // retail 82E52A66 (state marker)

// retail 822FD4A0 - PROVISIONAL name: grabs the target object (type 83098230, virtual 0x214 false): flags the owner (+0x121 bit 6), attaches it, stores its virtual 0x36C result at +0x1A0, posts a kind-8/status-0xD message when the owner is in state 0x40/0x80, enters the 82E52A66 state and calls virtual 0x58(target,1,0,1); otherwise releases the target via 822FD7B0
char AI_cStateMachine2_GrabTarget_822FD4A0(char* pThis, char* pObj)
{
    if (pObj == 0
        || !((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_83098230)
        || ((char(*)(char*))(*(void***)pObj)[0x214 / 4])(pObj))
    {
        AI_cStateMachine2_ReleaseTarget_822FD7B0(pThis);
        *(short*)(pThis + 0x1A) = 0;
        return 0;
    }
    char* pOwner = *(char**)(pThis + 0x10);
    pOwner[0x121] = pOwner[0x121] | 0x40;
    pOwner = *(char**)(pThis + 0x10);
    char* pAttach = pOwner + 0x120;
    char* pBody = *(char**)(pOwner + 0x104);
    cActionManager_ClearAttachedObject_822DCD50(pAttach);
    cActionManager_SetAttachedObject_822DCCF0(pAttach, reinterpret_cast<cNonGameBase*>(pObj), reinterpret_cast<cNonGameBase*>(pBody));
    char* pOwner2 = *(char**)(pThis + 0x10);
    *(int*)(pOwner2 + 0x1A0) = ((int(*)(char*))(*(void***)pObj)[0x36C / 4])(pObj);
    pOwner = *(char**)(pThis + 0x10);
    unsigned char bFlags = *(unsigned char*)(pOwner + 0x120);
    if ((bFlags & 0x80) != 0 || (bFlags & 0x40) != 0)
    {
        sActionMsg msg;
        msg.m_n04 = 0;
        msg.m_b10 = 0;
        msg.m_n0C = 0;
        *(float*)&msg.m_n0C = Glob_820722DC;
        msg.m_pType = Glob_82089DF0;
        msg.m_b08 = 8;
        msg.m_b09 = 5;
        msg.m_bStatus = 0xD;
        msg.m_b0B &= 0x1F;
        msg.m_b0B |= 0xE0;
        cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
        pOwner = *(char**)(pThis + 0x10);
        pOwner[0x120] = pOwner[0x120] | 0x10;
    }
    sub_822DB8B8(*(char**)(pThis + 0x10));
    pThis[0x25] = 0;
    if (*(char**)(pThis + 4) != Glob_82E52A66)
    {
        ((void(*)(char*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A66;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
    }
    *(short*)(pThis + 0x1A) = 0;
    ((void(*)(char*, char*, int, int, int))(*(void***)pThis)[0x58 / 4])(pThis, *(char**)(*(char**)(pThis + 0x10) + 0x1A4), 1, 0, 1);
    return 0;
}

extern char Glob_82E52A62[];   // retail 82E52A62 (state marker)

// retail 822FB3F0 - PROVISIONAL name: when owner flag +0x493 bit 7 is set posts a kind-9 message (dispatched when the +0x1A4 target's virtual 0x36C is 2, else sent as kind 0x13 followed by body virtual 0x448 and body flag +0xA4C bit 5), then activates states, 822DB298 and enters the 82E52A62 state (id 0x19); returns 0
char AI_cStateMachine2_EnterState19_822FB3F0(char* pThis)
{
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x493) & 0x80) != 0)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        char* pTarget = *(char**)(pOwner + 0x1A4);
        bool bIs2 = pTarget != 0 && ((int(*)(char*))(*(void***)pTarget)[0x36C / 4])(pTarget) == 2;
        pOwner = *(char**)(pThis + 0x10);
        if (bIs2)
        {
            sActionMsg msg;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            *(float*)&msg.m_n0C = Glob_820722DC;
            msg.m_pType = Glob_82089DCC;
            msg.m_b08 = 9;
            msg.m_bStatus = 0xC;
            msg.m_b0B &= 0x1F;
            msg.m_b0B |= 0x80;
            cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
        }
        else
        {
            sActionMsg msg;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            *(float*)&msg.m_n0C = Glob_820722DC;
            msg.m_pType = Glob_82089DCC;
            msg.m_b08 = 9;
            msg.m_bStatus = 0xA;
            msg.m_b0B &= 0x1F;
            msg.m_b0B |= 0x80;
            cActionManager_SendMessage_822D67C0(pOwner, &msg, 0x13);
            char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            ((void(*)(char*))(*(void***)pBody)[0x448 / 4])(pBody);
            char* pSub = pBody + 0xC0;
            *(float*)(pSub + 0x974) = Glob_820722DC;
            pSub[0x98C] = pSub[0x98C] | 0x20;
        }
    }
    sub_822DB8B8(*(char**)(pThis + 0x10));
    char* pOwner2 = *(char**)(pThis + 0x10);
    sub_822DB298(pOwner2, *(int*)(pOwner2 + 0x1A4), 1);
    if (*(char**)(pThis + 4) != Glob_82E52A62)
    {
        ((void(*)(char*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A62;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49F] = 0x19;
        *(unsigned short*)(pChar + 0x116) = nVal;
    }
    return 0;
}

extern char Glob_82E52A6A[];   // retail 82E52A6A (state marker)
extern char Glob_82E52A6B[];   // retail 82E52A6B (state marker)
extern char Glob_82E52A6C[];   // retail 82E52A6C (state marker)
extern char Glob_82E52A6D[];   // retail 82E52A6D (state marker)
extern const float g_f8206F394;   // retail 8206F394 (820722DC - 0x2F48)
extern void sub_822BB4A8(char* pBody);   // retail 822BB4A8, declared only

// retail 82300840 - PROVISIONAL name: ends the current action: in the 82E52A6C/6D states posts kind-5 immediately (input) or resets the body sub-object (+0xC0 +0x970/+0x98C) first; elsewhere sets that float from +0x17D and either sends kind 5 (states 6A/6B with input) or kind 2; returns 1
char AI_cStateMachine2_EndAction_82300840(char* pThis)
{
    char* pMarker = *(char**)(pThis + 4);
    if (pMarker == Glob_82E52A6C || pMarker == Glob_82E52A6D)
    {
        if (AI_cBaseActionIF_HasInput_822DF3F0(pThis))
        {
            AI_cBaseActionIF_SendKind5_82300AD8(pThis);
            return 1;
        }
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = ((char*(*)(char*))(*(void***)pBody)[0x448 / 4])(pBody);
        char* pSub = pObj + 0xC0;
        *(float*)(pSub + 0x970) = Glob_820722DC;
        pSub[0x98C] = pSub[0x98C] | 0x40;
        sub_822BB4A8(*(char**)(*(char**)(pThis + 0x10) + 0x104));
        sActionMsg msg;
        msg.m_pType = Glob_8208B0FC;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 7;
        msg.m_bStatus = 3;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
        return 1;
    }
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = ((char*(*)(char*))(*(void***)pBody)[0x448 / 4])(pBody);
        float fVal = (*(unsigned char*)(pThis + 0x17D) != 0) ? g_f8206F394 : Glob_820722DC;
        char* pSub = pObj + 0xC0;
        pSub[0x98C] = pSub[0x98C] | 0x40;
        *(float*)(pSub + 0x970) = fVal;
    }
    pMarker = *(char**)(pThis + 4);
    if (pMarker == Glob_82E52A6A || pMarker == Glob_82E52A6B)
    {
        if (AI_cBaseActionIF_HasInput_822DF3F0(pThis))
        {
            AI_cBaseActionIF_SendKind5_82300AD8(pThis);
            return 1;
        }
    }
    sub_822BB4A8(*(char**)(*(char**)(pThis + 0x10) + 0x104));
    AI_cStateMachine2_SendKind2Msg4_82300A08(pThis);
    return 1;
}

// retail 82302388 - PROVISIONAL name: true when the body virtual 0xC4 holds and none of the owner's blocking state bits (+0x490..+0x496, +0x121, held object +0x50) are set; finishes via CanTrigger(1)
char AI_cStateMachine2_CanStart_82302388(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (!((char(*)(char*))(*(void***)pBody)[0xC4 / 4])(pBody))
        return 0;
    char* pChar = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pChar + 0x49B) & 0x80) == 0)
        return 0;
    unsigned char b121 = *(unsigned char*)(pChar + 0x121);
    if ((b121 & 0x10) != 0)
        return 0;
    char* pHeld = *(char**)(pChar + 0x50);
    bool bBusy = false;
    if (pHeld != 0)
    {
        unsigned nFlags = *(unsigned*)(pHeld + 0x20);
        char* pHeldOwner = *(char**)(pHeld + 0x10);
        if (((nFlags >> 30) & 1) != 0)
            bBusy = *(unsigned char*)(pHeldOwner + 0x49E) != 0x45;
        else
            bBusy = *(int*)(pHeldOwner + 0x110) != 0;
    }
    if (bBusy)
        return 0;
    if ((*(unsigned char*)(pChar + 0x493) & 0x20) != 0 && (*(unsigned char*)(pChar + 0x494) & 0x40) == 0)
        return 0;
    if ((b121 & 0x20) != 0)
        return 0;
    if ((*(unsigned char*)(pChar + 0x492) & 0x20) != 0)
        return 0;
    if ((*(unsigned char*)(pChar + 0x495) & 0x1F) != 0)
        return 0;
    if ((*(unsigned char*)(pChar + 0x496) & 0x23) != 0)
        return 0;
    if ((*(unsigned char*)(pChar + 0x491) & 0x40) != 0)
        return 0;
    if ((*(unsigned char*)(pChar + 0x490) & 1) != 0)
    {
        if (sub_822B2DA0(*(char**)(pChar + 0x104) + 0x540, 0) == 0)
            return 0;
    }
    return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
}

extern char sub_82303710(char* pThis);                 // retail 82303710, declared only
extern void sub_82299DF0(void* pObj, char* pBody);     // retail 82299DF0, declared only
extern void* g_pUnknown82DE2584;                       // retail 82DE2584 (PROVISIONAL name)

// retail 82304B68 - PROVISIONAL name: sends kind 6 (variants 5/6/plain by body virtual 0xC4, mode +0x30 == 9, body virtuals 0x430, 82303710 and owner flags +0x496 bits 0/1/4), then calls 82299DF0 with the 82DE2584 object and the body
void AI_cStateMachine2_SendKind6Dispatch_82304B68(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (((char(*)(char*))(*(void***)pBody)[0xC4 / 4])(pBody))
    {
        bool bQuiet = false;
        if (*(int*)(pThis + 0x30) == 9)
        {
            char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            if ((*(unsigned char*)(pB + 0x234D) & 0x80) != 0
                && !((char(*)(char*))(*(void***)pB)[0x430 / 4])(pB)
                && !sub_82303710(pThis)
                && (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x496) & 0x13) == 0)
                bQuiet = true;
        }
        if (bQuiet)
            AI_cStateMachine2_SendKind6Msg6_82304DC8(pThis);
        else
            AI_cStateMachine2_SendKind6Msg5_82304D60(pThis);
    }
    else
    {
        unsigned char bFlag = 0;
        if (*(int*)(pThis + 0x30) == 9)
        {
            char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            if (!((char(*)(char*))(*(void***)pB)[0x430 / 4])(pB)
                && !sub_82303710(pThis))
            {
                unsigned char b496 = *(unsigned char*)(*(char**)(pThis + 0x10) + 0x496);
                if ((b496 & 0x12) == 0 && (b496 & 1) == 0)
                    bFlag = 1;
            }
        }
        AI_cStateMachine2_SendKind6Msg_82304CE0(pThis, bFlag);
    }
    sub_82299DF0(g_pUnknown82DE2584, *(char**)(*(char**)(pThis + 0x10) + 0x104));
}

#include "fundamental/cRandGen.h"
extern cRandGen g_RandGen82E508A4;      // retail 82E508A4 (global random generator)
extern void sub_82305158();             // retail 82305158 (state handler, declared only)
extern void sub_82305190();             // retail 82305190 (state handler, declared only)
extern char Glob_82E52A75[];            // retail 82E52A75 (state marker)
extern char Glob_82E52A77[];            // retail 82E52A77 (state marker)

// retail 823045B8 - PROVISIONAL name: while the target object (body +0x4D4) has +0x378 bit 7 clear: in the 82E52A75/77 states extends the +0x28 deadline by a random value between its +0x370/+0x372 shorts, otherwise (after the +0x128 cooldown) enters state 0x64 (owner +0x490 bit 0) or 0x66 stamping +0x24/+0x28 with game time
void AI_cStateMachine2_UpdateTimer2_823045B8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pObj = *(char**)(*(char**)(pOwner + 0x104) + 0x4D4);
    if ((*(unsigned char*)(pObj + 0x378) & 0x80) != 0)
        return;
    char* pMarker = *(char**)(pThis + 4);
    if (pMarker == Glob_82E52A77 || pMarker == Glob_82E52A75)
    {
        unsigned nTime = g_nUnknown8307107C;
        unsigned nMin = *(unsigned short*)(pObj + 0x370);
        unsigned nMax = *(unsigned short*)(pObj + 0x372);
        unsigned nAdd = nMax;
        if (nMin < nMax)
            nAdd = g_RandGen82E508A4.Rand(nMax - nMin) + nMin;
        if (*(unsigned*)(pThis + 0x24) + nAdd > nTime)
            *(unsigned*)(pThis + 0x28) = nTime + 10;
        return;
    }
    if (g_nUnknown8307107C < *(unsigned*)(pOwner + 0x128))
        return;
    if ((*(unsigned char*)(pOwner + 0x490) & 1) != 0)
    {
        if (pMarker == Glob_82E52A75)
            return;
        ((void(*)(char*))*(void**)(pThis + 0xC))(pThis);
        unsigned nTime = g_nUnknown8307107C;
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A75;
        *(void**)(pThis + 0xC) = (void*)AI_cStateMachine2_UpdateTimer_823051C8;
        *(void**)(pThis + 8) = (void*)sub_82305158;
        pOwner[0x49E] = 0x64;
        *(unsigned short*)(pOwner + 0x114) = nVal;
        *(unsigned*)(pThis + 0x24) = nTime;
        *(unsigned*)(pThis + 0x28) = nTime;
    }
    else
    {
        if (pMarker == Glob_82E52A77)
            return;
        ((void(*)(char*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nVal = *(unsigned short*)(pThis + 0x18);
        pOwner = *(char**)(pThis + 0x10);
        unsigned nTime = g_nUnknown8307107C;
        *(char**)(pThis + 4) = Glob_82E52A77;
        *(void**)(pThis + 0xC) = (void*)AI_cStateMachine2_UpdateTimer_823051C8;
        *(void**)(pThis + 8) = (void*)sub_82305190;
        pOwner[0x49E] = 0x66;
        *(unsigned short*)(pOwner + 0x114) = nVal;
        *(unsigned*)(pThis + 0x24) = nTime;
        *(unsigned*)(pThis + 0x28) = nTime;
    }
}

// retail 82305610 - PROVISIONAL name: handles action messages whose +0xC code is 3..13; when virtual 0x54(0) allows (or flag bit 30 is set for 3/4/10/13) and the body's virtual 0xC4 is false, queues request 2/3/1/4 and clears the message status/code
void AI_cStateMachine2_HandleMsgCode_82305610(char* pThis, sActionMsg* pMsg)
{
    int nReq;
    switch (pMsg->m_n0C)
    {
    case 3:
    case 10:
    case 4:
    case 13:
    {
        nReq = (pMsg->m_n0C == 3 || pMsg->m_n0C == 10) ? 2 : 3;
        if (!((char(*)(char*, int))(*(void***)pThis)[0x54 / 4])(pThis, 0) && ((*(unsigned*)(pThis + 0x20) >> 30) & 1) == 0)
            return;
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (((char(*)(char*))(*(void***)pBody)[0xC4 / 4])(pBody))
            return;
        break;
    }
    case 11:
    case 12:
    {
        nReq = (pMsg->m_n0C == 11) ? 1 : 4;
        if (!((char(*)(char*, int))(*(void***)pThis)[0x54 / 4])(pThis, 0))
            return;
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (((char(*)(char*))(*(void***)pBody)[0xC4 / 4])(pBody))
            return;
        break;
    }
    default:
        return;
    }
    *(short*)(pThis + 0x1A) = (short)nReq;
    ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
    pMsg->m_bStatus = 0;
    pMsg->m_n0C = 0;
}

// retail 823074A8 - PROVISIONAL name: forwards body virtual 0x19C/0x198 values (or 82298430 / body+0x6D0 when bUseBody) to 822BB838
void AI_cStateMachine2_ApplyBodyParam2_823074A8(char* pThis, int nArg, char bUseBody)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float f30 = ((float(*)(char*))(*(void***)pBody)[0x19C / 4])(pBody);
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float f31 = ((float(*)(char*))(*(void***)pBody)[0x198 / 4])(pBody);
    if (bUseBody)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        f31 = *(float*)(pBody + 0x6D0);
        f30 = sub_82298430(pBody);
    }
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    sub_822BB838(pBody, nArg, f30, f31, 0x68701, (int)pBody, 0);
}

// retail 82306960 - PROVISIONAL name: maps a type-1 message with code 0x6B..0x71 and short arg to a pending request and fires virtual 0x1C
void AI_cStateMachine2_HandleMsgCode_82306960(char* pThis, sActionMsg* pMsg, int nCode, short nArg)
{
    if (*(int*)pMsg != 1)
        return;
    unsigned u = (unsigned)(nCode - 0x6B);
    if (u > 6)
        return;
    int nReq;
    switch (u)
    {
    case 0:
    case 2:
        if (nArg != -1)
            return;
        nReq = 4;
        break;
    case 1:
        if (nArg != -1)
            return;
        nReq = 5;
        break;
    case 5:
        if (nArg != -1)
            return;
        nReq = (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x370) != 0) ? 0xD : 0xA;
        break;
    default:
        if (nArg == 2)
        {
            *(unsigned char*)(pThis + 0x4E) = 1;
            *(int*)pMsg = 0;
            return;
        }
        if (nArg != -1)
            return;
        nReq = (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x370) != 0) ? 0xD : 0xC;
        break;
    }
    *(short*)(pThis + 0x1A) = (short)nReq;
    ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
    *(int*)pMsg = 0;
}

// retail 82307340 - PROVISIONAL name: tracks the body's 0x150 position height in owner+0x1B0 and picks pending request 1 or 0xB
void AI_cStateMachine2_UpdateHeight_82307340(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float vPos[4];
    if (!(*(unsigned char*)(pBody + 0x53C) & 0x40) && *(unsigned char*)(pBody + 0x370) == 0)
    {
        char* p = ((char*(*)(char*))(*(void***)pBody)[0x150 / 4])(pBody);
        *(unsigned long long*)(vPos) = *(unsigned long long*)(p + 0x30);
        *(unsigned long long*)(vPos + 2) = *(unsigned long long*)(p + 0x38);
        char* pOwner = *(char**)(pThis + 0x10);
        if (*(unsigned char*)(pThis + 0x50) != 0)
        {
            if (*(float*)(pOwner + 0x1B0) < vPos[1])
                *(float*)(pOwner + 0x1B0) = vPos[1];
            return;
        }
        *(float*)(pOwner + 0x1B0) = vPos[1];
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x122) &= 0xEF;
        *(unsigned char*)(pThis + 0x50) = 1;
        return;
    }
    if (*(unsigned char*)(pThis + 0x50) != 0)
    {
        char* p = ((char*(*)(char*))(*(void***)pBody)[0x150 / 4])(pBody);
        char* pOwner = *(char**)(pThis + 0x10);
        float fOld = *(float*)(pOwner + 0x1B0);
        *(unsigned long long*)(vPos) = *(unsigned long long*)(p + 0x30);
        *(unsigned long long*)(vPos + 2) = *(unsigned long long*)(p + 0x38);
        sub_822D9F68(pOwner, 0, 1, fOld - vPos[1]);
        *(unsigned char*)(pThis + 0x50) = 0;
    }
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(short*)(pThis + 0x1A) = ((char(*)(char*))(*(void***)pBody)[0xC4 / 4])(pBody) ? 1 : 0xB;
}

extern void sub_82308DE8(char* pThis);   // retail 82308DE8, declared only

// retail 82308B48 - PROVISIONAL name: handles message kinds 1 and 4 by entering state 1/2 or releasing and switching on the owner flag bytes
void AI_cStateMachine2_HandleMsgKind_82308B48(char* pThis, sActionMsg* pMsg)
{
    if (pMsg->m_n0C == 1)
    {
        if (!((char(*)(char*, int))(*(void***)pThis)[0x54 / 4])(pThis, 1) && !pMsg->m_b10)
            return;
        char* pChar = *(char**)(pThis + 0x10);
        bool bA = (*(unsigned char*)(pChar + 0x493) & 0x20) || (*(unsigned char*)(pChar + 0x492) & 0x20);
        bool bB = bA && ((*(unsigned char*)(pChar + 0x493) & 0x80) == 0);
        if (bB)
        {
            if (((*(unsigned*)(pThis + 0x20) >> 30) & 1) == 0)
                sub_822DB7E8(pChar);
            sub_82309018(pThis);
            pMsg->m_bStatus = 0;
            pMsg->m_n0C = 0;
            return;
        }
        AI_cStateMachine2_EnterState1Or2_82308EF0(pThis);
        pMsg->m_bStatus = 0;
        pMsg->m_n0C = 0;
    }
    else if (pMsg->m_n0C == 4)
    {
        if (!((char(*)(char*, int))(*(void***)pThis)[0x54 / 4])(pThis, 1) && !pMsg->m_b10)
            return;
        AI_cStateMachine2_EnterState1Or2_82308EF0(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(unsigned char*)(pChar + 0x49E) = 1;
        *(short*)(pChar + 0x114) = *(short*)(pThis + 0x18);
        sub_82308DE8(pThis);
        pMsg->m_bStatus = 0;
        pMsg->m_n0C = 0;
    }
}

// retail 82308CA8 - PROVISIONAL name: maps a type-1 message with code 2..0x11 and short arg to entering state 1 or a pending request 1
void AI_cStateMachine2_HandleMsgCode_82308CA8(char* pThis, sActionMsg* pMsg, int nCode, short nArg)
{
    if (*(int*)pMsg != 1)
        return;
    unsigned u = (unsigned)(nCode - 2);
    if (u > 0xF)
        return;
    switch (u)
    {
    case 0:
    case 13:
    case 14:
    case 15:
    {
        if (nArg != -1)
            return;
        char* pChar = *(char**)(pThis + 0x10);
        *(unsigned char*)(pChar + 0x49E) = 1;
        *(short*)(pChar + 0x114) = *(short*)(pThis + 0x18);
        sub_82308DE8(pThis);
        return;
    }
    case 4:
    case 5:
    case 6:
    case 7:
        if (nArg != -1)
            return;
        break;
    case 8:
    {
        if (nArg != -2)
            return;
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (fabsf(*(float*)(pBody + 0x1048)) > g_f820722D0)
        {
            *(int*)pMsg = 0;
            return;
        }
        break;
    }
    default:
        return;
    }
    *(short*)(pThis + 0x1A) = 1;
    ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
    *(int*)pMsg = 0;
}

// retail 82309978 - PROVISIONAL name: like Update0A but gated on owner +0x493/+0x492 bit 0x20 (and not +0x493 bit 0x80) plus +0x493 bit 4, otherwise posts request 5 or 6 from +0x494 bit 0x40
void AI_cStateMachine2_Update0A_82309978(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    bool bA = (*(unsigned char*)(pOwner + 0x493) & 0x20) || (*(unsigned char*)(pOwner + 0x492) & 0x20);
    bool bB = bA && ((*(unsigned char*)(pOwner + 0x493) & 0x80) == 0);
    if (bB && (*(unsigned char*)(pOwner + 0x493) & 4))
    {
        if (fabsf(*(float*)(*(char**)(pOwner + 0x104) + 0x1048)) > g_f820EDB08)
        {
            if (*(char**)(pThis + 4) != Glob_82E52A91)
            {
                ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
                *(char**)(pThis + 4) = Glob_82E52A91;
                *(void**)(pThis + 8) = (void*)sub_82309748;
                *(void**)(pThis + 0xC) = (void*)sub_82299000;
                AI_cStateMachine2_EnterState0A_823096B8(pThis);
            }
        }
        else if (*(int*)(pOwner + 0x1B4) == 1)
        {
            *(int*)(pOwner + 0x1B4) = -1;
            pThis[0x2E] = 1;
        }
        return;
    }
    *(short*)(pThis + 0x1A) = (*(unsigned char*)(pOwner + 0x494) & 0x40) ? 6 : 5;
}

// retail 82309AD0 - PROVISIONAL name: Update0A variant gated on owner +0x494 bit 0x40, acknowledging owner +0x1B4 == 3, otherwise posts request 3/4/1
void AI_cStateMachine2_Update0A_82309AD0(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    bool bA = (*(unsigned char*)(pOwner + 0x493) & 0x20) || (*(unsigned char*)(pOwner + 0x492) & 0x20);
    bool bB = bA && ((*(unsigned char*)(pOwner + 0x493) & 0x80) == 0);
    if (bB && (*(unsigned char*)(pOwner + 0x494) & 0x40))
    {
        if (fabsf(*(float*)(*(char**)(pOwner + 0x104) + 0x1048)) > g_f820EDB08)
        {
            if (*(char**)(pThis + 4) != Glob_82E52A91)
            {
                ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
                *(char**)(pThis + 4) = Glob_82E52A91;
                *(void**)(pThis + 8) = (void*)sub_82309748;
                *(void**)(pThis + 0xC) = (void*)sub_82299000;
                AI_cStateMachine2_EnterState0A_823096B8(pThis);
            }
        }
        else if (*(int*)(pOwner + 0x1B4) == 3)
        {
            *(int*)(pOwner + 0x1B4) = -1;
            pThis[0x2E] = 1;
        }
        return;
    }
    if (*(unsigned char*)(pOwner + 0x494) & 0x80)
        *(short*)(pThis + 0x1A) = 3;
    else if (*(unsigned char*)(pOwner + 0x493) & 4)
        *(short*)(pThis + 0x1A) = 4;
    else
        *(short*)(pThis + 0x1A) = 1;
}

extern char Glob_82E52A97[];   // retail 82E52A97 (state marker)
extern char Glob_82E52A98[];   // retail 82E52A98 (state marker)
extern char Glob_82E52A99[];   // retail 82E52A99 (state marker)

// retail 8230AB98 - PROVISIONAL name: fills the control-input bytes (+3/+4/+9/+0xA/+0xB) of pOut from the current state marker and owner flags
void AI_cStateMachine2_BuildInput_8230AB98(char* pThis, char* pOut)
{
    char* pState = *(char**)(pThis + 4);
    if (pState == Glob_82E52A96)
    {
        pOut[4] |= 0x80;
    }
    else if (pState == Glob_82E52A97)
    {
        pOut[3] |= 0x24;
        pOut[0xB] &= 0xDF;
    }
    else if (pState == Glob_82E52A99)
    {
        pOut[3] |= 0x24;
        pOut[0xB] &= 0xDF;
    }
    else if (pState == Glob_82E52A98)
    {
        pOut[3] |= 0x2;
    }
    char* pChar = *(char**)(pThis + 0x10);
    if ((pChar[0x121] & 1) != 0 ||
        ((char(*)(void*))(*(void***)*(void**)(*(char**)(pChar + 0x104) + 0x1420))[0xC / 4])(*(void**)(*(char**)(pChar + 0x104) + 0x1420)))
    {
        pOut[9] &= 0x3E;
        pOut[0xA] &= 0xDB;
    }
    pOut[3] = (pOut[3] & 1) | (*(char**)(pThis + 0x10))[0x121] & 0xFE;
}

// retail 8230B908 - PROVISIONAL name: notifies owner +0x470, picks a virtual by held-item usability and owner flags, calls it, then pings the object at body+0x141C (-0x20) with virtual 0x118(2, 0xB, 3); returns the virtual's result
int AI_cStateMachine2_NotifyAndSelect_8230B908(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    char* pObj = *(char**)(pChar + 0x470);
    if (pObj)
        ((void(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BC78);
    int nOff;
    if (cActionManager_IsHeldItemUsable_822D8F00(*(char**)(pThis + 0x10)))
    {
        pChar = *(char**)(pThis + 0x10);
        if ((*(unsigned char*)(*(char**)(pChar + 0x104) + 0x929) & 2) && (pChar[0x121] & 1))
            nOff = 0x90;
        else
            nOff = 0x68;
    }
    else
        nOff = ((*(char**)(pThis + 0x10))[0x121] & 1) ? 0x84 : 0x88;
    int nRet = ((int(*)(char*))(*(void***)pThis)[nOff / 4])(pThis);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pPtr = *(char**)(pBody + 0x141C);
    if (pPtr && (pPtr - 0x20) != 0)
    {
        char* pTarget = (pPtr != 0) ? pPtr - 0x20 : 0;
        ((void(*)(char*, int, int, int))(*(void***)pTarget)[0x118 / 4])(pTarget, 2, 0xB, 3);
    }
    return nRet;
}

// retail 8230C2F8 - PROVISIONAL name: copies values from the owner's +0x470 (or +0x474) object virtuals 0x420/0x440/0x444/0x448 into pOut +0x1C/+0x3C/+0x3D/+0x3E depending on body +0x1550 bits 0x80/0x40
void AI_cStateMachine2_CopyFromAttached_8230C2F8(char* pThis, char* pOut)
{
    char* pChar = *(char**)(pThis + 0x10);
    unsigned char bFlags = *(unsigned char*)(*(char**)(pChar + 0x104) + 0x1550);
    if (bFlags & 0x80)
    {
        char* pObj = *(char**)(pChar + 0x470);
        *(int*)(pOut + 0x1C) = ((int(*)(char*))(*(void***)pObj)[0x420 / 4])(pObj);
        *(unsigned char*)(pOut + 0x3C) = ((unsigned char(*)(char*))(*(void***)pObj)[0x440 / 4])(pObj);
        *(unsigned char*)(pOut + 0x3D) = ((unsigned char(*)(char*))(*(void***)pObj)[0x444 / 4])(pObj);
        *(unsigned char*)(pOut + 0x3E) = ((unsigned char(*)(char*))(*(void***)pObj)[0x448 / 4])(pObj);
    }
    else if (bFlags & 0x40)
    {
        char* pObj = *(char**)(pChar + 0x474);
        *(int*)(pOut + 0x1C) = ((int(*)(char*))(*(void***)pObj)[0x420 / 4])(pObj);
    }
}

// retail 8230E6A8 - PROVISIONAL name: picks virtual 0x64(1) or 0x60 by owner/body flags, then (unless this+0x29) pings the body+0x141C object with virtual 0x118(2, 0xC, 3); returns the virtual's result
int AI_cStateMachine2_SelectAndNotify_8230E6A8(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    int nRet;
    if ((pChar[0x121] & 1) ||
        ((char(*)(void*))(*(void***)*(void**)(*(char**)(pChar + 0x104) + 0x1420))[0x8 / 4])(*(void**)(*(char**)(pChar + 0x104) + 0x1420)))
    {
        if (!(*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x929) & 2))
        {
            nRet = ((int(*)(char*, int))(*(void***)pThis)[0x64 / 4])(pThis, 1);
            goto Notify;
        }
    }
    nRet = ((int(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis);
Notify:
    if (*(unsigned char*)(pThis + 0x29) == 0)
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pPtr = *(char**)(pBody + 0x141C);
        if (pPtr && (pPtr - 0x20) != 0)
        {
            char* pTarget = (pPtr != 0) ? pPtr - 0x20 : 0;
            ((void(*)(char*, int, int, int))(*(void***)pTarget)[0x118 / 4])(pTarget, 2, 0xC, 3);
        }
    }
    return nRet;
}

extern int Glob_8306BC4C;   // retail 8306BC4C (class id for the +0x34 type test)

// retail 8230E8A0 - PROVISIONAL name: true when the owner's +0x470 object (of class 8306BC78, virtual 0x4F0 true) and the owner flag bytes allow the action, then defers to CanTrigger(1)
char AI_cStateMachine2_CanTriggerChecked_8230E8A0(char* pThis, unsigned char bArg)
{
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (!pObj)
        return 0;
    if (!((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BC78))
        return 0;
    if (!((char(*)(char*))(*(void***)pObj)[0x4F0 / 4])(pObj))
        return 0;
    char* pChar = *(char**)(pThis + 0x10);
    unsigned char b49B = *(unsigned char*)(pChar + 0x49B);
    if (!(b49B & 0x40))
        return 0;
    if ((b49B & 0x20) == 0 && bArg == 0 && (*(unsigned char*)(pChar + 0x493) & 4) == 0)
        return 0;
    if (!(b49B & 8))
        return 0;
    if (*(unsigned char*)(pChar + 0x121) & 0x20)
        return 0;
    if ((*(unsigned char*)(pChar + 0x120) & 0x80) == 0)
        return 0;
    if (((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BC4C))
        return 0;
    unsigned char b493 = *(unsigned char*)(*(char**)(pThis + 0x10) + 0x493);
    if ((b493 & 0x20) && bArg == 0 && (b493 & 4) == 0)
        return 0;
    return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
}

extern char* sub_82357B10(char* pInventory);   // retail 82357B10, declared only

// retail 8230F1C0 - PROVISIONAL name: when owner flags allow, cycles to the next usable inventory item (via the attached object's virtual 0x424), otherwise latches bArg and posts request 1
void AI_cStateMachine2_NextItemOrRequest_8230F1C0(char* pThis, unsigned char bArg, unsigned char bArg2)
{
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char b49B = *(unsigned char*)(pOwner + 0x49B);
    bool bBlock = ((b49B & 0x40) && (b49B & 2) && (b49B & 0x20))
        || (*(unsigned char*)(pOwner + 0x494) & 0x40)
        || ((*(unsigned char*)(pOwner + 0x121) & 0x40) && bArg);
    if (!bBlock)
    {
        char* pItem = ((cEquipmentInventory*)(pOwner + 0x1C0))->Unknown823578E8();
        if (!pItem)
        {
            pItem = sub_82357B10(*(char**)(pThis + 0x10) + 0x1C0);
            if (!pItem)
                return;
        }
        pOwner = *(char**)(pThis + 0x10);
        char* pObj = *(char**)(pOwner + 0x470);
        unsigned char bHi = (unsigned char)(*(unsigned char*)(pOwner + 0x120) >> 7);
        ((void(*)(char*, int))(*(void***)pObj)[0x424 / 4])(pObj, 2);
        ((cEquipmentInventory*)(*(char**)(pThis + 0x10) + 0x1C0))->Unknown82357890(*(int*)(pItem + 0x98));
        ((void(*)(char*, int))(*(void***)pItem)[0x424 / 4])(pItem, bHi ? 3 : 2);
        return;
    }
    *(unsigned char*)(pThis + 0x24) = bArg;
    *(unsigned char*)(pThis + 0x2C) = (bArg2 != 0 || (*(unsigned char*)(pOwner + 0x495) & 0x80) != 0) ? 1 : 0;
    *(short*)(pThis + 0x1A) = 1;
    ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
}

extern const double g_d820ED710;   // retail 820ED710
extern const double g_d820ED480;   // retail 820ED480
extern char Glob_82E52A9F[];   // retail 82E52A9F (state marker)
extern char Glob_82E52AA0[];   // retail 82E52AA0 (state marker)
extern char Glob_82E52AA1[];   // retail 82E52AA1 (state marker)

// retail 8230EA00 - PROVISIONAL name: adds a marker-dependent constant plus the int at +0x28 and byte at +0x24 into the body stat block, then runs the common helper
void AI_cStateMachine2_AccumulateStatsMarker_8230EA00(char* pThis)
{
    char* pMarker = *(char**)(pThis + 4);
    const double* pConst = 0;
    if (pMarker == Glob_82E52A21)
        pConst = &g_d820ED510;
    else if (pMarker == Glob_82E52A9F)
        pConst = &g_d820ED708;
    else if (pMarker == Glob_82E52AA0)
        pConst = &g_d820ED710;
    else if (pMarker == Glob_82E52AA1)
        pConst = &g_d820ED480;
    if (pConst)
    {
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = *(double*)(pStat + 0x38) + *pConst;
    }
    {
        double dVal = (double)(*(int*)(pThis + 0x28));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x24));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    sub_822DEFD0(pThis);
}

// retail 8230F600 - PROVISIONAL name: unless bArg, calls virtual 0x68 (class-8306BC78 attached object and usable held item) or 0x60; pings the body+0x141C object with virtual 0x118(2, 0xA, 3) and, when +0x2C, zeroes float +0x974 and sets flag 0x20 at +0x98C in the body's 0x448 object; returns the virtual's result
int AI_cStateMachine2_SelectAndNotify_8230F600(char* pThis, unsigned char bArg)
{
    char* pAttached = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pAttached && ((char(*)(void*, int))(*(void***)(pAttached + 0x34))[1])(pAttached + 0x34, Glob_8306BC78))
        pAttached = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    else
        pAttached = 0;
    int nRet = 0;
    if (bArg == 0)
    {
        int nOff = 0x60;
        if (pAttached && cActionManager_IsHeldItemUsable_822D8F00(*(char**)(pThis + 0x10)))
            nOff = 0x68;
        nRet = ((int(*)(char*))(*(void***)pThis)[nOff / 4])(pThis);
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pPtr = *(char**)(pBody + 0x141C);
    if (pPtr && (pPtr - 0x20) != 0)
    {
        char* pTarget = (pPtr != 0) ? pPtr - 0x20 : 0;
        ((void(*)(char*, int, int, int))(*(void***)pTarget)[0x118 / 4])(pTarget, 2, 0xA, 3);
    }
    if (*(unsigned char*)(pThis + 0x2C) != 0)
    {
        char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = ((char*(*)(char*))(*(void***)pB)[0x448 / 4])(pB) + 0xC0;
        *(float*)(pObj + 0x974) = Glob_820722DC;
        pObj[0x98C] |= 0x20;
    }
    return nRet;
}

extern const float g_f82BA8A8C;   // retail 82BA8A8C

// retail 8230FA40 - PROVISIONAL name: sets +0x2D, calls virtual 0x68 (class-8306BC78 attached object and usable held item) or 0x60 (also priming the body's 0x448 object with 82BA8A8C), pings body+0x141C with virtual 0x118(2, 8, 3) and, when +0x2C, zeroes the 0x448 object float +0x974; returns the virtual's result
int AI_cStateMachine2_SelectAndNotify_8230FA40(char* pThis)
{
    char* pAttached = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pAttached && ((char(*)(void*, int))(*(void***)(pAttached + 0x34))[1])(pAttached + 0x34, Glob_8306BC78))
        pAttached = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    else
        pAttached = 0;
    *(unsigned char*)(pThis + 0x2D) = 1;
    int nRet;
    if (pAttached && cActionManager_IsHeldItemUsable_822D8F00(*(char**)(pThis + 0x10)))
    {
        nRet = ((int(*)(char*))(*(void***)pThis)[0x68 / 4])(pThis);
    }
    else
    {
        nRet = ((int(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis);
        char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = ((char*(*)(char*))(*(void***)pB)[0x448 / 4])(pB) + 0xC0;
        *(float*)(pObj + 0x974) = g_f82BA8A8C;
        pObj[0x98C] |= 0x20;
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pPtr = *(char**)(pBody + 0x141C);
    if (pPtr && (pPtr - 0x20) != 0)
    {
        char* pTarget = (pPtr != 0) ? pPtr - 0x20 : 0;
        ((void(*)(char*, int, int, int))(*(void***)pTarget)[0x118 / 4])(pTarget, 2, 8, 3);
    }
    if (*(unsigned char*)(pThis + 0x2C) != 0)
    {
        char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = ((char*(*)(char*))(*(void***)pB)[0x448 / 4])(pB) + 0xC0;
        *(float*)(pObj + 0x974) = Glob_820722DC;
        pObj[0x98C] |= 0x20;
    }
    return nRet;
}

// retail 8230FC48 - PROVISIONAL name: accumulates byte +0x24, float +0x28 and bytes +0x30..+0x33 into the body stat block (calling the common helper after the first)
void AI_cStateMachine2_AccumulateStats9_8230FC48(char* pThis)
{
    {
        double dVal = (double)(*(unsigned char*)(pThis + 0x24));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
    sub_822DEFD0(pThis);
    {
        double dVal = (double)(*(float*)(pThis + 0x28));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
    }
    for (int i = 0x30; i <= 0x33; i++)
    {
        double dVal = (double)(*(unsigned char*)(pThis + i));
        char* pStat = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(short*)(pStat + 0x4A) = *(short*)(pStat + 0x4A) + 1;
        *(double*)(pStat + 0x38) = dVal + *(double*)(pStat + 0x38);
    }
}

// retail 82310038 - PROVISIONAL name: handles message status 7..10 by latching float +0x28 / clearing +0x32/+0x33 and posting pending request 1 (or 3 for status 10), then clears the status
void AI_cStateMachine2_HandleMsgStatus5_82310038(char* pThis, sActionMsg* pMsg)
{
    switch ((unsigned char)(pMsg->m_bStatus - 7))
    {
    case 0:
        if (!((char(*)(char*, int))(*(void***)pThis)[0x54 / 4])(pThis, *(unsigned char*)(pThis + 0x30)))
            return;
        *(float*)(pThis + 0x28) = *(float*)((char*)pMsg + 0xC);
        pThis[0x32] = 0;
        pThis[0x33] = 0;
        *(short*)(pThis + 0x1A) = 1;
        ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
        pMsg->m_bStatus = 0;
        break;
    case 1:
        if (!((char(*)(char*, int))(*(void***)pThis)[0x54 / 4])(pThis, *(unsigned char*)(pThis + 0x30)))
            return;
        pThis[0x32] = 0;
        *(short*)(pThis + 0x1A) = 1;
        ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
        pMsg->m_bStatus = 0;
        break;
    case 2:
        if (((*(unsigned*)(pThis + 0x20) >> 30) & 1) == 0 || *(unsigned char*)(pThis + 0x33) == 0)
            return;
        *(float*)(pThis + 0x28) = *(float*)((char*)pMsg + 0xC);
        pThis[0x32] = 0;
        pThis[0x33] = 0;
        *(short*)(pThis + 0x1A) = 1;
        ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
        pMsg->m_bStatus = 0;
        break;
    case 3:
        if (((*(unsigned*)(pThis + 0x20) >> 30) & 1) == 0 || *(unsigned char*)(pThis + 0x30) == 0 || *(unsigned char*)(pThis + 0x32) == 0)
            return;
        if (*(short*)(pThis + 0x1A) != 3)
        {
            *(short*)(pThis + 0x1A) = 3;
            ((void(*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
        }
        pMsg->m_bStatus = 0;
        break;
    default:
        return;
    }
}

extern char Glob_82E52AA2[];   // retail 82E52AA2 (state marker)
extern void sub_82310AB8();    // retail 82310AB8 (state handler)

// retail 823102E8 - PROVISIONAL name: enters the 82E52AA2 state, driving the attached objects (+0x470/+0x474) via virtual 0x424 and caching the latter's virtual 0x420 value in +0x2C
char AI_cStateMachine2_EnterState1F_823102E8(char* pThis)
{
    sub_822DB8B8(*(void**)(pThis + 0x10));
    *(*(char**)(pThis + 0x10) + 0x120) |= 0x40;
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pObj)
    {
        ((void(*)(char*, int))(*(void***)pObj)[0x424 / 4])(pObj, 2);
        *(*(char**)(pThis + 0x10) + 0x120) &= 0x7F;
    }
    char* pObj2 = *(char**)(*(char**)(pThis + 0x10) + 0x474);
    ((void(*)(char*, int))(*(void***)pObj2)[0x424 / 4])(pObj2, 3);
    *(int*)(pThis + 0x2C) = ((int(*)(char*))(*(void***)pObj2)[0x420 / 4])(pObj2);
    if (*(char**)(pThis + 4) != Glob_82E52AA2)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA2;
        *(void**)(pThis + 8) = (void*)sub_82310AB8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49F] = 0xE;
        *(unsigned short*)(pChar + 0x116) = *(unsigned short*)(pThis + 0x18);
        *(int*)(*(char**)(pThis + 0x10) + 0x1B4) = 5;
        pThis[0x31] = 1;
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pPtr = *(char**)(pBody + 0x141C);
    if (pPtr && (pPtr - 0x20) != 0)
    {
        char* pTarget = (pPtr != 0) ? pPtr - 0x20 : 0;
        ((void(*)(char*, int, int, int))(*(void***)pTarget)[0x118 / 4])(pTarget, 2, 0xD, 1);
    }
    return 1;
}

// retail 82310B78 - PROVISIONAL name: ProcessRequest; dispatches the pending request (+0x1A, 1..6) to the EnterState18/19/1A/1B functions or a posted message, clears it when handled, then fires and clears the +0x1C callback
void AI_cStateMachine2_ProcessRequest7_82310B78(char* pThis)
{
    char bOk = 0;
    switch ((short)(*(short*)(pThis + 0x1A) - 1))
    {
    case 0:
        bOk = AI_cStateMachine2_EnterState1A_823111E0(pThis);
        break;
    case 1:
        bOk = AI_cStateMachine2_EnterState19_82311138(pThis);
        break;
    case 2:
        bOk = AI_cStateMachine2_EnterState18_82310F20(pThis);
        break;
    case 3:
        bOk = AI_cStateMachine2_EnterState1B_82310FC8(pThis);
        break;
    case 4:
    {
        sActionMsg msg;
        msg.m_pType = Glob_82089DA8;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b10 = 0;
        msg.m_f14 = Glob_820722DC;
        msg.m_b0B &= 0x1F;
        msg.m_bStatus = 1;
        msg.m_b08 = 2;
        msg.m_n0C = 1;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
        msg.m_pType = Glob_8208B0FC;
        bOk = (msg.m_bStatus == 0);
        break;
    }
    case 5:
        bOk = AI_cBaseActionIF_SendKind5Body_82311070(pThis);
        break;
    default:
        goto callback;
    }
    if (bOk != 0)
        *(short*)(pThis + 0x1A) = 0;
callback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(int*)(pThis + 0x1C) = 0;
    }
}

// retail 82310D68 - PROVISIONAL name: handles message status 6/7/8 by choosing EnterState19/1B, 18/1B or 1A/SendKind5Body from the body float +0x530 against 82071E28, then clears the status
void AI_cStateMachine2_HandleMsgStatus6_82310D68(char* pThis, sActionMsg* pMsg)
{
    unsigned char bStatus = pMsg->m_bStatus;
    if (bStatus == 6)
    {
        if (!((char(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis))
            return;
        if (*(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530) > g_f82071E28)
            AI_cStateMachine2_EnterState1B_82310FC8(pThis);
        else
            AI_cStateMachine2_EnterState19_82311138(pThis);
    }
    else if (bStatus == 7)
    {
        if (!((char(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis))
            return;
        if (*(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530) > g_f82071E28)
            AI_cStateMachine2_EnterState1B_82310FC8(pThis);
        else
            AI_cStateMachine2_EnterState18_82310F20(pThis);
    }
    else if (bStatus == 8)
    {
        if (!((char(*)(char*))(*(void***)pThis)[0x64 / 4])(pThis))
            return;
        if (*(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530) > g_f82071E28)
            AI_cBaseActionIF_SendKind5Body_82311070(pThis);
        else
            AI_cStateMachine2_EnterState1A_823111E0(pThis);
    }
    else
        return;
    pMsg->m_bStatus = 0;
}

// retail 82313608 - PROVISIONAL name: clears +0x59, restores the cached float +0x4C into the body's 0x448 object when +0x54, pings body+0x141C with virtual 0x118(1, 3, 4) when +0x5A, and when bArg dispatches a kind 8, 9 or 1 message depending on the owner flags; always returns 1
char AI_cBaseActionIF_Release2_82313608(char* pThis, unsigned char bArg)
{
    pThis[0x59] = 0;
    if (pThis[0x54])
    {
        float fVal = *(float*)(pThis + 0x4C);
        char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = ((char*(*)(char*))(*(void***)pB)[0x448 / 4])(pB) + 0xC0;
        *(float*)(pObj + 0x974) = fVal;
        pObj[0x98C] |= 0x20;
    }
    if (pThis[0x5A])
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pPtr = *(char**)(pBody + 0x141C);
        if (pPtr && (pPtr - 0x20) != 0)
        {
            char* pTarget = (pPtr != 0) ? pPtr - 0x20 : 0;
            ((void(*)(char*, int, int, int))(*(void***)pTarget)[0x118 / 4])(pTarget, 1, 3, 4);
        }
    }
    if (bArg)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        sActionMsg msg;
        if (*(unsigned char*)(pOwner + 0x120) & 0x80)
        {
            msg.m_pType = Glob_82089DF0;
            msg.m_n04 = 0;
            msg.m_b10 = 0;
            msg.m_n0C = 0;
            msg.m_b0B = (msg.m_b0B & 0x1F) | 0x40;
            msg.m_b08 = 8;
            msg.m_b09 = 2;
            msg.m_bStatus = 1;
            cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
            return 1;
        }
        if (*(int*)(pOwner + 0x1A4) != 0 && (*(unsigned char*)(pOwner + 0x121) & 0x20))
        {
            msg.m_pType = Glob_82089DCC;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            msg.m_n0C = 0;
            msg.m_b0B = (msg.m_b0B & 0x1F) | 0x40;
            msg.m_b08 = 9;
            msg.m_bStatus = 1;
            cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
            return 1;
        }
        msg.m_pType = Glob_8208B0FC;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 1;
        msg.m_bStatus = 1;
        cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
    }
    return 1;
}

extern char Glob_82E52AAD[];   // retail 82E52AAD (state marker)
extern void sub_82314D28();    // retail 82314D28 (state handler)

// retail 82314998 - PROVISIONAL name: releases the owner (unless flag bit 30), runs 822D9730, enters the 82E52AAD state (id 0x2F) and posts HUD message 0x3B when the owner body is the linked one
char AI_cStateMachine2_EnterState2F_82314998(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 30) & 1) == 0)
        sub_822DB7E8(*(void**)(pThis + 0x10));
    sub_822D9730(*(void**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52AAD)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AAD;
        *(void**)(pThis + 8) = (void*)sub_82314D28;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pChar[0x49E] = 0x2F;
        *(unsigned short*)(pChar + 0x114) = *(unsigned short*)(pThis + 0x18);
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLinked = 0;
    if (g_pUnknown82DE3F3C != 0 && *(int*)(g_pUnknown82DE3F3C + 0x124) != 0)
        pLinked = *(char**)(g_pUnknown82DE3F3C + 0x124) - 0x20;
    if (pBody == pLinked)
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x3B;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
    }
    return 1;
}

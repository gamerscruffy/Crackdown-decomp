#include "fundamental/Vector.h"
#include "fundamental/Memory.h"

// Allocate + construct factories for AI node objects built on the shared base ctor 82185AD0.
// PROVISIONAL names: node class names are not evidenced in retail strings.
extern void* sub_82185520(unsigned int nSize); // retail 82185520 (pool allocate)
extern void* AiNodeBaseCtor_82185AD0(void* pThis, void* a, void* b, void* c); // retail 82185AD0
extern char g_Data_8207B3B4[]; // retail 8207B3B4 vtable
extern char g_Data_8207C7AC[]; // retail 8207C7AC vtable
extern char g_Data_8207C7E4[]; // retail 8207C7E4 vtable
extern char g_Data_8207B3EC[]; // retail 8207B3EC vtable
extern char g_Data_8207B508[]; // retail 8207B508 vtable
extern char g_Data_8207B578[]; // retail 8207B578 vtable
extern char g_Data_8207B55C[]; // retail 8207B55C vtable
extern char g_Data_8207B540[]; // retail 8207B540 vtable

extern void* AiNodeSmallCtor_82A1CF58(void* pThis, void* a); // retail 82A1CF58

extern void* AiNodeCtor_82A44948(void* pThis); // retail 82A44948
extern void* AiNodeCtor_82A20960(void* pThis); // retail 82A20960
extern char g_Data_8207C4E0[]; // retail 8207C4E0 vtable
extern char g_Data_8207B5C8[]; // retail 8207B5C8 vtable

extern void* AiNodeCtor_82A17568(void* pThis); // retail 82A17568
extern void* AiNodeCtor_82A19DE8(void* pThis, void* a, void* b); // retail 82A19DE8
extern char g_Data_8207B594[]; // retail 8207B594 vtable
extern char g_Data_8207C648[]; // retail 8207C648 vtable

struct cAiNodeBase
{
    void** vtbl;
    char m_Unknown04[0xD0];
    char m_Flag;
};

// retail 821649E8
void* CreateAiNode_821649E8(void* a, void* b, void* c)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xD8);
    if (p)
    {
    AiNodeBaseCtor_82185AD0(p, a, b, c);
    p->m_Flag = 1;
    p->vtbl = (void**)g_Data_8207C7AC;
    return p;
    }
    return 0;
}

// retail 82165328
void* CreateAiNode_82165328(void* a, void* b, void* c)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xD8);
    if (p)
    {
    AiNodeBaseCtor_82185AD0(p, a, b, c);
    p->m_Flag = 1;
    p->vtbl = (void**)g_Data_8207B3B4;
    return p;
    }
    return 0;
}

// retail 82165390
void* CreateAiNode_82165390(void* a, void* b, void* c)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xD8);
    if (p)
    {
    AiNodeBaseCtor_82185AD0(p, a, b, c);
    p->m_Flag = 1;
    p->vtbl = (void**)g_Data_8207C7E4;
    return p;
    }
    return 0;
}

// retail 821653F8
void* CreateAiNode_821653F8(void* a, void* b, void* c)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xD4);
    if (p)
    {
        AiNodeBaseCtor_82185AD0(p, a, b, c);
        p->vtbl = (void**)g_Data_8207B3EC;
        return p;
    }
    return 0;
}

// retail 82165538
void* CreateAiNode_82165538(void* a, void* b, void* c)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xD4);
    if (p)
    {
        AiNodeBaseCtor_82185AD0(p, a, b, c);
        p->vtbl = (void**)g_Data_8207B508;
        return p;
    }
    return 0;
}

// retail 82165790
void* CreateAiNode_82165790(void* a)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xC);
    if (p)
    {
        AiNodeSmallCtor_82A1CF58(p, a);
        p->vtbl = (void**)g_Data_8207B540;
        return p;
    }
    return 0;
}

// retail 821659A0
void* CreateAiNode_821659A0(void* a)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(8);
    if (p)
    {
        AiNodeSmallCtor_82A1CF58(p, a);
        p->vtbl = (void**)g_Data_8207B55C;
        return p;
    }
    return 0;
}

// retail 82165B98
void* CreateAiNode_82165B98(void* a)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(8);
    if (p)
    {
        AiNodeSmallCtor_82A1CF58(p, a);
        p->vtbl = (void**)g_Data_8207B578;
        return p;
    }
    return 0;
}

// retail 8216A698
void* CreateAiNode_8216A698()
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0x58);
    if (p)
    {
        AiNodeCtor_82A44948(p);
        p->vtbl = (void**)g_Data_8207C4E0;
        return p;
    }
    return 0;
}

// retail 8216A788
void* CreateAiNode_8216A788()
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0x24);
    if (p)
    {
        AiNodeCtor_82A20960(p);
        p->vtbl = (void**)g_Data_8207B5C8;
        return p;
    }
    return 0;
}

// retail 82162168
void* CreateAiNode_82162168(void* a, void* b)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0x70);
    if (p)
    {
        AiNodeCtor_82A19DE8(p, a, b);
        *(int*)((char*)p + 0x6C) = 0;
        p->vtbl = (void**)g_Data_8207C648;
        return p;
    }
    return 0;
}

// retail 82165D00
void* CreateAiNode_82165D00()
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xCC);
    if (p)
    {
        AiNodeCtor_82A17568(p);
        p->vtbl = (void**)g_Data_8207B594;
        return p;
    }
    return 0;
}

extern void* AiNodeCtor_82A267C0(void* pThis, void* a, void* b); // retail 82A267C0
extern void* AiNodeCtor_82A39058(void* pThis, void* a); // retail 82A39058
extern void* AiNodeAttach_82A19598(void* pThis, void* pKey); // retail 82A19598
extern char g_Data_82D1D6EC[]; // retail 82D1D6EC
extern char g_Data_82D1DB3C[]; // retail 82D1DB3C
extern char g_Data_82D1DC50[]; // retail 82D1DC50
extern char g_Data_8207BE84[]; // retail 8207BE84 vtable
extern char g_Data_8207C5B8[]; // retail 8207C5B8 vtable
extern char g_Data_8207C6C8[]; // retail 8207C6C8 vtable
extern float g_f82BAAE94; // retail 82BAAE94

// retail 82160D10
void* CreateAiNode_82160D10(void* a, void* b)
{
    int* p = (int*)sub_82185520(0x8C);
    if (p == 0)
    {
        return 0;
    }
    AiNodeCtor_82A19DE8(p, a, b);
    p[0x1E] = 0;
    p[0] = (int)g_Data_8207BE84;
    *(float*)&p[0x1F] = g_f82BAAE94;
    *(float*)&p[0x20] = g_f82BAAE94;
    *(float*)&p[0x21] = g_f82BAAE94;
    *(char*)&p[0x22] = 0;
    p[0x1B] = (int)AiNodeAttach_82A19598(p, g_Data_82D1D6EC);
    p[0x1D] = (int)AiNodeAttach_82A19598(p, g_Data_82D1DB3C);
    p[0x1C] = (int)AiNodeAttach_82A19598(p, g_Data_82D1DC50);
    return p;
}

// retail 82161478
void* CreateAiNode_82161478(void* a, void* b)
{
    int* p = (int*)sub_82185520(0x94);
    if (p == 0)
    {
        return 0;
    }
    AiNodeCtor_82A267C0(p, a, b);
    p[0x21] = 0;
    p[0] = (int)g_Data_8207C5B8;
    p[0x22] = (int)AiNodeAttach_82A19598(p, g_Data_82D1D6EC);
    p[0x24] = (int)AiNodeAttach_82A19598(p, g_Data_82D1DB3C);
    p[0x23] = (int)AiNodeAttach_82A19598(p, g_Data_82D1DC50);
    return p;
}

// retail 82162D10
void* CreateAiNode_82162D10(void* a)
{
    int* p = (int*)sub_82185520(0x1DC);
    if (p == 0)
    {
        return 0;
    }
    AiNodeCtor_82A39058(p, a);
    *(char*)&p[0x73] = 0;
    p[0] = (int)g_Data_8207C6C8;
    p[0x74] = 0;
    p[0x75] = 0;
    p[0x76] = 0;
    return p;
}

extern void AiNodeMemberCtor_8213E4F8(void* pThis); // retail 8213E4F8
extern char g_Data_8207B470[]; // retail 8207B470 vtable

// retail 821642A8
void* CreateAiNode_821642A8()
{
    char* p = (char*)sub_82185520(0xC0);
    if (p == 0)
    {
        return 0;
    }
    p[4] = 0;
    *(char**)p = g_Data_8207B470;
    AiNodeMemberCtor_8213E4F8(p + 0x10);
    return p;
}

extern char g_Data_8207B488[]; // retail 8207B488 vtable
extern char g_Data_8207B4A0[]; // retail 8207B4A0 vtable

// retail 82164768
void* CreateAiNode_82164768()
{
    char* p = (char*)sub_82185520(0x30);
    if (p == 0)
    {
        return 0;
    }
    p[4] = 0;
    *(char**)p = g_Data_8207B488;
    *(float*)(p + 0x10) = g_vZero8306F480.X();
    *(float*)(p + 0x14) = g_vZero8306F480.Y();
    *(float*)(p + 0x18) = g_vZero8306F480.Z();
    *(float*)(p + 0x1C) = 1.0f;
    return p;
}

// retail 82164840
void* CreateAiNode_82164840()
{
    char* p = (char*)sub_82185520(0x30);
    if (p == 0)
    {
        return 0;
    }
    p[4] = 0;
    *(char**)p = g_Data_8207B4A0;
    *(float*)(p + 0x10) = g_vZero8306F480.X();
    *(float*)(p + 0x14) = g_vZero8306F480.Y();
    *(float*)(p + 0x18) = g_vZero8306F480.Z();
    *(float*)(p + 0x1C) = 1.0f;
    return p;
}

extern void AiNodeBaseDtor_82A1D080(void* pThis); // retail 82A1D080
extern void (*g_pfnRelease_82BA2BFC)(void*); // retail 82BA2BFC (function pointer variable)

// retail 821657F8: scalar deleting destructor of the node whose vtable is 8207B540.
void* AiNode_Dtor_821657F8(void** pThis, unsigned int nFlags)
{
    pThis[0] = g_Data_8207B540;
    AiNodeBaseDtor_82A1D080(pThis);
    if (nFlags & 1)
    {
        g_pfnRelease_82BA2BFC(pThis);
    }
    return pThis;
}

// retail 82165A08: scalar deleting destructor of the node whose vtable is 8207B55C.
void* AiNode_Dtor_82165A08(void** pThis, unsigned int nFlags)
{
    pThis[0] = g_Data_8207B55C;
    AiNodeBaseDtor_82A1D080(pThis);
    if (nFlags & 1)
    {
        g_pfnRelease_82BA2BFC(pThis);
    }
    return pThis;
}

// retail 82165C00: scalar deleting destructor of the node whose vtable is 8207B578.
void* AiNode_Dtor_82165C00(void** pThis, unsigned int nFlags)
{
    pThis[0] = g_Data_8207B578;
    AiNodeBaseDtor_82A1D080(pThis);
    if (nFlags & 1)
    {
        g_pfnRelease_82BA2BFC(pThis);
    }
    return pThis;
}

// retail 82165860 (PROVISIONAL name)
bool AiNode_Check_82165860(void* a, void* b, char* pCtx)
{
    int* p = *(int**)(pCtx + 0x20);
    int nLink = p[0x49];
    char* pChar = nLink ? (char*)(nLink - 0x20) : 0;
    if (p[0x280] < (int)(unsigned char)pChar[0x234B] || (((char*)p)[0xBB] & 1) == 0)
    {
        return true;
    }
    return ((char(**)(void*))*(void***)p)[0xC4 / 4](p) == 0;
}

extern void* AiNodeCtor_82A27E68(void* pThis); // retail 82A27E68
extern char g_Data_8207C850[]; // retail 8207C850 vtable
extern float g_f82BAAE84; // retail 82BAAE84

// retail 82165FF0
void* CreateAiNode_82165FF0()
{
    int* p = (int*)sub_82185520(0x50);
    if (p == 0)
    {
        return 0;
    }
    AiNodeCtor_82A27E68(p);
    p[0xE] = 0;
    p[0] = (int)g_Data_8207C850;
    *(float*)&p[0xF] = g_f82BAAE84;
    *(float*)&p[0x10] = g_f82BAAE84;
    *(float*)&p[0x11] = g_f82BAAE84;
    p[0x12] = 0;
    p[0x13] = 0;
    return p;
}

extern void AiNodeBaseDtor_82A27AE0(void* pThis); // retail 82A27AE0

// Destroys and frees the owned object at pOwner+0x4C (virtual slot 0 with flag 0, then the block release).
static void ReleaseOwned4C(char* pOwner)
{
    void** pObj = *reinterpret_cast<void***>(pOwner + 0x4C);
    if (pObj != 0)
    {
        (*reinterpret_cast<void(**)(void*, int)>(*pObj))(pObj, 0);
        if (*reinterpret_cast<void**>(pOwner + 0x4C) != 0)
        {
            Fun_Runtime::cMemoryBlock block(*reinterpret_cast<void**>(pOwner + 0x4C), Fun_Runtime::eMemCtorType_New);
            block.Deallocate();
        }
    }
}

// retail 821660E0 (PROVISIONAL name): destructor body of the node whose vtable is 8207C850.
void AiNode_DtorBody_821660E0(char* pThis)
{
    *(char**)pThis = g_Data_8207C850;
    ReleaseOwned4C(pThis);
    *reinterpret_cast<int*>(pThis + 0x4C) = 0;
    AiNodeBaseDtor_82A27AE0(pThis);
}

// retail 821662F0 (PROVISIONAL name): releases the owned object and clears the three fields.
void AiNode_ReleaseOwned_821662F0(char* pThis)
{
    ReleaseOwned4C(pThis);
    *reinterpret_cast<int*>(pThis + 0x4C) = 0;
    *reinterpret_cast<int*>(pThis + 0x48) = 0;
    *reinterpret_cast<int*>(pThis + 0x38) = 0;
}

extern char AiNode_82166C70(int nA, int nB, void* pOut, int nC); // retail 82166C70, declared only

// retail 82166BE0 (PROVISIONAL name): returns 1 while still running, 0 once the step completes (state 5).
int AiNode_Update_82166BE0(char* pThis)
{
    char aBuf[16];
    if (AiNode_82166C70(*reinterpret_cast<int*>(pThis + 0x48), *reinterpret_cast<int*>(pThis + 0x4C), aBuf, 0) == 0)
    {
        return 1;
    }
    *reinterpret_cast<int*>(pThis + 0x38) = 5;
    pThis[0xC] = 1;
    return 0;
}

extern char AiNode_82A271F0(void* pThis, int nArg); // retail 82A271F0, declared only

// retail 82169858 (PROVISIONAL name)
bool AiNode_Run_82169858(void** pThis, int nArg)
{
    (*reinterpret_cast<void(**)(void*)>(reinterpret_cast<char*>(*pThis) + 0x1C))(pThis);
    return AiNode_82A271F0(pThis, nArg) != 0;
}

extern char* g_pAIManager_82DE2368;
extern void AiNodeBaseDtor_82A44A18(void* pThis); // retail 82A44A18
extern void AiNodeBaseDtor_82A203C0(void* pThis); // retail 82A203C0

// retail 8216A700: scalar deleting destructor; clears the AI manager's slot at +0x1C4.
void* AiNode_Dtor_8216A700(void** pThis, unsigned int nFlags)
{
    pThis[0] = g_Data_8207C4E0;
    *reinterpret_cast<int*>(g_pAIManager_82DE2368 + 0x1C4) = 0;
    AiNodeBaseDtor_82A44A18(pThis);
    if (nFlags & 1)
    {
        g_pfnRelease_82BA2BFC(pThis);
    }
    return pThis;
}

// retail 8216A7F0: scalar deleting destructor; clears the AI manager's slot at +0x1BC.
void* AiNode_Dtor_8216A7F0(void** pThis, unsigned int nFlags)
{
    pThis[0] = g_Data_8207B5C8;
    *reinterpret_cast<int*>(g_pAIManager_82DE2368 + 0x1BC) = 0;
    AiNodeBaseDtor_82A203C0(pThis);
    if (nFlags & 1)
    {
        g_pfnRelease_82BA2BFC(pThis);
    }
    return pThis;
}

extern int AiNode_8215C2C8(double dArg, int nId); // retail 8215C2C8, declared only

// retail 8216A3B0 (PROVISIONAL name): latches the two endpoints of a type-4 link; false when it is not usable.
int AiNode_Latch_8216A3B0(char* pThis, int nUnused1, int nUnused2, char* pLink)
{
    if (*reinterpret_cast<int*>(pLink + 0x14) == 4)
    {
        int nA = AiNode_8215C2C8(8.0, *reinterpret_cast<int*>(pLink + 8));
        int nB = AiNode_8215C2C8(8.0, *reinterpret_cast<int*>(pLink + 8));
        if (nA != 0 && nB != 0 && nA != nB)
        {
            int nId = *reinterpret_cast<int*>(pLink + 4);
            *reinterpret_cast<int*>(pThis + 0x2C) = nA;
            *reinterpret_cast<int*>(pThis + 0x30) = nB;
            *reinterpret_cast<int*>(pThis + 0x34) = (int)pLink;
            *reinterpret_cast<int*>(pThis + 0x28) = nId;
            return 1;
        }
    }
    return 0;
}

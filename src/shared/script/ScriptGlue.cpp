// Script call glue (PROVISIONAL grouping and names): fetches the first script argument (a handle whose target is the
// object 0x20 before the referenced pointer), then forwards it with the binding's 64-bit field at +8 and the VM to the
// native method. Native methods keep their retail addresses.
struct sGlueBinding { int m_nUnused; int m_nPad; __int64 m_nField; };
struct lua_State;
#include <string>
extern "C" void* lua_touserdata(lua_State* L, int nIndex); // retail 82AEFEF0 (Lua is in the LTCG set, so its register use is known)

extern void ScriptMethod_821809B0(void* pObj, __int64 nField, void* pVM, int nMode); // retail 821809B0
extern void ScriptMethod_82180AA0(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82180AA0
extern void ScriptMethod_82180B78(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82180B78
extern void ScriptMethod_82180C78(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82180C78
extern void ScriptMethod_82180DC0(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82180DC0
extern void ScriptMethod_82180ED0(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82180ED0
extern void ScriptMethod_82180FC8(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82180FC8
extern void ScriptMethod_821810C8(void* pObj, __int64 nField, void* pVM, int nMode); // retail 821810C8
extern void ScriptMethod_821811B0(void* pObj, __int64 nField, void* pVM, int nMode); // retail 821811B0
extern void ScriptMethod_821812A8(void* pObj, __int64 nField, void* pVM, int nMode); // retail 821812A8
extern void ScriptMethod_82181390(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82181390
extern void ScriptMethod_82181468(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82181468
extern void ScriptMethod_82181548(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82181548
extern void ScriptMethod_82181618(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82181618
extern void ScriptMethod_82181700(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82181700
extern void ScriptMethod_82182B88(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82182B88
extern void ScriptMethod_82182CA0(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82182CA0
extern void ScriptMethod_82182E30(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82182E30
extern void ScriptMethod_82213138(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82213138
extern void ScriptMethod_82376740(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82376740
extern void ScriptMethod_8239D358(void* pObj, __int64 nField, void* pVM, int nMode); // retail 8239D358
extern void ScriptMethod_8239D448(void* pObj, __int64 nField, void* pVM, int nMode); // retail 8239D448
extern void ScriptMethod_8239D5A0(void* pObj, __int64 nField, void* pVM, int nMode); // retail 8239D5A0
extern void ScriptMethod_824F1828(void* pObj, __int64 nField, void* pVM, int nMode); // retail 824F1828
extern void ScriptMethod_824F1900(void* pObj, __int64 nField, void* pVM, int nMode); // retail 824F1900
extern void ScriptMethod_824F1A98(void* pObj, __int64 nField, void* pVM, int nMode); // retail 824F1A98

void ScriptGlue_8217BF88(sGlueBinding* pThis, void* pVM) // retail 8217BF88
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_821809B0(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217BFD8(sGlueBinding* pThis, void* pVM) // retail 8217BFD8
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82180AA0(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217C028(sGlueBinding* pThis, void* pVM) // retail 8217C028
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82180B78(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217C150(sGlueBinding* pThis, void* pVM) // retail 8217C150
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82180C78(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217C490(sGlueBinding* pThis, void* pVM) // retail 8217C490
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82180DC0(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217C4E0(sGlueBinding* pThis, void* pVM) // retail 8217C4E0
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82180ED0(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217CA78(sGlueBinding* pThis, void* pVM) // retail 8217CA78
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82180FC8(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217CAC8(sGlueBinding* pThis, void* pVM) // retail 8217CAC8
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_821810C8(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217CB18(sGlueBinding* pThis, void* pVM) // retail 8217CB18
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_821811B0(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217CC30(sGlueBinding* pThis, void* pVM) // retail 8217CC30
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_821812A8(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217CEE0(sGlueBinding* pThis, void* pVM) // retail 8217CEE0
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82181390(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217D0C8(sGlueBinding* pThis, void* pVM) // retail 8217D0C8
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82181468(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217D118(sGlueBinding* pThis, void* pVM) // retail 8217D118
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82181548(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217D290(sGlueBinding* pThis, void* pVM) // retail 8217D290
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82181618(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217DAE8(sGlueBinding* pThis, void* pVM) // retail 8217DAE8
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82181700(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217FAF0(sGlueBinding* pThis, void* pVM) // retail 8217FAF0
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82182B88(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217FB40(sGlueBinding* pThis, void* pVM) // retail 8217FB40
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82182CA0(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8217FB90(sGlueBinding* pThis, void* pVM) // retail 8217FB90
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82182E30(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_82297360(sGlueBinding* pThis, void* pVM) // retail 82297360
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82213138(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_82376648(sGlueBinding* pThis, void* pVM) // retail 82376648
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_82376740(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8239D128(sGlueBinding* pThis, void* pVM) // retail 8239D128
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_8239D358(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8239D178(sGlueBinding* pThis, void* pVM) // retail 8239D178
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_8239D448(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_8239D308(sGlueBinding* pThis, void* pVM) // retail 8239D308
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_8239D5A0(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_824F1738(sGlueBinding* pThis, void* pVM) // retail 824F1738
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_824F1828(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_824F1788(sGlueBinding* pThis, void* pVM) // retail 824F1788
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_824F1900(pObj, pThis->m_nField, pVM, 2);
}

void ScriptGlue_824F17D8(sGlueBinding* pThis, void* pVM) // retail 824F17D8
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    ScriptMethod_824F1A98(pObj, pThis->m_nField, pVM, 2);
}

// ---- Moved from HandSmall batches: first script argument handle forwarded with the binding field at +8 ----
extern void Use_821E8920(unsigned a, int b);
void UseFirstOf(char* p, void* b) // retail 821E8648
{
    unsigned* q = (unsigned int*)lua_touserdata((lua_State*)b, 1);
    Use_821E8920(*q, *(int*)(p + 8));
}

extern void Fn_82181C38(unsigned a, int b);
void Call181C38(char* p, void* a) // retail 8217EA28
{
    unsigned* q = (unsigned int*)lua_touserdata((lua_State*)a, 1);
    Fn_82181C38(*q, *(int*)(p + 8));
}

extern void Fn_82564C60(unsigned a, int b);
void Call564C60(char* p, void* a) // retail 82564B00
{
    unsigned* q = (unsigned int*)lua_touserdata((lua_State*)a, 1);
    Fn_82564C60(*q, *(int*)(p + 8));
}

extern void Fn_821F4C68(unsigned a, int b);
void Call1F4C68(char* p, void* a) // retail 821F4B18
{
    unsigned* q = (unsigned int*)lua_touserdata((lua_State*)a, 1);
    Fn_821F4C68(*q, *(int*)(p + 8));
}

extern void Fn_82181848(unsigned a, int b);
void CallWithLookup8(int p, void* a) // retail 8217E450
{
    unsigned* r = (unsigned int*)lua_touserdata((lua_State*)a, 1);
    Fn_82181848(*r, *(int*)(p + 8));
}


extern void ScriptMethod_82213220(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82213220

// The handle's pointer is passed on as is (no -0x20 adjustment).
void ScriptGlue_82212728(sGlueBinding* pThis, void* pVM) // retail 82212728
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    ScriptMethod_82213138((void*)*pHandle, pThis->m_nField, pVM, 2);
}

void ScriptGlue_82212838(sGlueBinding* pThis, void* pVM) // retail 82212838
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    ScriptMethod_82213220((void*)*pHandle, pThis->m_nField, pVM, 2);
}

// Same glue with the handle pointer passed on unadjusted.
extern void ScriptMethod_82181B50(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82181B50
extern void ScriptMethod_82181D28(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82181D28
extern void ScriptMethod_82181E38(void* pObj, __int64 nField, void* pVM, int nMode); // retail 82181E38
extern void ScriptMethod_821F4B58(void* pObj, __int64 nField, void* pVM, int nMode); // retail 821F4B58
void ScriptGlue_8217E490(sGlueBinding* pThis, void* pVM) // retail 8217E490
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    ScriptMethod_8239D358((void*)*pHandle, pThis->m_nField, pVM, 2);
}
void ScriptGlue_8217E680(sGlueBinding* pThis, void* pVM) // retail 8217E680
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    ScriptMethod_82181B50((void*)*pHandle, pThis->m_nField, pVM, 2);
}
void ScriptGlue_8217EA68(sGlueBinding* pThis, void* pVM) // retail 8217EA68
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    ScriptMethod_82181D28((void*)*pHandle, pThis->m_nField, pVM, 2);
}
void ScriptGlue_8217EAA8(sGlueBinding* pThis, void* pVM) // retail 8217EAA8
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    ScriptMethod_82181E38((void*)*pHandle, pThis->m_nField, pVM, 2);
}
void ScriptGlue_821F4AD8(sGlueBinding* pThis, void* pVM) // retail 821F4AD8
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    ScriptMethod_821F4B58((void*)*pHandle, pThis->m_nField, pVM, 2);
}
void ScriptGlue_823CE190(sGlueBinding* pThis, void* pVM) // retail 823CE190
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    ScriptMethod_82181548((void*)*pHandle, pThis->m_nField, pVM, 2);
}

// Member-function-pointer glue: the binding's 64-bit field is {function pointer, this adjustment}.
union uGluePmf { __int64 m_n; struct { void (*m_pFn)(void*); int m_nAdj; } m_s; };

int ScriptGlue_8217E500(sGlueBinding* pThis, void* pVM) // retail 8217E500 (returns 0 results)
{
    uGluePmf pmf;
    pmf.m_n = pThis->m_nField;
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    pmf.m_s.m_pFn((char*)pmf.m_s.m_nAdj + *pHandle);
    return 0;
}

class cScriptHost;
extern int ExposePushObject(lua_State* L, cScriptHost* pObj); // retail 82560B30
union uGluePmfObj { __int64 m_n; struct { cScriptHost* (*m_pFn)(void*); int m_nAdj; } m_s; };

// Member-function-pointer glue that pushes the returned object.
int ScriptGlue_821F4788(sGlueBinding* pThis, void* pVM) // retail 821F4788
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    uGluePmfObj pmf;
    pmf.m_n = pThis->m_nField;
    return ExposePushObject((lua_State*)pVM, pmf.m_s.m_pFn(reinterpret_cast<char*>(*pHandle) + pmf.m_s.m_nAdj));
}
extern int ExposePushWString(lua_State* L, const std::wstring& String); // retail 82560A80
union uGluePmfWString { __int64 m_n; struct { const std::wstring* (*m_pFn)(void*); int m_nAdj; } m_s; };

// Member-function-pointer glue that pushes the returned string.
int ScriptGlue_823CDEE0(sGlueBinding* pThis, void* pVM) // retail 823CDEE0
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    uGluePmfWString pmf;
    pmf.m_n = pThis->m_nField;
    return ExposePushWString((lua_State*)pVM, *pmf.m_s.m_pFn(reinterpret_cast<char*>(*pHandle) + pmf.m_s.m_nAdj));
}
extern int ExposePushString(lua_State* L, const char* pString); // retail 821855A0
union uGluePmfString { __int64 m_n; struct { const char* (*m_pFn)(void*); int m_nAdj; } m_s; };

// Member-function-pointer glue that pushes the returned string.
int ScriptGlue_82564BF8(sGlueBinding* pThis, void* pVM) // retail 82564BF8
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    uGluePmfString pmf;
    pmf.m_n = pThis->m_nField;
    return ExposePushString((lua_State*)pVM, pmf.m_s.m_pFn(reinterpret_cast<char*>(*pHandle) + pmf.m_s.m_nAdj));
}

// Plain function-pointer glue (binding +0xc): the handle is null-checked twice.
struct sGlueFnBinding { int m_n0; int m_n4; int m_n8; void (*m_pFn)(void*); };
int ScriptGlue_8217F430(sGlueFnBinding* pThis, void* pVM) // retail 8217F430
{
    void (*pFn)(void*) = pThis->m_pFn;
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    unsigned int* pTarget = pHandle ? (*pHandle ? (unsigned int*)*pHandle : 0) : 0;
    pFn(pTarget);
    return 0;
}
int ScriptGlue_825FF430(sGlueFnBinding* pThis, void* pVM) // retail 825FF430 (handle target is 0x20 before the pointer)
{
    void (*pFn)(void*) = pThis->m_pFn;
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    void* pObj = 0;
    if (pHandle && *pHandle)
        pObj = (char*)*pHandle - 0x20;
    pFn(pObj);
    return 0;
}

// Member-function-pointer glue on a handle whose target is 0x20 before the referenced pointer.
int ScriptGlue_8217FBE0(sGlueBinding* pThis, void* pVM) // retail 8217FBE0
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    char* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    uGluePmf pmf;
    pmf.m_n = pThis->m_nField;
    void* pAdj = pmf.m_s.m_nAdj + pObj;
    void (*pFn)(void*) = pmf.m_s.m_pFn;
    pFn(pAdj);
    return 0;
}

// PROVISIONAL: pushes the unsigned result of a member-function-pointer call as a Lua number (tag 3).
extern int g_nGlueResult_82BAAE88; // retail 82BAAE88 (returned as the glue's result count)
int ScriptGlue_8236B610(sGlueBinding* pThis, void* pVM) // retail 8236B610
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    char* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    uGluePmf pmf;
    pmf.m_n = pThis->m_nField;
    void* pAdj = pmf.m_s.m_nAdj + pObj;
    unsigned int (*pFn)(void*) = (unsigned int (*)(void*))pmf.m_s.m_pFn;
    unsigned int nRet = pFn(pAdj);
    int* pTop = *(int**)((char*)pVM + 8);
    pTop[0] = 3;
    ((float*)pTop)[1] = (float)(unsigned __int64)nRet;
    *(int**)((char*)pVM + 8) = pTop + 2;
    return g_nGlueResult_82BAAE88;
}

// PROVISIONAL: forwards the second Lua argument (as float, default from the retail constant at 820722DC) to the member function.
extern "C" void* luaV_tonumber(void* pObj, void* pOut); // retail luaV_tonumber
extern float g_fGlueDefault_820722DC; // retail 820722DC
int ScriptGlue_8236B558(sGlueBinding* pThis, void* pVM) // retail 8236B558
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    char* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    char* pArg = *(char**)((char*)pVM + 0xC) + 8;
    uGluePmf pmf;
    pmf.m_n = pThis->m_nField;
    float fArg;
    char aTmp[8];
    if (pArg < *(char**)((char*)pVM + 8) && pArg && (*(int*)pArg == 3 || (pArg = (char*)luaV_tonumber(pArg, aTmp)) != 0))
        fArg = *(float*)(pArg + 4);
    else
        fArg = g_fGlueDefault_820722DC;
    void (*pFn)(void*, float) = (void (*)(void*, float))pmf.m_s.m_pFn;
    pFn(pmf.m_s.m_nAdj + pObj, fArg);
    return 0;
}

// PROVISIONAL: object-by-id glue (retail 8250E6B0): r3 is the lookup function itself, called with Lua argument 1 as an
// integer; the result (handle target is 0x20 before the pointer) is pushed, or null.
extern "C" double lua_tonumber(lua_State* L, int nIndex); // retail lua_tonumber
int ScriptGlue_8250E6B0(cScriptHost* (*pFn)(int), void* pVM)
{
    cScriptHost* pObj = pFn((int)lua_tonumber((lua_State*)pVM, 1));
    return ExposePushObject((lua_State*)pVM, pObj ? (cScriptHost*)((char*)pObj + 0x20) : 0);
}

// PROVISIONAL: forwards (boolean arg 2, number arg 3) to the member function; the boolean test is lua_toboolean inlined.
int ScriptGlue_8250E190(sGlueBinding* pThis, void* pVM) // retail 8250E190
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    char* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    uGluePmf pmf;
    pmf.m_n = pThis->m_nField;
    char* pBase = *(char**)((char*)pVM + 0xC);
    int bArg = 0;
    if ((unsigned)(pBase + 8) < *(unsigned*)((char*)pVM + 8) && pBase != (char*)-8)
    {
        if (*(int*)(pBase + 8) != 0 && (*(int*)(pBase + 8) != 1 || *(int*)(pBase + 0xC) != 0))
            bArg = 1;
    }
    float fArg = (float)lua_tonumber((lua_State*)pVM, 3);
    void (*pFn)(void*, int, float) = (void (*)(void*, int, float))pmf.m_s.m_pFn;
    pFn(pmf.m_s.m_nAdj + pObj, bArg, fArg);
    return 0;
}

// PROVISIONAL: as ScriptGlue_8236B610 but the member function returns a signed int. retail 8250E278
int ScriptGlue_8250E278(sGlueBinding* pThis, void* pVM)
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    char* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    uGluePmf pmf;
    pmf.m_n = pThis->m_nField;
    void* pAdj = pmf.m_s.m_nAdj + pObj;
    int (*pFn)(void*) = (int (*)(void*))pmf.m_s.m_pFn;
    int nRet = pFn(pAdj);
    int* pTop = *(int**)((char*)pVM + 8);
    pTop[0] = 3;
    ((float*)pTop)[1] = (float)(__int64)nRet;
    *(int**)((char*)pVM + 8) = pTop + 2;
    return g_nGlueResult_82BAAE88;
}

// PROVISIONAL: float f(float arg2, float arg3) member glue; arg2 defaults to 0. retail 8250E320
int ScriptGlue_8250E320(sGlueBinding* pThis, void* pVM)
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    char* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    char* pArg = *(char**)((char*)pVM + 0xC) + 8;
    uGluePmf pmf;
    pmf.m_n = pThis->m_nField;
    float fArg;
    char aTmp[8];
    if (pArg < *(char**)((char*)pVM + 8) && pArg != (char*)0 && (*(int*)pArg == 3 || (pArg = (char*)luaV_tonumber(pArg, aTmp)) != 0))
        fArg = *(float*)(pArg + 4);
    else
        fArg = 0.0f;
    float fArg3 = (float)lua_tonumber((lua_State*)pVM, 3);
    float (*pFn)(void*, float, float) = (float (*)(void*, float, float))pmf.m_s.m_pFn;
    float fRet = pFn(pmf.m_s.m_nAdj + pObj, fArg, fArg3);
    int* pTop = *(int**)((char*)pVM + 8);
    ((float*)pTop)[1] = fRet;
    pTop[0] = 3;
    *(int**)((char*)pVM + 8) = pTop + 2;
    return g_nGlueResult_82BAAE88;
}

// PROVISIONAL: object* f(float arg2) member glue (arg2 defaults to 0); pushes the result (+0x20) or null. retail 8250E420
int ScriptGlue_8250E420(sGlueBinding* pThis, void* pVM)
{
    unsigned int* pHandle = (unsigned int*)lua_touserdata((lua_State*)pVM, 1);
    char* pObj = *pHandle ? (char*)*pHandle - 0x20 : 0;
    char* pArg = *(char**)((char*)pVM + 0xC) + 8;
    uGluePmf pmf;
    pmf.m_n = pThis->m_nField;
    float fArg;
    char aTmp[8];
    if (pArg < *(char**)((char*)pVM + 8) && pArg != (char*)0 && (*(int*)pArg == 3 || (pArg = (char*)luaV_tonumber(pArg, aTmp)) != 0))
        fArg = *(float*)(pArg + 4);
    else
        fArg = 0.0f;
    cScriptHost* (*pFn)(void*, float) = (cScriptHost* (*)(void*, float))pmf.m_s.m_pFn;
    cScriptHost* pRet = pFn(pmf.m_s.m_nAdj + pObj, fArg);
    return ExposePushObject((lua_State*)pVM, pRet ? (cScriptHost*)((char*)pRet + 0x20) : 0);
}

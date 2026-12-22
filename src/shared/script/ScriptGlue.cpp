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

float* ExposeGetVector3(float* pOut, int a, int b, lua_State* L, int idx); // 82561000
void** ExposeGetSubscriptionID(void** pOut, int nTag, lua_State* L, int idx); // 82560F88
class cScriptHost;
extern void ExposePushVector3(lua_State* L, const float* pVector); // retail 82560B90
extern void ExposePushMatrix(lua_State* L, const float* pMatrix); // retail 82560CE0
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

// ---- Member/static method bindings (PROVISIONAL names): each unpacks its Lua arguments and calls the bound method. ----
struct sGlueMethod { void* m_pFn; int m_nDelta; };      // the binding's 64-bit field as a member pointer
struct sGlueTValue { int tt; union { int b; float n; } v; };
struct sGlueState { char m_Unknown0[8]; sGlueTValue* top; };
class cScriptHost;
extern int ExposePushObject(lua_State* L, cScriptHost* pObj); // retail 82560B30
extern "C" double lua_tonumber(lua_State* L, int nIndex);
extern "C" int lua_toboolean(lua_State* L, int nIndex);
extern "C" const char* lua_tostring(lua_State* L, int nIndex);
extern int g_aGlueResults_82BAAE84[2];
extern int* ExposeGetIntVector3(int* pOut, int a, int b, lua_State* L, int idx); // retail ExposeHelper.cpp
extern int g_aGlueResults_82BADCD4[2];
extern int g_aGlueResults_82C636E0[2];

// Argument handles point 0x20 past the object, or (raw) straight at it.
inline void* GlueObject(lua_State* L, int i)
{
    unsigned int* p = (unsigned int*)lua_touserdata(L, i);
    return *p ? (char*)*p - 0x20 : 0;
}
inline void* GlueOptObject(lua_State* L, int i)
{
    unsigned int* p = (unsigned int*)lua_touserdata(L, i);
    return p && *p ? (char*)*p - 0x20 : 0;
}
inline void* GlueRawObject(lua_State* L, int i)
{
    void** p = (void**)lua_touserdata(L, i);
    return p ? *p : 0;
}
inline cScriptHost* GlueHost(void* p) { return p ? (cScriptHost*)((char*)p + 0x20) : 0; }
inline void GluePushPointer(lua_State* L, void* v)
{
    sGlueTValue* p = ((sGlueState*)L)->top;
    if (v) { *(void**)&p->v = v; p->tt = 2; }
    else p->tt = 0;
    ((sGlueState*)L)->top++;
}
inline void GluePushPointerAlways(lua_State* L, void* v)
{
    sGlueTValue* p = ((sGlueState*)L)->top;
    p->tt = 2;
    *(void**)&p->v = v;
    ((sGlueState*)L)->top++;
}
inline int GluePushBool(lua_State* L, bool b)
{
    sGlueTValue* p = ((sGlueState*)L)->top;
    p->tt = 1;
    p->v.b = b;
    ((sGlueState*)L)->top++;
    return g_aGlueResults_82BAAE84[1];
}
inline int GluePushNumber(lua_State* L, float f)
{
    sGlueTValue* p = ((sGlueState*)L)->top;
    p->v.n = f;
    p->tt = 3;
    ((sGlueState*)L)->top++;
    return g_aGlueResults_82BAAE84[1];
}

int ScriptGlue_8217B3A0(sGlueBinding* pThis, lua_State* L) // retail 8217B3A0
{
    void* pObj1 = GlueObject(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta));
}

int ScriptGlue_8217B4E0(sGlueBinding* pThis, lua_State* L) // retail 8217B4E0
{
    void* pObj1 = GlueObject(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    bool result = ((bool (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta);
    return GluePushBool(L, result);
}

int ScriptGlue_8217B668(sGlueBinding* pThis, lua_State* L) // retail 8217B668
{
    void* pObj1 = GlueObject(L, 1);
    const char* a2 = lua_tostring(L, 2);
    void* pObj3 = GlueRawObject(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, const char*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, pObj3);
    return 0;
}

int ScriptGlue_8217BA40(sGlueBinding* pThis, lua_State* L) // retail 8217BA40
{
    void* pObj1 = GlueObject(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    bool result = ((bool (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return GluePushBool(L, result);
}

int ScriptGlue_8217BB08(sGlueBinding* pThis, lua_State* L) // retail 8217BB08
{
    void* pObj1 = GlueObject(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    float result = ((float (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return GluePushNumber(L, result);
}

int ScriptGlue_8217BBC0(sGlueBinding* pThis, lua_State* L) // retail 8217BBC0
{
    void* pObj1 = GlueObject(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    float a3 = lua_tonumber(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, void*, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2, a3);
    return 0;
}

int ScriptGlue_8217BD50(sGlueBinding* pThis, lua_State* L) // retail 8217BD50
{
    void* pObj1 = GlueObject(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    float a3 = lua_tonumber(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    bool result = ((bool (*)(void*, void*, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2, a3);
    return GluePushBool(L, result);
}

int ScriptGlue_8217BE28(sGlueBinding* pThis, lua_State* L) // retail 8217BE28
{
    void* pObj1 = GlueObject(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    float a3 = lua_tonumber(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, void*, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2, a3);
    return 0;
}

int ScriptGlue_8217CE20(sGlueBinding* pThis, lua_State* L) // retail 8217CE20
{
    void* pObj1 = GlueObject(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    float a3 = lua_tonumber(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, void*, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2, a3);
    return 0;
}

int ScriptGlue_8217D020(sGlueBinding* pThis, lua_State* L) // retail 8217D020
{
    void* pObj1 = GlueObject(L, 1);
    void* pObj2 = GlueRawObject(L, 2);
    float a3 = lua_tonumber(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, void*, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2, a3));
}

int ScriptGlue_8217D208(sGlueBinding* pThis, lua_State* L) // retail 8217D208
{
    void* pObj1 = GlueObject(L, 1);
    void* pObj2 = GlueRawObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return 0;
}

int ScriptGlue_8217D4C0(sGlueBinding* pThis, lua_State* L) // retail 8217D4C0
{
    void* pObj1 = GlueObject(L, 1);
    void* pObj2 = GlueRawObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    bool result = ((bool (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return GluePushBool(L, result);
}

int ScriptGlue_8217DA68(sGlueBinding* pThis, lua_State* L) // retail 8217DA68
{
    void* pObj1 = GlueObject(L, 1);
    const char* a2 = lua_tostring(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, const char*))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2);
    return 0;
}

int ScriptGlue_8217DB38(sGlueBinding* pThis, lua_State* L) // retail 8217DB38
{
    void* pObj1 = GlueObject(L, 1);
    void* pObj2 = GlueRawObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2));
}

int ScriptGlue_8217E5E0(sGlueBinding* pThis, lua_State* L) // retail 8217E5E0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    float a3 = lua_tonumber(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, void*, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2, a3));
}

int ScriptGlue_8217E6C0(sGlueBinding* pThis, lua_State* L) // retail 8217E6C0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return 0;
}

int ScriptGlue_8217E818(sGlueBinding* pThis, lua_State* L) // retail 8217E818
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2));
}

int ScriptGlue_8217E8A8(sGlueBinding* pThis, lua_State* L) // retail 8217E8A8
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    float a3 = lua_tonumber(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    bool result = ((bool (*)(void*, void*, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2, a3);
    return GluePushBool(L, result);
}

int ScriptGlue_8217E978(sGlueBinding* pThis, lua_State* L) // retail 8217E978
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    float result = ((float (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return GluePushNumber(L, result);
}

int ScriptGlue_8217F280(sGlueBinding* pThis, lua_State* L) // retail 8217F280
{
    void* pObj1 = GlueRawObject(L, 1);
    void* pObj2 = GlueRawObject(L, 2);
    bool result = ((bool (*)(void*, void*))(int)pThis->m_nField)(pObj1, pObj2);
    return GluePushBool(L, result);
}

int ScriptGlue_8217F3B8(sGlueBinding* pThis, lua_State* L) // retail 8217F3B8
{
    void* pObj1 = GlueRawObject(L, 1);
    const char* a2 = lua_tostring(L, 2);
    ((void (*)(void*, const char*))(int)pThis->m_nField)(pObj1, a2);
    return 0;
}

int ScriptGlue_8217F8B8(sGlueBinding* pThis, lua_State* L) // retail 8217F8B8
{
    void* pObj1 = GlueOptObject(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    bool result = ((bool (*)(void*, void*))(int)pThis->m_nField)(pObj1, pObj2);
    return GluePushBool(L, result);
}

int ScriptGlue_821DF3D0(sGlueBinding* pThis, lua_State* L) // retail 821DF3D0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    bool result = ((bool (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return GluePushBool(L, result);
}

int ScriptGlue_821E8688(sGlueBinding* pThis, lua_State* L) // retail 821E8688
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    bool result = ((bool (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta);
    return GluePushBool(L, result);
}

int ScriptGlue_821E88A0(sGlueBinding* pThis, lua_State* L) // retail 821E88A0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    float result = ((float (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta);
    return GluePushNumber(L, result);
}

int ScriptGlue_821FA8B8(sGlueBinding* pThis, lua_State* L) // retail 821FA8B8
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    const char* a2 = lua_tostring(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, const char*))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2);
    return 0;
}

int ScriptGlue_821FE330(sGlueBinding* pThis, lua_State* L) // retail 821FE330
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    float a3 = lua_tonumber(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    bool result = ((bool (*)(void*, void*, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2, a3);
    return GluePushBool(L, result);
}

int ScriptGlue_822123A0(sGlueBinding* pThis, lua_State* L) // retail 822123A0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    const char* a2 = lua_tostring(L, 2);
    void* pObj3 = GlueRawObject(L, 3);
    const char* a4 = lua_tostring(L, 4);
    float a5 = lua_tonumber(L, 5);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, const char*, void*, const char*, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, pObj3, a4, a5));
}

int ScriptGlue_82212548(sGlueBinding* pThis, lua_State* L) // retail 82212548
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    const char* a2 = lua_tostring(L, 2);
    void* pObj3 = GlueRawObject(L, 3);
    const char* a4 = lua_tostring(L, 4);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, const char*, void*, const char*))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, pObj3, a4));
}

int ScriptGlue_822125F0(sGlueBinding* pThis, lua_State* L) // retail 822125F0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueRawObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return 0;
}

int ScriptGlue_82212670(sGlueBinding* pThis, lua_State* L) // retail 82212670
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueRawObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    bool result = ((bool (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return GluePushBool(L, result);
}

int ScriptGlue_82212E40(sGlueBinding* pThis, lua_State* L) // retail 82212E40
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    const char* a2 = lua_tostring(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    bool result = ((bool (*)(void*, const char*))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2);
    return GluePushBool(L, result);
}

int ScriptGlue_823CE020(sGlueBinding* pThis, lua_State* L) // retail 823CE020
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    void* pObj3 = GlueOptObject(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2, pObj3);
    return 0;
}

int ScriptGlue_823CE110(sGlueBinding* pThis, lua_State* L) // retail 823CE110
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    const char* a2 = lua_tostring(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, const char*))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2));
}

int ScriptGlue_823CE400(sGlueBinding* pThis, lua_State* L) // retail 823CE400
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueRawObject(L, 2);
    float a3 = lua_tonumber(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, void*, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2, a3);
    return 0;
}

int ScriptGlue_823CE4B0(sGlueBinding* pThis, lua_State* L) // retail 823CE4B0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2);
    return 0;
}

int ScriptGlue_824F1518(sGlueBinding* pThis, lua_State* L) // retail 824F1518
{
    void* pObj1 = GlueObject(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    float result = ((float (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta);
    return GluePushNumber(L, result);
}

int ScriptGlue_824F15A8(sGlueBinding* pThis, lua_State* L) // retail 824F15A8
{
    void* pObj1 = GlueObject(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return 0;
}

int ScriptGlue_825FF2D8(sGlueBinding* pThis, lua_State* L) // retail 825FF2D8
{
    void* pObj1 = GlueObject(L, 1);
    const char* a2 = lua_tostring(L, 2);
    const char* a3 = lua_tostring(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, const char*, const char*))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, a3));
}

int ScriptGlue_826A58D8(sGlueBinding* pThis, lua_State* L) // retail 826A58D8
{
    void* pObj1 = GlueObject(L, 1);
    const char* a2 = lua_tostring(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, const char*))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2));
}

int ScriptGlue_8217BEE8(sGlueBinding* pThis, lua_State* L) // retail 8217BEE8
{
    void* pObj1 = GlueObject(L, 1);
    float vec2[4];
    float* pVec2 = ExposeGetVector3(vec2, 0, 0, L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, __int64, __int64))method.m_pFn)((char*)pObj1 + method.m_nDelta, ((__int64*)pVec2)[0], ((__int64*)pVec2)[1]);
    return 0;
}

int ScriptGlue_8217F088(sGlueBinding* pThis, lua_State* L) // retail 8217F088
{
    void* pObj1 = GlueRawObject(L, 1);
    float vec2[4];
    float* pVec2 = ExposeGetVector3(vec2, 0, 0, L, 2);
    float result = ((float (*)(void*, __int64, __int64))(int)pThis->m_nField)(pObj1, ((__int64*)pVec2)[0], ((__int64*)pVec2)[1]);
    return GluePushNumber(L, result);
}

int ScriptGlue_8217FA10(sGlueBinding* pThis, lua_State* L) // retail 8217FA10
{
    void* pObj1 = GlueObject(L, 1);
    float vec2[4];
    float* pVec2 = ExposeGetVector3(vec2, 0, 0, L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    bool result = ((bool (*)(void*, __int64, __int64))method.m_pFn)((char*)pObj1 + method.m_nDelta, ((__int64*)pVec2)[0], ((__int64*)pVec2)[1]);
    return GluePushBool(L, result);
}

int ScriptGlue_821DF568(sGlueBinding* pThis, lua_State* L) // retail 821DF568
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float vec2[4];
    float* pVec2 = ExposeGetVector3(vec2, 0, 0, L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    float result = ((float (*)(void*, __int64, __int64))method.m_pFn)((char*)pObj1 + method.m_nDelta, ((__int64*)pVec2)[0], ((__int64*)pVec2)[1]);
    return GluePushNumber(L, result);
}

int ScriptGlue_821F6960(sGlueBinding* pThis, lua_State* L) // retail 821F6960
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float vec2[4];
    float* pVec2 = ExposeGetVector3(vec2, 0, 0, L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, __int64, __int64))method.m_pFn)((char*)pObj1 + method.m_nDelta, ((__int64*)pVec2)[0], ((__int64*)pVec2)[1]);
    return 0;
}

int ScriptGlue_823CE298(sGlueBinding* pThis, lua_State* L) // retail 823CE298
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float vec2[4];
    float* pVec2 = ExposeGetVector3(vec2, 0, 0, L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, __int64, __int64))method.m_pFn)((char*)pObj1 + method.m_nDelta, ((__int64*)pVec2)[0], ((__int64*)pVec2)[1]));
}

int ScriptGlue_823CE558(sGlueBinding* pThis, lua_State* L) // retail 823CE558
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float vec2[4];
    float* pVec2 = ExposeGetVector3(vec2, 0, 0, L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    bool result = ((bool (*)(void*, __int64, __int64))method.m_pFn)((char*)pObj1 + method.m_nDelta, ((__int64*)pVec2)[0], ((__int64*)pVec2)[1]);
    return GluePushBool(L, result);
}

int ScriptGlue_8217CD78(sGlueBinding* pThis, lua_State* L) // retail 8217CD78
{
    void* pObj1 = GlueObject(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    unsigned char result = ((unsigned char (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta);
    return GluePushNumber(L, (float)result);
}

int ScriptGlue_8217E550(sGlueBinding* pThis, lua_State* L) // retail 8217E550
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    const char* a2 = lua_tostring(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, GlueHost(((cScriptHost* (*)(void*, const char*))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2)));
}

int ScriptGlue_8217E740(sGlueBinding* pThis, lua_State* L) // retail 8217E740
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, GlueHost(((cScriptHost* (*)(void*, int))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2)));
}

int ScriptGlue_8217EAE8(sGlueBinding* pThis, lua_State* L) // retail 8217EAE8
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float vec2[4];
    float* pVec2 = ExposeGetVector3(vec2, 0, 0, L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, GlueHost(((cScriptHost* (*)(void*, __int64, __int64))method.m_pFn)((char*)pObj1 + method.m_nDelta, ((__int64*)pVec2)[0], ((__int64*)pVec2)[1])));
}

int ScriptGlue_8217ECB8(sGlueBinding* pThis, lua_State* L) // retail 8217ECB8
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    unsigned int result = ((unsigned int (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return GluePushNumber(L, (float)result);
}

int ScriptGlue_8217F978(sGlueBinding* pThis, lua_State* L) // retail 8217F978
{
    void* pObj1 = GlueObject(L, 1);
    const char* a2 = lua_tostring(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, GlueHost(((cScriptHost* (*)(void*, const char*))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2)));
}

int ScriptGlue_82181988(sGlueBinding* pThis, lua_State* L) // retail 82181988
{
    void* pObj1 = GlueOptObject(L, 1);
    float a2 = lua_tonumber(L, 2);
    int n2 = (int)a2;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, int, float))pThis)(pObj1, n2, a2));
}

int ScriptGlue_82181A00(sGlueBinding* pThis, lua_State* L) // retail 82181A00
{
    void* pObj1 = GlueOptObject(L, 1);
    void* id2[1];
    void** pId2 = ExposeGetSubscriptionID(id2, g_aGlueResults_82BAAE84[0], L, 2);
    ((void (*)(void*, void*))pThis)(pObj1, *pId2);
    return 0;
}

int ScriptGlue_82182008(sGlueBinding* pThis, lua_State* L) // retail 82182008
{
    void* pObj1 = GlueOptObject(L, 1);
    return ExposePushObject(L, ((cScriptHost* (*)(void*))pThis)(pObj1));
}

int ScriptGlue_821DEEF8(sGlueBinding* pThis, lua_State* L) // retail 821DEEF8
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    float result = ((float (*)(void*, int))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2);
    return GluePushNumber(L, result);
}

int ScriptGlue_821DEFE0(sGlueBinding* pThis, lua_State* L) // retail 821DEFE0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    unsigned int result = ((unsigned int (*)(void*, int))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2);
    return GluePushNumber(L, (float)result);
}

int ScriptGlue_821DF2C8(sGlueBinding* pThis, lua_State* L) // retail 821DF2C8
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = lua_tonumber(L, 3);
    int n3 = (int)a3;
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    float result = ((float (*)(void*, int, int, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2, n3, a3);
    return GluePushNumber(L, result);
}

int ScriptGlue_821DF490(sGlueBinding* pThis, lua_State* L) // retail 821DF490
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float vec2[4];
    float* pVec2 = ExposeGetVector3(vec2, 0, 0, L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    unsigned int result = ((unsigned int (*)(void*, __int64, __int64))method.m_pFn)((char*)pObj1 + method.m_nDelta, ((__int64*)pVec2)[0], ((__int64*)pVec2)[1]);
    return GluePushNumber(L, (float)result);
}

int ScriptGlue_821E8718(sGlueBinding* pThis, lua_State* L) // retail 821E8718
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    int result = ((int (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta);
    return GluePushNumber(L, (float)result);
}

int ScriptGlue_821E87B0(sGlueBinding* pThis, lua_State* L) // retail 821E87B0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, GlueHost(((cScriptHost* (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta)));
}

int ScriptGlue_821F4A20(sGlueBinding* pThis, lua_State* L) // retail 821F4A20
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, int))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2);
    return 0;
}

int ScriptGlue_821FE0F8(sGlueBinding* pThis, lua_State* L) // retail 821FE0F8
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = lua_tonumber(L, 3);
    int n3 = (int)a3;
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, int, int, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2, n3, a3);
    return 0;
}

int ScriptGlue_821FE1E0(sGlueBinding* pThis, lua_State* L) // retail 821FE1E0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    unsigned short result = ((unsigned short (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta);
    GluePushNumber(L, (float)result);
    return g_aGlueResults_82BADCD4[1];
}

int ScriptGlue_82212768(sGlueBinding* pThis, lua_State* L) // retail 82212768
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    const char* a2 = lua_tostring(L, 2);
    const char* a3 = lua_tostring(L, 3);
    float a4 = lua_tonumber(L, 4);
    int n4 = (int)a4;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    unsigned int result = ((unsigned int (*)(void*, const char*, const char*, int, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, a3, n4, a4);
    return GluePushNumber(L, (float)result);
}

int ScriptGlue_82212B80(sGlueBinding* pThis, lua_State* L) // retail 82212B80
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = lua_tonumber(L, 3);
    int n3 = (int)a3;
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, int, int, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2, n3, a3));
}

int ScriptGlue_82212C70(sGlueBinding* pThis, lua_State* L) // retail 82212C70
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    const char* a3 = lua_tostring(L, 3);
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, int, const char*))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2, a3);
    return 0;
}

int ScriptGlue_82316E98(sGlueBinding* pThis, lua_State* L) // retail 82316E98
{
    void* pObj1 = GlueObject(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, GlueHost(((cScriptHost* (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta)));
}

int ScriptGlue_82316F18(sGlueBinding* pThis, lua_State* L) // retail 82316F18
{
    void* pObj1 = GlueObject(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    int result = ((int (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return GluePushNumber(L, (float)result);
}

int ScriptGlue_8239D1C8(sGlueBinding* pThis, lua_State* L) // retail 8239D1C8
{
    void* pObj1 = GlueObject(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushString(L, ((const char* (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta));
}

int ScriptGlue_823CE1D0(sGlueBinding* pThis, lua_State* L) // retail 823CE1D0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, int))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2));
}

int ScriptGlue_823CE340(sGlueBinding* pThis, lua_State* L) // retail 823CE340
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    int result = ((int (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return GluePushNumber(L, (float)result);
}

int ScriptGlue_823CE630(sGlueBinding* pThis, lua_State* L) // retail 823CE630
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, int))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2);
    return 0;
}

int ScriptGlue_823CE7E8(sGlueBinding* pThis, lua_State* L) // retail 823CE7E8
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueRawObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    unsigned char result = ((unsigned char (*)(void*, void*))method.m_pFn)((char*)pObj1 + method.m_nDelta, pObj2);
    return GluePushNumber(L, (float)result);
}

int ScriptGlue_823CE8A8(sGlueBinding* pThis, lua_State* L) // retail 823CE8A8
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    const char* a2 = lua_tostring(L, 2);
    const char* a3 = lua_tostring(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    unsigned char result = ((unsigned char (*)(void*, const char*, const char*))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, a3);
    return GluePushNumber(L, (float)result);
}

int ScriptGlue_823CE958(sGlueBinding* pThis, lua_State* L) // retail 823CE958
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    const char* a2 = lua_tostring(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    unsigned char result = ((unsigned char (*)(void*, const char*))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2);
    return GluePushNumber(L, (float)result);
}

int ScriptGlue_823CECC0(sGlueBinding* pThis, lua_State* L) // retail 823CECC0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    unsigned char result = ((unsigned char (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta);
    return GluePushNumber(L, (float)result);
}

int ScriptGlue_826A5538(sGlueBinding* pThis, lua_State* L) // retail 826A5538
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    unsigned int result = ((unsigned int (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta);
    return GluePushNumber(L, (float)result);
}

int ScriptGlue_826A5968(sGlueBinding* pThis, lua_State* L) // retail 826A5968
{
    const char* a1 = lua_tostring(L, 1);
    void* pObj2 = GlueRawObject(L, 2);
    ((void (*)(const char*, void*))pThis)(a1, pObj2);
    return 0;
}

int ScriptGlue_8217D8E8(sGlueBinding* pThis, lua_State* L) // retail 8217D8E8
{
    void* pObj1 = GlueObject(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    void* pResult = (void*)((cScriptHost* (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta);
    GluePushPointer(L, pResult);
    return g_aGlueResults_82C636E0[1];
}

int ScriptGlue_82181468(void* pSelf, __int64 nPacked, lua_State* L) // retail 82181468
{
    void* pObj2 = GlueRawObject(L, 2);
    float vec3[4];
    float* pVec3 = ExposeGetVector3(vec3, 0, 0, L, 3);
    float a4 = lua_tonumber(L, 4);
    int n4 = (int)a4;
    __int64 nMethod = nPacked;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, void*, __int64, __int64, int, float))method.m_pFn)((char*)pSelf + method.m_nDelta, pObj2, ((__int64*)pVec3)[0], ((__int64*)pVec3)[1], n4, a4));
}

int ScriptGlue_82181B50(void* pSelf, __int64 nPacked, lua_State* L) // retail 82181B50
{
    void* pObj2 = GlueOptObject(L, 2);
    float vec3[4];
    float* pVec3 = ExposeGetVector3(vec3, 0, 0, L, 3);
    float a4 = lua_tonumber(L, 4);
    int n4 = (int)a4;
    __int64 nMethod = nPacked;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, void*, __int64, __int64, int, float))method.m_pFn)((char*)pSelf + method.m_nDelta, pObj2, ((__int64*)pVec3)[0], ((__int64*)pVec3)[1], n4, a4));
}

int ScriptGlue_82212990(sGlueBinding* pThis, lua_State* L) // retail 82212990
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    void* pResult = (void*)((cScriptHost* (*)(void*, int))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2);
    GluePushPointer(L, pResult);
    return g_aGlueResults_82C636E0[1];
}

int ScriptGlue_8239D448(void* pSelf, __int64 nPacked, lua_State* L) // retail 8239D448
{
    void* pObj2 = GlueOptObject(L, 2);
    float a3 = lua_tonumber(L, 3);
    float vec4[4];
    float* pVec4 = ExposeGetVector3(vec4, 0, 0, L, 4);
    float vec5[4];
    float* pVec5 = ExposeGetVector3(vec5, 0, 0, L, 5);
    float a6 = lua_tonumber(L, 6);
    int n6 = (int)a6;
    __int64 nMethod = nPacked;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, void*, float, __int64, __int64, __int64, __int64, int))method.m_pFn)((char*)pSelf + method.m_nDelta, pObj2, a3, ((__int64*)pVec4)[0], ((__int64*)pVec4)[1], ((__int64*)pVec5)[0], ((__int64*)pVec5)[1], n6);
    return 0;
}

int ScriptGlue_824F1A98(void* pSelf, __int64 nPacked, lua_State* L) // retail 824F1A98
{
    void* pObj2 = GlueOptObject(L, 2);
    void* pObj3 = GlueOptObject(L, 3);
    float vec4[4];
    float* pVec4 = ExposeGetVector3(vec4, 0, 0, L, 4);
    float vec5[4];
    float* pVec5 = ExposeGetVector3(vec5, 0, 0, L, 5);
    __int64 nMethod = nPacked;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    bool result = ((bool (*)(void*, void*, void*, __int64, __int64, __int64, __int64))method.m_pFn)((char*)pSelf + method.m_nDelta, pObj2, pObj3, ((__int64*)pVec4)[0], ((__int64*)pVec4)[1], ((__int64*)pVec5)[0], ((__int64*)pVec5)[1]);
    return GluePushBool(L, result);
}

int ScriptGlue_82564C60(void* pSelf, __int64 nPacked, lua_State* L) // retail 82564C60
{
    float a2 = lua_tonumber(L, 2);
    void* pObj3 = GlueRawObject(L, 3);
    void* id4[1];
    void** pId4 = ExposeGetSubscriptionID(id4, g_aGlueResults_82BAAE84[0], L, 4);
    int n2 = (int)a2;
    __int64 nMethod = nPacked;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    void* pResult = (void*)((cScriptHost* (*)(void*, int, void*, void*))method.m_pFn)((char*)pSelf + method.m_nDelta, n2, pObj3, *pId4);
    GluePushPointer(L, pResult);
    return g_aGlueResults_82C636E0[1];
}

int ScriptGlue_821812A8(void* pSelf, __int64 nPacked, lua_State* L) // retail 821812A8
{
    bool a2 = lua_toboolean(L, 2) != 0;
    void* pObj3 = GlueRawObject(L, 3);
    float vec4[4];
    float* pVec4 = ExposeGetVector3(vec4, 0, 0, L, 4);
    float a5 = lua_tonumber(L, 5);
    __int64 nMethod = nPacked;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, bool, void*, __int64, __int64, float))method.m_pFn)((char*)pSelf + method.m_nDelta, a2, pObj3, ((__int64*)pVec4)[0], ((__int64*)pVec4)[1], a5);
    return 0;
}

int ScriptGlue_82181F60(sGlueBinding* pThis, lua_State* L) // retail 82181F60
{
    const char* a1 = lua_tostring(L, 1);
    void* pObj2 = GlueRawObject(L, 2);
    bool a3 = lua_toboolean(L, 3) != 0;
    float a4 = lua_tonumber(L, 4);
    int n4 = (int)a4;
    return ExposePushObject(L, ((cScriptHost* (*)(const char*, void*, bool, int, float))pThis)(a1, pObj2, a3, n4, a4));
}

int ScriptGlue_823171C8(sGlueBinding* pThis, lua_State* L) // retail 823171C8
{
    void* pObj1 = GlueObject(L, 1);
    const char* a2 = lua_tostring(L, 2);
    bool a3 = lua_toboolean(L, 3) != 0;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, GlueHost(((cScriptHost* (*)(void*, const char*, bool))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, a3)));
}

int ScriptGlue_821FE278(sGlueBinding* pThis, lua_State* L) // retail 821FE278
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    unsigned short n2 = (unsigned short)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, unsigned short))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2);
    return 0;
}

int ScriptGlue_822122E8(sGlueBinding* pThis, lua_State* L) // retail 822122E8
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    unsigned char n2 = (unsigned char)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, unsigned char))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2);
    return 0;
}

int ScriptGlue_823CEA08(sGlueBinding* pThis, lua_State* L) // retail 823CEA08
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = lua_tonumber(L, 3);
    unsigned char n3 = (unsigned char)a3;
    unsigned char n2 = (unsigned char)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, unsigned char, unsigned char, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2, n3, a3);
    return 0;
}

int ScriptGlue_823CEAE8(sGlueBinding* pThis, lua_State* L) // retail 823CEAE8
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = lua_tonumber(L, 3);
    unsigned char n3 = (unsigned char)a3;
    float a4 = lua_tonumber(L, 4);
    const char* a5 = lua_tostring(L, 5);
    unsigned char n2 = (unsigned char)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, unsigned char, unsigned char, float, const char*))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2, n3, a4, a5);
    return 0;
}

int ScriptGlue_823CEBE0(sGlueBinding* pThis, lua_State* L) // retail 823CEBE0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = lua_tonumber(L, 3);
    int n3 = (int)a3;
    unsigned char n2 = (unsigned char)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, unsigned char, int, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2, n3, a3);
    return 0;
}

int ScriptGlue_825FF1E0(sGlueBinding* pThis, lua_State* L) // retail 825FF1E0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = lua_tonumber(L, 3);
    unsigned char n3 = (unsigned char)a3;
    float a4 = lua_tonumber(L, 4);
    unsigned char n4 = (unsigned char)a4;
    unsigned char n2 = (unsigned char)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, unsigned char, unsigned char, unsigned char, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2, n3, n4, a4);
    return 0;
}

int ScriptGlue_82212468(sGlueBinding* pThis, lua_State* L) // retail 82212468
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    const char* a2 = lua_tostring(L, 2);
    void* pObj3 = GlueRawObject(L, 3);
    const char* a4 = lua_tostring(L, 4);
    float a5 = lua_tonumber(L, 5);
    float a6 = lua_tonumber(L, 6);
    int n5 = (int)a5;
    int n6 = (int)a6;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushObject(L, ((cScriptHost* (*)(void*, const char*, void*, const char*, int, int, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, pObj3, a4, n5, n6, a6));
}

int ScriptGlue_82376698(sGlueBinding* pThis, lua_State* L) // retail 82376698
{
    void* pObj1 = GlueObject(L, 1);
    const char* a2 = lua_tostring(L, 2);
    float a3 = lua_tonumber(L, 3);
    float a4 = lua_tonumber(L, 4);
    int n3 = (int)a3;
    unsigned short n4 = (unsigned short)a4;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, const char*, int, unsigned short, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, n3, n4, a4);
    return 0;
}

int ScriptGlue_825649E0(sGlueBinding* pThis, lua_State* L) // retail 825649E0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    void* pObj3 = GlueRawObject(L, 3);
    float a4 = lua_tonumber(L, 4);
    int n2 = (int)a2;
    int n4 = (int)a4;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    void* pResult = (void*)((cScriptHost* (*)(void*, int, void*, int, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2, pObj3, n4, a4);
    GluePushPointer(L, pResult);
    return g_aGlueResults_82C636E0[1];
}

int ScriptGlue_821DEE30(sGlueBinding* pThis, lua_State* L) // retail 821DEE30
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushWString(L, ((const std::wstring& (*)(void*, int))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2));
}

int ScriptGlue_821DF1D8(sGlueBinding* pThis, lua_State* L) // retail 821DF1D8
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = lua_tonumber(L, 3);
    int n3 = (int)a3;
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    return ExposePushWString(L, ((const std::wstring& (*)(void*, int, int, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2, n3, a3));
}

int ScriptGlue_8217B818(sGlueBinding* pThis, lua_State* L) // retail 8217B818
{
    void* pObj1 = GlueObject(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ExposePushVector3(L, ((const float* (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta));
    return g_aGlueResults_82BAAE84[1];
}

int ScriptGlue_8217EE68(sGlueBinding* pThis, lua_State* L) // retail 8217EE68
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    void* aResult[1];
    void** pResult = ((void** (*)(void**, void*))method.m_pFn)(aResult, (char*)pObj1 + method.m_nDelta);
    GluePushPointerAlways(L, *pResult);
    return g_aGlueResults_82C636E0[1];
}

int ScriptGlue_82316E20(sGlueBinding* pThis, lua_State* L) // retail 82316E20
{
    void* pObj1 = GlueObject(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ExposePushMatrix(L, ((const float* (*)(void*))method.m_pFn)((char*)pObj1 + method.m_nDelta));
    return g_aGlueResults_82BAAE84[1];
}

int ScriptGlue_8217D168(sGlueBinding* pThis, lua_State* L) // retail 8217D168
{
    void* pObj1 = GlueObject(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    float aResult[3];
    float* pResult = ((float* (*)(float*, void*))method.m_pFn)(aResult, (char*)pObj1 + method.m_nDelta);
    ExposePushVector3(L, pResult);
    return g_aGlueResults_82BAAE84[1];
}

int ScriptGlue_8217D7A0(sGlueBinding* pThis, lua_State* L) // retail 8217D7A0
{
    void* pObj1 = GlueObject(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    float aResult[3];
    float* pResult = ((float* (*)(float*, void*, void*))method.m_pFn)(aResult, (char*)pObj1 + method.m_nDelta, pObj2);
    ExposePushVector3(L, pResult);
    return g_aGlueResults_82BAAE84[1];
}

int ScriptGlue_821F48D8(sGlueBinding* pThis, lua_State* L) // retail 821F48D8
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    float aResult[3];
    float* pResult = ((float* (*)(float*, void*))method.m_pFn)(aResult, (char*)pObj1 + method.m_nDelta);
    ExposePushVector3(L, pResult);
    return g_aGlueResults_82BAAE84[1];
}

int ScriptGlue_82212EF0(sGlueBinding* pThis, lua_State* L) // retail 82212EF0
{
    void* pObj1 = *(void**)lua_touserdata(L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    float aResult[3];
    float* pResult = ((float* (*)(float*, void*, void*))method.m_pFn)(aResult, (char*)pObj1 + method.m_nDelta, pObj2);
    ExposePushVector3(L, pResult);
    return g_aGlueResults_82BAAE84[1];
}

// retail 8247E690: glue for a free function taking two strings and returning a script object (pushed at +0x20)
void ScriptGlue_8247E690(char* (*pFn)(const char*, const char*), lua_State* L)
{
    const char* a1 = lua_tostring(L, 1);
    const char* a2 = lua_tostring(L, 2);
    char* pRes = pFn(a1, a2);
    char* pPush = pRes + 0x20;
    if (pRes == 0)
        pPush = 0;
    ExposePushObject(L, (cScriptHost*)pPush);
}

// ---- cInfo-argument glue family (vtable 8207B2D4..8207B32C): a plain function pointer at binding +0xC ----
class cInfo;
extern cInfo* ExposeGetCInfo(int nTag, lua_State* L, int idx); // retail 82560EB8
extern void sub_8213C980(float* pDst, const float* pSrc);      // 64-byte matrix copy

// retail 8217DF70: Lua passes a cInfo, the bound function returns a matrix by value
void ScriptGlue_8217DF70(sGlueBinding* pThis, lua_State* L)
{
    typedef void (*MatrixFn)(float* pOut, cInfo* pInfo);
    MatrixFn pFn = *(MatrixFn*)((char*)pThis + 0xC);
    int nTag; // ORIGINAL BUG: the unused tag argument is passed uninitialised
    cInfo* pInfo = ExposeGetCInfo(nTag, L, 1);
    float aRaw[16];
    pFn(aRaw, pInfo);
    float aMatrix[16];
    sub_8213C980(aMatrix, aRaw);
    ExposePushMatrix(L, aMatrix);
}

// retail 8217DFD8: bound function returns a float for a cInfo argument
int ScriptGlue_8217DFD8(sGlueBinding* pThis, lua_State* L)
{
    typedef float (*FloatFn)(cInfo* pInfo);
    FloatFn pFn = *(FloatFn*)((char*)pThis + 0xC);
    int nTag; // ORIGINAL BUG: the unused tag argument is passed uninitialised
    cInfo* pInfo = ExposeGetCInfo(nTag, L, 1);
    return GluePushNumber(L, pFn(pInfo));
}

// retail 8217E048: bound function returns a C string for a cInfo argument
int ScriptGlue_8217E048(sGlueBinding* pThis, lua_State* L)
{
    typedef const char* (*StringFn)(cInfo* pInfo);
    StringFn pFn = *(StringFn*)((char*)pThis + 0xC);
    int nTag; // ORIGINAL BUG: the unused tag argument is passed uninitialised
    cInfo* pInfo = ExposeGetCInfo(nTag, L, 1);
    return ExposePushString(L, pFn(pInfo));
}

// retail 8217E0A0: bound function returns a bool for a cInfo argument
int ScriptGlue_8217E0A0(sGlueBinding* pThis, lua_State* L)
{
    typedef char (*BoolFn)(cInfo* pInfo);
    BoolFn pFn = *(BoolFn*)((char*)pThis + 0xC);
    int nTag; // ORIGINAL BUG: the unused tag argument is passed uninitialised
    cInfo* pInfo = ExposeGetCInfo(nTag, L, 1);
    return GluePushBool(L, pFn(pInfo) != 0);
}

// retail 8217DE38: bound function returns a vector by value for a cInfo argument
void ScriptGlue_8217DE38(sGlueBinding* pThis, lua_State* L)
{
    typedef void (*VectorFn)(float* pOut, cInfo* pInfo);
    VectorFn pFn = *(VectorFn*)((char*)pThis + 0xC);
    int nTag; // ORIGINAL BUG: the unused tag argument is passed uninitialised
    cInfo* pInfo = ExposeGetCInfo(nTag, L, 1);
    float aResult[4];
    pFn(aResult, pInfo);
    ExposePushVector3(L, aResult);
}

// retail 8217E310: bound function with no result for a cInfo argument
int ScriptGlue_8217E310(sGlueBinding* pThis, lua_State* L)
{
    typedef void (*VoidFn)(cInfo* pInfo);
    VoidFn pFn = *(VoidFn*)((char*)pThis + 0xC);
    int nTag; // ORIGINAL BUG: the unused tag argument is passed uninitialised
    cInfo* pInfo = ExposeGetCInfo(nTag, L, 1);
    pFn(pInfo);
    return 0;
}

// retail 8217E120: bound function takes a cInfo and a vector, returns a bool
int ScriptGlue_8217E120(sGlueBinding* pThis, lua_State* L)
{
    typedef char (*BoolVecFn)(cInfo* pInfo, __int64 nVec0, __int64 nVec1);
    BoolVecFn pFn = *(BoolVecFn*)((char*)pThis + 0xC);
    int nTag; // ORIGINAL BUG: the unused tag argument is passed uninitialised
    cInfo* pInfo = ExposeGetCInfo(nTag, L, 1);
    float aVec[4];
    float* pVec = ExposeGetVector3(aVec, 0, 0, L, 2);
    return GluePushBool(L, pFn(pInfo, ((__int64*)pVec)[0], ((__int64*)pVec)[1]) != 0);
}

// retail 8217E1C8: bound function takes a cInfo and a vector, returns an int pushed as a number
int ScriptGlue_8217E1C8(sGlueBinding* pThis, lua_State* L)
{
    typedef int (*IntVecFn)(cInfo* pInfo, __int64 nVec0, __int64 nVec1);
    IntVecFn pFn = *(IntVecFn*)((char*)pThis + 0xC);
    int nTag; // ORIGINAL BUG: the unused tag argument is passed uninitialised
    cInfo* pInfo = ExposeGetCInfo(nTag, L, 1);
    float aVec[4];
    float* pVec = ExposeGetVector3(aVec, 0, 0, L, 2);
    return GluePushNumber(L, (float)pFn(pInfo, ((__int64*)pVec)[0], ((__int64*)pVec)[1]));
}

// retail 8217E278: bound function takes a cInfo and a vector, returns a float
int ScriptGlue_8217E278(sGlueBinding* pThis, lua_State* L)
{
    typedef float (*FloatVecFn)(cInfo* pInfo, __int64 nVec0, __int64 nVec1);
    FloatVecFn pFn = *(FloatVecFn*)((char*)pThis + 0xC);
    int nTag; // ORIGINAL BUG: the unused tag argument is passed uninitialised
    cInfo* pInfo = ExposeGetCInfo(nTag, L, 1);
    float aVec[4];
    float* pVec = ExposeGetVector3(aVec, 0, 0, L, 2);
    return GluePushNumber(L, pFn(pInfo, ((__int64*)pVec)[0], ((__int64*)pVec)[1]));
}

// retail 8217D988: member method taking a cInfo and a vector, returns a bool
int ScriptGlue_8217D988(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    int nTag; // ORIGINAL BUG: the unused tag argument is passed uninitialised
    cInfo* pInfo = ExposeGetCInfo(nTag, L, 2);
    float aVec[4];
    float* pVec = ExposeGetVector3(aVec, 0, 0, L, 3);
    char bResult = ((char (*)(void*, cInfo*, __int64, __int64))method.m_pFn)((char*)pObj1 + method.m_nDelta, pInfo, ((__int64*)pVec)[0], ((__int64*)pVec)[1]);
    return GluePushBool(L, bResult != 0);
}

// retail 8217F790: bound static function returns a float
int ScriptGlue_8217F790(sGlueBinding* pThis, lua_State* L)
{
    typedef float (*FloatFn)();
    FloatFn pFn = *(FloatFn*)((char*)pThis + 0xC);
    return GluePushNumber(L, pFn());
}

// retail 8217F6F8: bound static function takes a vector and returns a vector
void ScriptGlue_8217F6F8(sGlueBinding* pThis, lua_State* L)
{
    typedef void (*VecVecFn)(float* pOut, __int64 nVec0, __int64 nVec1);
    VecVecFn pFn = *(VecVecFn*)((char*)pThis + 0xC);
    float aVec[4];
    float* pVec = ExposeGetVector3(aVec, 0, 0, L, 1);
    float aResult[4];
    pFn(aResult, ((__int64*)pVec)[0], ((__int64*)pVec)[1]);
    ExposePushVector3(L, aResult);
}

// retail 8217B320: bound static function takes one number argument
int ScriptGlue_8217B320(sGlueBinding* pThis, lua_State* L)
{
    typedef void (*NumberFn)(float f);
    NumberFn pFn = *(NumberFn*)((char*)pThis + 0xC);
    pFn((float)lua_tonumber(L, 1));
    return 0;
}

// retail 8217C078: member method taking two numbers (args 2 and 3)
int ScriptGlue_8217C078(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = (float)lua_tonumber(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, float, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, a3);
    return 0;
}

// retail 8217C280: member method taking four numbers (args 2 to 5)
int ScriptGlue_8217C280(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = (float)lua_tonumber(L, 3);
    float a4 = (float)lua_tonumber(L, 4);
    float a5 = (float)lua_tonumber(L, 5);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, float, float, float, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, a3, a4, a5);
    return 0;
}

// retail 8217C7A8: member method taking two booleans (args 2 and 3)
int ScriptGlue_8217C7A8(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    bool b2 = lua_toboolean(L, 2) != 0;
    bool b3 = lua_toboolean(L, 3) != 0;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, bool, bool))method.m_pFn)((char*)pObj1 + method.m_nDelta, b2, b3);
    return 0;
}

// retail 8217C9A0: member method taking a boolean (arg 2) and a number (arg 3)
int ScriptGlue_8217C9A0(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    bool b2 = lua_toboolean(L, 2) != 0;
    float a3 = (float)lua_tonumber(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, bool, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, b2, a3);
    return 0;
}

// retail 8217C1A0: member method taking two booleans (args 2 and 3) and a number (arg 4)
int ScriptGlue_8217C1A0(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    bool b2 = lua_toboolean(L, 2) != 0;
    bool b3 = lua_toboolean(L, 3) != 0;
    float a4 = (float)lua_tonumber(L, 4);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, bool, bool, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, b2, b3, a4);
    return 0;
}

// retail 8217CC80: member method taking three numbers (args 2 to 4)
int ScriptGlue_8217CC80(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = (float)lua_tonumber(L, 3);
    float a4 = (float)lua_tonumber(L, 4);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, float, float, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, a3, a4);
    return 0;
}

// retail 8217F7F0: bound static function takes an integer (arg 1) and returns a vector
void ScriptGlue_8217F7F0(sGlueBinding* pThis, lua_State* L)
{
    typedef void (*IntVecFn)(float* pOut, int n);
    IntVecFn pFn = *(IntVecFn*)((char*)pThis + 0xC);
    float fArg = (float)lua_tonumber(L, 1);
    float aResult[4];
    pFn(aResult, (int)fArg);
    ExposePushVector3(L, aResult);
}

// retail 8217BC70: member method taking an integer (arg 2) and a number (arg 3)
int ScriptGlue_8217BC70(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = (float)lua_tonumber(L, 3);
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, int, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2, a3);
    return 0;
}

// retail 8217C6D0: member method taking a number (arg 2) and a boolean (arg 3)
int ScriptGlue_8217C6D0(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    bool b3 = lua_toboolean(L, 3) != 0;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, float, bool))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, b3);
    return 0;
}

// retail 8217C880: member method taking a boolean (arg 2), a vector (arg 3) and a number (arg 4)
int ScriptGlue_8217C880(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    bool b2 = lua_toboolean(L, 2) != 0;
    float aVec[4];
    float* pVec = ExposeGetVector3(aVec, 0, 0, L, 3);
    float a4 = (float)lua_tonumber(L, 4);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, bool, __int64, __int64, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, b2, ((__int64*)pVec)[0], ((__int64*)pVec)[1], a4);
    return 0;
}

// retail 8217CB68: member method taking an integer (arg 2)
int ScriptGlue_8217CB68(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, int))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2);
    return 0;
}

// retail 8217CF30: member method taking a number (arg 2), an optional object (arg 3) and a number (arg 4)
int ScriptGlue_8217CF30(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    void* pObj3 = GlueOptObject(L, 3);
    float a4 = (float)lua_tonumber(L, 4);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, float, void*, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, pObj3, a4);
    return 0;
}

// retail 8217D2E0: member method taking two numbers (args 2 and 3), returns an object
int ScriptGlue_8217D2E0(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = (float)lua_tonumber(L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    void* pRet = ((void* (*)(void*, float, float))method.m_pFn)((char*)pObj1 + method.m_nDelta, a2, a3);
    return ExposePushObject(L, pRet ? (cScriptHost*)((char*)pRet + 0x20) : 0);
}

// retail 8217DBD0: member method taking four integers (args 2 to 5)
int ScriptGlue_8217DBD0(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    int n3 = (int)lua_tonumber(L, 3);
    int n4 = (int)lua_tonumber(L, 4);
    int n5 = (int)lua_tonumber(L, 5);
    int n2 = (int)a2;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, int, int, int, int))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2, n3, n4, n5);
    return 0;
}

// retail 8217DCF8: bound static function takes a string (arg 1) and returns a pointer
int ScriptGlue_8217DCF8(sGlueBinding* pThis, lua_State* L)
{
    typedef void* (*StrPtrFn)(const char*);
    StrPtrFn pFn = *(StrPtrFn*)((char*)pThis + 0xC);
    const char* a1 = lua_tostring(L, 1);
    void* pResult = pFn(a1);
    GluePushPointer(L, pResult);
    return g_aGlueResults_82C636E0[1];
}

// retail 8217DD80: bound static function takes a vector (arg 1) and returns a pointer
int ScriptGlue_8217DD80(sGlueBinding* pThis, lua_State* L)
{
    typedef void* (*VecPtrFn)(__int64 nVec0, __int64 nVec1);
    VecPtrFn pFn = *(VecPtrFn*)((char*)pThis + 0xC);
    float aVec[4];
    float* pVec = ExposeGetVector3(aVec, 0, 0, L, 1);
    void* pResult = pFn(((__int64*)pVec)[0], ((__int64*)pVec)[1]);
    GluePushPointer(L, pResult);
    return g_aGlueResults_82C636E0[1];
}

// retail 8217DEC0: bound static function takes a cInfo (arg 1) and an optional object (arg 2), returns a position
void ScriptGlue_8217DEC0(sGlueBinding* pThis, lua_State* L)
{
    typedef float* (*InfoPosFn)(float* pOut, cInfo* pInfo, void* pObj);
    InfoPosFn pFn = *(InfoPosFn*)((char*)pThis + 0xC);
    int nTag; // ORIGINAL BUG: the unused tag argument is passed uninitialised
    cInfo* pInfo = ExposeGetCInfo(nTag, L, 1);
    void* pObj2 = GlueOptObject(L, 2);
    float aTemp[4];
    float* pPos = pFn(aTemp, pInfo, pObj2);
    float aResult[4];
    aResult[0] = pPos[0];
    aResult[1] = pPos[1];
    aResult[2] = pPos[2];
    aResult[3] = 1.0f;
    ExposePushVector3(L, aResult);
}

// retail 8217F558: bound static function takes a string, an integer, two strings and a raw pointer; returns an object
int ScriptGlue_8217F558(sGlueBinding* pThis, lua_State* L)
{
    typedef void* (*StrIntStrStrPtrFn)(const char*, int, const char*, const char*, void*);
    StrIntStrStrPtrFn pFn = *(StrIntStrStrPtrFn*)((char*)pThis + 0xC);
    const char* a1 = lua_tostring(L, 1);
    int n2 = (int)lua_tonumber(L, 2);
    const char* a3 = lua_tostring(L, 3);
    const char* a4 = lua_tostring(L, 4);
    void* p5 = GlueRawObject(L, 5);
    void* pRet = pFn(a1, n2, a3, a4, p5);
    return ExposePushObject(L, pRet ? (cScriptHost*)((char*)pRet + 0x20) : 0);
}

// retail 8217F620: bound static function takes a number (arg 1) and a vector (arg 2); the result vector is not pushed
int ScriptGlue_8217F620(sGlueBinding* pThis, lua_State* L)
{
    typedef int* (*NumVecFn)(float* pOut, float a1, __int64 nVec0, __int64 nVec1);
    NumVecFn pFn = *(NumVecFn*)((char*)pThis + 0xC);
    float a1 = (float)lua_tonumber(L, 1);
    float aVec[4];
    float* pVec = ExposeGetVector3(aVec, 0, 0, L, 2);
    float aResult[4];
    // ORIGINAL BUG: returns the first word of the result vector instead of a result count
    return *pFn(aResult, a1, ((__int64*)pVec)[0], ((__int64*)pVec)[1]);
}

// retail 8217FC40: member method taking two integers (args 2 and 3), returns an integer
int ScriptGlue_8217FC40(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    float a2 = (float)lua_tonumber(L, 2);
    float a3 = (float)lua_tonumber(L, 3);
    int n2 = (int)a2;
    int n3 = (int)a3;
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    int result = ((int (*)(void*, int, int))method.m_pFn)((char*)pObj1 + method.m_nDelta, n2, n3);
    return GluePushNumber(L, (float)result);
}

// retail 8217C390: member method taking a boolean (arg 2) and an integer vector (arg 3)
int ScriptGlue_8217C390(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    bool b2 = lua_toboolean(L, 2) != 0;
    int aVec[4];
    int* pVec = ExposeGetIntVector3(aVec, g_aGlueResults_82BAAE84[0], g_aGlueResults_82BAAE84[0], L, 3);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, bool, __int64, __int64))method.m_pFn)((char*)pObj1 + method.m_nDelta, b2, *(__int64*)pVec, (__int64)pVec[2] << 32);
    return 0;
}

// retail 8217C530: member method taking an integer vector (arg 2)
int ScriptGlue_8217C530(sGlueBinding* pThis, lua_State* L)
{
    void* pObj1 = GlueObject(L, 1);
    int aVec[4];
    int* pVec = ExposeGetIntVector3(aVec, g_aGlueResults_82BAAE84[0], g_aGlueResults_82BAAE84[0], L, 2);
    __int64 nMethod = pThis->m_nField;
    const sGlueMethod& method = *(const sGlueMethod*)&nMethod;
    ((void (*)(void*, __int64, __int64))method.m_pFn)((char*)pObj1 + method.m_nDelta, *(__int64*)pVec, (__int64)pVec[2] << 32);
    return 0;
}

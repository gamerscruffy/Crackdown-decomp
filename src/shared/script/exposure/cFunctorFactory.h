// z:/rtw/depts/prog/libraries/shared/script/exposure/cFunctorFactory.h (part): the inline factories that build
// script method exposures (heap objects tagged with this header and a line number per overload).
#pragma once
#include "script/cScriptMethodTable.h"
#include "fundamental/Memory.h"


template <class C, class R>
static __forceinline sScriptMethod<C, R>* CreateMethod(const char* pName, R (C::*pMethod)())
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sScriptMethod<C, R>(pName, pMethod);
}

template <class C, class R, class A>
static __forceinline sScriptConstMethod<C, R, A>* CreateConstMethod(const char* pName, R (C::*pMethod)(A) const)
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3E) sScriptConstMethod<C, R, A>(pName, pMethod);
}

// The exposed class is multiply derived: retail copies an 8-byte member function pointer (function, this adjustor).
template <class C, class R>
static __forceinline sScriptConstMethod0<C, R>* CreateConstMethod(const char* pName, R (C::*pMethod)() const)
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x70) sScriptConstMethod0<C, R>(pName, pMethod);
}

#define EXPOSE_NEW(LINE) new((eMemType)0x37, "cFunctorFactory.h", LINE)

template <class C, class R, class A1, class A2>
static __forceinline sScriptMethodBase* CreateMethod(const char* pName, R (C::*pMethod)(A1, A2))
{
    return EXPOSE_NEW(0x44) sScriptMethodN<C, R (C::*)(A1, A2)>(pName, pMethod);
}

template <class C, class R, class A1, class A2, class A3>
static __forceinline sScriptMethodBase* CreateMethod(const char* pName, R (C::*pMethod)(A1, A2, A3))
{
    return EXPOSE_NEW(0x4A) sScriptMethodN<C, R (C::*)(A1, A2, A3)>(pName, pMethod);
}

template <class C, class R, class A1, class A2, class A3, class A4, class A5>
static __forceinline sScriptMethodBase* CreateMethod(const char* pName, R (C::*pMethod)(A1, A2, A3, A4, A5))
{
    return EXPOSE_NEW(0x56) sScriptMethodN<C, R (C::*)(A1, A2, A3, A4, A5)>(pName, pMethod);
}

// Member exposures whose cFunctorFactory.h overload is not otherwise modelled: the line is passed explicitly.
template <int LINE, class C, class F>
static __forceinline sScriptMethodBase* CreateMethodAt(const char* pName, F pMethod)
{
    return EXPOSE_NEW(LINE) sScriptMethodN<C, F>(pName, pMethod);
}

template <class R>
static __forceinline sScriptMethodBase* CreateFunction(const char* pName, void* pOwner, R (*pFunction)())
{
    return EXPOSE_NEW(0xA2) sScriptFunction<R (*)()>(pName, pOwner, pFunction);
}

template <class R, class A1>
static __forceinline sScriptMethodBase* CreateFunction(const char* pName, void* pOwner, R (*pFunction)(A1))
{
    return EXPOSE_NEW(0xA8) sScriptFunction<R (*)(A1)>(pName, pOwner, pFunction);
}

template <class R, class A1, class A2>
static __forceinline sScriptMethodBase* CreateFunction(const char* pName, void* pOwner, R (*pFunction)(A1, A2))
{
    return EXPOSE_NEW(0xAE) sScriptFunction<R (*)(A1, A2)>(pName, pOwner, pFunction);
}

template <class R, class A1, class A2, class A3>
static __forceinline sScriptMethodBase* CreateFunction(const char* pName, void* pOwner, R (*pFunction)(A1, A2, A3))
{
    return EXPOSE_NEW(0xB4) sScriptFunction<R (*)(A1, A2, A3)>(pName, pOwner, pFunction);
}

template <class R, class A1, class A2, class A3, class A4>
static __forceinline sScriptMethodBase* CreateFunction(const char* pName, void* pOwner, R (*pFunction)(A1, A2, A3, A4))
{
    return EXPOSE_NEW(0xBA) sScriptFunction<R (*)(A1, A2, A3, A4)>(pName, pOwner, pFunction);
}

template <class R, class A1, class A2, class A3, class A4, class A5>
static __forceinline sScriptMethodBase* CreateFunction(const char* pName, void* pOwner,
                                                       R (*pFunction)(A1, A2, A3, A4, A5))
{
    return EXPOSE_NEW(0xC0) sScriptFunction<R (*)(A1, A2, A3, A4, A5)>(pName, pOwner, pFunction);
}

// The out-of-line member factories (FunctorFactories.cpp) take the 8-byte member function pointer as one 64-bit value.
template <class M>
static __forceinline __int64 MethodPayload(M pMethod)
{
    union { M m_pMethod; __int64 m_nPayload; } u;
    u.m_pMethod = pMethod;
    return u.m_nPayload;
}

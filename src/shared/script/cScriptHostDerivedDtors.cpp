// Scalar deleting destructors of classes derived from cScriptHost (PROVISIONAL grouping/names; owner classes unidentified).
#include "fundamental/Memory.h"

extern char Vtbl_8207BE64[]; // retail 8207BE64
extern char Vtbl_8207BE7C[]; // retail 8207BE7C
extern void sub_8255CF80(void* pThis); // cScriptHost::~cScriptHost

// retail 8213ED90
void* ScriptHostDerivedDeletingDtor_8213ED90(char* pThis, unsigned flags)
{
    *(char**)(pThis + 0x00) = Vtbl_8207BE64;
    *(char**)(pThis + 0x14) = Vtbl_8207BE7C;
    sub_8255CF80(pThis);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

extern void Dtor_82195B98(void* pThis); // retail 82195B98

// retail 821965A8: owner with an embedded script host member at +0x160
void* ScriptHostOwnerDeletingDtor_821965A8(char* pThis, unsigned flags)
{
    char* pHost = pThis + 0x160;
    *(char**)(pHost + 0x00) = Vtbl_8207BE64;
    *(char**)(pHost + 0x14) = Vtbl_8207BE7C;
    sub_8255CF80(pHost);
    Dtor_82195B98(pThis);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

extern void sub_82190328(void* pThis); // retail 82190328

// Inlined member destructor of an embedded script host (vtables then cScriptHost::~cScriptHost).
static inline void DestroyScriptHostMember(char* pHost)
{
    *(char**)(pHost + 0x00) = Vtbl_8207BE64;
    *(char**)(pHost + 0x14) = Vtbl_8207BE7C;
    sub_8255CF80(pHost);
}

// retail 8218B270: owner with four embedded script hosts at +0x180, +0x14C, +0x118, +0xE4
void* ScriptHostOwnerDeletingDtor_8218B270(char* pThis, unsigned flags)
{
    DestroyScriptHostMember(pThis + 0x180);
    DestroyScriptHostMember(pThis + 0x14C);
    DestroyScriptHostMember(pThis + 0x118);
    DestroyScriptHostMember(pThis + 0xE4);
    sub_82190328(pThis);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

extern char Vtbl_8207CAEC[]; // retail 8207CAEC
struct sBufVec { int m_Unknown0; char* m_pBegin; char* m_pEnd; char* m_pCapEnd; };

// retail 82196BF0: non-deleting body; script host member at +0xEC, buffer vector at +0xD0
void ScriptHostOwnerDestroyBody_82196BF0(char* pThis)
{
    *(char**)(pThis + 0x134) = Vtbl_8207CAEC;
    DestroyScriptHostMember(pThis + 0xEC);
    sBufVec* pVec = (sBufVec*)(pThis + 0xD0);
    if (pVec->m_pBegin)
    {
        Fun_Runtime::cMemoryBlock block(pVec->m_pBegin, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pVec->m_pBegin = 0;
    pVec->m_pEnd = 0;
    pVec->m_pCapEnd = 0;
    sub_82190328(pThis);
}

extern char Vtbl_82096B80[]; // retail 82096B80
extern char Vtbl_8207C2F0[]; // retail 8207C2F0
extern char Vtbl_820A805C[]; // retail 820A805C
extern void sub_82335F90(void* pThis);
extern void Dtor_823D8240(void* pThis);
extern void sub_8244D2C0(void* pThis);

// retail 82335EA8
void* ScriptHostDerivedDeletingDtor_82335EA8(char* pThis, unsigned flags)
{
    *(char**)(pThis + 0x00) = Vtbl_82096B80;
    *(char**)(pThis + 0x14) = Vtbl_8207C2F0;
    sub_82335F90(pThis);
    sub_8255CF80(pThis);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

// retail 823DF4D0
void* ScriptHostDerivedDeletingDtor_823DF4D0(char* pThis, unsigned flags)
{
    *(char**)(pThis + 0x00) = Vtbl_820A805C;
    *(char**)(pThis + 0x14) = Vtbl_8207C2F0;
    Dtor_823D8240(pThis + 0x28);
    sub_8244D2C0(pThis + 0x1C);
    sub_8255CF80(pThis);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

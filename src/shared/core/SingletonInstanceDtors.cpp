// Deleting destructors of singleton objects that only clear their global instance pointer (PROVISIONAL names; owners unidentified).
#include "fundamental/Memory.h"

extern char Vtbl_820B3950[];
extern char* g_SingletonInstance_82DE3F28;
extern char Vtbl_820E61E0[];
extern char* g_SingletonInstance_835AA880;
extern char Vtbl_820E64F0[];
extern char* g_SingletonInstance_835AA884;
extern char Vtbl_820E6D1C[];
extern char* g_SingletonInstance_835AA6C4;
extern char Vtbl_820E6E40[];
extern char* g_SingletonInstance_835AA888;
extern char Vtbl_820E6E54[];
extern char* g_SingletonInstance_835AA88C;

// retail 824EBFC0
char* SingletonInstanceDtor_824EBFC0(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820B3950;
    g_SingletonInstance_82DE3F28 = 0;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82693EB0
char* SingletonInstanceDtor_82693EB0(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E61E0;
    g_SingletonInstance_835AA880 = 0;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82693F18
char* SingletonInstanceDtor_82693F18(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E64F0;
    g_SingletonInstance_835AA884 = 0;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 826942A0
char* SingletonInstanceDtor_826942A0(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E6D1C;
    g_SingletonInstance_835AA6C4 = 0;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82694308
char* SingletonInstanceDtor_82694308(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E6E40;
    g_SingletonInstance_835AA888 = 0;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82694370
char* SingletonInstanceDtor_82694370(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E6E54;
    g_SingletonInstance_835AA88C = 0;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

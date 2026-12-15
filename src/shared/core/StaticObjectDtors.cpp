// Atexit destructors for static objects sharing one base destructor (sub_82258B50)
// followed by a buffer release at +0xCC.
#include "fundamental/Memory.h"

extern void sub_82258B50(void* pThis);
extern char g_StaticObj_82E4C0D8[];
extern char g_StaticObj_82E4C1B0[];
extern char g_StaticObj_82E4C288[];
extern char g_StaticObj_82E4C360[];
extern char g_StaticObj_82E4C438[];
extern char g_StaticObj_82E4C510[];
extern char g_StaticObj_82E4C5E8[];
extern char g_StaticObj_82E4C798[];
extern char g_StaticObj_82E4C870[];
extern char g_StaticObj_82E4C948[];
extern char g_StaticObj_82E4CA20[];
extern char g_StaticObj_82E4E820[];

namespace {
inline void ReleaseBuffer_CC(char* pObj)
{
    sub_82258B50(pObj);
    char* pData = *(char**)(pObj + 0xCC);
    if (pData)
    {
        Fun_Runtime::cMemoryBlock block(pData, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
        *(char**)(pObj + 0xCC) = 0;
    }
}
}

void StaticObjDtor_82B561D0()
{
    ReleaseBuffer_CC(g_StaticObj_82E4C0D8);
}

void StaticObjDtor_82B56230()
{
    ReleaseBuffer_CC(g_StaticObj_82E4C1B0);
}

void StaticObjDtor_82B56290()
{
    ReleaseBuffer_CC(g_StaticObj_82E4C288);
}

void StaticObjDtor_82B562F0()
{
    ReleaseBuffer_CC(g_StaticObj_82E4C360);
}

void StaticObjDtor_82B56350()
{
    ReleaseBuffer_CC(g_StaticObj_82E4C438);
}

void StaticObjDtor_82B563B0()
{
    ReleaseBuffer_CC(g_StaticObj_82E4C510);
}

void StaticObjDtor_82B56410()
{
    ReleaseBuffer_CC(g_StaticObj_82E4C5E8);
}

void StaticObjDtor_82B564D0()
{
    ReleaseBuffer_CC(g_StaticObj_82E4C798);
}

void StaticObjDtor_82B56530()
{
    ReleaseBuffer_CC(g_StaticObj_82E4C870);
}

void StaticObjDtor_82B56590()
{
    ReleaseBuffer_CC(g_StaticObj_82E4C948);
}

void StaticObjDtor_82B565F0()
{
    ReleaseBuffer_CC(g_StaticObj_82E4CA20);
}

void StaticObjDtor_82B567F0()
{
    ReleaseBuffer_CC(g_StaticObj_82E4E820);
}

// Free-and-clear of a static heap pointer (PROVISIONAL grouping and names): delete the object (cMemoryBlock + Deallocate
// inlined) and null the pointer.
#include "fundamental/Memory.h"

extern void* g_pStatic_82DE3FBC; // retail 82DE3FBC
extern void* g_pStatic_82BACF74; // retail 82BACF74
extern void* g_pStatic_82BACF90; // retail 82BACF90
extern void* g_pStatic_82C6378C; // retail 82C6378C
extern void* g_pStatic_82C637A8; // retail 82C637A8
extern void* g_pStatic_82C637C4; // retail 82C637C4
extern void* g_pStatic_82C637E0; // retail 82C637E0
extern void* g_pStatic_82C637FC; // retail 82C637FC
extern void* g_pStatic_82C63818; // retail 82C63818
extern void* g_pStatic_82C63834; // retail 82C63834
extern void* g_pStatic_82C63850; // retail 82C63850
extern void* g_pStatic_82C6386C; // retail 82C6386C
extern void* g_pStatic_82C63888; // retail 82C63888

void FreeStatic_82553E18() // retail 82553E18
{
    if (g_pStatic_82DE3FBC)
    {
        Fun_Runtime::cMemoryBlock block(g_pStatic_82DE3FBC, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
        g_pStatic_82DE3FBC = 0;
    }
}

void FreeStatic_82B542E0() // retail 82B542E0
{
    if (g_pStatic_82BACF74)
    {
        Fun_Runtime::cMemoryBlock block(g_pStatic_82BACF74, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        g_pStatic_82BACF74 = 0;
    }
}

void FreeStatic_82B54330() // retail 82B54330
{
    if (g_pStatic_82BACF90)
    {
        Fun_Runtime::cMemoryBlock block(g_pStatic_82BACF90, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        g_pStatic_82BACF90 = 0;
    }
}

void FreeStatic_82B61B80() // retail 82B61B80
{
    if (g_pStatic_82C6378C)
    {
        Fun_Runtime::cMemoryBlock block(g_pStatic_82C6378C, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        g_pStatic_82C6378C = 0;
    }
}

void FreeStatic_82B61BD0() // retail 82B61BD0
{
    if (g_pStatic_82C637A8)
    {
        Fun_Runtime::cMemoryBlock block(g_pStatic_82C637A8, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        g_pStatic_82C637A8 = 0;
    }
}

void FreeStatic_82B61C20() // retail 82B61C20
{
    if (g_pStatic_82C637C4)
    {
        Fun_Runtime::cMemoryBlock block(g_pStatic_82C637C4, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        g_pStatic_82C637C4 = 0;
    }
}

void FreeStatic_82B61C70() // retail 82B61C70
{
    if (g_pStatic_82C637E0)
    {
        Fun_Runtime::cMemoryBlock block(g_pStatic_82C637E0, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        g_pStatic_82C637E0 = 0;
    }
}

void FreeStatic_82B61CC0() // retail 82B61CC0
{
    if (g_pStatic_82C637FC)
    {
        Fun_Runtime::cMemoryBlock block(g_pStatic_82C637FC, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        g_pStatic_82C637FC = 0;
    }
}

void FreeStatic_82B61D10() // retail 82B61D10
{
    if (g_pStatic_82C63818)
    {
        Fun_Runtime::cMemoryBlock block(g_pStatic_82C63818, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        g_pStatic_82C63818 = 0;
    }
}

void FreeStatic_82B61D60() // retail 82B61D60
{
    if (g_pStatic_82C63834)
    {
        Fun_Runtime::cMemoryBlock block(g_pStatic_82C63834, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        g_pStatic_82C63834 = 0;
    }
}

void FreeStatic_82B61DB0() // retail 82B61DB0
{
    if (g_pStatic_82C63850)
    {
        Fun_Runtime::cMemoryBlock block(g_pStatic_82C63850, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        g_pStatic_82C63850 = 0;
    }
}

void FreeStatic_82B61E00() // retail 82B61E00
{
    if (g_pStatic_82C6386C)
    {
        Fun_Runtime::cMemoryBlock block(g_pStatic_82C6386C, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        g_pStatic_82C6386C = 0;
    }
}

void FreeStatic_82B61E50() // retail 82B61E50
{
    if (g_pStatic_82C63888)
    {
        Fun_Runtime::cMemoryBlock block(g_pStatic_82C63888, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        g_pStatic_82C63888 = 0;
    }
}

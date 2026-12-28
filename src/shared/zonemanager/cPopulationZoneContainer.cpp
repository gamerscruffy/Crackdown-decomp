// z:\rtw\depts\prog\libraries\shared\zonemanager\cPopulationZoneContainer.cpp (part: constructor, grid insert/remove, destructor; raw-offset pass, base chain not modelled)
#include <string.h>
#include "zonemanager/cPopulationZoneContainer.h"
#include "fundamental/Memory.h"

extern void sub_8231BB08(void* pBase);               // retail 8231BB08 (Network::cNetRoleObject constructor)
extern void sub_826A2E08(char* pThis);               // retail 826A2E08 (cPopulationZone constructor)
extern char Vtbl_820A1B44[];                         // retail 820A1B44 (base vtable, overwritten below)
extern char Vtbl_820E7F60[];                         // retail 820E7F60
extern char Vtbl_820E7F70[];                         // retail 820E7F70

// retail 826A4650 - PROVISIONAL name: cPopulationZoneContainer constructor; builds 32 zones (+0xCE0, stride 0x820), clears 20 slots (+0x60, 0xA0 each) and numbers the zones.
void* sub_826A4650(char* pThis)
{
    *(char**)pThis = Vtbl_820A1B44;
    sub_8231BB08(pThis + 8);
    *(char**)pThis = Vtbl_820E7F60;
    *(char**)(pThis + 8) = Vtbl_820E7F70;
    char* pZone = pThis + 0xCE0;
    for (int i = 0x1F; i >= 0; --i, pZone += 0x820)
        sub_826A2E08(pZone);
    *(unsigned char*)(pThis + 0x110E0) = 0;
    for (unsigned int i = 0; i < 0x14; i = (i + 1) & 0xFF)
        memset(pThis + 0x60 + i * 0xA0, 0, 0xA0);
    g_pPopulationZoneContainer = (cPopulationZoneContainer*)pThis;
    for (unsigned int i = 0; i < 0x20; i = (i + 1) & 0xFF)
        *(char*)(pThis + 0x14F0 + i * 0x820) = (char)i;
    return pThis;
}

extern void sub_826A3000(char* pZone);               // retail 826A3000 (cPopulationZone destructor)
extern char Vtbl_8208E040[];                         // retail 8208E040

static const char s_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\zonemanager\\cPopulationZoneContainer.cpp";

// Grid cell helpers: 20x20 cells over x -200.., z -4200.. (220 units per cell); clamped to 0..19 (inlined in retail, function statics).
static inline unsigned char GridCellX(float fPos)
{
    static float s_fScaleX = 1.0f / 220.0f;
    float f = (fPos - -200.0f) * s_fScaleX;
    f = f <= 19.0f ? f : 19.0f;
    f = 0.0f <= f ? f : 0.0f;
    return (unsigned char)(__int64)f;
}

static inline unsigned char GridCellZ(float fPos)
{
    static float s_fScaleZ = 1.0f / 220.0f;
    float f = (fPos - -4200.0f) * s_fScaleZ;
    f = f <= 19.0f ? f : 19.0f;
    f = 0.0f <= f ? f : 0.0f;
    return (unsigned char)(__int64)f;
}

// retail 826A4820 - PROVISIONAL name: add a zone pointer to every grid cell its bounds (+0x7F0/+0x7F4 min, +0x800/+0x804 max) overlap.
void cPopulationZoneContainer::sub_826A4820(cPopulationZone* pZone)
{
    char* pThis = (char*)this;
    char* pZ = (char*)pZone;
    unsigned char x0 = GridCellX(*(float*)(pZ + 0x7F0));
    unsigned char z0 = GridCellZ(*(float*)(pZ + 0x7F4));
    unsigned char x1 = GridCellX(*(float*)(pZ + 0x800));
    unsigned char z1 = GridCellZ(*(float*)(pZ + 0x804));
    for (unsigned char x = x0; x <= x1; x = (x + 1) & 0xFF)
    {
        for (unsigned char z = z0; z <= z1; z = (z + 1) & 0xFF)
        {
            char* pCell = pThis + (x * 0x14 + z + 0xC) * 8;
            void* pArray;
            if (*(unsigned char*)(pCell + 4) == 0)
                pArray = Fun_Runtime::FunMalloc(4, 0, (eMemType)3, false, Fun_Runtime::eMemCtorType_None, s_File, 0x8B);
            else
                pArray = Fun_Runtime::FunRealloc(*(void**)pCell, (*(unsigned char*)(pCell + 4) + 1) * 4, 0,
                                                 Fun_Runtime::eMemCtorType_None, s_File, 0x8D);
            *(void**)pCell = pArray;
            ((cPopulationZone**)pArray)[*(unsigned char*)(pCell + 4)] = pZone;
            ++*(unsigned char*)(pCell + 4);
        }
    }
}

// retail 826A4B58 - PROVISIONAL name: remove a zone pointer from every grid cell its bounds overlap (swap with last, shrink or free).
void cPopulationZoneContainer::sub_826A4B58(cPopulationZone* pZone)
{
    char* pThis = (char*)this;
    char* pZ = (char*)pZone;
    unsigned char x0 = GridCellX(*(float*)(pZ + 0x7F0));
    unsigned char z0 = GridCellZ(*(float*)(pZ + 0x7F4));
    unsigned char x1 = GridCellX(*(float*)(pZ + 0x800));
    unsigned char z1 = GridCellZ(*(float*)(pZ + 0x804));
    for (unsigned char x = x0; x <= x1; x = (x + 1) & 0xFF)
    {
        for (unsigned char z = z0; z <= z1; z = (z + 1) & 0xFF)
        {
            char* pCell = pThis + (x * 0x14 + z + 0xC) * 8;
            cPopulationZone** pArr = *(cPopulationZone***)pCell;
            cPopulationZone** pEnd = pArr + *(unsigned char*)(pCell + 4);
            for (; pArr != pEnd; ++pArr)
            {
                if (*pArr == pZone)
                {
                    unsigned char nLast = (unsigned char)(*(unsigned char*)(pCell + 4) - 1);
                    *(unsigned char*)(pCell + 4) = nLast;
                    *pArr = (*(cPopulationZone***)pCell)[nLast];
                    if (*(unsigned char*)(pCell + 4) == 0)
                    {
                        if (*(void**)pCell != 0)
                        {
                            Fun_Runtime::cMemoryBlock block(*(void**)pCell, Fun_Runtime::eMemCtorType_None);
                            block.Deallocate();
                            *(void**)pCell = 0;
                        }
                    }
                    else
                    {
                        *(void**)pCell = Fun_Runtime::FunRealloc(*(void**)pCell, *(unsigned char*)(pCell + 4) * 4, 0,
                                                                 Fun_Runtime::eMemCtorType_None, s_File, 0xBB);
                    }
                }
            }
        }
    }
}

// retail 826A4738 - PROVISIONAL name: cPopulationZoneContainer scalar deleting destructor (removes zones from the grid, destroys the 32 zones).
void* sub_826A4738(char* pThis, unsigned int nFlags)
{
    *(char**)pThis = Vtbl_820E7F60;
    unsigned char nZones = *(unsigned char*)(pThis + 0x110E0);
    *(char**)(pThis + 8) = Vtbl_820E7F70;
    if (nZones != 0)
    {
        for (int i = 0; i < (int)*(unsigned char*)(pThis + 0x110E0); ++i)
            ((cPopulationZoneContainer*)pThis)->sub_826A4B58((cPopulationZone*)(pThis + 0xCE0 + i * 0x820));
    }
    g_pPopulationZoneContainer = 0;
    char* pZone = pThis + 0x110E0;
    for (int i = 0x1F; i >= 0; --i)
    {
        pZone -= 0x820;
        sub_826A3000(pZone);
    }
    *(char**)(pThis + 8) = Vtbl_8208E040;
    *(char**)pThis = Vtbl_820A1B44;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

// ---- adjustor thunks in secondary vtables (PROVISIONAL names): adjust this, tail-call ----

// retail 826A5A18
void* cPopulationZoneContainer_Thunk_826A5A18(char* pThis, unsigned int nFlags)
{
    return sub_826A4738(pThis - 8, nFlags);
}

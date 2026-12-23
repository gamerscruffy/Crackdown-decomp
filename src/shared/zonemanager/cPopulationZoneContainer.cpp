// z:\rtw\depts\prog\libraries\shared\zonemanager\cPopulationZoneContainer.cpp (part: constructor; raw-offset pass, base chain not modelled)
#include <string.h>
#include "zonemanager/cPopulationZoneContainer.h"

extern void sub_8231BB08(void* pBase);               // retail 8231BB08 (Network::cNetRoleObject constructor)
extern void sub_826A2E08(void* pZone);               // retail 826A2E08 (cPopulationZone constructor)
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

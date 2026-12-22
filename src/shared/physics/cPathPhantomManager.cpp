// z:\rtw\depts\prog\libraries\shared\physics\cPathPhantomManager.cpp (raw-offset pass; class layout not modelled)
#include "fundamental/Memory.h"

extern void* sub_824E8FF8(void* pThis); // cVehicleTrainer.cpp: constructor of the 0x2B0 byte object

// retail 824F0610: PROVISIONAL name; resets the manager (unlinks it from its list) and allocates its path phantom object
void cPathPhantomManager_Reset_824F0610(int* pThis)
{
    pThis[0] = -1;
    if (pThis[5] != 0)
    {
        *(int*)(pThis[4] + 4) = pThis[3];
        *(int*)(pThis[3] + 8) = pThis[4];
    }
    pThis[5] = 0;
    char* pObj = new ((eMemType)5, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cPathPhantomManager.cpp", 0x27) char[0x2B0];
    if (pObj == 0)
    {
        pThis[1] = 0;
        return;
    }
    pThis[1] = (int)sub_824E8FF8(pObj);
}

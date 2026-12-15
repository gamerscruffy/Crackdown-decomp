#include "physics/cVehicleController.h"

// retail 82597E98
void SetVehicleControllerMode(void* pController, int nMode)
{
    char* p = (char*)pController;
    if (*(int*)(p + 0x8DC) != nMode)
    {
        switch (nMode)
        {
        case 0:
            *(int*)(p + 0x8DC) = nMode;
            *(int*)(p + 0x8E0) = 0;
            return;
        case 2:
            *(int*)(p + 0x8DC) = nMode;
            *(int*)(p + 0x8E0) = 2;
            return;
        case 4:
            *(int*)(p + 0x8DC) = nMode;
            *(int*)(p + 0x8E0) = 3;
            return;
        case 1:
        case 3:
            *(int*)(p + 0x8E0) = 1;
            *(int*)(p + 0x78C) = -1;
            *(char*)(p + 0x7A8) = 0;
            break;
        }
    }
    *(int*)(p + 0x8DC) = nMode;
}

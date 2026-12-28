// Havok hkVehicleDefaultAerodynamics (static library). The class name is in retail's Havok class strings; the vtable is installed
// by cWheelGroup's component set-up and matched to the class by behaviour. PROVISIONAL: slot names, layouts.
extern "C" double fabs(double);

// retail 829F01A0 (vtable 820B5864 slot 3): drag force at the given speed
float hkVehicleDefaultAerodynamics_Slot3_829F01A0(const char* pThis, float fSpeed)
{
    const float* p = (const float*)pThis;
    return (float)fabs(fSpeed) * p[4] * p[3] * p[2] * fSpeed * -0.5f;
}

// retail 829F0118 (slot 4): lift force at the given speed
float hkVehicleDefaultAerodynamics_Slot4_829F0118(const char* pThis, float fSpeed)
{
    const float* p = (const float*)pThis;
    return p[5] * p[3] * p[2] * fSpeed * fSpeed * 0.5f;
}

// retail 829EFF88 (slot 9): statistics gathering.
void hkVehicleDefaultAerodynamics_Slot9_829EFF88(char* pThis, void* pCollector)
{
    (*(void (***)(void*, int, int, void*))pCollector)[0](pCollector, 0, 1, pThis);
    int nCapAndFlags = *(int*)(pThis + 0x90);
    if (!(nCapAndFlags & 0x80000000))
        (*(void (***)(void*, const char*, int, void*, int, int))pCollector)[1](
            pCollector, "WheelParams", 1, *(void**)(pThis + 0x88), *(int*)(pThis + 0x8C) * 0x24, (nCapAndFlags & 0x3FFFFFFF) * 0x24);
    (*(void (***)(void*))pCollector)[5](pCollector);
}

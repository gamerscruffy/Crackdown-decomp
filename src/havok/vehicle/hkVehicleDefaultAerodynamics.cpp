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

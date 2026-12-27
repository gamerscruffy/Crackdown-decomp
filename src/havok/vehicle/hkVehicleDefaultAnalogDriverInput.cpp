// Havok hkVehicleDefaultAnalogDriverInput (static library). The class name is in retail's Havok class strings; the vtable is installed
// by cWheelGroup's component set-up and matched to the class by behaviour. PROVISIONAL: slot names, layouts.
#define VT(p, off) ((*(void***)(p))[(off) / 4])

struct sHkDriverInputOutput
{
    float m_fUnknown00;
    float m_fUnknown04;
    float m_fUnknown08;
    char  m_nUnknown0C;
    bool  m_bUnknown0D;
};

// retail 829F03F8 (vtable 820B58AC slot 3): the stick value as a positive pedal when it is negative
float hkVehicleDefaultAnalogDriverInput_Slot3_829F03F8(const char* pThis, float fDeltaTime, const char* pInfo, const char* pStatus)
{
    float f;
    if (*(const signed char*)(pInfo + 0xD0) != 0 && *(const signed char*)(pThis + 0x14) != 0)
        f = -*(const float*)(pStatus + 0xC);
    else
        f = *(const float*)(pStatus + 0xC);
    if (f > 0.0f)
        return 0.0f;
    return f * -1.0f;
}

// retail 829F0588 (slot 4)
float hkVehicleDefaultAnalogDriverInput_Slot4_829F0588(const char* pThis, float fDeltaTime, const char* pInfo, const char* pStatus)
{
    float f;
    if (*(const signed char*)(pInfo + 0xD0) != 0 && *(const signed char*)(pThis + 0x14) != 0)
        f = -*(const float*)(pStatus + 0xC);
    else
        f = *(const float*)(pStatus + 0xC);
    if (f < 0.0f)
        f = 0.0f;
    return f;
}

// retail 829F0460 (slot 2): the update
void hkVehicleDefaultAnalogDriverInput_Slot2_829F0460(void* pThis, float fDeltaTime, const char* pInfo, const char* pStatus,
                                                      sHkDriverInputOutput* pOut)
{
    typedef float (*tValue)(void*, float, const char*, const char*, sHkDriverInputOutput*);
    pOut->m_fUnknown00 = ((tValue)VT(pThis, 0xC))(pThis, fDeltaTime, pInfo, pStatus, pOut);
    pOut->m_fUnknown04 = ((tValue)VT(pThis, 0x10))(pThis, fDeltaTime, pInfo, pStatus, pOut);
    pOut->m_fUnknown08 = ((tValue)VT(pThis, 0x18))(pThis, fDeltaTime, pInfo, pStatus, pOut);
    pOut->m_nUnknown0C = pStatus[0x10];
    bool bReverse;
    typedef bool* (*tReverse)(bool*, void*, float, const char*, const char*, sHkDriverInputOutput*);
    pOut->m_bUnknown0D = *((tReverse)VT(pThis, 0x14))(&bReverse, pThis, fDeltaTime, pInfo, pStatus, pOut);
}

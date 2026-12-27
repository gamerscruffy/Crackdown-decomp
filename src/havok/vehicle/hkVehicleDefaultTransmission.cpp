// Havok hkVehicleDefaultTransmission (static library). The class name is in retail's Havok class strings; the vtable is installed
// by cWheelGroup's component set-up and matched to the class by behaviour. PROVISIONAL: slot names, layouts.
#include <stddef.h>

#define VT(p, off) ((*(void***)(p))[(off) / 4])

// retail 829F1150 (vtable 820B57FC slot 5): returns an hkBool through pResult
bool* hkVehicleDefaultTransmission_Slot5_829F1150(bool* pResult, const void* pThis, const char* pInfo, const char* pStatus)
{
    bool b = false;
    if (*(const signed char*)(pInfo + 0xB4) != 0)
        b = *(const signed char*)(pStatus + 0xE) <= 0;
    *pResult = b;
    return pResult;
}

// retail 829F1188 (slot 7): ratio of the current gear
float hkVehicleDefaultTransmission_Slot7_829F1188(const char* pThis, int nUnused, const char* pStatus)
{
    float fRatio;
    if (*(const signed char*)(pStatus + 0xD) != 0)
        fRatio = -*(const float*)(pThis + 0x18);
    else
        fRatio = (*(const float* const*)(pThis + 0x1C))[*(const signed char*)(pStatus + 0xE)];
    return *(const float*)(pThis + 0x10) * fRatio;
}

// retail 829F10E8 (slot 3)
float hkVehicleDefaultTransmission_Slot3_829F10E8(void* pThis, const char* pInfo, const char* pStatus)
{
    if (*(const signed char*)(pStatus + 0xF) != 0)
        return 0.0f;
    float fScale = *(const float*)(pInfo + 0xB8);
    typedef float (*tRatio)(void*, const char*, const char*);
    return ((tRatio)VT(pThis, 0x1C))(pThis, pInfo, pStatus) * fScale;
}

// retail 829F12C0 (slot 4)
float hkVehicleDefaultTransmission_Slot4_829F12C0(void* pThis, const char* pInfo, const char* pStatus)
{
    float fSum = 0.0f;
    int nWheels = *(const signed char*)(*(const char* const*)(pInfo + 0x1C) + 0x20);
    const float* pRatios = *(const float* const*)((const char*)pThis + 0x28);
    const char* pWheel = *(const char* const*)(pInfo + 0x4C) + 0xA0;
    for (int i = 0; i < nWheels; i++)
        fSum += *(const float*)(pWheel + i * 0xC0) * 9.549296379089355f * pRatios[i];
    typedef float (*tRatio)(void*, const char*, const char*);
    return ((tRatio)VT(pThis, 0x1C))(pThis, pInfo, pStatus) * fSum;
}

struct sHkTransmissionOutput
{
    float  m_fUnknown00;
    float  m_fUnknown04;
    float* m_pWheels08;
    char   m_nUnknown0C;
    bool   m_bUnknown0D;
};

// retail 829F11D0 (slot 2): the update
void hkVehicleDefaultTransmission_Slot2_829F11D0(void* pThis, float fDeltaTime, const char* pInfo, sHkTransmissionOutput* pOut)
{
    bool bReverse;
    typedef bool* (*tIsReverse)(bool*, void*, const char*, sHkTransmissionOutput*);
    pOut->m_bUnknown0D = *((tIsReverse)VT(pThis, 0x14))(&bReverse, pThis, pInfo, pOut);
    typedef float (*tValue)(void*, const char*, sHkTransmissionOutput*);
    pOut->m_fUnknown04 = ((tValue)VT(pThis, 0xC))(pThis, pInfo, pOut);
    pOut->m_fUnknown00 = ((tValue)VT(pThis, 0x10))(pThis, pInfo, pOut);
    for (int i = 0; i < *(const int*)((char*)pThis + 0x2C); i++)
        pOut->m_pWheels08[i] = (*(const float* const*)((char*)pThis + 0x28))[i] * pOut->m_fUnknown04;
    typedef void (*tGear)(void*, float, const char*, sHkTransmissionOutput*);
    ((tGear)VT(pThis, 0x18))(pThis, fDeltaTime, pInfo, pOut);
}

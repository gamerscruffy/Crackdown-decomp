// Havok hkVehicleDefaultSuspension (static library). The class name is in retail's Havok class strings; the vtable is installed
// by cWheelGroup's component set-up and matched to the class by behaviour. PROVISIONAL: slot names, layouts.
extern float sub_82988A48(void* pMotion); // retail 82988A48 (mass of the chassis)

// retail 829F0FE8 (vtable 820B581C slot 5): spring and damper force of every wheel
void hkVehicleDefaultSuspension_Slot5_829F0FE8(const char* pThis, float fDeltaTime, const char* pInstance,
                                               const char* pWheelInfo, float* pForceOut)
{
    float fMass = sub_82988A48(*(void**)(*(const char* const*)(pInstance + 0x44) + 0x50));
    const char* pData = *(const char* const*)(pInstance + 0x1C);
    for (int i = 0; i < *(const signed char*)(pData + 0x20); i++)
    {
        const char* pWheel = pWheelInfo + i * 0x40;
        if (*(const int*)(pWheel + 0x24) != 0)
        {
            const char* pSpring = *(const char* const*)(pThis + 8) + i * 0x30;
            const float* pStrength = (const float*)(*(const char* const*)(pThis + 0x14) + i * 0xC);
            float fLength = *(const float*)(pWheel + 0x2C);
            float fClosing = *(const float*)(pWheel + 0x30);
            float fScale = *(const float*)(pWheel + 0x34);
            float fSpring = (*(const float*)(pSpring + 0x20) - fLength) * fScale * pStrength[0];
            float fDamping = fClosing < 0.0f ? pStrength[1] : pStrength[2];
            pForceOut[i] = (fSpring - fDamping * fClosing) * fMass;
        }
        else
            pForceOut[i] = 0.0f;
    }
}

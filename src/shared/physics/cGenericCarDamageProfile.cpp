// z:\rtw\depts\prog\libraries\shared\physics\cGenericCarDamageProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cGenericCarDamageProfile.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"

// retail 82B2B6C8: static initialiser registering the class with the RWS class factory (object 8309E1D7).
RWS_REGISTERCLASS(cGenericCarDamageProfile, 0x5C);

extern float g_f82072008; // retail 82072008
extern void sub_8213BFF8(void* pThis, int bBuilt, int nNewSize); // retail 8213BFF8 (std::string::_Tidy)
class cGenericCarDamageProfile;
extern cGenericCarDamageProfile* g_pGenericCarDamageProfile; // retail 82DE3F20 (PROVISIONAL name)
// Retail vtable 820B3594; the class's own virtuals are not decompiled, so one stands in to give it a vtable.
struct sHandler_824B2460 : public RWS::CAttributeHandler
{
    int m_n18, m_n1c;
    char m_Str20[0x1c]; // std::string
    char m_Str3c[0x1c]; // std::string
    float m_f58;
    virtual void Virtual_08() {}
    __forceinline sHandler_824B2460() : m_n18(0), m_n1c(0)
    {
        sub_8213BFF8(m_Str20, 0, 0);
        sub_8213BFF8(m_Str3c, 0, 0);
        m_f58 = g_f82072008;
        g_pGenericCarDamageProfile = (cGenericCarDamageProfile*)this;
    }
};
RWS::CAttributeHandler* cGenericCarDamageProfile::MakeNew(const RWS::CAttributePacket& attr) // retail 824B2460
{
    return new((eMemType)0x10, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cGenericCarDamageProfile.h", 0x25) sHandler_824B2460;
}

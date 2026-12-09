// z:\rtw\depts\prog\libraries\shared\explosionmanager\cExplosionLevelInfo.cpp (part: only MakeNew so far)
#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "rws/attributes.h"

namespace ExplosionManager
{
class cExplosionLevelInfo
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82371B08
};
} // namespace ExplosionManager

extern char Vtbl_8209DE70[]; // retail 8209DE70
extern float g_af820722DC[]; // retail 820722DC: [-4] 1.0f, [-1644] 5.0f, [364] 10.0f, [0] 0.0f
extern float g_af82C3E364[]; // retail 82C3E364: [0] read as int (0), [4] 0.0f
// Retail vtable 8209DE70; the class's own virtuals are not decompiled here, so one stands in to give it a vtable.
struct sHandler_82371B08 : public RWS::CAttributeHandler
{
    int m_n18;
    float m_f1c, m_f20, m_f24, m_f28, m_f2c, m_f30, m_f34, m_f38;
    int m_n3c;
    float m_f40, m_f44, m_f48, m_f4c, m_f50;
    int m_n54;
    char m_Pad58[8];
    virtual void Virtual_08() {}
    __forceinline sHandler_82371B08()
    {
        float one = g_af820722DC[-4];
        float five = g_af820722DC[-1644];
        float ten = g_af820722DC[364];
        float zero = g_af820722DC[0];
        m_n18 = 0;
        m_f1c = one;
        m_f20 = one;
        m_f24 = five;
        m_f28 = g_af82C3E364[4];
        m_f2c = g_af82C3E364[4];
        m_f30 = g_af82C3E364[4];
        m_f34 = ten;
        m_f38 = five;
        m_n3c = *(int*)&g_af82C3E364[0];
        m_f40 = zero;
        m_f44 = zero;
        m_f48 = zero;
        m_f50 = g_af82C3E364[4];
        m_n54 = -1;
    }
};
RWS::CAttributeHandler* ExplosionManager::cExplosionLevelInfo::MakeNew(const RWS::CAttributePacket& attr) // retail 82371B08
{
    return new((eMemType)0x10, "z:\rtw\depts\prog\libraries\shared\explosionmanager\cExplosionLevelInfo.h", 0x44) sHandler_82371B08;
}

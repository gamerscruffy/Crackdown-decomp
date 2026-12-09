// z:\rtw\depts\prog\libraries\shared\character\cGameDamageProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "character/characterconsts.h" // header statics: this TU's initialiser run includes them
#include "cGameDamageProfile.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"

// retail 82B151E8: static initialiser registering the class with the RWS class factory (object 82E52AB0).
RWS_REGISTERCLASS(cGameDamageProfile, 0x88);

extern char Glob_820722DC[]; // retail 820722DC (float)
extern char Vtbl_8208B86C[]; // retail 8208B86C
extern char Vtbl_8208B838[]; // retail 8208B838
extern void sub_8231BB08(void* pThis); // retail 8231BB08
// Retail vtable 8208B838; the class's own virtuals are not decompiled, so one stands in to give it a vtable.
struct sHandler_82298D38 : public RWS::CAttributeHandler
{
    char m_Sub18[0x70 - 0x18]; // secondary base at +0x18, vtable 8208B86C, constructed by 8231BB08
    float m_f70, m_f74, m_f78, m_f7c;
    char m_b80;
    int m_n84;
    virtual void Virtual_08() {}
    __forceinline sHandler_82298D38() : m_b80(0), m_n84(0)
    {
        sub_8231BB08(m_Sub18);
        m_f70 = m_f74 = m_f78 = m_f7c = *(float*)Glob_820722DC;
        *(int*)m_Sub18 = (int)Vtbl_8208B86C;
    }
};
RWS::CAttributeHandler* cGameDamageProfile::MakeNew(const RWS::CAttributePacket& attr) // retail 82298D38
{
    return new((eMemType)0x10, "z:\\rtw\\depts\\prog\\libraries\\shared\\character\\cGameDamageProfile.h", 0x1b) sHandler_82298D38;
}

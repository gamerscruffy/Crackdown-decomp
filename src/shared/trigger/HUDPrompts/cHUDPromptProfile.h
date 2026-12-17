// z:\rtw\depts\prog\libraries\shared\trigger\hudprompts\cHUDPromptProfile.h (part)
// An RWS attribute handler with no members of its own: retail's MakeNew (82587A40) allocates 0x18 bytes, the size of
// CAttributeHandler, and stores the vtable 820D31C8 after the base's zeroing. Vtable slots: dtor 825D4E18 (the base's),
// HandleAttributes 825896E0, the base's slots 0x08..0x20, +0x24 82A25DD0 (returns 1 where the base's returns 0; CD2 calls it
// HandleDataInNewDesignBuild, our base models it as Virtual_24), +0x28 the base's, RetClassName 82587AB8.
#ifndef CHUDPROMPTPROFILE_H
#define CHUDPROMPTPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"
#include <map>

// PROVISIONAL names: the per-prompt settings HandleAttributes writes. A std::map at retail 830CCA9C keyed by prompt id,
// with an 8 byte mapped value (operator[] is 8258E368); what the two words mean is unknown.
struct sHUDPromptSetting
{
    int m_nValue0; // 0x00
    int m_nValue1; // 0x04
};
extern std::map<int, sHUDPromptSetting> g_mHUDPromptSettings; // retail 830CCA9C
extern unsigned int g_n82DE409C;
extern unsigned short g_n82DE40A0;
extern unsigned short g_n82DE40A4;

class cHUDPromptProfile : public RWS::CAttributeHandler
{
public:
    // retail 82587A40 (defined in the header: the allocation names this header, line 25)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 25) cHUDPromptProfile();
    }

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 825896E0
    // +0x28: the base's 827B76E8 (returns 0); our CAttributeHandler models ten slots only (see cMovableLight.h).
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const { return "cHUDPromptProfile"; } // +0x2C, retail 82587AB8 (no .pdata); CD2's name
};

#endif // CHUDPROMPTPROFILE_H

// z:\rtw\depts\prog\libraries\shared\audiologic\Logic\cAudioBaseProfile.h (part)
#ifndef CAUDIOBASEPROFILE_H
#define CAUDIOBASEPROFILE_H

#include "rws/classfactory.h"

namespace Fun_Runtime { class cClass; }

class cAudioBaseProfile
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82263230
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 8226F648 (non-virtual here: the base chain is unmodelled)
    // retail 8226F3A8. Builds the class descriptor on first use: class ID 2800, size 0x60.
    static Fun_Runtime::cClass* StaticCreateClass();
    // retail 8226F7A0 PROVISIONAL name: the empty name means no profile; otherwise sends the named "return cAudioBaseProfile*" message.
    // `this` is ignored: every caller (other profile classes) passes its own.
    cAudioBaseProfile* RequestProfile(const char* pName);
};

#endif // CAUDIOBASEPROFILE_H

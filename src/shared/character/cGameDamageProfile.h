// z:\rtw\depts\prog\libraries\shared\character\cGameDamageProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CGAMEDAMAGEPROFILE_H
#define CGAMEDAMAGEPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "network/cNetRoleObject.h"

class cGameDamageProfile;

// PROVISIONAL names: only HandleAttributes' registration is known (retail 823160C0 appends at +0x58, counts at +0x70).
struct cGameDamageProfileList
{
    char m_Unknown00[0x58];
    cGameDamageProfile* m_apProfiles[6]; // +0x58
    unsigned char m_nNumProfiles;        // +0x70
};
extern bool g_bRegisterGameDamageProfiles;              // 82DE4511
extern cGameDamageProfileList* g_pGameDamageProfileList; // 82DE259C

// Layout from retail's inlined constructor: the net role base at +0x18, size 0x88. The class's own virtuals are
// not decompiled, so one stands in to give it a vtable (retail 8208B838).
class cGameDamageProfile : public RWS::CAttributeHandler, public Network::cNetRoleObject
{
public:
    const char* RetName() const; // retail 82298DE8 (non-virtual here: the base chain is unmodelled)
    cGameDamageProfile();

    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82298D38

    virtual void Virtual_08() {}
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 823160C0

    // Member names PROVISIONAL.
    float m_fUnknown70, m_fUnknown74, m_fUnknown78, m_fUnknown7C; // +0x70
    bool m_bUnknown80;                                            // +0x80
    int m_nUnknown84;                                             // +0x84
};

#endif // CGAMEDAMAGEPROFILE_H

// z:\rtw\depts\prog\libraries\shared\animation\canimationprofile.h (part)
// The profile keeps maps from animation id to the tuning values read from the packet; the cProfileData* parser
// objects (cCommonAnimProfile.h) fill them. Members at 0x18..0x28 and from 0x40 (object is 0x5C) are unmodelled.
#ifndef CANIMATIONPROFILE_H
#define CANIMATIONPROFILE_H

#include <map>

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/cClass.h"

// retail 82BADF4C PROVISIONAL name: the defaults a new entry takes (float at +0x14, byte at +0x00).
struct sProfileDefaults
{
    unsigned char m_nType; // 0x00
    char m_Unknown01[0x10 - 0x01];
    float m_fBlend;        // 0x10: blend time the animation actions pass (PROVISIONAL name)
    float m_fScale;        // 0x14
};
extern sProfileDefaults g_ProfileDefaults;

// Map value (PROVISIONAL names): the default constructor is inlined into the map's operator[] (retail 82248B30).
struct sProfileDataEntry
{
    sProfileDataEntry()
        : m_nUnknown00(-1),
          m_nScale((unsigned short)(unsigned int)(g_ProfileDefaults.m_fScale * 100.0f)),
          m_nType(g_ProfileDefaults.m_nType),
          m_nFlag(0)
    {
    }

    union
    {
        int m_nUnknown00; // 0x00: -1 by default
        float m_fValue;   // some handlers store the raw attribute float here
    };
    unsigned short m_nScale;   // 0x04: percentage (value * 100)
    unsigned char m_nType;     // 0x06
    unsigned char m_nFlag;     // 0x07
};

// PROVISIONAL name: the loaded animation and its event table.
struct sAnimResource
{
    void* m_pAnim;            // 0x00
    unsigned int m_aEvents[2]; // 0x04
};

class cAnimationProfile : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 82213AB8 (non-virtual here: the base chain is unmodelled)
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 82213E88
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82213A50
    // retail 82213B30. Builds the class descriptor on first use: class ID 1515, size 0x5C.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 822139D0 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 822139E0 (non-virtual here)

    bool Unknown82214CD0(const char* pType) const; // vtable 82084A2C slot 4, retail 82214CD0 PROVISIONAL name (non-virtual here: base slot unmodelled): true for the anim-event chunk names
    void LoadAnimations(const RWS::CAttributePacket& attr); // PROVISIONAL name, retail 82214238
    cAnimationProfile* RequestProfile(const char* pName); // retail 822202D8 PROVISIONAL name: sends the named "return cAnimationProfile*" message

    // PROVISIONAL names: store value * 100 in one entry of one map.
    // noinline: retail calls these from the handlers (Transformation has its own inlined copy of the store).
    __declspec(noinline) void SetValue(int nSet, unsigned int nAnim, int nValue);          // retail 82214A30 (raw word)
    __declspec(noinline) void SetFlag(int nSet, unsigned int nAnim, unsigned char nFlag); // retail 82214B50
    __declspec(noinline) void SetScale(int nSet, unsigned int nAnim, float fValue); // retail 82214A80
    __declspec(noinline) void SetType(int nSet, unsigned int nAnim, float fValue);  // retail 82214AE8

    char m_Unknown18[0x28 - 0x18];
    std::map<int, sProfileDataEntry> m_aEntries[2]; // 0x28 (the handlers use indices 0 and 1)
    std::map<int, sAnimResource> m_aAnims[2];      // 0x40
};

// PROVISIONAL name: base of the cProfileData* attribute parsers (vtable retail 820E69FC; both slots pure). Its constructor
// (retail 82213AC8) seeds entry 0 of both entry maps with 0x3E9.
class cProfileData
{
public:
    cProfileData(cAnimationProfile& profile); // retail 82213AC8
    virtual void Unknown00() = 0;
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr) = 0;
};

#endif // CANIMATIONPROFILE_H

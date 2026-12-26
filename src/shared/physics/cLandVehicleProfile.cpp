// z:\rtw\depts\prog\libraries\shared\physics\cLandVehicleProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cLandVehicleProfile.h"
#include "physics/vehiclepartnames.h"
#include "fundamental/Vector.h"
#include <string>
#include "rws/message.h"
#include <math.h>

// retail 824804A8 (no .pdata)
const char* cLandVehicleProfile::RetName() const
{
    return "cLandVehicleProfile";
}

// retail 82B2B588: static initialiser registering the class with the RWS class factory (object 8309E1CF).
RWS_REGISTERCLASS(cLandVehicleProfile, 0x930);

extern void sub_824AA9D0(void* pThis); // retail 824AA9D0 (member ctor at +0x360)
extern int Linear_824B08B0(int pThis, int pAttr); // retail 824B08B0 (base ctor)
extern char Vtbl_820B5928[]; // retail 820B5928
extern char Vtbl_820B5A38[]; // retail 820B5A38
extern char Vtbl_820B5A50[]; // retail 820B5A50
extern char Vtbl_820A15F4[]; // retail 820A15F4
extern char Vtbl_820B5A68[]; // retail 820B5A68
struct sDefaults_82C626B0 // PROVISIONAL name
{
    int m_Unknown0[4];
    float f;                 // +0x10
    float m_fUnknown14;      // +0x14
};
extern sDefaults_82C626B0 g_Defaults82C626B0; // retail 82C626B0

// retail 824ABFE8
cLandVehicleProfile::cLandVehicleProfile(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    sub_824AA9D0(p + 0x360);
    Linear_824B08B0((int)this, (int)&attr);
    *(char**)p = Vtbl_820B5928;
    *(char**)(p + 0x18) = Vtbl_820B5A38;
    *(char**)(p + 0x20) = Vtbl_820B5A50;
    *(char**)(p + 0x34) = Vtbl_820A15F4;
    *(char**)(p + 0x40) = Vtbl_820B5A68;
    *(float*)(p + 0x924) = g_Defaults82C626B0.f;
    *(float*)(p + 0x920) = g_Defaults82C626B0.f;
    *(int*)(p + 0x81C) = 0;
    *(char*)(p + 0x570) = 0;
    *(char**)(p + 0x818) = p + 0x100;
}

// The base class's handler (defined with cRigidBodyProfile).
struct cRigidBodyProfile
{
    void HandleAttributes(const RWS::CAttributePacket& attr);
};

// Attribute groups, split out of the handler by type ID range (no names evidenced).
extern void sub_824AC930(void* pThis, int nType, RWS::CAttributeCursor& cursor); // retail 824AC930
extern void sub_824AD598(void* pThis, int nType, RWS::CAttributeCursor& cursor); // retail 824AD598
struct sWheelVec
{
    float x, y, z, w;
};
extern float g_f82070470;  // retail 82070470
extern float g_f820709C8;  // retail 820709C8
struct sWheelSetup // PROVISIONAL name, stride 0x24
{
    float m_fUnknown00;
    float m_fUnknown04;
    float m_fUnknown08;
    float m_fUnknown0C;
    float m_fUnknown10;
    float m_fUnknown14;
    int m_Unknown18[2];
    bool m_bUnknown20;
};
extern float g_f8207288C;  // retail 8207288C
extern float g_f820EDA24;  // retail 820EDA24
extern float g_f820708BC;  // retail 820708BC
extern float g_f82070E6C;  // retail 82070E6C
extern float g_f820709D0;  // retail 820709D0
extern float g_f83098890;  // retail 83098890
extern float g_f82071E88;  // retail 82071E88
extern float g_f820ED7E0;  // retail 820ED7E0
extern float g_f8206F394;  // retail 8206F394
extern double g_d820EE0D8;  // retail 820EE0D8

// Stand-ins for the engine at +0x360.
struct sGearbox824AAF88 // PROVISIONAL name
{
    char m_Unknown00[0x124];
    float m_fUnknown124;
    char m_Unknown128[8];
    const float* m_pfGearRatios; // +0x130
};
extern bool sub_824AB2E8(void* pEngine, unsigned char nWheel);             // retail 824AB2E8
// Havok's hkArray layout: capacity keeps two flag bits.
struct sHkFloatArray
{
    float* m_pData;
    int m_nSize;
    int m_nCapacityAndFlags;
};
extern void sub_8294EAC8(void* pArray, int nCapacity, int nElementSize); // retail 8294EAC8 (hkArray grow)

struct sWheelBrake // PROVISIONAL name
{
    float m_fMaxTorque;
    float m_fMinPedalInputToBlock;
    bool m_bHandbrake;
};
extern sGearbox824AAF88* sub_824AAF88(void* pEngine, int nUnknown);        // retail 824AAF88

extern float g_f830987F4;  // retail 830987F4
extern float g_f83098888;  // retail 83098888
extern float g_f82BA9090;  // retail 82BA9090
extern float g_f82BA7124;  // retail 82BA7124
extern float g_f820ED564;  // retail 820ED564
extern float g_f820ED568;  // retail 820ED568
extern float g_f820ED570;  // retail 820ED570
extern float g_f820ED574;  // retail 820ED574
extern float g_f820EE108;  // retail 820EE108
extern float g_f820709BC;  // retail 820709BC

extern float g_f820722D0;  // retail 820722D0
extern float g_f82070478;  // retail 82070478
extern float g_f8206F5A4;  // retail 8206F5A4
extern float g_f82071E8C;  // retail 82071E8C
extern float g_f82072F40;  // retail 82072F40

#define FIELD(type, offset) (*reinterpret_cast<type*>(p + (offset)))

// retail 824AC390
void cLandVehicleProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    char* p = reinterpret_cast<char*>(this);
    reinterpret_cast<cRigidBodyProfile*>(this)->cRigidBodyProfile::HandleAttributes(attr);

    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cLandVehicleProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        const int nType = cursor.m_pEntry->m_nType;
        if (static_cast<unsigned>(nType - 1) <= 0x14)
            sub_824AC930(this, nType, cursor);
        else if (static_cast<unsigned>(nType - 60) <= 15)
            HandleTransmissionAttributes(nType, cursor);
        else if (static_cast<unsigned>(nType - 22) <= 4)
            HandleAttributeGroup22(nType, cursor);
        else if (static_cast<unsigned>(nType - 97) <= 7)
            sub_824AD598(this, nType, cursor);
        else if (static_cast<unsigned>(nType - 76) <= 14)
            HandleWheelAttributes(nType, cursor);
        else if (static_cast<unsigned>(nType - 91) <= 5)
            HandleBrakeAttributes(nType, cursor);
        else if (static_cast<unsigned>(nType - 27) <= 0x20)
            HandleDriveAttributes(nType, cursor);
        else if (static_cast<unsigned>(nType - 140) <= 0x13)
            HandleCountedAttributes(nType, cursor);
        else if (static_cast<unsigned>(nType - 160) <= 2)
        {
            switch (nType)
            {
            case 160:
                FIELD(Fun_Runtime::Vec3, 0x8f0) = RWS::ReadEntryVector(*cursor.m_pEntry);
                break;
            case 161:
                FIELD(Fun_Runtime::Vec3, 0x900) = RWS::ReadEntryVector(*cursor.m_pEntry);
                break;
            case 162:
                FIELD(unsigned int, 0x910) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
                break;
            }
            ++FIELD(int, 0x824);
        }
        else
            HandleMiscAttributes(nType, cursor);
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }

    FIELD(float, 0x7d8) = FIELD(float, 0x78c);
    FIELD(float, 0x7dc) = FIELD(float, 0x790);
    FIELD(float, 0x7e0) = FIELD(float, 0x794);

    FIELD(XMFLOAT4A, 0x560) = XMFLOAT4A(0.0f, -g_f830987F4, 0.0f, 0.0f);
    FIELD(float, 0x5d0) = 0.5f;
    FIELD(float, 0x5c0) = 0.5f;
    FIELD(XMFLOAT4A, 0x5a0) = XMFLOAT4A(g_f82BA9090, 0.0f, 0.0f, 0.0f);
    FIELD(XMFLOAT4A, 0x590) = XMFLOAT4A(0.0f, 0.0f, 1.0f, 0.0f);
    FIELD(XMFLOAT4A, 0x580) = XMFLOAT4A(0.0f, 1.0f, 0.0f, 0.0f);

    for (int i = 0; i < FIELD(signed char, 0x570); ++i)
    {
        unsigned char nA;
        int nB;
        if (sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
        {
            nA = static_cast<unsigned char>(FIELD(int, 0x758));
            nB = static_cast<unsigned char>(FIELD(int, 0x750)) * static_cast<unsigned short>(FIELD(int, 0x748));
        }
        else
        {
            nA = static_cast<unsigned char>(FIELD(int, 0x75c));
            nB = static_cast<unsigned char>(FIELD(int, 0x754)) * static_cast<unsigned short>(FIELD(int, 0x74c));
        }
        *reinterpret_cast<float*>(FIELD(char*, 0x5d8) + i * 0x24) =
            static_cast<float>(nB) * g_f820ED568 + static_cast<float>(nA) * g_f820ED564;
    }

    // virtual slot 67 (+0x10C); name unknown
    typedef void (*VirtualFn)(cLandVehicleProfile*);
    (*reinterpret_cast<VirtualFn**>(this))[0x10c / 4](this);

    if (FIELD(signed char, 0x570) > 4 && FIELD(bool, 0x79c))
    {
        FIELD(float*, 0x3b4)[2] = FIELD(float, 0x77c) * g_f820709BC;
        FIELD(float*, 0x3b4)[3] = FIELD(float, 0x77c) * g_f820709BC;
    }

    sGearbox824AAF88* pGearbox = sub_824AAF88(p + 0x360, FIELD(int, 0x4b0));
    FIELD(float, 0x47c) = FIELD(float, 0x4d8) * FIELD(float, 0x480);

    float* pfRatios = reinterpret_cast<float*>(p + 0x4bc);
    for (int j = 0; j < 6; ++j)
        reinterpret_cast<int*>(pfRatios)[j] = 0;

    for (int nGear = 1; nGear <= static_cast<unsigned char>(FIELD(int, 0x494)); ++nGear)
    {
        pfRatios[nGear - 1] = FIELD(float, 0x3ec)
            / (pGearbox->m_pfGearRatios[static_cast<unsigned char>(nGear) - 1] * pGearbox->m_fUnknown124)
            * g_f820ED574 * FIELD(float, 0x4d4) * g_f82BA7124 * g_f820ED570;
    }

    const float fSize = g_Defaults82C626B0.f;
    const float fHigh = FIELD(float, 0x924);
    FIELD(XMFLOAT4A, 0x530) = XMFLOAT4A(fSize, fSize, fHigh - (fHigh - FIELD(float, 0x920)) * FIELD(float, 0x528), 0.0f);
    FIELD(float, 0x4f8) = g_f83098888;
    FIELD(float, 0x4fc) = FIELD(float, 0x1a0) * g_f820EE108;

    // ORIGINAL BUG (probable): the profile name is tested against two test profiles and the result is unused.
    const std::wstring& sName = FIELD(std::wstring, 0x330);
    if (sName != L"TestSixWheeler Profile")
        if (sName != L"TestEightWheeler Profile")
        {
        }
}

// retail 824AD428 (PROVISIONAL name): attribute types 22-26 (0x16-0x1A): plain words at +0x500, +0x504, +0x528 and +0x514 (types 22, 23, 25, 26),
// type 24 is a flag at +0x540; type 26 first zeroes the aligned vec4 at +0x510.
void cLandVehicleProfile::HandleAttributeGroup22(int nType, RWS::CAttributeCursor& cursor)
{
    char* p = reinterpret_cast<char*>(this);
    const char* pData = reinterpret_cast<const char*>(cursor.m_pEntry) + 8;
    switch (nType)
    {
    case 22:
        FIELD(unsigned int, 0x500) = SwapU32(pData);
        break;
    case 23:
        FIELD(unsigned int, 0x504) = SwapU32(pData);
        break;
    case 24:
        FIELD(bool, 0x540) = SwapU32(pData) != 0;
        break;
    case 25:
        FIELD(unsigned int, 0x528) = SwapU32(pData);
        break;
    case 26:
    {
        unsigned int* pVec = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned int>(p + 0x510) & ~0xFu);
        pVec[0] = 0;
        pVec[1] = 0;
        pVec[2] = 0;
        pVec[3] = 0;
        FIELD(unsigned int, 0x514) = SwapU32(pData);
        break;
    }
    }
}

// retail 824AD920
void cLandVehicleProfile::HandleBrakeAttributes(int nType, RWS::CAttributeCursor& cursor)
{
    char* p = reinterpret_cast<char*>(this);
    switch (nType)
    {
    case 91:
    case 92:
    {
        const int nTorque = static_cast<int>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8));
        const bool bFront = nType == 91;
        for (int i = 0; i < FIELD(signed char, 0x570); ++i)
        {
            if (sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)) == bFront)
            {
                FIELD(sWheelBrake*, 0x368)[i].m_fMaxTorque = static_cast<float>(nTorque);
                FIELD(sWheelBrake*, 0x368)[i].m_bHandbrake = !bFront;
                FIELD(sWheelBrake*, 0x368)[i].m_fMinPedalInputToBlock = g_f82071E8C;
            }
        }
        break;
    }
    case 93:
    {
        const float fValue = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        FIELD(float, 0x384) = g_Defaults82C626B0.m_fUnknown14;
        FIELD(float, 0x380) = g_Defaults82C626B0.m_fUnknown14;
        if (fValue < 0.0)
            FIELD(float, 0x380) = fValue * g_f82072F40;
        else if (fValue > 0.0)
            FIELD(float, 0x384) = (g_Defaults82C626B0.m_fUnknown14 - fValue) * g_f82072F40;
        break;
    }
    case 94:
        FIELD(bool, 0x38c) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) != 0;
        break;
    case 95:
        FIELD(float, 0x374) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 96:
        FIELD(float, 0x388) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    }
}

// retail 824ACF10
void cLandVehicleProfile::HandleTransmissionAttributes(int nType, RWS::CAttributeCursor& cursor)
{
    char* p = reinterpret_cast<char*>(this);
    switch (nType)
    {
    case 60:
        switch (SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8))
        {
        case 0: FIELD(int, 0x4b0) = 0; break;
        case 1: FIELD(int, 0x4b0) = 1; break;
        case 2: FIELD(int, 0x4b0) = 2; break;
        }
        break;
    case 61:
        FIELD(float, 0x4b8) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 62:
    {
        const int nGears = static_cast<int>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8));
        sHkFloatArray& gears = FIELD(sHkFloatArray, 0x490);
        const int nCapacity = gears.m_nCapacityAndFlags & 0x3fffffff;
        if (nCapacity < nGears)
            sub_8294EAC8(&gears, nGears < nCapacity * 2 ? nCapacity * 2 : nGears, 4);
        gears.m_nSize = nGears;
        break;
    }
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    {
        const int nGear = nType - 63;
        if (static_cast<unsigned char>(FIELD(int, 0x494)) > nGear)
            FIELD(float*, 0x490)[nGear] = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    }
    case 69:
        FIELD(float, 0x484) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 70:
        FIELD(float, 0x48c) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 71:
        FIELD(float, 0x488) = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8)) * g_f820722D0;
        break;
    case 72:
        FIELD(float, 0x480) = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8));
        break;
    case 73:
        FIELD(float, 0x4d8) = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8)) * g_f82070478;
        break;
    case 74:
        FIELD(float, 0x4dc) = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8)) * g_f8206F5A4;
        break;
    case 75:
        FIELD(bool, 0x4e0) = true;
        break;
    }
}

// retail 824AF728
void cLandVehicleProfile::HandleCountedAttributes(int nType, RWS::CAttributeCursor& cursor)
{
    char* p = reinterpret_cast<char*>(this);
    XMFLOAT3 vValue(0.0f, 0.0f, 0.0f);
    switch (nType)
    {
    case 140:
        FIELD(float, 0x830) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 141:
        FIELD(float, 0x834) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 142:
        FIELD(float, 0x838) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 143:
        FIELD(float, 0x840) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 144:
        FIELD(float, 0x844) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 145:
        FIELD(float, 0x850) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 146:
        FIELD(float, 0x854) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 147:
        FIELD(float, 0x858) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 148:
    {
        Fun_Runtime::Vec3 v = RWS::ReadEntryVector(*cursor.m_pEntry);
        vValue = reinterpret_cast<const XMFLOAT3&>(v);
    }
        FIELD(XMFLOAT3, 0x860) = vValue;
        break;
    case 149:
        FIELD(float, 0x86c) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 150:
    {
        Fun_Runtime::Vec3 v = RWS::ReadEntryVector(*cursor.m_pEntry);
        vValue = reinterpret_cast<const XMFLOAT3&>(v);
    }
        FIELD(XMFLOAT3, 0x88c) = vValue;
        break;
    case 151:
    {
        Fun_Runtime::Vec3 v = RWS::ReadEntryVector(*cursor.m_pEntry);
        vValue = reinterpret_cast<const XMFLOAT3&>(v);
    }
        FIELD(XMFLOAT3, 0x870) = vValue;
        break;
    case 152:
        FIELD(float, 0x87c) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 153:
    {
        Fun_Runtime::Vec3 v = RWS::ReadEntryVector(*cursor.m_pEntry);
        vValue = reinterpret_cast<const XMFLOAT3&>(v);
    }
        FIELD(XMFLOAT3, 0x880) = vValue;
        break;
    case 154:
        FIELD(float, 0x898) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 155:
        FIELD(Fun_Runtime::Vec3, 0x8a0) = RWS::ReadEntryVector(*cursor.m_pEntry);
        break;
    case 156:
        FIELD(float, 0x8b0) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 157:
        FIELD(Fun_Runtime::Vec3, 0x8c0) = RWS::ReadEntryVector(*cursor.m_pEntry);
        break;
    case 158:
        FIELD(float, 0x8d0) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
        break;
    case 159:
        FIELD(Fun_Runtime::Vec3, 0x8e0) = RWS::ReadEntryVector(*cursor.m_pEntry);
        break;
    }
    ++FIELD(int, 0x824);
}

    void cLandVehicleProfile::HandleWheelAttributes(int nType, RWS::CAttributeCursor& cursor)
    {
        char* p = reinterpret_cast<char*>(this);
        switch (nType)
        {
        case 76:
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                    *reinterpret_cast<float*>(FIELD(char*, 0x454) + i * 0xc + 0x0) = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8)) * g_Defaults82C626B0.m_fUnknown14;
            }
            break;
        case 82:
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (!sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                    *reinterpret_cast<float*>(FIELD(char*, 0x454) + i * 0xc + 0x0) = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8)) * g_Defaults82C626B0.m_fUnknown14;
            }
            break;
        case 77:
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                    *reinterpret_cast<float*>(FIELD(char*, 0x454) + i * 0xc + 0x4) = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8)) * g_f82070470;
            }
            break;
        case 83:
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (!sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                    *reinterpret_cast<float*>(FIELD(char*, 0x454) + i * 0xc + 0x4) = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8)) * g_f82070470;
            }
            break;
        case 78:
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                    *reinterpret_cast<float*>(FIELD(char*, 0x454) + i * 0xc + 0x8) = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8)) * g_f82070470;
            }
            break;
        case 84:
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (!sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                    *reinterpret_cast<float*>(FIELD(char*, 0x454) + i * 0xc + 0x8) = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8)) * g_f82070470;
            }
            break;
        case 79:
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                    *reinterpret_cast<float*>(FIELD(char*, 0x448) + i * 0x30 + 0x20) = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8)) * g_f82070478;
            }
            break;
        case 85:
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (!sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                    *reinterpret_cast<float*>(FIELD(char*, 0x448) + i * 0x30 + 0x20) = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8)) * g_f82070478;
            }
            break;
        case 80:
        {
            Fun_Runtime::Vec3 v = RWS::ReadEntryVector(*cursor.m_pEntry);
            const float s = g_f820709C8;
            sWheelVec vecBase = { v.X() * s, v.Y() * s, v.Z() * s, 0.0f * s };
            sWheelVec vecAlt = vecBase;
            if (FIELD(signed char, 0x570) == 2)
                vecBase.x = g_Defaults82C626B0.f;
            else
                vecAlt.x = -vecBase.x;
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                {
                    const bool bAlt = FIELD(signed char, 0x570) != 2 && i % 2 == 0;
                    *reinterpret_cast<sWheelVec*>(FIELD(char*, 0x448) + i * 0x30) = bAlt ? vecAlt : vecBase;
                }
            }
            FIELD(float, 0x924) = vecAlt.z;
            break;
        }
        case 86:
        {
            Fun_Runtime::Vec3 v = RWS::ReadEntryVector(*cursor.m_pEntry);
            const float s = g_f820709C8;
            sWheelVec vecBase = { v.X() * s, v.Y() * s, -v.Z() * s, 0.0f * s };
            sWheelVec vecAlt = vecBase;
            if (FIELD(signed char, 0x570) == 2)
                vecBase.x = g_Defaults82C626B0.f;
            else
                vecAlt.x = -vecBase.x;
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (!sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                {
                    const bool bAlt = FIELD(signed char, 0x570) != 2 && i % 2 == 0;
                    *reinterpret_cast<sWheelVec*>(FIELD(char*, 0x448) + i * 0x30) = bAlt ? vecAlt : vecBase;
                }
            }
            FIELD(float, 0x920) = vecAlt.z;
            break;
        }
        case 81:
        {
            Fun_Runtime::Vec3 v = RWS::ReadEntryVector(*cursor.m_pEntry);
            const float fInvLength = 1.0f / static_cast<float>(sqrt(v.X() * v.X() + v.Y() * v.Y() + v.Z() * v.Z()));
            const sWheelVec dir = { v.X() * fInvLength, v.Y() * fInvLength, v.Z() * fInvLength, 0.0f };
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                    *reinterpret_cast<sWheelVec*>(FIELD(char*, 0x448) + i * 0x30 + 0x10) = dir;
            }
            break;
        }
        case 87:
        {
            Fun_Runtime::Vec3 v = RWS::ReadEntryVector(*cursor.m_pEntry);
            const float fInvLength = 1.0f / static_cast<float>(sqrt(v.X() * v.X() + v.Y() * v.Y() + v.Z() * v.Z()));
            const sWheelVec dir = { v.X() * fInvLength, v.Y() * fInvLength, v.Z() * fInvLength, 0.0f };
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (!sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                    *reinterpret_cast<sWheelVec*>(FIELD(char*, 0x448) + i * 0x30 + 0x10) = dir;
            }
            break;
        }
        case 88:
            FIELD(float, 0x468) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) * g_f820709BC;
            break;
        case 89:
            FIELD(bool, 0x46c) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) != 0;
            break;
        case 90:
            FIELD(float, 0x470) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        }
    }

    void cLandVehicleProfile::HandleDriveAttributes(int nType, RWS::CAttributeCursor& cursor)
    {
        char* p = reinterpret_cast<char*>(this);
        switch (nType)
        {
        case 27:
            FIELD(unsigned int, 0x748) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                {
                    FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown08 = static_cast<float>(FIELD(unsigned int, 0x748)) * g_f820722D0;
                }
            }
            break;
        case 28:
            FIELD(unsigned int, 0x750) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 29:
            FIELD(unsigned int, 0x758) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 30:
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                {
                    FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown04 = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8));
                    FIELD(sWheelSetup*, 0x5d8)[i].m_bUnknown20 = false;
                }
            }
            break;
        case 31:
        {
            const float fValue = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            const float fArm = FIELD(float, 0x514) - g_f8207288C;
            const float fScaled = fValue * (g_f820EDA24 / fArm);
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                {
                    FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown0C = fScaled;
                    FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown14 = fScaled * g_f82072F40;
                    FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown10 = g_f82070470;
                    const int nWheels = FIELD(signed char, 0x570);
                    if ((nWheels >= 6 && (i == 2 || i == 3)) || (nWheels == 8 && (i == 4 || i == 5)))
                    {
                        FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown0C *= g_f820708BC;
                        FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown14 *= g_f820708BC;
                    }
                }
            }
            break;
        }
        case 32:
            switch (SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8))
            {
            case 1:
                FIELD(int, 0x6e8) = 1;
                break;
            case 2:
                FIELD(int, 0x6e8) = 2;
                break;
            case 3:
                FIELD(int, 0x6e8) = 3;
                break;
            default:
                FIELD(int, 0x6e8) = 0;
                break;
            }
            break;
        case 33:
            FIELD(unsigned int, 0x74c) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (!sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                {
                    FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown08 = static_cast<float>(FIELD(unsigned int, 0x74c)) * g_f820722D0;
                }
            }
            break;
        case 34:
            FIELD(unsigned int, 0x754) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 35:
            FIELD(unsigned int, 0x75c) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 36:
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (!sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                {
                    FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown04 = static_cast<float>(SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8));
                    FIELD(sWheelSetup*, 0x5d8)[i].m_bUnknown20 = true;
                }
            }
            break;
        case 37:
        {
            const float fValue = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            const float fArm = g_f83098890 - g_f8207288C;
            const float fScaled = fValue * (g_f820EDA24 / fArm);
            for (int i = 0; i < FIELD(signed char, 0x570); ++i)
            {
                if (!sub_824AB2E8(p + 0x360, static_cast<unsigned char>(i)))
                {
                    FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown0C = fScaled;
                    FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown14 = fScaled * g_f82072F40;
                    FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown10 = g_f82070470;
                    const int nWheels = FIELD(signed char, 0x570);
                    if ((nWheels == 6 && (i == 2 || i == 3)) || (nWheels == 8 && (i == 4 || i == 5)))
                    {
                        FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown0C *= g_f820708BC;
                        FIELD(sWheelSetup*, 0x5d8)[i].m_fUnknown14 *= g_f820708BC;
                    }
                }
            }
            break;
        }
        case 38:
            switch (SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8))
            {
            case 1:
                FIELD(int, 0x6ec) = 1;
                break;
            case 2:
                FIELD(int, 0x6ec) = 2;
                break;
            case 3:
                FIELD(int, 0x6ec) = 3;
                break;
            default:
                FIELD(int, 0x6ec) = 0;
                break;
            }
            break;
        case 39:
            FIELD(float, 0x6f0) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 40:
            FIELD(float, 0x6f4) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 41:
            FIELD(float, 0x720) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 42:
            FIELD(float, 0x724) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            if (!(FIELD(float, 0x720) < FIELD(float, 0x724)))
                FIELD(float, 0x724) = FIELD(float, 0x720) + g_Defaults82C626B0.m_fUnknown14;
            break;
        case 43:
            FIELD(float, 0x6f8) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 44:
            FIELD(float, 0x6fc) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 45:
            FIELD(float, 0x728) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 46:
            FIELD(float, 0x72c) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            if (!(FIELD(float, 0x728) < FIELD(float, 0x72c)))
                FIELD(float, 0x72c) = FIELD(float, 0x728) + g_Defaults82C626B0.m_fUnknown14;
            break;
        case 47:
            FIELD(float, 0x730) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 48:
            FIELD(float, 0x734) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 49:
            FIELD(float, 0x704) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) * g_f82070470;
            break;
        case 50:
            FIELD(float, 0x708) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) * g_f82070470;
            break;
        case 51:
            FIELD(float, 0x70c) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 52:
            FIELD(float, 0x710) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) * g_f82070E6C;
            break;
        case 53:
            FIELD(float, 0x714) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) * g_f82070E6C;
            break;
        case 54:
            FIELD(bool, 0x6d1) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) != 0;
            break;
        case 55:
            FIELD(float, 0x738) = static_cast<float>(cos(SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) * g_f820709D0));
            break;
        case 56:
            FIELD(float, 0x73c) = static_cast<float>(cos(SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) * g_f820709D0));
            break;
        case 57:
            FIELD(float, 0x740) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 58:
            FIELD(float, 0x744) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 59:
            FIELD(float, 0x760) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) * g_f820709D0;
            break;
        }
    }

    void cLandVehicleProfile::HandleMiscAttributes(int nType, RWS::CAttributeCursor& cursor)
    {
        char* p = reinterpret_cast<char*>(this);
        switch (nType)
        {
        case 0:
        {
            RWS::CEventId id;
            id.m_linked_count = 0;
            id.m_registered_count = 0;
            id.Register(reinterpret_cast<const char*>(cursor.m_pEntry) + 8, "return cAudioBaseProfile*");
            RWS::CMsg message(id, 0);
            RWS::SendMsg(message);
            FIELD(void*, 0x820) = message.pData;
            break;
        }
        case 105:
            FIELD(float, 0x768) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) * g_f82071E88;
            break;
        case 106:
            FIELD(float, 0x76c) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) * g_f820ED7E0;
            break;
        case 107:
            FIELD(float, 0x770) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) * g_f820ED7E0;
            break;
        case 108:
            FIELD(float, 0x774) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 109:
            FIELD(bool, 0x79b) = false;
            break;
        case 110:
            FIELD(float, 0x718) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 111:
            FIELD(float, 0x71c) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 112:
            FIELD(float, 0x5bc) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 113:
            FIELD(float, 0x5b0) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            if (FIELD(float, 0x5b0) < g_d820EE0D8)
                FIELD(float, 0x5b0) = g_f8206F394;
            break;
        case 114:
            FIELD(float, 0x5b4) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            if (FIELD(float, 0x5b4) < g_d820EE0D8)
                FIELD(float, 0x5b4) = g_f8206F394;
            break;
        case 115:
            FIELD(float, 0x5b8) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            if (FIELD(float, 0x5b8) < g_d820EE0D8)
                FIELD(float, 0x5b8) = g_f8206F394;
            break;
        case 116:
            FIELD(float, 0x780) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 117:
            FIELD(float, 0x784) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            if (!(FIELD(float, 0x780) < FIELD(float, 0x784)))
                FIELD(float, 0x784) = FIELD(float, 0x780) + g_Defaults82C626B0.m_fUnknown14;
            break;
        case 118:
            FIELD(float, 0x788) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 119:
            FIELD(bool, 0x79f) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) != 0;
            break;
        case 120:
            FIELD(float, 0x5c8) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            if (FIELD(float, 0x5c8) < g_f8206F394)
                FIELD(float, 0x5c8) = g_f8206F394;
            break;
        case 121:
            FIELD(float, 0x5c4) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            if (FIELD(float, 0x5c4) < g_f8206F394)
                FIELD(float, 0x5c4) = g_f8206F394;
            break;
        case 122:
            FIELD(float, 0x5cc) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            if (FIELD(float, 0x5cc) < g_f8206F394)
                FIELD(float, 0x5cc) = g_f8206F394;
            break;
        case 123:
            FIELD(float, 0x794) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 124:
            FIELD(float, 0x78c) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 125:
            FIELD(float, 0x790) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 126:
            FIELD(float, 0x778) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 127:
            FIELD(bool, 0x7c0) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) != 0;
            break;
        case 128:
            FIELD(bool, 0x7c1) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) != 0;
            break;
        case 129:
            FIELD(float, 0x7c4) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 130:
            FIELD(bool, 0x798) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) != 0;
            break;
        case 131:
            *reinterpret_cast<Fun_Runtime::Vec3*>(p + 0x7a0) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 132:
            *reinterpret_cast<Fun_Runtime::Vec3*>(p + 0x7b0) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 133:
            FIELD(float, 0x7fc) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 134:
            FIELD(float, 0x800) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 135:
            FIELD(float, 0x804) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 136:
            FIELD(float, 0x808) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 137:
            FIELD(float, 0x80c) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 138:
            FIELD(float, 0x810) = SwapFloat(reinterpret_cast<const char*>(cursor.m_pEntry) + 8);
            break;
        case 139:
            FIELD(bool, 0x814) = SwapU32(reinterpret_cast<const char*>(cursor.m_pEntry) + 8) != 0;
            break;
        }
    }

#undef FIELD

// PROVISIONAL name, retail 824B0798
void cLandVehicleProfile::Unknown824B0798()
{
    char* p = reinterpret_cast<char*>(this);
    p[0x79C] = 0;
    p[0x79D] = 0;
}

// retail 824804B8 PROVISIONAL name: float at +0x100
float cLandVehicleProfile::Unknown824804B8() const
{
    return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x100);
}

extern void* DeletingDtor_824AC0A0(void* pThis, unsigned nFlags); // retail 824AC0A0

// retail 824F1F38 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void* cLandVehicleProfile_Slot0_824F1F38(char* pThis, unsigned nFlags)
{
    return DeletingDtor_824AC0A0(pThis - 0x18, nFlags);
}

// retail 824F20E0 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void* cLandVehicleProfile_Slot0_824F20E0(char* pThis, unsigned nFlags)
{
    return DeletingDtor_824AC0A0(pThis - 0x20, nFlags);
}

// retail 824F2118 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void* cLandVehicleProfile_Slot0_824F2118(char* pThis, unsigned nFlags)
{
    return DeletingDtor_824AC0A0(pThis - 0x40, nFlags);
}

extern float g_f82D9909C, g_f82D990A0, g_f82D990A4, g_f820EDA30;
extern float g_af830987E0[];
extern int g_n83098208;

// retail 824AC108 (PROVISIONAL name): virtual slot returning a 4-byte struct through r3 (sret); this = r4
void cLandVehicleProfile_Sub_824AC108(int* pRet, char* pThis, char* pArg, signed char nWheels)
{
    pThis[0x570] = nWheels;
    static const int aSub[7] = { 0x378, 0x3AC, 0x4A8, 0x460, 0x40C, 0x520, 0x6E0 };
    static const int aArg[7] = { 0, 6, 6, 0, 0, 0, 0 };
    for (int i = 0; i < 7; ++i)
    {
        char* pSub = pThis + aSub[i];
        (*(void (**)(char*, int, int))(**(char***)pSub))(pSub, (signed char)pThis[0x570], aArg[i]);
    }
    *(float*)(pThis + 0x7EC) = g_f82D990A0;
    *(float*)(pThis + 0x7F0) = g_f82D990A4;
    *(float*)(pThis + 0x7F4) = g_f82D9909C;
    pThis[0x7F8] = 1;
    int nCount = (signed char)pThis[0x570];
    if (nCount > 0)
    {
        float fB = g_f82072F40;
        float fA = *(float*)((char*)&g_f82072F40 - 0x3BAC);
        for (int i = 0; i < nCount; ++i)
        {
            char* pW = *(char**)(pThis + 0x5D8) + i * 0x24;
            *(float*)(pW + 0x18) = fA;
            *(float*)(pW + 0x1C) = g_af830987E0[5] * fB;
            nCount = (signed char)pThis[0x570];
        }
    }
    *(float*)(pThis + 0x778) = g_f820EDA30;
    pThis[0x79A] = 0;
    (*(void (**)(char*, char*))(*(char**)pThis + 0x104))(pThis, pArg);
    *pRet = g_n83098208;
}

// 824AC930: attribute handler (21 cases, jump table at 824AC954); r3=this, r4=type, r5=cursor.
// PROVISIONAL name; reached from cLandVehicleProfile::HandleAttributes.
extern float g_af82C626B0[];  // retail 82C626B0
static inline float LVP_BitsToFloat(unsigned int n)
{
    union { unsigned int u; float f; } c;
    c.u = n;
    return c.f;
}
void cLandVehicleProfile_Sub_824AC930(char* pThis, int nType, RWS::CAttributeCursor& cursor)
{
    const char* pData = reinterpret_cast<const char*>(cursor.m_pEntry) + 8;
    switch (nType)
    {
    case 1:
    {
        unsigned int n = SwapU32(pData);
        if (n < 1)
            *(int*)(pThis + 0x414) = 0;
        else if (n == 1)
            *(int*)(pThis + 0x414) = 1;
        else if (n < 3)
            *(int*)(pThis + 0x414) = 2;
        return;
    }
    case 2: *(float*)(pThis + 0x3F0) = (float)SwapU32(pData); return;
    case 3: *(float*)(pThis + 0x3E4) = (float)SwapU32(pData); return;
    case 4: *(float*)(pThis + 0x3E8) = (float)SwapU32(pData); return;
    case 5:
    {
        float fBase = *(float*)(pThis + 0x3E4);
        float f = (float)SwapU32(pData);
        *(float*)(pThis + 0x3EC) = f;
        float fMin = fBase + g_af82C626B0[7];
        if (f >= fMin)
            return;
        *(float*)(pThis + 0x3EC) = fMin;
        return;
    }
    case 6: *(float*)(pThis + 0x408) = (float)SwapU32(pData); return;
    case 7: *(float*)(pThis + 0x3F4) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 8: *(float*)(pThis + 0x3F8) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 9: *(float*)(pThis + 0x3FC) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 10: *(float*)(pThis + 0x400) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 11: *(float*)(pThis + 0x404) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 12: *(float*)(pThis + 0x428) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 13: *(float*)(pThis + 0x42C) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 14: *(float*)(pThis + 0x430) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 15: pThis[0x43C] = SwapU32(pData) != 0; return;
    case 16: *(float*)(pThis + 0x434) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 17: *(float*)(pThis + 0x438) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 18: pThis[0x418] = SwapU32(pData) != 0; return;
    case 19: *(float*)(pThis + 0x41C) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 20:
    {
        float f = LVP_BitsToFloat(SwapU32(pData));
        *(float*)(pThis + 0x420) = (f > g_f8206F394) ? f : g_f8206F394;
        return;
    }
    case 21: *(unsigned int*)(pThis + 0x424) = SwapU32(pData); return;
    }
}

// 824AD598: attribute handler for types 0x61..0x68 (jump table at 824AD5BC); r3=this, r4=type, r5=cursor.
extern float g_f820709D0;  // retail 820709D0 (8206F5A4 + 0x142C)
extern float g_f820ED718;  // retail 820ED718
void cLandVehicleProfile_Sub_824AD598(char* pThis, int nType, RWS::CAttributeCursor& cursor)
{
    const char* pData = reinterpret_cast<const char*>(cursor.m_pEntry) + 8;
    switch (nType)
    {
    case 0x61: *(float*)(pThis + 0x3C8) = (float)SwapU32(pData) * g_f820709D0; return;
    case 0x62:
    {
        int nWheels = (signed char)pThis[0x570];
        *(float*)(pThis + 0x39C) = g_f820ED718;
        float f = (float)SwapU32(pData) * g_f820709D0;
        *(float*)(pThis + 0x3CC) = f;
        *(float*)(pThis + 0x398) = f;
        switch (nWheels)
        {
        case 2:
            (*(char**)(pThis + 0x3A0))[0] = 1;
            (*(char**)(pThis + 0x3A0))[1] = 0;
            return;
        case 4:
            (*(char**)(pThis + 0x3A0))[0] = 1;
            (*(char**)(pThis + 0x3A0))[1] = 1;
            (*(char**)(pThis + 0x3A0))[2] = 0;
            (*(char**)(pThis + 0x3A0))[3] = 0;
            return;
        case 6:
            (*(char**)(pThis + 0x3A0))[0] = 1;
            (*(char**)(pThis + 0x3A0))[1] = 1;
            (*(char**)(pThis + 0x3A0))[2] = pThis[0x79E];
            (*(char**)(pThis + 0x3A0))[3] = pThis[0x79E];
            (*(char**)(pThis + 0x3A0))[4] = 0;
            (*(char**)(pThis + 0x3A0))[5] = 0;
            return;
        case 8:
            (*(char**)(pThis + 0x3A0))[0] = 1;
            (*(char**)(pThis + 0x3A0))[1] = 1;
            (*(char**)(pThis + 0x3A0))[2] = 0;
            (*(char**)(pThis + 0x3A0))[3] = 0;
            (*(char**)(pThis + 0x3A0))[4] = 0;
            (*(char**)(pThis + 0x3A0))[5] = 0;
            (*(char**)(pThis + 0x3A0))[6] = 0;
            (*(char**)(pThis + 0x3A0))[7] = 0;
            return;
        }
        return;
    }
    case 0x63: *(float*)(pThis + 0x3D0) = (float)SwapU32(pData) * g_f8206F5A4; return;
    case 0x64: *(float*)(pThis + 0x3D4) = (float)SwapU32(pData) * g_f8206F5A4; return;
    case 0x65: *(float*)(pThis + 0x3D8) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 0x66: *(float*)(pThis + 0x3C0) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 0x67: *(float*)(pThis + 0x3C4) = LVP_BitsToFloat(SwapU32(pData)); return;
    case 0x68: pThis[0x799] = (char)SwapU32(pData); return;
    }
}

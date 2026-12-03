// z:\rtw\depts\prog\libraries\shared\gamerenderer\cMovableLight.h
// GameRenderer::cMovableLight (class name from the 2007 Release build's asserts, e.g.
// "nIndex < GameRenderer::cMovableLight::MAX_VEHICLE_PALETTE_COLOR"): the time-of-day light direction/colour model.
// Retail size 0x1B14 (MakeNew 823A40F8). Layout from the constructor 823A9898 and the destructor 823AAC28; member names
// are unknown (no PDB has this class: CD2 replaced it with cCD2Lighting, whose LightParams m_Params[8] + m_Current
// sit at the same +0x30 and give the PROVISIONAL name of the 0x154-byte block).
// Vtables: 820A41DC (CAttributeHandler: dtor, HandleAttributes 823AB038, RetClassName 823A4160, Destruct 82480958),
// 820A4210 (CEventHandler: HandleEvents 823AAFD0).
#ifndef CMOVABLELIGHT_H
#define CMOVABLELIGHT_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "rws/eventhandler.h"
#include "fundamental/cRandGen.h"
#include "fundamental/Memory.h"
#include "commandprocessor/cConsoleCommand.h"
#include "vfx/cSkybox.h"

namespace RWS
{
class CMsg;
}

namespace GameRenderer
{

class cMovableLight : public RWS::CAttributeHandler, public RWS::CEventHandler
{
public:
    // PROVISIONAL name (see the file comment). Constructor retail 823A42C0.
    struct LightParams
    {
        LightParams();

        float m_fUnknown00;       // +0x00
        float m_fUnknown04;       // +0x04
        float m_fUnknown08;       // +0x08
        float m_fUnknown0C;       // +0x0C
        float m_fUnknown10;       // +0x10
        float m_fUnknown14;       // +0x14
        float m_fUnknown18[6];    // +0x18 not set by the constructor
        float m_fUnknown30;       // +0x30
        float m_fUnknown34;       // +0x34
        float m_fUnknown38;       // +0x38
        float m_fUnknown3C;       // +0x3C
        float m_fUnknown40;       // +0x40
        float m_fUnknown44;       // +0x44
        float m_fUnknown48;       // +0x48
        float m_fUnknown4C;       // +0x4C
        float m_fUnknown50;       // +0x50
        float m_fUnknown54;       // +0x54
        float m_fUnknown58;       // +0x58
        float m_fUnknown5C;       // +0x5C
        float m_fUnknown60;       // +0x60
        float m_fUnknown64;       // +0x64
        float m_fUnknown68;       // +0x68
        float m_fUnknown6C;       // +0x6C
        float m_fUnknown70;       // +0x70
        float m_fUnknown74;       // +0x74
        float m_fUnknown78;       // +0x78
        float m_fUnknown7C;       // +0x7C
        float m_fUnknown80;       // +0x80
        float m_fUnknown84;       // +0x84
        float m_fUnknown88;       // +0x88
        float m_fUnknown8C;       // +0x8C
        float m_fUnknown90;       // +0x90
        float m_fUnknown94;       // +0x94
        float m_fUnknown98;       // +0x98
        float m_fUnknown9C;       // +0x9C
        float m_fUnknownA0;       // +0xA0
        float m_fUnknownA4;       // +0xA4
        float m_fUnknownA8;       // +0xA8
        float m_fUnknownAC;       // +0xAC
        float m_fUnknownB0;       // +0xB0
        float m_fUnknownB4;       // +0xB4
        float m_fUnknownB8;       // +0xB8
        float m_fUnknownBC;       // +0xBC
        float m_fUnknownC0;       // +0xC0
        float m_fUnknownC4;       // +0xC4
        float m_fUnknownC8;       // +0xC8
        float m_fUnknownCC;       // +0xCC
        float m_fUnknownD0;       // +0xD0
        float m_fUnknownD4;       // +0xD4
        float m_fUnknownD8;       // +0xD8
        float m_fUnknownDC;       // +0xDC
        float m_fUnknownE0;       // +0xE0
        float m_fUnknownE4;       // +0xE4
        float m_fUnknownE8;       // +0xE8
        float m_fUnknownEC;       // +0xEC
        float m_fUnknownF0;       // +0xF0
        float m_fUnknownF4;       // +0xF4
        float m_fUnknownF8;       // +0xF8
        float m_fUnknownFC;       // +0xFC
        float m_fUnknown100;      // +0x100
        float m_fUnknown104;      // +0x104
        float m_fUnknown108;      // +0x108
        float m_fUnknown10C;      // +0x10C
        float m_fUnknown110;      // +0x110
        float m_fUnknown114;      // +0x114
        float m_fUnknown118;      // +0x118
        float m_fUnknown11C;      // +0x11C
        float m_fUnknown120;      // +0x120
        float m_fUnknown124;      // +0x124
        float m_fUnknown128;      // +0x128
        float m_fUnknown12C;      // +0x12C
        float m_fUnknown130;      // +0x130
        float m_fUnknown134;      // +0x134
        float m_fUnknown138;      // +0x138
        float m_fUnknown13C;      // +0x13C
        float m_fUnknown140;      // +0x140
        float m_fUnknown144;      // +0x144
        float m_fUnknown148;      // +0x148
        float m_fUnknown14C;      // +0x14C
        float m_fUnknown150;      // +0x150
    };

    // PROVISIONAL name: four of these sit at +0xC34; the constructor gives each the same defaults. Member names follow
    // the attribute keys their parser 823A84D8 reads ('CAMH', 'RAY', 'KR', 'KM', 'SUN', 'G'): atmospheric scattering
    // terms (Rayleigh and Mie coefficients, sun intensity, Mie phase asymmetry g).
    struct sScatteringParams
    {
        sScatteringParams()
            : m_fCamHeight(0.0f), m_fRay(0.3f), m_fKr(0.0045f), m_fKm(0.03f), m_fSun(50.0f), m_fG(-0.995f)
        {
        }

        bool HandleAttribute(int nKey, const RWS::CAttributeCursor& cursor); // retail 823A84D8 PROVISIONAL name

        float m_fCamHeight; // +0x00 'CAMH'
        float m_fRay;       // +0x04 'RAY'
        float m_fKr;        // +0x08 'KR': 0.0045 * 10^value
        float m_fKm;        // +0x0C 'KM': 0.03 * 10^value
        float m_fSun;       // +0x10 'SUN'
        float m_fG;         // +0x14 'G'
    };

    // retail 823A40F8 (inline here in retail: the allocation passes this header's path).
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 84) cMovableLight(attr);
    }

    cMovableLight(const RWS::CAttributePacket& attr); // retail 823A9898
    virtual ~cMovableLight();                         // retail 823AAC28 (deleting 823AABC0)

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 823AB038
    // +0x28: Burn's CAttributeHandler::AllocatedFromFixedPool (retail keeps the base's 827B76E8, which returns 0). Our
    // CAttributeHandler models ten slots only, so the slot is declared here, as cNonGameBase does with its Virtual_28.
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const; // +0x2C, retail 823A4160 (no .pdata); CD2's name
    // +0x30, retail 82480958 (shared by many classes: calls the destructor through the vtable); CD2's name.
    virtual void Destruct() { this->~cMovableLight(); }

    virtual void HandleEvents(RWS::CMsg& msg); // CEventHandler +0x14, retail 823AAFD0 (no .pdata)

    void SaveParams(); // retail 823B02C0 PROVISIONAL name: writes the tuned parameters to <output dir>TODParams.dat
    void Update(float fTime); // retail 823B0048 PROVISIONAL name: HandleEvents passes the time of day (0..1)

    static int ms_nInstances;               // retail 82DE26E8 PROVISIONAL name: live instances
    static cMovableLight* ms_pFirstInstance; // retail 82DE26EC PROVISIONAL name: set by the first constructed instance

private:
    unsigned int m_nUnknown20; // +0x20 zeroed by the constructor
    float m_fTimeOfDay;        // +0x24 PROVISIONAL name: Update stores its time-of-day argument (0..1) here
    // +0x28 PROVISIONAL name: ms_nInstances when this one was built; HandleEvents and Update do nothing unless it is 0.
    unsigned int m_nInstanceIndex;
    unsigned char m_Unknown2C[0x30 - 0x2C];
    LightParams m_Params[8];   // +0x30
    LightParams m_Current;     // +0xAD0
    // +0xC24..+0xC30: passed to 823A5480 by Update and saved by SaveParams.
    float m_fUnknownC24;
    float m_fUnknownC28;
    float m_fUnknownC2C;
    float m_fUnknownC30;
    sScatteringParams m_Scattering[4]; // +0xC34
    VFX::sSkyScattering m_SkyScattering[8]; // +0xC94
    // +0x1054..+0x1060: passed to 823A5480 by Update and saved by SaveParams.
    float m_fUnknown1054;
    float m_fUnknown1058;
    float m_fUnknown105C;
    float m_fUnknown1060;
    float m_fUnknown1064[13]; // +0x1064 saved by SaveParams as one block
    unsigned char m_Unknown1098[0x1434 - 0x1098];
    float m_fUnknown1434[8][3]; // +0x1434 PROVISIONAL: an RGB per vehicle palette colour (MAX_VEHICLE_PALETTE_COLOR)?
    float m_fUnknown1494[8];    // +0x1494
    float m_fUnknown14B4[8];    // +0x14B4
    float m_fUnknown14D4[8];    // +0x14D4
    float m_fUnknown14F4;       // +0x14F4
    float m_fUnknown14F8;       // +0x14F8
    float m_fUnknown14FC;       // +0x14FC
    float m_fUnknown1500;       // +0x1500
    float m_fUnknown1504;       // +0x1504
    float m_fUnknown1508;       // +0x1508
    float m_fUnknown150C;       // +0x150C
    float m_fUnknown1510;       // +0x1510
    float m_fUnknown1514;       // +0x1514
    float m_fUnknown1518;       // +0x1518
    float m_fUnknown151C;       // +0x151C
    float m_fUnknown1520;       // +0x1520
    float m_fUnknown1524;       // +0x1524
    float m_fUnknown1528;       // +0x1528
    float m_fUnknown152C;       // +0x152C
    float m_fUnknown1530;       // +0x1530
    float m_fUnknown1534;       // +0x1534
    float m_fUnknown1538;       // +0x1538
    float m_fUnknown153C;       // +0x153C
    float m_fUnknown1540;       // +0x1540
    float m_fUnknown1544;       // +0x1544
    unsigned char m_Unknown1548[0x160C - 0x1548];
    cRandGen m_RandGen; // +0x160C
    // The debug console commands, registered by the constructor (object pointer 0, category L"Game Renderer").
    Cmd::cConsoleCommand m_ShowMLDirCommand;                     // +0x1614
    Cmd::cConsoleCommand m_SunMiddayAngleCommand;                // +0x1634
    Cmd::cConsoleCommand m_SunMorningAngleCommand;               // +0x1654
    Cmd::cConsoleCommand m_SunMinAngleCommand;                   // +0x1674
    Cmd::cConsoleCommand m_SunMidnightAngleCommand;              // +0x1694
    Cmd::cConsoleCommand m_SpecMiddayAngleCommand;               // +0x16B4
    Cmd::cConsoleCommand m_SpecMorningAngleCommand;              // +0x16D4
    Cmd::cConsoleCommand m_SpecMinAngleCommand;                  // +0x16F4
    Cmd::cConsoleCommand m_SpecMidnightAngleCommand;             // +0x1714
    Cmd::cConsoleCommand m_BacklightMiddayAngleCommand;          // +0x1734
    Cmd::cConsoleCommand m_BacklightMorningAngleCommand;         // +0x1754
    Cmd::cConsoleCommand m_BacklightMinAngleCommand;             // +0x1774
    Cmd::cConsoleCommand m_BacklightMidnightAngleCommand;        // +0x1794
    Cmd::cConsoleCommand m_ShadowMiddayAngleCommand;             // +0x17B4
    Cmd::cConsoleCommand m_ShadowMorningAngleCommand;            // +0x17D4
    Cmd::cConsoleCommand m_ShadowMinAngleCommand;                // +0x17F4
    Cmd::cConsoleCommand m_ShadowMidnightAngleCommand;           // +0x1814
    Cmd::cConsoleCommand m_SunFlareMiddayAngleCommand;           // +0x1834
    Cmd::cConsoleCommand m_SunFlareMorningAngleCommand;          // +0x1854
    Cmd::cConsoleCommand m_SunFlareMinAngleCommand;              // +0x1874
    Cmd::cConsoleCommand m_SunFlareMidnightAngleCommand;         // +0x1894
    Cmd::cConsoleCommand m_NewLightDirSettingsCommand;           // +0x18B4
    Cmd::cConsoleCommand m_TerrainAmbientScaleMiddayCommand;     // +0x18D4
    Cmd::cConsoleCommand m_TerrainAmbientScaleMorningCommand;    // +0x18F4
    Cmd::cConsoleCommand m_TerrainAmbientScaleTwilightCommand;   // +0x1914
    Cmd::cConsoleCommand m_TerrainAmbientScaleMidnightCommand;   // +0x1934
    Cmd::cConsoleCommand m_TerrainDiffuseScaleMiddayCommand;     // +0x1954
    Cmd::cConsoleCommand m_TerrainDiffuseScaleMorningCommand;    // +0x1974
    Cmd::cConsoleCommand m_TerrainDiffuseScaleTwilightCommand;   // +0x1994
    Cmd::cConsoleCommand m_TerrainDiffuseScaleMidnightCommand;   // +0x19B4
    Cmd::cConsoleCommand m_TerrainSpecularScaleMiddayCommand;    // +0x19D4
    Cmd::cConsoleCommand m_TerrainSpecularScaleMorningCommand;   // +0x19F4
    Cmd::cConsoleCommand m_TerrainSpecularScaleTwilightCommand;  // +0x1A14
    Cmd::cConsoleCommand m_TerrainSpecularScaleMidnightCommand;  // +0x1A34
    Cmd::cConsoleCommand m_TerrainBacklightScaleMiddayCommand;   // +0x1A54
    Cmd::cConsoleCommand m_TerrainBacklightScaleMorningCommand;  // +0x1A74
    Cmd::cConsoleCommand m_TerrainBacklightScaleTwilightCommand; // +0x1A94
    Cmd::cConsoleCommand m_TerrainBacklightScaleMidnightCommand; // +0x1AB4
    Cmd::cConsoleCommand m_VehicleSpecularScaleCommand;          // +0x1AD4
    Cmd::cConsoleCommand m_VehicleSpecularModeCommand;           // +0x1AF4
};

} // namespace GameRenderer

#endif // CMOVABLELIGHT_H

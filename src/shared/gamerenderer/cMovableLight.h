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

// PROVISIONAL name: ten opaque RGBA colours that cMovableLight's attributes set (also read by retail 82326A90, owner
// unknown); defined in another translation unit (its data sits far from this file's).
extern float g_afLightColourTable[10][4]; // retail 82BAEE98
// PROVISIONAL name: the sun direction the lighting update (retail 823A5480) blends from the Sun*Angle values; read by
// many renderers (owner unknown).
extern XMFLOAT3 g_SunDirection; // retail 82D9CAF0

class cMovableLight : public RWS::CAttributeHandler, public RWS::CEventHandler
{
public:
    const char* RetName() const; // retail 823A4160 (non-virtual here: the base chain is unmodelled)
    bool Unknown823A4170() const; // retail 823A4170 PROVISIONAL name: float at +0x48 lies strictly between +0x54 and +0x58 (raw offsets)
    // PROVISIONAL name (see the file comment). Constructor retail 823A42C0.
    struct LightParams
    {
        LightParams();
        bool Interpolate(const LightParams& a, const LightParams& b, float fT); // retail 823A4520 PROVISIONAL name
        bool HandleAttribute(int nKey, const RWS::CAttributeCursor& cursor); // retail 823A7318 PROVISIONAL name

        float m_afAMB[3];            // +0x00 'AMB' (RGB, 0..1)
        float m_afDIR[3];            // +0x0C 'DIR' (RGB, 0..1)
        float m_afSPEC[3];           // +0x18 'SPEC' (RGB, 0..1)
        float m_afBACK[3];           // +0x24 'BACK' (RGB, 0..1)
        float m_afSHAD[4];           // +0x30 'SHAD' (RGBA)
        float m_afAON[3];            // +0x40 'AON' (RGB, 0..1)
        float m_fAONB;               // +0x4C 'AONB'
        float m_afAOX[3];            // +0x50 'AOX' (RGB, 0..1)
        float m_fAOXB;               // +0x5C 'AOXB'
        float m_fBRI;                // +0x60 'BRI'
        float m_fCTR;                // +0x64 'CTR'
        float m_afCAMB[3];           // +0x68 'CAMB' (RGB, 0..1)
        float m_afCDIR[3];           // +0x74 'CDIR' (RGB, 0..1)
        float m_afUnknown80[3];      // +0x80 no attribute key (constructor: 0.5 each)
        float m_afCBKL[3];           // +0x8C 'CBKL' (RGB, 0..1)
        float m_fCCTR;               // +0x98 'CCTR'
        float m_afSGLO[3];           // +0x9C 'SGLO' (RGB, 0..1)
        float m_afVAMB[3];           // +0xA8 'VAMB' (RGB, 0..1)
        float m_afVDIR[3];           // +0xB4 'VDIR' (RGB, 0..1)
        float m_afVSPC[3];           // +0xC0 'VSPC' (RGB, 0..1)
        float m_afVBKL[3];           // +0xCC 'VBKL' (RGB, 0..1)
        float m_fVCTR;               // +0xD8 'VCTR'
        float m_afNAMB[3];           // +0xDC 'NAMB' (RGB, 0..1)
        float m_afNDIR[3];           // +0xE8 'NDIR' (RGB, 0..1)
        float m_afNBKL[3];           // +0xF4 'NBKL' (RGB, 0..1)
        float m_fNBRI;               // +0x100 'NBRI'
        float m_fNCTR;               // +0x104 'NCTR'
        float m_afPAMB[3];           // +0x108 'PAMB' (RGB, 0..1)
        float m_afPDIR[3];           // +0x114 'PDIR' (RGB, 0..1)
        float m_afPBKL[3];           // +0x120 'PBKL' (RGB, 0..1)
        float m_fPCTR;               // +0x12C 'PCTR'
        float m_afCTNT[3];           // +0x130 'CTNT' (RGB, 0..1)
        float m_afRFLD[3];           // +0x13C 'RFLD' (RGB, 0..1)
        float m_afRFLL[3];           // +0x148 'RFLL' (RGB, 0..1)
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

    // PROVISIONAL name (a guess from the keys COMN/COMX/COB/CD): 13 floats, four of these sit at +0x1064. Members are
    // named after the attribute keys their parser 823A8D60 reads.
    struct sCloudParams
    {
        bool HandleAttribute(int nKey, const RWS::CAttributeCursor& cursor); // retail 823A8D60 PROVISIONAL name

        float m_fGSS;  // +0x00 'GSS'
        float m_fCSS;  // +0x04 'CSS'
        float m_fCDA;  // +0x08 'CDA'
        float m_fCDB;  // +0x0C 'CDB'
        float m_fCCS;  // +0x10 'CCS'
        float m_fCDS;  // +0x14 'CDS'
        float m_fCOMN; // +0x18 'COMN'
        float m_fCOMX; // +0x1C 'COMX'
        float m_fCOB;  // +0x20 'COB'
        float m_fSSB;  // +0x24 'SSB'
        float m_fSSC;  // +0x28 'SSC'
        float m_fCD;   // +0x2C 'CD'
        float m_fMCB;  // +0x30 'MCB'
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
    sCloudParams m_Clouds[4]; // +0x1064 (SaveParams saves only [0])
    // +0x1134..+0x1434: four parallel 24-entry tables (HandleAttributes sets entry i of each in turn).
    float m_fUnknown1134[24][3]; // +0x1134 RGB 0..1
    float m_fUnknown1254[24];    // +0x1254
    float m_fUnknown12B4[24][3]; // +0x12B4 RGB 0..1
    float m_fUnknown13D4[24];    // +0x13D4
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
    float m_fIntensityMode;     // +0x1520 PROVISIONAL name: published as g_fIntensityMode by Update
    float m_fUnknown1524;       // +0x1524
    float m_fUnknown1528;       // +0x1528
    float m_fUnknown152C;       // +0x152C
    float m_fUnknown1530;       // +0x1530
    float m_fUnknown1534;       // +0x1534
    float m_fUnknown1538;       // +0x1538
    float m_fUnknown153C;       // +0x153C
    float m_fUnknown1540;       // +0x1540
    float m_fUnknown1544;       // +0x1544
    float m_fUnknown1548;        // +0x1548
    float m_fUnknown154C;        // +0x154C
    float m_fUnknown1550;        // +0x1550
    float m_fUnknown1554;        // +0x1554
    float m_fUnknown1558[3][3];  // +0x1558 RGB 0..1
    float m_fUnknown157C[36];    // +0x157C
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

// z:\rtw\depts\prog\libraries\shared\gamerenderer\cMovableLight.cpp (path from the retail assert in 823A5480)
// GameRenderer::cMovableLight: the time-of-day light direction/colour model, with its "Game Renderer" debug console
// tuning (sun/specular/backlight/shadow/flare angles and terrain colour scales per time of day).
#include "physics/vehiclepartnames.h" // header statics: this TU's initialiser run includes them
#include "character/characterconsts.h" // header statics: this TU's initialiser run includes them
#include "core/datadrive.h" // header statics: this TU's initialiser run includes them
#include "gamerenderer/cMovableLight.h"
#include "gamerenderer/cTestRenderer.h"
#include "graphicaldebug/console.h"
#include "fundamental/Fundamental.h"
#include "fundamental/cFile.h"
#include "fundamental/cString.h"
#include "fundamental/Vector.h"
#include "fundamental/maths.h"
#include "rwlegacy/src/plcore/bastream.h"
#include "rws/message.h"
#include "sim/cTimeOfDay.h"
#include <math.h>
#include <stdlib.h>
#include <wchar.h>

// The console-command tuning values and handlers have file scope (their matched names are global).
float g_fVehicleSpecularScale = 0.2f; // retail 82BA8F40
float g_fSunMiddayAngle = 80.0f; // retail 82BA8F44
float g_fSunMorningAngle = 70.0f; // retail 82BA8F48
float g_fSunMinAngle = 35.0f; // retail 82BA8F4C
float g_fSunMidnightAngle = 120.0f; // retail 82BA8F50
float g_fSpecMiddayAngle = 80.0f; // retail 82BA8F54
float g_fSpecMorningAngle = 70.0f; // retail 82BA8F58
float g_fSpecMinAngle = 35.0f; // retail 82BA8F5C
float g_fSpecMidnightAngle = 120.0f; // retail 82BA8F60
float g_fBacklightMiddayAngle = 80.0f; // retail 82BA8F64
float g_fBacklightMorningAngle = 65.0f; // retail 82BA8F68
float g_fBacklightMinAngle = 50.0f; // retail 82BA8F6C
float g_fBacklightMidnightAngle = 120.0f; // retail 82BA8F70
float g_fShadowMiddayAngle = 80.0f; // retail 82BA8F74
float g_fShadowMorningAngle = 70.0f; // retail 82BA8F78
float g_fShadowMinAngle = 50.0f; // retail 82BA8F7C
float g_fShadowMidnightAngle = 120.0f; // retail 82BA8F80
float g_fSunFlareMiddayAngle = 70.0f; // retail 82BA8F84
float g_fSunFlareMorningAngle = 30.0f; // retail 82BA8F88
float g_fSunFlareMinAngle = -1.0f; // retail 82BA8F8C
float g_fSunFlareMidnightAngle = -50.0f; // retail 82BA8F90
int g_nNewLightDirSettings = 1; // retail 82BA8F94
float g_fTerrainAmbientScaleMidday = 0.8f; // retail 82BA8F98
float g_fTerrainAmbientScaleMorning = 0.8f; // retail 82BA8F9C
float g_fTerrainAmbientScaleTwilight = 0.8f; // retail 82BA8FA0
float g_fTerrainAmbientScaleMidnight = 0.8f; // retail 82BA8FA4
float g_fTerrainDiffuseScaleMidday = 0.8f; // retail 82BA8FA8
float g_fTerrainDiffuseScaleMorning = 0.8f; // retail 82BA8FAC
float g_fTerrainDiffuseScaleTwilight = 1.3f; // retail 82BA8FB0
float g_fTerrainDiffuseScaleMidnight = 0.8f; // retail 82BA8FB4
float g_fTerrainSpecularScaleMidday = 1.0f; // retail 82BA8FB8
float g_fTerrainSpecularScaleMorning = 1.2f; // retail 82BA8FBC
float g_fTerrainSpecularScaleTwilight = 2.0f; // retail 82BA8FC0
float g_fTerrainSpecularScaleMidnight = 2.0f; // retail 82BA8FC4
float g_fTerrainBacklightScaleMidday = 1.2f; // retail 82BA8FC8
float g_fTerrainBacklightScaleMorning = 1.5f; // retail 82BA8FCC
float g_fTerrainBacklightScaleTwilight = 1.4f; // retail 82BA8FD0
float g_fTerrainBacklightScaleMidnight = 1.0f; // retail 82BA8FD4
int g_nVehicleSpecularMode = 0; // retail 82DE26E4
// PROVISIONAL names: the time of day (0..1) at which the dawn blends start (dusk is the literal 0.755), and the slope
// of the time-of-day warp at each quarter-day boundary (read by WarpTimeOfDay only; never written).
float g_fDawnTime = 0.245f; // retail 82BA8ED8
float g_afQuarterDaySlope[5] = {0.0f, 0.0f, 0.5f, 0.0f, 0.0f}; // retail 82CFF1A4
// PROVISIONAL name: published by Update from its member; set to 1.0 by this file's initialiser (from a shared constant).
float g_fUnknown14F4 = 1.0f; // retail 83077F10
// PROVISIONAL names (the stems of the members Update copies into them, +0x14F8..+0x1544): tuned values published
// for the sky/cloud rendering (read by retail 825AA008/825AA490); the initial values equal the constructor's defaults.
float g_fUnknown14F8 = 0.6f; // retail 82BA8EE8
float g_fUnknown14FC = 0.4f; // retail 82BA8EEC
float g_fUnknown1500 = 0.99f; // retail 82BA8EF0
float g_fUnknown1504 = 0.08f; // retail 82BA8EF4
float g_fUnknown1508 = 0.018f; // retail 82BA8EF8
float g_fUnknown150C = 0.3f; // retail 82BA8EFC
float g_fUnknown1510 = 0.12f; // retail 82BA8F00
float g_fUnknown1514 = 0.5f; // retail 82BA8F04
float g_fUnknown1518 = -0.25f; // retail 82BA8F08
float g_fUnknown151C = 0.09f; // retail 82BA8F0C
// PROVISIONAL name: one of the 20 floats Update copies from the instance (+0x1520); when it is exactly 1,
// IntensityToColour clamps the squared intensity to 1..100 instead of scaling it.
float g_fIntensityMode = -1.8f; // retail 82BA8F10
float g_fUnknown1524 = 1.8f; // retail 82BA8F14
float g_fUnknown1528 = 0.2f; // retail 82BA8F18
float g_fUnknown152C = 0.08f; // retail 82BA8F1C
float g_fUnknown1530 = 0.2f; // retail 82BA8F20
float g_fUnknown1534 = 0.6510417f; // retail 82BA8F24
float g_fUnknown1538 = 0.078125f; // retail 82BA8F28
float g_fUnknown153C = 0.05f; // retail 82BA8F2C
float g_fUnknown1540 = 0.1f; // retail 82BA8F30
float g_fUnknown1544 = 0.15f; // retail 82BA8F34

// retail 823A9148: console command "SunMiddayAngle".
void ConsoleCmd_SunMiddayAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSunMiddayAngle = (float)_wtof(pArgs);
}

// retail 823A9178: console command "SunMorningAngle".
void ConsoleCmd_SunMorningAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSunMorningAngle = (float)_wtof(pArgs);
}

// retail 823A91A8: console command "SunMinAngle".
void ConsoleCmd_SunMinAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSunMinAngle = (float)_wtof(pArgs);
}

// retail 823A91D8: console command "SunMidnightAngle".
void ConsoleCmd_SunMidnightAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSunMidnightAngle = (float)_wtof(pArgs);
}

// retail 823A9208: console command "SpecMiddayAngle".
void ConsoleCmd_SpecMiddayAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSpecMiddayAngle = (float)_wtof(pArgs);
}

// retail 823A9238: console command "SpecMorningAngle".
void ConsoleCmd_SpecMorningAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSpecMorningAngle = (float)_wtof(pArgs);
}

// retail 823A9268: console command "SpecMinAngle".
void ConsoleCmd_SpecMinAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSpecMinAngle = (float)_wtof(pArgs);
}

// retail 823A9298: console command "SpecMidnightAngle".
void ConsoleCmd_SpecMidnightAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSpecMidnightAngle = (float)_wtof(pArgs);
}

// retail 823A92C8: console command "BacklightMiddayAngle".
void ConsoleCmd_BacklightMiddayAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fBacklightMiddayAngle = (float)_wtof(pArgs);
}

// retail 823A92F8: console command "BacklightMorningAngle".
void ConsoleCmd_BacklightMorningAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fBacklightMorningAngle = (float)_wtof(pArgs);
}

// retail 823A9328: console command "BacklightMinAngle".
void ConsoleCmd_BacklightMinAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fBacklightMinAngle = (float)_wtof(pArgs);
}

// retail 823A9358: console command "BacklightMidnightAngle".
void ConsoleCmd_BacklightMidnightAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fBacklightMidnightAngle = (float)_wtof(pArgs);
}

// retail 823A9388: console command "ShadowMiddayAngle".
void ConsoleCmd_ShadowMiddayAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fShadowMiddayAngle = (float)_wtof(pArgs);
}

// retail 823A93B8: console command "ShadowMorningAngle".
void ConsoleCmd_ShadowMorningAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fShadowMorningAngle = (float)_wtof(pArgs);
}

// retail 823A93E8: console command "ShadowMinAngle".
void ConsoleCmd_ShadowMinAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fShadowMinAngle = (float)_wtof(pArgs);
}

// retail 823A9418: console command "ShadowMidnightAngle".
void ConsoleCmd_ShadowMidnightAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fShadowMidnightAngle = (float)_wtof(pArgs);
}

// retail 823A9448: console command "SunFlareMiddayAngle".
void ConsoleCmd_SunFlareMiddayAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSunFlareMiddayAngle = (float)_wtof(pArgs);
}

// retail 823A9478: console command "SunFlareMorningAngle".
void ConsoleCmd_SunFlareMorningAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSunFlareMorningAngle = (float)_wtof(pArgs);
}

// retail 823A94A8: console command "SunFlareMinAngle".
void ConsoleCmd_SunFlareMinAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSunFlareMinAngle = (float)_wtof(pArgs);
}

// retail 823A94D8: console command "SunFlareMidnightAngle".
void ConsoleCmd_SunFlareMidnightAngle(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSunFlareMidnightAngle = (float)_wtof(pArgs);
}

// retail 823A9508: console command "NewLightDirSettings".
void ConsoleCmd_NewLightDirSettings(void* /*pObject*/, wchar_t* pArgs)
{
    g_nNewLightDirSettings = _wtoi(pArgs);
}

// retail 823A9538: console command "TerrainAmbientScaleMidday".
void ConsoleCmd_TerrainAmbientScaleMidday(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainAmbientScaleMidday = (float)_wtof(pArgs);
}

// retail 823A9568: console command "TerrainAmbientScaleMorning".
void ConsoleCmd_TerrainAmbientScaleMorning(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainAmbientScaleMorning = (float)_wtof(pArgs);
}

// retail 823A9598: console command "TerrainAmbientScaleTwilight".
void ConsoleCmd_TerrainAmbientScaleTwilight(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainAmbientScaleTwilight = (float)_wtof(pArgs);
}

// retail 823A95C8: console command "TerrainAmbientScaleMidnight".
void ConsoleCmd_TerrainAmbientScaleMidnight(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainAmbientScaleMidnight = (float)_wtof(pArgs);
}

// retail 823A95F8: console command "TerrainDiffuseScaleMidday".
void ConsoleCmd_TerrainDiffuseScaleMidday(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainDiffuseScaleMidday = (float)_wtof(pArgs);
}

// retail 823A9628: console command "TerrainDiffuseScaleMorning".
void ConsoleCmd_TerrainDiffuseScaleMorning(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainDiffuseScaleMorning = (float)_wtof(pArgs);
}

// retail 823A9658: console command "TerrainDiffuseScaleTwilight".
void ConsoleCmd_TerrainDiffuseScaleTwilight(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainDiffuseScaleTwilight = (float)_wtof(pArgs);
}

// retail 823A9688: console command "TerrainDiffuseScaleMidnight".
void ConsoleCmd_TerrainDiffuseScaleMidnight(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainDiffuseScaleMidnight = (float)_wtof(pArgs);
}

// retail 823A96B8: console command "TerrainSpecularScaleMidday".
void ConsoleCmd_TerrainSpecularScaleMidday(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainSpecularScaleMidday = (float)_wtof(pArgs);
}

// retail 823A96E8: console command "TerrainSpecularScaleMorning".
void ConsoleCmd_TerrainSpecularScaleMorning(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainSpecularScaleMorning = (float)_wtof(pArgs);
}

// retail 823A9718: console command "TerrainSpecularScaleTwilight".
void ConsoleCmd_TerrainSpecularScaleTwilight(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainSpecularScaleTwilight = (float)_wtof(pArgs);
}

// retail 823A9748: console command "TerrainSpecularScaleMidnight".
void ConsoleCmd_TerrainSpecularScaleMidnight(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainSpecularScaleMidnight = (float)_wtof(pArgs);
}

// retail 823A9778: console command "TerrainBacklightScaleMidday".
void ConsoleCmd_TerrainBacklightScaleMidday(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainBacklightScaleMidday = (float)_wtof(pArgs);
}

// retail 823A97A8: console command "TerrainBacklightScaleMorning".
void ConsoleCmd_TerrainBacklightScaleMorning(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainBacklightScaleMorning = (float)_wtof(pArgs);
}

// retail 823A97D8: console command "TerrainBacklightScaleTwilight".
void ConsoleCmd_TerrainBacklightScaleTwilight(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainBacklightScaleTwilight = (float)_wtof(pArgs);
}

// retail 823A9808: console command "TerrainBacklightScaleMidnight".
void ConsoleCmd_TerrainBacklightScaleMidnight(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTerrainBacklightScaleMidnight = (float)_wtof(pArgs);
}

// retail 823A9838: console command "VehicleSpecularScale".
void ConsoleCmd_VehicleSpecularScale(void* /*pObject*/, wchar_t* pArgs)
{
    g_fVehicleSpecularScale = (float)_wtof(pArgs);
}

// retail 823A9868: console command "VehicleSpecularMode".
void ConsoleCmd_VehicleSpecularMode(void* /*pObject*/, wchar_t* pArgs)
{
    g_nVehicleSpecularMode = _wtoi(pArgs);
}


bool g_bShowMLDir = false; // retail 82DE26E1

// retail 823B04E0: console command "ShowMLDir".
void ConsoleCmd_ShowMLDir(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowMLDir = !g_bShowMLDir;
    if (g_bShowMLDir)
    {
        GDb::ConsoleOutput(L"Showing light direction ON");
        return;
    }
    GDb::ConsoleOutput(L"Showing light direction OFF");
}

namespace GameRenderer
{

// retail 82B22AD8: static initialiser registering the class with the RWS class factory.
RWS_REGISTERCLASS(cMovableLight, 0x1B14);

int cMovableLight::ms_nInstances;                  // retail 82DE26E8
cMovableLight* cMovableLight::ms_pFirstInstance;   // retail 82DE26EC

// retail 823A4160 (no .pdata)
const char* cMovableLight::RetClassName() const
{
    return "cMovableLight";
}

// An attribute entry's payload as a float (the stream is big-endian).
static inline float ReadFloatAttribute(const RWS::CAttributeCursor& cursor)
{
    unsigned int raw = cursor.m_pEntry->m_Data[0];
    RwMemNative32(&raw, 4);
    return *(float*)&raw;
}

// An attribute entry's payload as a packed ARGB colour word (the stream is big-endian).
static inline unsigned int ReadColourAttribute(const RWS::CAttributeCursor& cursor)
{
    unsigned int colour = cursor.m_pEntry->m_Data[0];
    RwMemNative32(&colour, 4);
    return colour;
}

// retail 823A41D8 (no .pdata; inlined in the parameter parsers) PROVISIONAL name: the red, green and blue bytes of a
// packed ARGB colour, scaled to 0..1.
static bool ColourToRGB(unsigned int colour, float* afRGB)
{
    afRGB[0] = ((colour >> 16) & 0xFF) * (1.0f / 255.0f);
    afRGB[1] = ((colour >> 8) & 0xFF) * (1.0f / 255.0f);
    afRGB[2] = (colour & 0xFF) * (1.0f / 255.0f);
    return true;
}

// The same for an XMFLOAT3 (VFX::sSkyScattering's colours).
static inline bool ColourToRGB(unsigned int colour, XMFLOAT3& rgb)
{
    rgb.x = ((colour >> 16) & 0xFF) * (1.0f / 255.0f);
    rgb.y = ((colour >> 8) & 0xFF) * (1.0f / 255.0f);
    rgb.z = (colour & 0xFF) * (1.0f / 255.0f);
    return true;
}

// retail 823A4248 (no .pdata) PROVISIONAL name: as ColourToRGB, with an opaque alpha (the colour's own is ignored).
static bool ColourToRGBA(unsigned int colour, float* afRGBA)
{
    afRGBA[3] = 1.0f;
    afRGBA[0] = ((colour >> 16) & 0xFF) * (1.0f / 255.0f);
    afRGBA[1] = ((colour >> 8) & 0xFF) * (1.0f / 255.0f);
    afRGBA[2] = (colour & 0xFF) * (1.0f / 255.0f);
    return true;
}

// retail 823A42C0
cMovableLight::LightParams::LightParams()
{
    m_afAMB[0] = 0.25f;
    m_afAMB[1] = 0.0f;
    m_afAMB[2] = 0.0f;
    m_afDIR[0] = 0.95f;
    m_afDIR[1] = 0.9f;
    m_afDIR[2] = 0.9f;
    m_afSHAD[0] = 0.0f;
    m_afSHAD[1] = 0.0f;
    m_afSHAD[2] = 0.0f;
    m_afSHAD[3] = 0.0f;
    m_afAON[0] = 0.0f;
    m_afAON[1] = 0.0f;
    m_afAON[2] = 0.0f;
    m_fAONB = 1.0f;
    m_afAOX[0] = 1.0f;
    m_afAOX[1] = 1.0f;
    m_afAOX[2] = 1.0f;
    m_fAOXB = 1.0f;
    m_fBRI = 0.0f;
    m_fCTR = 0.0f;
    m_afCAMB[0] = 0.25f;
    m_afCAMB[1] = 0.0f;
    m_afCAMB[2] = 0.0f;
    m_afCDIR[0] = 0.95f;
    m_afCDIR[1] = 0.9f;
    m_afCDIR[2] = 0.9f;
    m_afUnknown80[0] = 0.5f;
    m_afUnknown80[1] = 0.5f;
    m_afUnknown80[2] = 0.5f;
    m_afCBKL[0] = 0.0f;
    m_afCBKL[1] = 0.0f;
    m_afCBKL[2] = 0.0f;
    m_fCCTR = 0.0f;
    m_afSGLO[0] = 0.0f;
    m_afSGLO[1] = 0.0f;
    m_afSGLO[2] = 1.0f;
    m_afVAMB[0] = 0.25f;
    m_afVAMB[1] = 0.0f;
    m_afVAMB[2] = 0.0f;
    m_afVDIR[0] = 0.95f;
    m_afVDIR[1] = 0.9f;
    m_afVDIR[2] = 0.9f;
    m_afVSPC[0] = 0.0f;
    m_afVSPC[1] = 0.0f;
    m_afVSPC[2] = 0.0f;
    m_afVBKL[0] = 0.0f;
    m_afVBKL[1] = 0.0f;
    m_afVBKL[2] = 0.0f;
    m_fVCTR = 0.0f;
    m_afNAMB[0] = 0.25f;
    m_afNAMB[1] = 0.0f;
    m_afNAMB[2] = 0.0f;
    m_afNDIR[0] = 0.95f;
    m_afNDIR[1] = 0.9f;
    m_afNDIR[2] = 0.9f;
    m_afNBKL[0] = 0.0f;
    m_afNBKL[1] = 0.0f;
    m_afNBKL[2] = 0.0f;
    m_fNBRI = 0.0f;
    m_fNCTR = 0.0f;
    m_afPAMB[0] = 0.25f;
    m_afPAMB[1] = 0.0f;
    m_afPAMB[2] = 0.0f;
    m_afPDIR[0] = 0.95f;
    m_afPDIR[1] = 0.9f;
    m_afPDIR[2] = 0.9f;
    m_afPBKL[0] = 0.0f;
    m_afPBKL[1] = 0.0f;
    m_afPBKL[2] = 0.0f;
    m_fPCTR = 0.0f;
    m_afCTNT[0] = 0.95f;
    m_afCTNT[1] = 0.9f;
    m_afCTNT[2] = 0.9f;
    m_afRFLD[0] = 0.0f;
    m_afRFLD[1] = 0.0f;
    m_afRFLD[2] = 0.0f;
    m_afRFLL[0] = 0.0f;
    m_afRFLL[1] = 0.0f;
    m_afRFLL[2] = 0.0f;
}

// retail 823A4520 (no .pdata) PROVISIONAL name: every parameter linearly from a (fT = 0) to b (fT = 1).
bool cMovableLight::LightParams::Interpolate(const LightParams& a, const LightParams& b, float fT)
{
    m_afAMB[0] = (b.m_afAMB[0] - a.m_afAMB[0]) * fT + a.m_afAMB[0];
    m_afAMB[1] = (b.m_afAMB[1] - a.m_afAMB[1]) * fT + a.m_afAMB[1];
    m_afAMB[2] = (b.m_afAMB[2] - a.m_afAMB[2]) * fT + a.m_afAMB[2];
    m_afDIR[0] = (b.m_afDIR[0] - a.m_afDIR[0]) * fT + a.m_afDIR[0];
    m_afDIR[1] = (b.m_afDIR[1] - a.m_afDIR[1]) * fT + a.m_afDIR[1];
    m_afDIR[2] = (b.m_afDIR[2] - a.m_afDIR[2]) * fT + a.m_afDIR[2];
    m_afSPEC[0] = (b.m_afSPEC[0] - a.m_afSPEC[0]) * fT + a.m_afSPEC[0];
    m_afSPEC[1] = (b.m_afSPEC[1] - a.m_afSPEC[1]) * fT + a.m_afSPEC[1];
    m_afSPEC[2] = (b.m_afSPEC[2] - a.m_afSPEC[2]) * fT + a.m_afSPEC[2];
    m_afBACK[0] = (b.m_afBACK[0] - a.m_afBACK[0]) * fT + a.m_afBACK[0];
    m_afBACK[1] = (b.m_afBACK[1] - a.m_afBACK[1]) * fT + a.m_afBACK[1];
    m_afBACK[2] = (b.m_afBACK[2] - a.m_afBACK[2]) * fT + a.m_afBACK[2];
    m_afSHAD[0] = (b.m_afSHAD[0] - a.m_afSHAD[0]) * fT + a.m_afSHAD[0];
    m_afSHAD[1] = (b.m_afSHAD[1] - a.m_afSHAD[1]) * fT + a.m_afSHAD[1];
    m_afSHAD[2] = (b.m_afSHAD[2] - a.m_afSHAD[2]) * fT + a.m_afSHAD[2];
    m_afSHAD[3] = (b.m_afSHAD[3] - a.m_afSHAD[3]) * fT + a.m_afSHAD[3];
    m_afAON[0] = (b.m_afAON[0] - a.m_afAON[0]) * fT + a.m_afAON[0];
    m_afAON[1] = (b.m_afAON[1] - a.m_afAON[1]) * fT + a.m_afAON[1];
    m_afAON[2] = (b.m_afAON[2] - a.m_afAON[2]) * fT + a.m_afAON[2];
    m_fAONB = (b.m_fAONB - a.m_fAONB) * fT + a.m_fAONB;
    m_afAOX[0] = (b.m_afAOX[0] - a.m_afAOX[0]) * fT + a.m_afAOX[0];
    m_afAOX[1] = (b.m_afAOX[1] - a.m_afAOX[1]) * fT + a.m_afAOX[1];
    m_afAOX[2] = (b.m_afAOX[2] - a.m_afAOX[2]) * fT + a.m_afAOX[2];
    m_fAOXB = (b.m_fAOXB - a.m_fAOXB) * fT + a.m_fAOXB;
    m_fBRI = (b.m_fBRI - a.m_fBRI) * fT + a.m_fBRI;
    m_fCTR = (b.m_fCTR - a.m_fCTR) * fT + a.m_fCTR;
    m_afCAMB[0] = (b.m_afCAMB[0] - a.m_afCAMB[0]) * fT + a.m_afCAMB[0];
    m_afCAMB[1] = (b.m_afCAMB[1] - a.m_afCAMB[1]) * fT + a.m_afCAMB[1];
    m_afCAMB[2] = (b.m_afCAMB[2] - a.m_afCAMB[2]) * fT + a.m_afCAMB[2];
    m_afCDIR[0] = (b.m_afCDIR[0] - a.m_afCDIR[0]) * fT + a.m_afCDIR[0];
    m_afCDIR[1] = (b.m_afCDIR[1] - a.m_afCDIR[1]) * fT + a.m_afCDIR[1];
    m_afCDIR[2] = (b.m_afCDIR[2] - a.m_afCDIR[2]) * fT + a.m_afCDIR[2];
    m_afUnknown80[0] = (b.m_afUnknown80[0] - a.m_afUnknown80[0]) * fT + a.m_afUnknown80[0];
    m_afUnknown80[1] = (b.m_afUnknown80[1] - a.m_afUnknown80[1]) * fT + a.m_afUnknown80[1];
    m_afUnknown80[2] = (b.m_afUnknown80[2] - a.m_afUnknown80[2]) * fT + a.m_afUnknown80[2];
    m_afCBKL[0] = (b.m_afCBKL[0] - a.m_afCBKL[0]) * fT + a.m_afCBKL[0];
    m_afCBKL[1] = (b.m_afCBKL[1] - a.m_afCBKL[1]) * fT + a.m_afCBKL[1];
    m_afCBKL[2] = (b.m_afCBKL[2] - a.m_afCBKL[2]) * fT + a.m_afCBKL[2];
    m_fCCTR = (b.m_fCCTR - a.m_fCCTR) * fT + a.m_fCCTR;
    m_afSGLO[0] = (b.m_afSGLO[0] - a.m_afSGLO[0]) * fT + a.m_afSGLO[0];
    m_afSGLO[1] = (b.m_afSGLO[1] - a.m_afSGLO[1]) * fT + a.m_afSGLO[1];
    m_afSGLO[2] = (b.m_afSGLO[2] - a.m_afSGLO[2]) * fT + a.m_afSGLO[2];
    m_afVAMB[0] = (b.m_afVAMB[0] - a.m_afVAMB[0]) * fT + a.m_afVAMB[0];
    m_afVAMB[1] = (b.m_afVAMB[1] - a.m_afVAMB[1]) * fT + a.m_afVAMB[1];
    m_afVAMB[2] = (b.m_afVAMB[2] - a.m_afVAMB[2]) * fT + a.m_afVAMB[2];
    m_afVDIR[0] = (b.m_afVDIR[0] - a.m_afVDIR[0]) * fT + a.m_afVDIR[0];
    m_afVDIR[1] = (b.m_afVDIR[1] - a.m_afVDIR[1]) * fT + a.m_afVDIR[1];
    m_afVDIR[2] = (b.m_afVDIR[2] - a.m_afVDIR[2]) * fT + a.m_afVDIR[2];
    m_afVSPC[0] = (b.m_afVSPC[0] - a.m_afVSPC[0]) * fT + a.m_afVSPC[0];
    m_afVSPC[1] = (b.m_afVSPC[1] - a.m_afVSPC[1]) * fT + a.m_afVSPC[1];
    m_afVSPC[2] = (b.m_afVSPC[2] - a.m_afVSPC[2]) * fT + a.m_afVSPC[2];
    m_afVBKL[0] = (b.m_afVBKL[0] - a.m_afVBKL[0]) * fT + a.m_afVBKL[0];
    m_afVBKL[1] = (b.m_afVBKL[1] - a.m_afVBKL[1]) * fT + a.m_afVBKL[1];
    m_afVBKL[2] = (b.m_afVBKL[2] - a.m_afVBKL[2]) * fT + a.m_afVBKL[2];
    m_fVCTR = (b.m_fVCTR - a.m_fVCTR) * fT + a.m_fVCTR;
    m_afNAMB[0] = (b.m_afNAMB[0] - a.m_afNAMB[0]) * fT + a.m_afNAMB[0];
    m_afNAMB[1] = (b.m_afNAMB[1] - a.m_afNAMB[1]) * fT + a.m_afNAMB[1];
    m_afNAMB[2] = (b.m_afNAMB[2] - a.m_afNAMB[2]) * fT + a.m_afNAMB[2];
    m_afNDIR[0] = (b.m_afNDIR[0] - a.m_afNDIR[0]) * fT + a.m_afNDIR[0];
    m_afNDIR[1] = (b.m_afNDIR[1] - a.m_afNDIR[1]) * fT + a.m_afNDIR[1];
    m_afNDIR[2] = (b.m_afNDIR[2] - a.m_afNDIR[2]) * fT + a.m_afNDIR[2];
    m_afNBKL[0] = (b.m_afNBKL[0] - a.m_afNBKL[0]) * fT + a.m_afNBKL[0];
    m_afNBKL[1] = (b.m_afNBKL[1] - a.m_afNBKL[1]) * fT + a.m_afNBKL[1];
    m_afNBKL[2] = (b.m_afNBKL[2] - a.m_afNBKL[2]) * fT + a.m_afNBKL[2];
    m_fNBRI = (b.m_fNBRI - a.m_fNBRI) * fT + a.m_fNBRI;
    m_fNCTR = (b.m_fNCTR - a.m_fNCTR) * fT + a.m_fNCTR;
    m_afPAMB[0] = (b.m_afPAMB[0] - a.m_afPAMB[0]) * fT + a.m_afPAMB[0];
    m_afPAMB[1] = (b.m_afPAMB[1] - a.m_afPAMB[1]) * fT + a.m_afPAMB[1];
    m_afPAMB[2] = (b.m_afPAMB[2] - a.m_afPAMB[2]) * fT + a.m_afPAMB[2];
    m_afPDIR[0] = (b.m_afPDIR[0] - a.m_afPDIR[0]) * fT + a.m_afPDIR[0];
    m_afPDIR[1] = (b.m_afPDIR[1] - a.m_afPDIR[1]) * fT + a.m_afPDIR[1];
    m_afPDIR[2] = (b.m_afPDIR[2] - a.m_afPDIR[2]) * fT + a.m_afPDIR[2];
    m_afPBKL[0] = (b.m_afPBKL[0] - a.m_afPBKL[0]) * fT + a.m_afPBKL[0];
    m_afPBKL[1] = (b.m_afPBKL[1] - a.m_afPBKL[1]) * fT + a.m_afPBKL[1];
    m_afPBKL[2] = (b.m_afPBKL[2] - a.m_afPBKL[2]) * fT + a.m_afPBKL[2];
    m_fPCTR = (b.m_fPCTR - a.m_fPCTR) * fT + a.m_fPCTR;
    m_afCTNT[0] = (b.m_afCTNT[0] - a.m_afCTNT[0]) * fT + a.m_afCTNT[0];
    m_afCTNT[1] = (b.m_afCTNT[1] - a.m_afCTNT[1]) * fT + a.m_afCTNT[1];
    m_afCTNT[2] = (b.m_afCTNT[2] - a.m_afCTNT[2]) * fT + a.m_afCTNT[2];
    m_afRFLD[0] = (b.m_afRFLD[0] - a.m_afRFLD[0]) * fT + a.m_afRFLD[0];
    m_afRFLD[1] = (b.m_afRFLD[1] - a.m_afRFLD[1]) * fT + a.m_afRFLD[1];
    m_afRFLD[2] = (b.m_afRFLD[2] - a.m_afRFLD[2]) * fT + a.m_afRFLD[2];
    m_afRFLL[0] = (b.m_afRFLL[0] - a.m_afRFLL[0]) * fT + a.m_afRFLL[0];
    m_afRFLL[1] = (b.m_afRFLL[1] - a.m_afRFLL[1]) * fT + a.m_afRFLL[1];
    m_afRFLL[2] = (b.m_afRFLL[2] - a.m_afRFLL[2]) * fT + a.m_afRFLL[2];
    return true;
}

static const float kDegToRad = 0.017453292f;

// retail 823A4BD0 PROVISIONAL name: a colour scale for the time of day (0..1) from its midnight, twilight, morning and
// midday values. Each quarter day eases quadratically towards the half-day turning points, then the eight eighths of
// the day interpolate linearly between midnight, twilight, morning, midday and back.
static float BlendTimeOfDayScale(float fTime, float fMidnight, float fTwilight, float fMorning, float fMidday)
{
    float fQuarters = fTime * 4.0f;
    int nFrom = (int)floorf(fQuarters) & 3;
    int nTo = nFrom + 1;
    float fFraction = fQuarters - floorf(fQuarters);
    if (nFrom == 1 || nFrom == 3)
    {
        fFraction = 1.0f - fFraction;
        int nSwap = nFrom;
        nFrom = nTo;
        nTo = nSwap;
    }
    float fEased = ((float)nTo - (float)nFrom) * (fFraction * fFraction) + (float)nFrom;
    float fDay = fEased * 0.25f;
    float fEighths = (fDay - floorf(fDay)) * 8.0f;
    float afScale[8] = {fMidnight, (fMidnight + fTwilight) * 0.5f, fTwilight, fMorning,
                        fMidday,   fMorning,                         fTwilight, (fMidnight + fTwilight) * 0.5f};
    float fFrom = afScale[(int)floorf(fEighths) & 7];
    float fTo = afScale[((int)floorf(fEighths) + 1) & 7];
    return (fEighths - floorf(fEighths)) * (fTo - fFrom) + fFrom;
}

// retail 823A4D68 PROVISIONAL name: the unit direction for an elevation and a heading, both in degrees.
static Fun_Runtime::Vec3 AnglesToDirection(float fElevation, float fHeading)
{
    float fHeadingRad = fHeading * kDegToRad;
    float fSinHeading = sinf(fHeadingRad);
    float fCosHeading = cosf(fHeadingRad);
    float fElevationRad = fElevation * kDegToRad;
    Fun_Runtime::Vec3 vDir(0.0f, 0.0f, 0.0f);
    vDir.X() = cosf(fElevationRad) * fSinHeading;
    vDir.Y() = -sinf(fElevationRad);
    vDir.Z() = cosf(fElevationRad) * fCosHeading;
    return vDir;
}

// retail 823A4E40 PROVISIONAL name: a light direction for the time of day (0..1) from its elevation angles at midnight,
// at the low points (sunrise and sunset), in the morning/afternoon and at midday. Six directions round the compass
// are blended across the day; outside daylight it holds the midnight direction, or with bNightBlend eases into it.
static XMVECTOR BlendLightDirection(float fTime, float fMidnight, float fMin, float fMorning, float fMidday,
                                    bool bNightBlend)
{
    // ORIGINAL dead code: two directions computed and never used (retail keeps their sin/cos calls).
    Fun_Runtime::Vec3 vUnused1 = AnglesToDirection(fMidday, fMin);
    Fun_Runtime::Vec3 vUnused2 = AnglesToDirection(fMidnight, fMin);

    Fun_Runtime::Vec3 vSunrise = AnglesToDirection(fMin, -90.0f);
    Fun_Runtime::Vec3 vMorning = AnglesToDirection(fMorning, -45.0f);
    Fun_Runtime::Vec3 vMidday = AnglesToDirection(fMidday, 0.0f);
    Fun_Runtime::Vec3 vAfternoon = AnglesToDirection(fMorning, 45.0f);
    Fun_Runtime::Vec3 vSunset = AnglesToDirection(fMin, 90.0f);
    Fun_Runtime::Vec3 vMidnight = AnglesToDirection(fMidnight, 180.0f);

    XMVECTOR vResult = XMVectorSet(vMidnight.X(), vMidnight.Y(), vMidnight.Z(), 1.0f);
    if (fTime >= g_fDawnTime && fTime <= 0.5f)
    {
        float fBlend = (fTime - g_fDawnTime) * 3.9215686f;
        if (fBlend > 0.5f)
        {
            vResult = vMorning.m_Vector + (vMidday.m_Vector - vMorning.m_Vector) * ((fBlend - 0.5f) * 2.0f);
        }
        else
        {
            vResult = vSunrise.m_Vector + (vMorning.m_Vector - vSunrise.m_Vector) * (fBlend * 2.0f);
        }
    }
    if (fTime >= 0.5f && fTime <= 0.755f)
    {
        float fBlend = (fTime - 0.5f) * 3.9215686f;
        // ORIGINAL dead store: overwritten by both branches below.
        vResult = vMidday.m_Vector + (vSunset.m_Vector - vMidday.m_Vector) * fBlend;
        if (fBlend > 0.5f)
        {
            vResult = vAfternoon.m_Vector + (vSunset.m_Vector - vAfternoon.m_Vector) * ((fBlend - 0.5f) * 2.0f);
        }
        else
        {
            vResult = vMidday.m_Vector + (vAfternoon.m_Vector - vMidday.m_Vector) * (fBlend * 2.0f);
        }
    }
    if (fTime < g_fDawnTime || fTime > 0.755f)
    {
        if (bNightBlend)
        {
            Fun_Runtime::Vec3 vFrom = vSunset;
            float fNight = (fTime - 0.755f) * 4.0f;
            if (fTime < 0.5f)
            {
                vFrom = vSunrise;
                fNight = (g_fDawnTime - fTime) * 4.0f;
            }
            fNight = Fun_Runtime::Clamp(fNight * 8.0f, 0.0f, 1.0f);
            fNight = fNight * fNight * 3.0f + fNight * fNight * fNight * -2.0f;
            vResult = vFrom.m_Vector + (vMidnight.m_Vector - vFrom.m_Vector) * fNight;
        }
        else
        {
            vResult = vMidnight.m_Vector;
        }
    }
    vResult = XMVector3Normalize(vResult);
    return XMVectorSet(vResult.x, vResult.y, vResult.z, 0.0f);
}

// retail 823A52B8 (no .pdata) PROVISIONAL name: a grey colour (w = 0) from an intensity, squared and scaled (never
// below 0), or squared and clamped to 1..100 when g_fIntensityMode is 1.
static void IntensityToColour(XMVECTOR* pResult, float fIntensity, float fScale)
{
    float fSquared = fIntensity * fIntensity;
    float fScaled = fSquared * fScale;
    float fValue = fScaled < 0.0f ? 0.0f : fScaled;
    if (g_fIntensityMode == 1.0f)
    {
        fValue = Fun_Runtime::Clamp(fSquared, 1.0f, 100.0f);
    }
    *pResult = XMVectorSet(fValue, fValue, fValue, 0.0f);
}

// retail 823A5368 PROVISIONAL name: warps the time of day (any real, wrapped to 0..1) per quarter day, easing between
// a line through the quarter's start (slope g_afQuarterDaySlope[n]) and one through its end (slope [n + 1]).
static float WarpTimeOfDay(float fTime)
{
    float fQuarters = (fTime - floorf(fTime)) * 4.0f;
    int nQuarter = (int)floorf(fQuarters);
    float fStartSlope = g_afQuarterDaySlope[nQuarter];
    float fEndSlope = g_afQuarterDaySlope[nQuarter + 1];
    float fFraction = fQuarters - (float)nQuarter;
    // The exponent is the double 1 / (1 - 0.4f) in retail.
    const double dExponent = 1.0 / (1.0 - 0.4f);
    float fEase;
    if (fFraction > 0.5f)
    {
        fEase = 1.0f - (float)pow((double)((1.0f - fFraction) * 2.0f), dExponent) * 0.5f;
    }
    else
    {
        fEase = (float)pow((double)(fFraction * 2.0f), dExponent) * 0.5f;
    }
    float fStart = fFraction * fStartSlope;
    float fEnd = (fFraction - 1.0f) * fEndSlope + 1.0f;
    float fWarped = ((fEnd - fStart) * fEase + fStart + (float)nQuarter) * 0.25f;
    return fWarped - floorf(fWarped);
}

// retail 823A5480 PROVISIONAL name, not written yet (declared so Update can call it; static once written): blends the
// parameter blocks for the time of day and publishes the lighting.
void UpdateLighting(float fTime, cMovableLight::LightParams* pParams, cMovableLight::LightParams* pCurrent, float fC24,
                    float fC28, float fC2C, float fC30, cMovableLight::sScatteringParams* pScattering,
                    VFX::sSkyScattering* pSkyScattering, float f1054, float f1058, float f105C, float f1060,
                    float (*pf1134)[3], float* pf1254, float (*pf12B4)[3], float* pf13D4, float (*pf1434)[3],
                    float* pf1494, float* pf14B4, float* pf14D4, cMovableLight::sCloudParams* pClouds);

// retail 823A7318 (no .pdata)
bool cMovableLight::LightParams::HandleAttribute(int nKey, const RWS::CAttributeCursor& cursor)
{
    switch (nKey)
    {
    case 'AMB':
        ColourToRGB(ReadColourAttribute(cursor), m_afAMB);
        break;
    case 'DIR':
        ColourToRGB(ReadColourAttribute(cursor), m_afDIR);
        break;
    case 'SPEC':
        ColourToRGB(ReadColourAttribute(cursor), m_afSPEC);
        break;
    case 'BACK':
        ColourToRGB(ReadColourAttribute(cursor), m_afBACK);
        break;
    case 'SHAD':
    {
        unsigned int colour = ReadColourAttribute(cursor);
        ColourToRGB(colour, m_afSHAD);
        m_afSHAD[3] = (colour >> 24) * (1.0f / 255.0f);
        break;
    }
    case 'AON':
        ColourToRGB(ReadColourAttribute(cursor), m_afAON);
        break;
    case 'AONB':
        m_fAONB = ReadFloatAttribute(cursor);
        break;
    case 'AOX':
        ColourToRGB(ReadColourAttribute(cursor), m_afAOX);
        break;
    case 'AOXB':
        m_fAOXB = ReadFloatAttribute(cursor);
        break;
    case 'BRI':
        m_fBRI = ReadFloatAttribute(cursor);
        break;
    case 'CTR':
        m_fCTR = ReadFloatAttribute(cursor);
        break;
    case 'CAMB':
        ColourToRGB(ReadColourAttribute(cursor), m_afCAMB);
        break;
    case 'CDIR':
        ColourToRGB(ReadColourAttribute(cursor), m_afCDIR);
        break;
    case 'CBKL':
        ColourToRGB(ReadColourAttribute(cursor), m_afCBKL);
        break;
    case 'CCTR':
        m_fCCTR = ReadFloatAttribute(cursor);
        break;
    case 'SGLO':
        ColourToRGB(ReadColourAttribute(cursor), m_afSGLO);
        break;
    case 'VAMB':
        ColourToRGB(ReadColourAttribute(cursor), m_afVAMB);
        break;
    case 'VDIR':
        ColourToRGB(ReadColourAttribute(cursor), m_afVDIR);
        break;
    case 'VSPC':
        ColourToRGB(ReadColourAttribute(cursor), m_afVSPC);
        break;
    case 'VBKL':
        ColourToRGB(ReadColourAttribute(cursor), m_afVBKL);
        break;
    case 'VCTR':
        m_fVCTR = ReadFloatAttribute(cursor);
        break;
    case 'NAMB':
        ColourToRGB(ReadColourAttribute(cursor), m_afNAMB);
        break;
    case 'NDIR':
        ColourToRGB(ReadColourAttribute(cursor), m_afNDIR);
        break;
    case 'NBKL':
        ColourToRGB(ReadColourAttribute(cursor), m_afNBKL);
        break;
    case 'NBRI':
        m_fNBRI = ReadFloatAttribute(cursor);
        break;
    case 'NCTR':
        m_fNCTR = ReadFloatAttribute(cursor);
        break;
    case 'PAMB':
        ColourToRGB(ReadColourAttribute(cursor), m_afPAMB);
        break;
    case 'PDIR':
        ColourToRGB(ReadColourAttribute(cursor), m_afPDIR);
        break;
    case 'PBKL':
        ColourToRGB(ReadColourAttribute(cursor), m_afPBKL);
        break;
    case 'PCTR':
        m_fPCTR = ReadFloatAttribute(cursor);
        break;
    case 'CTNT':
        ColourToRGB(ReadColourAttribute(cursor), m_afCTNT);
        break;
    case 'RFLD':
        ColourToRGB(ReadColourAttribute(cursor), m_afRFLD);
        break;
    case 'RFLL':
        ColourToRGB(ReadColourAttribute(cursor), m_afRFLL);
        break;
    }
    return true;
}

// retail 823A84D8
bool cMovableLight::sScatteringParams::HandleAttribute(int nKey, const RWS::CAttributeCursor& cursor)
{
    switch (nKey)
    {
    case 'RAY':
        m_fRay = ReadFloatAttribute(cursor);
        break;
    case 'G':
        m_fG = ReadFloatAttribute(cursor);
        break;
    case 'KM':
        m_fKm = powf(10.0f, ReadFloatAttribute(cursor)) * 0.03f;
        break;
    case 'KR':
        m_fKr = powf(10.0f, ReadFloatAttribute(cursor)) * 0.0045f;
        break;
    case 'SUN':
        m_fSun = ReadFloatAttribute(cursor);
        break;
    case 'CAMH':
        m_fCamHeight = ReadFloatAttribute(cursor);
        break;
    }
    return true;
}

// retail 823A86E8 (no .pdata) PROVISIONAL name: sets one of a VFX::sSkyScattering block's members from its attribute key.
static bool HandleSkyScatteringAttribute(VFX::sSkyScattering& sky, int nKey, const RWS::CAttributeCursor& cursor)
{
    switch (nKey)
    {
    case 'AMB':
        ColourToRGB(ReadColourAttribute(cursor), sky.m_AMB);
        break;
    case 'BC':
        ColourToRGB(ReadColourAttribute(cursor), sky.m_BC);
        break;
    case 'BCB':
        sky.m_fBCB = ReadFloatAttribute(cursor);
        break;
    case 'DC':
        ColourToRGB(ReadColourAttribute(cursor), sky.m_DC);
        break;
    case 'DCB':
        sky.m_fDCB = ReadFloatAttribute(cursor);
        break;
    case 'AMBF':
        ColourToRGB(ReadColourAttribute(cursor), sky.m_AMBF);
        break;
    case 'BCF':
        ColourToRGB(ReadColourAttribute(cursor), sky.m_BCF);
        break;
    case 'AMBS':
        ColourToRGB(ReadColourAttribute(cursor), sky.m_AMBS);
        break;
    case 'BCS':
        ColourToRGB(ReadColourAttribute(cursor), sky.m_BCS);
        break;
    case 'AMBM':
        ColourToRGB(ReadColourAttribute(cursor), sky.m_AMBM);
        break;
    case 'BCM':
        ColourToRGB(ReadColourAttribute(cursor), sky.m_BCM);
        break;
    case 'SCB':
        sky.m_fSCB = ReadFloatAttribute(cursor);
        break;
    }
    return true;
}

// retail 823A8D60 (no .pdata)
bool cMovableLight::sCloudParams::HandleAttribute(int nKey, const RWS::CAttributeCursor& cursor)
{
    switch (nKey)
    {
    case 'GSS':
        m_fGSS = ReadFloatAttribute(cursor);
        break;
    case 'CSS':
        m_fCSS = ReadFloatAttribute(cursor);
        break;
    case 'CDA':
        m_fCDA = ReadFloatAttribute(cursor);
        break;
    case 'CDB':
        m_fCDB = ReadFloatAttribute(cursor);
        break;
    case 'CCS':
        m_fCCS = ReadFloatAttribute(cursor);
        break;
    case 'CDS':
        m_fCDS = ReadFloatAttribute(cursor);
        break;
    case 'COMN':
        m_fCOMN = ReadFloatAttribute(cursor);
        break;
    case 'COMX':
        m_fCOMX = ReadFloatAttribute(cursor);
        break;
    case 'COB':
        m_fCOB = ReadFloatAttribute(cursor);
        break;
    case 'SSB':
        m_fSSB = ReadFloatAttribute(cursor);
        break;
    case 'SSC':
        m_fSSC = ReadFloatAttribute(cursor);
        break;
    case 'CD':
        m_fCD = ReadFloatAttribute(cursor);
        break;
    case 'MCB':
        m_fMCB = ReadFloatAttribute(cursor);
        break;
    }
    return true;
}

// retail 823A9898
cMovableLight::cMovableLight(const RWS::CAttributePacket& /*attr*/)
{
    m_nUnknown20 = 0;
    m_nInstanceIndex = ms_nInstances;
    if (ms_nInstances == 0)
    {
        ms_pFirstInstance = this;
    }
    ++ms_nInstances;
    LinkMsg(RWS::iMsgRunningTick, 0x8000);

    const wchar_t* sCategory = L"Game Renderer";
    m_ShowMLDirCommand.Add(L"ShowMLDir", ConsoleCmd_ShowMLDir, 0,
                           L"Shows current movable light direction as an arron on-screen", sCategory, false, 0);
    m_SunMiddayAngleCommand.Add(L"SunMiddayAngle", ConsoleCmd_SunMiddayAngle, 0,
                                L"Sets the angle of the sun above the horizon at midday, in degrees", sCategory, false,
                                0);
    m_SunMorningAngleCommand.Add(
        L"SunMorningAngle", ConsoleCmd_SunMorningAngle, 0,
        L"Sets the angle of the sun above the horizon at mid-morning/mid-afternoon, in degrees", sCategory, false, 0);
    m_SunMinAngleCommand.Add(L"SunMinAngle", ConsoleCmd_SunMinAngle, 0,
                             L"Sets the angle of the sun above the horizon at dawn/dusk, in degrees", sCategory, false,
                             0);
    m_SunMidnightAngleCommand.Add(L"SunMidnightAngle", ConsoleCmd_SunMidnightAngle, 0,
                                  L"Sets the angle of the sun above the horizon at midnight, in degrees", sCategory,
                                  false, 0);
    m_SpecMiddayAngleCommand.Add(L"SpecMiddayAngle", ConsoleCmd_SpecMiddayAngle, 0,
                                 L"Sets the angle of the specular above the horizon at midday, in degrees", sCategory,
                                 false, 0);
    m_SpecMorningAngleCommand.Add(
        L"SpecMorningAngle", ConsoleCmd_SpecMorningAngle, 0,
        L"Sets the angle of the specular above the horizon at mid-morning/mid-afternoon, in degrees", sCategory, false,
        0);
    m_SpecMinAngleCommand.Add(L"SpecMinAngle", ConsoleCmd_SpecMinAngle, 0,
                              L"Sets the angle of the specular above the horizon at dawn/dusk, in degrees", sCategory,
                              false, 0);
    m_SpecMidnightAngleCommand.Add(L"SpecMidnightAngle", ConsoleCmd_SpecMidnightAngle, 0,
                                   L"Sets the angle of the specular above the horizon at midnight, in degrees",
                                   sCategory, false, 0);
    m_BacklightMiddayAngleCommand.Add(L"BacklightMiddayAngle", ConsoleCmd_BacklightMiddayAngle, 0,
                                      L"Sets the angle of the backlight above the horizon at midday, in degrees",
                                      sCategory, false, 0);
    m_BacklightMorningAngleCommand.Add(
        L"BacklightMorningAngle", ConsoleCmd_BacklightMorningAngle, 0,
        L"Sets the angle of the backlight above the horizon at mid-morning/mid-afternoon, in degrees", sCategory,
        false, 0);
    m_BacklightMinAngleCommand.Add(L"BacklightMinAngle", ConsoleCmd_BacklightMinAngle, 0,
                                   L"Sets the angle of the backlight above the horizon at dawn/dusk, in degrees",
                                   sCategory, false, 0);
    m_BacklightMidnightAngleCommand.Add(L"BacklightMidnightAngle", ConsoleCmd_BacklightMidnightAngle, 0,
                                        L"Sets the angle of the backlight above the horizon at midnight, in degrees",
                                        sCategory, false, 0);
    m_ShadowMiddayAngleCommand.Add(L"ShadowMiddayAngle", ConsoleCmd_ShadowMiddayAngle, 0,
                                   L"Sets the angle of the shadows above the horizon at midday, in degrees",
                                   sCategory, false, 0);
    m_ShadowMorningAngleCommand.Add(
        L"ShadowMorningAngle", ConsoleCmd_ShadowMorningAngle, 0,
        L"Sets the angle of the shadows above the horizon at mid-morning/mid-afternoon, in degrees", sCategory, false,
        0);
    m_ShadowMinAngleCommand.Add(L"ShadowMinAngle", ConsoleCmd_ShadowMinAngle, 0,
                                L"Sets the angle of the shadows above the horizon at dawn/dusk, in degrees", sCategory,
                                false, 0);
    m_ShadowMidnightAngleCommand.Add(L"ShadowMidnightAngle", ConsoleCmd_ShadowMidnightAngle, 0,
                                     L"Sets the angle of the shadows above the horizon at midnight, in degrees",
                                     sCategory, false, 0);
    m_SunFlareMiddayAngleCommand.Add(L"SunFlareMiddayAngle", ConsoleCmd_SunFlareMiddayAngle, 0,
                                     L"Sets the angle of the sun flare above the horizon at midday, in degrees",
                                     sCategory, false, 0);
    m_SunFlareMorningAngleCommand.Add(
        L"SunFlareMorningAngle", ConsoleCmd_SunFlareMorningAngle, 0,
        L"Sets the angle of the sun flare above the horizon at mid-morning/mid-afternoon, in degrees", sCategory,
        false, 0);
    m_SunFlareMinAngleCommand.Add(L"SunFlareMinAngle", ConsoleCmd_SunFlareMinAngle, 0,
                                  L"Sets the angle of the sun flare above the horizon at dawn/dusk, in degrees",
                                  sCategory, false, 0);
    m_SunFlareMidnightAngleCommand.Add(L"SunFlareMidnightAngle", ConsoleCmd_SunFlareMidnightAngle, 0,
                                       L"Sets the angle of the sun flare above the horizon at midnight, in degrees",
                                       sCategory, false, 0);
    m_NewLightDirSettingsCommand.Add(L"NewLightDirSettings", ConsoleCmd_NewLightDirSettings, 0,
                                     L"Enable/disable the new light direction settings with a 1/0.", sCategory, false,
                                     0);

    const wchar_t* sAmbientHelp = L"Sets the scale of the terrain ambient color relative to the default ambient color";
    m_TerrainAmbientScaleMiddayCommand.Add(L"TerrainAmbientScaleMidday", ConsoleCmd_TerrainAmbientScaleMidday, 0,
                                           sAmbientHelp, sCategory, false, 0);
    m_TerrainAmbientScaleMorningCommand.Add(L"TerrainAmbientScaleMorning", ConsoleCmd_TerrainAmbientScaleMorning, 0,
                                            sAmbientHelp, sCategory, false, 0);
    m_TerrainAmbientScaleTwilightCommand.Add(L"TerrainAmbientScaleTwilight", ConsoleCmd_TerrainAmbientScaleTwilight,
                                             0, sAmbientHelp, sCategory, false, 0);
    m_TerrainAmbientScaleMidnightCommand.Add(L"TerrainAmbientScaleMidnight", ConsoleCmd_TerrainAmbientScaleMidnight,
                                             0, sAmbientHelp, sCategory, false, 0);

    const wchar_t* sDiffuseHelp = L"Sets the scale of the terrain diffuse color relative to the default diffuse color";
    m_TerrainDiffuseScaleMiddayCommand.Add(L"TerrainDiffuseScaleMidday", ConsoleCmd_TerrainDiffuseScaleMidday, 0,
                                           sDiffuseHelp, sCategory, false, 0);
    m_TerrainDiffuseScaleMorningCommand.Add(L"TerrainDiffuseScaleMorning", ConsoleCmd_TerrainDiffuseScaleMorning, 0,
                                            sDiffuseHelp, sCategory, false, 0);
    m_TerrainDiffuseScaleTwilightCommand.Add(L"TerrainDiffuseScaleTwilight", ConsoleCmd_TerrainDiffuseScaleTwilight,
                                             0, sDiffuseHelp, sCategory, false, 0);
    m_TerrainDiffuseScaleMidnightCommand.Add(L"TerrainDiffuseScaleMidnight", ConsoleCmd_TerrainDiffuseScaleMidnight,
                                             0, sDiffuseHelp, sCategory, false, 0);

    const wchar_t* sSpecularHelp =
        L"Sets the scale of the terrain specular color relative to the default specular color";
    m_TerrainSpecularScaleMiddayCommand.Add(L"TerrainSpecularScaleMidday", ConsoleCmd_TerrainSpecularScaleMidday, 0,
                                            sSpecularHelp, sCategory, false, 0);
    m_TerrainSpecularScaleMorningCommand.Add(L"TerrainSpecularScaleMorning", ConsoleCmd_TerrainSpecularScaleMorning,
                                             0, sSpecularHelp, sCategory, false, 0);
    m_TerrainSpecularScaleTwilightCommand.Add(L"TerrainSpecularScaleTwilight",
                                              ConsoleCmd_TerrainSpecularScaleTwilight, 0, sSpecularHelp, sCategory,
                                              false, 0);
    m_TerrainSpecularScaleMidnightCommand.Add(L"TerrainSpecularScaleMidnight",
                                              ConsoleCmd_TerrainSpecularScaleMidnight, 0, sSpecularHelp, sCategory,
                                              false, 0);

    const wchar_t* sBacklightHelp =
        L"Sets the scale of the terrain backlight color relative to the default backlight color";
    m_TerrainBacklightScaleMiddayCommand.Add(L"TerrainBacklightScaleMidday", ConsoleCmd_TerrainBacklightScaleMidday,
                                             0, sBacklightHelp, sCategory, false, 0);
    m_TerrainBacklightScaleMorningCommand.Add(L"TerrainBacklightScaleMorning",
                                              ConsoleCmd_TerrainBacklightScaleMorning, 0, sBacklightHelp, sCategory,
                                              false, 0);
    m_TerrainBacklightScaleTwilightCommand.Add(L"TerrainBacklightScaleTwilight",
                                               ConsoleCmd_TerrainBacklightScaleTwilight, 0, sBacklightHelp, sCategory,
                                               false, 0);
    m_TerrainBacklightScaleMidnightCommand.Add(L"TerrainBacklightScaleMidnight",
                                               ConsoleCmd_TerrainBacklightScaleMidnight, 0, sBacklightHelp, sCategory,
                                               false, 0);

    m_VehicleSpecularScaleCommand.Add(L"VehicleSpecularScale", ConsoleCmd_VehicleSpecularScale, 0,
                                      L"Sets the scale of the vehicle specular relative to the default specular color",
                                      sCategory, false, 0);
    m_VehicleSpecularModeCommand.Add(L"VehicleSpecularMode", ConsoleCmd_VehicleSpecularMode, 0,
                                     L"Switch between separate specular and scaled mainlight specular", sCategory,
                                     false, 0);

    for (int i = 0; i < 8; ++i)
    {
        m_fUnknown1434[i][0] = 0.83f;
        m_fUnknown1434[i][1] = 0.36f;
        m_fUnknown1434[i][2] = 0.21f;
        m_fUnknown1494[i] = 8.0f;
        m_fUnknown14B4[i] = 20.0f;
        m_fUnknown14D4[i] = 1.0f;
    }

    m_fUnknown14F4 = 1.0f;
    m_fUnknown14F8 = 0.6f;
    m_fUnknown14FC = 0.4f;
    m_fUnknown1500 = 0.99f;
    m_fUnknown1504 = 0.08f;
    m_fUnknown1508 = 0.018f;
    m_fUnknown150C = 0.3f;
    m_fUnknown1510 = 0.12f;
    m_fUnknown1514 = 0.5f;
    m_fUnknown1518 = -0.25f;
    m_fUnknown151C = 0.09f;
    m_fIntensityMode = -1.8f;
    m_fUnknown1524 = 1.8f;
    m_fUnknown1528 = 0.2f;
    m_fUnknown152C = 0.08f;
    m_fUnknown1530 = 0.2f;
    m_fUnknown1534 = 0.6510417f;
    m_fUnknown1538 = 0.078125f;
    m_fUnknown153C = 0.05f;
    m_fUnknown1540 = 0.1f;
    m_fUnknown1544 = 0.15f;
}

// retail 823AAC28 (the members' destructors unregister the console commands and the random generator)
cMovableLight::~cMovableLight()
{
    --ms_nInstances;
    UnLinkMsg(RWS::iMsgRunningTick);
}

// retail 823AAFD0 (no .pdata): only the first instance follows the time of day.
void cMovableLight::HandleEvents(RWS::CMsg& msg)
{
    if (m_nInstanceIndex > 0)
    {
        return;
    }
    if (msg.Id == RWS::iMsgRunningTick.pEventId && g_pTimeOfDay != 0)
    {
        float fPhase = *(float*)((char*)g_pTimeOfDay + 0x48); // TODO typed member: cTimeOfDay::m_fPhase
        if (fPhase < 0.0f || fPhase >= 1.0f)
        {
            fPhase = 0.0f;
        }
        Update(fPhase);
    }
}

// retail 823AB038: each command sets one tuned parameter (most through the parameter blocks' own key parsers); if any
// was set, the lighting is recomputed for the current time of day. The command ids have no known names.
void cMovableLight::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cMovableLight";
    cursor.Step(0);
    bool bChanged = false;
    const RWS::CAttributePacket* pEntry = &attr;
    while (pEntry->m_nNextOffset != 0)
    {
        bool bHandled = true;
        switch (pEntry->m_nType)
        {
        case 0x1:
            m_Params[1].HandleAttribute('AMB', cursor);
            break;
        case 0x2:
            m_Params[1].HandleAttribute('DIR', cursor);
            break;
        case 0x3:
            m_Params[1].HandleAttribute('SPEC', cursor);
            break;
        case 0x4:
            m_Params[1].HandleAttribute('BACK', cursor);
            break;
        case 0x5:
            m_Params[1].HandleAttribute('SHAD', cursor);
            break;
        case 0x6:
            m_Params[1].HandleAttribute('AON', cursor);
            break;
        case 0x7:
            m_Params[1].HandleAttribute('AONB', cursor);
            break;
        case 0x8:
            m_Params[1].HandleAttribute('AOX', cursor);
            break;
        case 0x9:
            m_Params[1].HandleAttribute('AOXB', cursor);
            break;
        case 0xA:
            m_Params[1].HandleAttribute('BRI', cursor);
            break;
        case 0xB:
            m_Params[1].HandleAttribute('CTR', cursor);
            break;
        case 0xC:
            m_Params[1].HandleAttribute('CAMB', cursor);
            break;
        case 0xD:
            m_Params[1].HandleAttribute('CDIR', cursor);
            break;
        case 0xF:
            m_Params[1].HandleAttribute('CBKL', cursor);
            break;
        case 0x10:
            m_Params[1].HandleAttribute('CCTR', cursor);
            break;
        case 0x11:
            m_Params[1].HandleAttribute('SGLO', cursor);
            break;
        case 0x12:
            m_fUnknownC24 = ReadFloatAttribute(cursor);
            break;
        case 0x13:
            m_Params[1].HandleAttribute('VAMB', cursor);
            break;
        case 0x14:
            m_Params[1].HandleAttribute('VDIR', cursor);
            break;
        case 0x15:
            m_Params[1].HandleAttribute('VSPC', cursor);
            break;
        case 0x16:
            m_Params[1].HandleAttribute('VBKL', cursor);
            break;
        case 0x17:
            m_Params[1].HandleAttribute('VCTR', cursor);
            break;
        case 0x18:
            m_Params[1].HandleAttribute('NAMB', cursor);
            break;
        case 0x19:
            m_Params[1].HandleAttribute('NDIR', cursor);
            break;
        case 0x1A:
            m_Params[1].HandleAttribute('NBKL', cursor);
            break;
        case 0x1B:
            m_Params[1].HandleAttribute('NBRI', cursor);
            break;
        case 0x1C:
            m_Params[1].HandleAttribute('NCTR', cursor);
            break;
        case 0x1D:
            m_Params[1].HandleAttribute('PAMB', cursor);
            break;
        case 0x1E:
            m_Params[1].HandleAttribute('PDIR', cursor);
            break;
        case 0x1F:
            m_Params[1].HandleAttribute('PBKL', cursor);
            break;
        case 0x20:
            m_Params[1].HandleAttribute('PCTR', cursor);
            break;
        case 0x21:
            m_Params[1].HandleAttribute('CTNT', cursor);
            break;
        case 0x22:
            m_Params[1].HandleAttribute('RFLD', cursor);
            break;
        case 0x23:
            m_Params[1].HandleAttribute('RFLL', cursor);
            break;
        case 0x24:
            m_Params[2].HandleAttribute('AMB', cursor);
            break;
        case 0x25:
            m_Params[2].HandleAttribute('DIR', cursor);
            break;
        case 0x26:
            m_Params[2].HandleAttribute('SPEC', cursor);
            break;
        case 0x27:
            m_Params[2].HandleAttribute('BACK', cursor);
            break;
        case 0x28:
            m_Params[2].HandleAttribute('SHAD', cursor);
            break;
        case 0x29:
            m_Params[2].HandleAttribute('AON', cursor);
            break;
        case 0x2A:
            m_Params[2].HandleAttribute('AONB', cursor);
            break;
        case 0x2B:
            m_Params[2].HandleAttribute('AOX', cursor);
            break;
        case 0x2C:
            m_Params[2].HandleAttribute('AOXB', cursor);
            break;
        case 0x2D:
            m_Params[2].HandleAttribute('BRI', cursor);
            break;
        case 0x2E:
            m_Params[2].HandleAttribute('CTR', cursor);
            break;
        case 0x2F:
            m_Params[2].HandleAttribute('CAMB', cursor);
            break;
        case 0x30:
            m_Params[2].HandleAttribute('CDIR', cursor);
            break;
        case 0x32:
            m_Params[2].HandleAttribute('CBKL', cursor);
            break;
        case 0x33:
            m_Params[2].HandleAttribute('CCTR', cursor);
            break;
        case 0x34:
            m_Params[2].HandleAttribute('SGLO', cursor);
            break;
        case 0x35:
            m_Params[2].HandleAttribute('VAMB', cursor);
            break;
        case 0x36:
            m_Params[2].HandleAttribute('VDIR', cursor);
            break;
        case 0x38:
            m_Params[2].HandleAttribute('VBKL', cursor);
            break;
        case 0x39:
            m_Params[2].HandleAttribute('VCTR', cursor);
            break;
        case 0x3A:
            m_Params[2].HandleAttribute('NAMB', cursor);
            break;
        case 0x3B:
            m_Params[2].HandleAttribute('NDIR', cursor);
            break;
        case 0x3C:
            m_Params[2].HandleAttribute('NBKL', cursor);
            break;
        case 0x3D:
            m_Params[2].HandleAttribute('NBRI', cursor);
            break;
        case 0x3E:
            m_Params[2].HandleAttribute('NCTR', cursor);
            break;
        case 0x3F:
            m_Params[2].HandleAttribute('PAMB', cursor);
            break;
        case 0x40:
            m_Params[2].HandleAttribute('PDIR', cursor);
            break;
        case 0x41:
            m_Params[2].HandleAttribute('PBKL', cursor);
            break;
        case 0x42:
            m_Params[2].HandleAttribute('PCTR', cursor);
            break;
        case 0x43:
            m_Params[2].HandleAttribute('CTNT', cursor);
            break;
        case 0x44:
            m_Params[2].HandleAttribute('RFLD', cursor);
            break;
        case 0x45:
            m_Params[2].HandleAttribute('RFLL', cursor);
            break;
        case 0x46:
            m_Params[3].HandleAttribute('AMB', cursor);
            break;
        case 0x47:
            m_Params[3].HandleAttribute('DIR', cursor);
            break;
        case 0x48:
            m_Params[3].HandleAttribute('SPEC', cursor);
            break;
        case 0x49:
            m_Params[3].HandleAttribute('BACK', cursor);
            break;
        case 0x4A:
            m_Params[3].HandleAttribute('SHAD', cursor);
            break;
        case 0x4B:
            m_Params[3].HandleAttribute('AON', cursor);
            break;
        case 0x4C:
            m_Params[3].HandleAttribute('AONB', cursor);
            break;
        case 0x4D:
            m_Params[3].HandleAttribute('AOX', cursor);
            break;
        case 0x4E:
            m_Params[3].HandleAttribute('AOXB', cursor);
            break;
        case 0x4F:
            m_Params[3].HandleAttribute('BRI', cursor);
            break;
        case 0x50:
            m_Params[3].HandleAttribute('CTR', cursor);
            break;
        case 0x51:
            m_Params[3].HandleAttribute('CAMB', cursor);
            break;
        case 0x52:
            m_Params[3].HandleAttribute('CDIR', cursor);
            break;
        case 0x54:
            m_Params[3].HandleAttribute('CBKL', cursor);
            break;
        case 0x55:
            m_Params[3].HandleAttribute('CCTR', cursor);
            break;
        case 0x56:
            m_Params[3].HandleAttribute('SGLO', cursor);
            break;
        case 0x57:
            m_fUnknownC28 = ReadFloatAttribute(cursor);
            break;
        case 0x58:
            m_Params[3].HandleAttribute('VAMB', cursor);
            break;
        case 0x59:
            m_Params[3].HandleAttribute('VDIR', cursor);
            break;
        case 0x5B:
            m_Params[3].HandleAttribute('VBKL', cursor);
            break;
        case 0x5C:
            m_Params[3].HandleAttribute('VCTR', cursor);
            break;
        case 0x5D:
            m_Params[3].HandleAttribute('NAMB', cursor);
            break;
        case 0x5E:
            m_Params[3].HandleAttribute('NDIR', cursor);
            break;
        case 0x5F:
            m_Params[3].HandleAttribute('NBKL', cursor);
            break;
        case 0x60:
            m_Params[3].HandleAttribute('NBRI', cursor);
            break;
        case 0x61:
            m_Params[3].HandleAttribute('NCTR', cursor);
            break;
        case 0x62:
            m_Params[3].HandleAttribute('PAMB', cursor);
            break;
        case 0x63:
            m_Params[3].HandleAttribute('PDIR', cursor);
            break;
        case 0x64:
            m_Params[3].HandleAttribute('PBKL', cursor);
            break;
        case 0x65:
            m_Params[3].HandleAttribute('PCTR', cursor);
            break;
        case 0x66:
            m_Params[3].HandleAttribute('CTNT', cursor);
            break;
        case 0x67:
            m_Params[3].HandleAttribute('RFLD', cursor);
            break;
        case 0x68:
            m_Params[3].HandleAttribute('RFLL', cursor);
            break;
        case 0x69:
            m_Params[4].HandleAttribute('AMB', cursor);
            break;
        case 0x6A:
            m_Params[4].HandleAttribute('DIR', cursor);
            break;
        case 0x6B:
            m_Params[4].HandleAttribute('SPEC', cursor);
            break;
        case 0x6C:
            m_Params[4].HandleAttribute('BACK', cursor);
            break;
        case 0x6D:
            m_Params[4].HandleAttribute('SHAD', cursor);
            break;
        case 0x6E:
            m_Params[4].HandleAttribute('AON', cursor);
            break;
        case 0x6F:
            m_Params[4].HandleAttribute('AONB', cursor);
            break;
        case 0x70:
            m_Params[4].HandleAttribute('AOX', cursor);
            break;
        case 0x71:
            m_Params[4].HandleAttribute('AOXB', cursor);
            break;
        case 0x72:
            m_Params[4].HandleAttribute('BRI', cursor);
            break;
        case 0x73:
            m_Params[4].HandleAttribute('CTR', cursor);
            break;
        case 0x74:
            m_Params[4].HandleAttribute('CAMB', cursor);
            break;
        case 0x75:
            m_Params[4].HandleAttribute('CDIR', cursor);
            break;
        case 0x77:
            m_Params[4].HandleAttribute('CBKL', cursor);
            break;
        case 0x78:
            m_Params[4].HandleAttribute('CCTR', cursor);
            break;
        case 0x79:
            m_Params[4].HandleAttribute('SGLO', cursor);
            break;
        case 0x7A:
            m_Params[4].HandleAttribute('VAMB', cursor);
            break;
        case 0x7B:
            m_Params[4].HandleAttribute('VDIR', cursor);
            break;
        case 0x7D:
            m_Params[4].HandleAttribute('VBKL', cursor);
            break;
        case 0x7E:
            m_Params[4].HandleAttribute('VCTR', cursor);
            break;
        case 0x7F:
            m_Params[4].HandleAttribute('NAMB', cursor);
            break;
        case 0x80:
            m_Params[4].HandleAttribute('NDIR', cursor);
            break;
        case 0x81:
            m_Params[4].HandleAttribute('NBKL', cursor);
            break;
        case 0x82:
            m_Params[4].HandleAttribute('NBRI', cursor);
            break;
        case 0x83:
            m_Params[4].HandleAttribute('NCTR', cursor);
            break;
        case 0x84:
            m_Params[4].HandleAttribute('PAMB', cursor);
            break;
        case 0x85:
            m_Params[4].HandleAttribute('PDIR', cursor);
            break;
        case 0x86:
            m_Params[4].HandleAttribute('PBKL', cursor);
            break;
        case 0x87:
            m_Params[4].HandleAttribute('PCTR', cursor);
            break;
        case 0x88:
            m_Params[4].HandleAttribute('CTNT', cursor);
            break;
        case 0x89:
            m_Params[4].HandleAttribute('RFLD', cursor);
            break;
        case 0x8A:
            m_Params[4].HandleAttribute('RFLL', cursor);
            break;
        case 0x8B:
            m_Params[5].HandleAttribute('AMB', cursor);
            break;
        case 0x8C:
            m_Params[5].HandleAttribute('DIR', cursor);
            break;
        case 0x8D:
            m_Params[5].HandleAttribute('SPEC', cursor);
            break;
        case 0x8E:
            m_Params[5].HandleAttribute('BACK', cursor);
            break;
        case 0x8F:
            m_Params[5].HandleAttribute('SHAD', cursor);
            break;
        case 0x90:
            m_Params[5].HandleAttribute('AON', cursor);
            break;
        case 0x91:
            m_Params[5].HandleAttribute('AONB', cursor);
            break;
        case 0x92:
            m_Params[5].HandleAttribute('AOX', cursor);
            break;
        case 0x93:
            m_Params[5].HandleAttribute('AOXB', cursor);
            break;
        case 0x94:
            m_Params[5].HandleAttribute('BRI', cursor);
            break;
        case 0x95:
            m_Params[5].HandleAttribute('CTR', cursor);
            break;
        case 0x96:
            m_Params[5].HandleAttribute('CAMB', cursor);
            break;
        case 0x97:
            m_Params[5].HandleAttribute('CDIR', cursor);
            break;
        case 0x99:
            m_Params[5].HandleAttribute('CBKL', cursor);
            break;
        case 0x9A:
            m_Params[5].HandleAttribute('CCTR', cursor);
            break;
        case 0x9B:
            m_Params[5].HandleAttribute('SGLO', cursor);
            break;
        case 0x9C:
            m_fUnknownC2C = ReadFloatAttribute(cursor);
            break;
        case 0x9D:
            m_Params[5].HandleAttribute('VAMB', cursor);
            break;
        case 0x9E:
            m_Params[5].HandleAttribute('VDIR', cursor);
            break;
        case 0xA0:
            m_Params[5].HandleAttribute('VBKL', cursor);
            break;
        case 0xA1:
            m_Params[5].HandleAttribute('VCTR', cursor);
            break;
        case 0xA2:
            m_Params[5].HandleAttribute('NAMB', cursor);
            break;
        case 0xA3:
            m_Params[5].HandleAttribute('NDIR', cursor);
            break;
        case 0xA4:
            m_Params[5].HandleAttribute('NBKL', cursor);
            break;
        case 0xA5:
            m_Params[5].HandleAttribute('NBRI', cursor);
            break;
        case 0xA6:
            m_Params[5].HandleAttribute('NCTR', cursor);
            break;
        case 0xA7:
            m_Params[5].HandleAttribute('PAMB', cursor);
            break;
        case 0xA8:
            m_Params[5].HandleAttribute('PDIR', cursor);
            break;
        case 0xA9:
            m_Params[5].HandleAttribute('PBKL', cursor);
            break;
        case 0xAA:
            m_Params[5].HandleAttribute('PCTR', cursor);
            break;
        case 0xAB:
            m_Params[5].HandleAttribute('CTNT', cursor);
            break;
        case 0xAC:
            m_Params[5].HandleAttribute('RFLD', cursor);
            break;
        case 0xAD:
            m_Params[5].HandleAttribute('RFLL', cursor);
            break;
        case 0xAE:
            m_Params[6].HandleAttribute('AMB', cursor);
            break;
        case 0xAF:
            m_Params[6].HandleAttribute('DIR', cursor);
            break;
        case 0xB0:
            m_Params[6].HandleAttribute('SPEC', cursor);
            break;
        case 0xB1:
            m_Params[6].HandleAttribute('BACK', cursor);
            break;
        case 0xB2:
            m_Params[6].HandleAttribute('SHAD', cursor);
            break;
        case 0xB3:
            m_Params[6].HandleAttribute('AON', cursor);
            break;
        case 0xB4:
            m_Params[6].HandleAttribute('AONB', cursor);
            break;
        case 0xB5:
            m_Params[6].HandleAttribute('AOX', cursor);
            break;
        case 0xB6:
            m_Params[6].HandleAttribute('AOXB', cursor);
            break;
        case 0xB7:
            m_Params[6].HandleAttribute('BRI', cursor);
            break;
        case 0xB8:
            m_Params[6].HandleAttribute('CTR', cursor);
            break;
        case 0xB9:
            m_Params[6].HandleAttribute('CAMB', cursor);
            break;
        case 0xBA:
            m_Params[6].HandleAttribute('CDIR', cursor);
            break;
        case 0xBC:
            m_Params[6].HandleAttribute('CBKL', cursor);
            break;
        case 0xBD:
            m_Params[6].HandleAttribute('CCTR', cursor);
            break;
        case 0xBE:
            m_Params[6].HandleAttribute('SGLO', cursor);
            break;
        case 0xBF:
            m_Params[6].HandleAttribute('VAMB', cursor);
            break;
        case 0xC0:
            m_Params[6].HandleAttribute('VDIR', cursor);
            break;
        case 0xC2:
            m_Params[6].HandleAttribute('VBKL', cursor);
            break;
        case 0xC3:
            m_Params[6].HandleAttribute('VCTR', cursor);
            break;
        case 0xC4:
            m_Params[6].HandleAttribute('NAMB', cursor);
            break;
        case 0xC5:
            m_Params[6].HandleAttribute('NDIR', cursor);
            break;
        case 0xC6:
            m_Params[6].HandleAttribute('NBKL', cursor);
            break;
        case 0xC7:
            m_Params[6].HandleAttribute('NBRI', cursor);
            break;
        case 0xC8:
            m_Params[6].HandleAttribute('NCTR', cursor);
            break;
        case 0xC9:
            m_Params[6].HandleAttribute('PAMB', cursor);
            break;
        case 0xCA:
            m_Params[6].HandleAttribute('PDIR', cursor);
            break;
        case 0xCB:
            m_Params[6].HandleAttribute('PBKL', cursor);
            break;
        case 0xCC:
            m_Params[6].HandleAttribute('PCTR', cursor);
            break;
        case 0xCD:
            m_Params[6].HandleAttribute('CTNT', cursor);
            break;
        case 0xCE:
            m_Params[6].HandleAttribute('RFLD', cursor);
            break;
        case 0xCF:
            m_Params[6].HandleAttribute('RFLL', cursor);
            break;
        case 0xD0:
            m_Params[7].HandleAttribute('AMB', cursor);
            break;
        case 0xD1:
            m_Params[7].HandleAttribute('DIR', cursor);
            break;
        case 0xD2:
            m_Params[7].HandleAttribute('SPEC', cursor);
            break;
        case 0xD3:
            m_Params[7].HandleAttribute('BACK', cursor);
            break;
        case 0xD4:
            m_Params[7].HandleAttribute('SHAD', cursor);
            break;
        case 0xD5:
            m_Params[7].HandleAttribute('AON', cursor);
            break;
        case 0xD6:
            m_Params[7].HandleAttribute('AONB', cursor);
            break;
        case 0xD7:
            m_Params[7].HandleAttribute('AOX', cursor);
            break;
        case 0xD8:
            m_Params[7].HandleAttribute('AOXB', cursor);
            break;
        case 0xD9:
            m_Params[7].HandleAttribute('BRI', cursor);
            break;
        case 0xDA:
            m_Params[7].HandleAttribute('CTR', cursor);
            break;
        case 0xDB:
            m_Params[7].HandleAttribute('CAMB', cursor);
            break;
        case 0xDC:
            m_Params[7].HandleAttribute('CDIR', cursor);
            break;
        case 0xDE:
            m_Params[7].HandleAttribute('CBKL', cursor);
            break;
        case 0xDF:
            m_Params[7].HandleAttribute('CCTR', cursor);
            break;
        case 0xE0:
            m_Params[7].HandleAttribute('SGLO', cursor);
            break;
        case 0xE1:
            m_fUnknownC30 = ReadFloatAttribute(cursor);
            break;
        case 0xE2:
            m_Params[7].HandleAttribute('VAMB', cursor);
            break;
        case 0xE3:
            m_Params[7].HandleAttribute('VDIR', cursor);
            break;
        case 0xE5:
            m_Params[7].HandleAttribute('VBKL', cursor);
            break;
        case 0xE6:
            m_Params[7].HandleAttribute('VCTR', cursor);
            break;
        case 0xE7:
            m_Params[7].HandleAttribute('NAMB', cursor);
            break;
        case 0xE8:
            m_Params[7].HandleAttribute('NDIR', cursor);
            break;
        case 0xE9:
            m_Params[7].HandleAttribute('NBKL', cursor);
            break;
        case 0xEA:
            m_Params[7].HandleAttribute('NBRI', cursor);
            break;
        case 0xEB:
            m_Params[7].HandleAttribute('NCTR', cursor);
            break;
        case 0xEC:
            m_Params[7].HandleAttribute('PAMB', cursor);
            break;
        case 0xED:
            m_Params[7].HandleAttribute('PDIR', cursor);
            break;
        case 0xEE:
            m_Params[7].HandleAttribute('PBKL', cursor);
            break;
        case 0xEF:
            m_Params[7].HandleAttribute('PCTR', cursor);
            break;
        case 0xF0:
            m_Params[7].HandleAttribute('CTNT', cursor);
            break;
        case 0xF1:
            m_Params[7].HandleAttribute('RFLD', cursor);
            break;
        case 0xF2:
            m_Params[7].HandleAttribute('RFLL', cursor);
            break;
        case 0xF3:
            m_Params[0].HandleAttribute('AMB', cursor);
            break;
        case 0xF4:
            m_Params[0].HandleAttribute('DIR', cursor);
            break;
        case 0xF5:
            m_Params[0].HandleAttribute('SPEC', cursor);
            break;
        case 0xF6:
            m_Params[0].HandleAttribute('BACK', cursor);
            break;
        case 0xF7:
            m_Params[0].HandleAttribute('SHAD', cursor);
            break;
        case 0xF8:
            m_Params[0].HandleAttribute('AON', cursor);
            break;
        case 0xF9:
            m_Params[0].HandleAttribute('AONB', cursor);
            break;
        case 0xFA:
            m_Params[0].HandleAttribute('AOX', cursor);
            break;
        case 0xFB:
            m_Params[0].HandleAttribute('AOXB', cursor);
            break;
        case 0xFC:
            m_Params[0].HandleAttribute('BRI', cursor);
            break;
        case 0xFD:
            m_Params[0].HandleAttribute('CTR', cursor);
            break;
        case 0xFE:
            m_Params[0].HandleAttribute('CAMB', cursor);
            break;
        case 0xFF:
            m_Params[0].HandleAttribute('CDIR', cursor);
            break;
        case 0x101:
            m_Params[0].HandleAttribute('CBKL', cursor);
            break;
        case 0x102:
            m_Params[0].HandleAttribute('CCTR', cursor);
            break;
        case 0x103:
            m_Params[0].HandleAttribute('SGLO', cursor);
            break;
        case 0x104:
            m_Params[0].HandleAttribute('VAMB', cursor);
            break;
        case 0x105:
            m_Params[0].HandleAttribute('VDIR', cursor);
            break;
        case 0x107:
            m_Params[0].HandleAttribute('VBKL', cursor);
            break;
        case 0x108:
            m_Params[0].HandleAttribute('VCTR', cursor);
            break;
        case 0x109:
            m_Params[0].HandleAttribute('NAMB', cursor);
            break;
        case 0x10A:
            m_Params[0].HandleAttribute('NDIR', cursor);
            break;
        case 0x10B:
            m_Params[0].HandleAttribute('NBKL', cursor);
            break;
        case 0x10C:
            m_Params[0].HandleAttribute('NBRI', cursor);
            break;
        case 0x10D:
            m_Params[0].HandleAttribute('NCTR', cursor);
            break;
        case 0x10E:
            m_Params[0].HandleAttribute('PAMB', cursor);
            break;
        case 0x10F:
            m_Params[0].HandleAttribute('PDIR', cursor);
            break;
        case 0x110:
            m_Params[0].HandleAttribute('PBKL', cursor);
            break;
        case 0x111:
            m_Params[0].HandleAttribute('PCTR', cursor);
            break;
        case 0x112:
            m_Params[0].HandleAttribute('CTNT', cursor);
            break;
        case 0x113:
            m_Params[0].HandleAttribute('RFLD', cursor);
            break;
        case 0x114:
            m_Params[0].HandleAttribute('RFLL', cursor);
            break;
        case 0x115:
            m_Current.HandleAttribute('AMB', cursor);
            break;
        case 0x116:
            m_Current.HandleAttribute('DIR', cursor);
            break;
        case 0x117:
            m_Current.HandleAttribute('SPEC', cursor);
            break;
        case 0x118:
            m_Current.HandleAttribute('BACK', cursor);
            break;
        case 0x119:
            m_Current.HandleAttribute('SHAD', cursor);
            break;
        case 0x11A:
            m_Current.HandleAttribute('AON', cursor);
            break;
        case 0x11B:
            m_Current.HandleAttribute('AONB', cursor);
            break;
        case 0x11C:
            m_Current.HandleAttribute('AOX', cursor);
            break;
        case 0x11D:
            m_Current.HandleAttribute('AOXB', cursor);
            break;
        case 0x11E:
            m_Current.HandleAttribute('BRI', cursor);
            break;
        case 0x11F:
            m_Current.HandleAttribute('CTR', cursor);
            break;
        case 0x120:
            m_Current.HandleAttribute('CAMB', cursor);
            break;
        case 0x121:
            m_Current.HandleAttribute('CDIR', cursor);
            break;
        case 0x123:
            m_Current.HandleAttribute('CBKL', cursor);
            break;
        case 0x124:
            m_Current.HandleAttribute('CCTR', cursor);
            break;
        case 0x125:
            m_Current.HandleAttribute('SGLO', cursor);
            break;
        case 0x126:
            m_Current.HandleAttribute('VAMB', cursor);
            break;
        case 0x127:
            m_Current.HandleAttribute('VDIR', cursor);
            break;
        case 0x129:
            m_Current.HandleAttribute('VBKL', cursor);
            break;
        case 0x12A:
            m_Current.HandleAttribute('VCTR', cursor);
            break;
        case 0x12B:
            m_Current.HandleAttribute('NAMB', cursor);
            break;
        case 0x12C:
            m_Current.HandleAttribute('NDIR', cursor);
            break;
        case 0x12D:
            m_Current.HandleAttribute('NBKL', cursor);
            break;
        case 0x12E:
            m_Current.HandleAttribute('NBRI', cursor);
            break;
        case 0x12F:
            m_Current.HandleAttribute('NCTR', cursor);
            break;
        case 0x130:
            m_Current.HandleAttribute('PAMB', cursor);
            break;
        case 0x131:
            m_Current.HandleAttribute('PDIR', cursor);
            break;
        case 0x132:
            m_Current.HandleAttribute('PBKL', cursor);
            break;
        case 0x133:
            m_Current.HandleAttribute('PCTR', cursor);
            break;
        case 0x134:
            m_Scattering[1].HandleAttribute('CAMH', cursor);
            break;
        case 0x135:
            m_Scattering[1].HandleAttribute('RAY', cursor);
            break;
        case 0x136:
            m_Scattering[1].HandleAttribute('KR', cursor);
            break;
        case 0x137:
            m_Scattering[1].HandleAttribute('KM', cursor);
            break;
        case 0x138:
            m_Scattering[1].HandleAttribute('SUN', cursor);
            break;
        case 0x139:
            m_Scattering[1].HandleAttribute('G', cursor);
            break;
        case 0x13A:
            m_Scattering[2].HandleAttribute('CAMH', cursor);
            break;
        case 0x13B:
            m_Scattering[2].HandleAttribute('RAY', cursor);
            break;
        case 0x13C:
            m_Scattering[2].HandleAttribute('KR', cursor);
            break;
        case 0x13D:
            m_Scattering[2].HandleAttribute('KM', cursor);
            break;
        case 0x13E:
            m_Scattering[2].HandleAttribute('SUN', cursor);
            break;
        case 0x13F:
            m_Scattering[2].HandleAttribute('G', cursor);
            break;
        case 0x140:
            m_Scattering[3].HandleAttribute('CAMH', cursor);
            break;
        case 0x141:
            m_Scattering[3].HandleAttribute('RAY', cursor);
            break;
        case 0x142:
            m_Scattering[3].HandleAttribute('KR', cursor);
            break;
        case 0x143:
            m_Scattering[3].HandleAttribute('KM', cursor);
            break;
        case 0x144:
            m_Scattering[3].HandleAttribute('SUN', cursor);
            break;
        case 0x145:
            m_Scattering[3].HandleAttribute('G', cursor);
            break;
        case 0x146:
            m_Scattering[0].HandleAttribute('CAMH', cursor);
            break;
        case 0x147:
            m_Scattering[0].HandleAttribute('RAY', cursor);
            break;
        case 0x148:
            m_Scattering[0].HandleAttribute('KR', cursor);
            break;
        case 0x149:
            m_Scattering[0].HandleAttribute('KM', cursor);
            break;
        case 0x14A:
            m_Scattering[0].HandleAttribute('SUN', cursor);
            break;
        case 0x14B:
            m_Scattering[0].HandleAttribute('G', cursor);
            break;
        case 0x14C:
            HandleSkyScatteringAttribute(m_SkyScattering[1], 'AMB', cursor);
            break;
        case 0x14D:
            HandleSkyScatteringAttribute(m_SkyScattering[1], 'BC', cursor);
            break;
        case 0x14E:
            HandleSkyScatteringAttribute(m_SkyScattering[1], 'AMBF', cursor);
            break;
        case 0x14F:
            HandleSkyScatteringAttribute(m_SkyScattering[1], 'BCF', cursor);
            break;
        case 0x150:
            HandleSkyScatteringAttribute(m_SkyScattering[1], 'AMBS', cursor);
            break;
        case 0x151:
            HandleSkyScatteringAttribute(m_SkyScattering[1], 'BCS', cursor);
            break;
        case 0x152:
            HandleSkyScatteringAttribute(m_SkyScattering[1], 'AMBM', cursor);
            break;
        case 0x153:
            HandleSkyScatteringAttribute(m_SkyScattering[1], 'BCM', cursor);
            break;
        case 0x154:
            HandleSkyScatteringAttribute(m_SkyScattering[1], 'BCB', cursor);
            break;
        case 0x155:
            HandleSkyScatteringAttribute(m_SkyScattering[1], 'DC', cursor);
            break;
        case 0x156:
            HandleSkyScatteringAttribute(m_SkyScattering[1], 'DCB', cursor);
            break;
        case 0x157:
            m_fUnknown1054 = ReadFloatAttribute(cursor);
            break;
        case 0x158:
            HandleSkyScatteringAttribute(m_SkyScattering[1], 'SCB', cursor);
            break;
        case 0x159:
            HandleSkyScatteringAttribute(m_SkyScattering[2], 'AMB', cursor);
            break;
        case 0x15A:
            HandleSkyScatteringAttribute(m_SkyScattering[2], 'BC', cursor);
            break;
        case 0x15B:
            HandleSkyScatteringAttribute(m_SkyScattering[2], 'AMBF', cursor);
            break;
        case 0x15C:
            HandleSkyScatteringAttribute(m_SkyScattering[2], 'BCF', cursor);
            break;
        case 0x15D:
            HandleSkyScatteringAttribute(m_SkyScattering[2], 'AMBS', cursor);
            break;
        case 0x15E:
            HandleSkyScatteringAttribute(m_SkyScattering[2], 'BCS', cursor);
            break;
        case 0x15F:
            HandleSkyScatteringAttribute(m_SkyScattering[2], 'AMBM', cursor);
            break;
        case 0x160:
            HandleSkyScatteringAttribute(m_SkyScattering[2], 'BCM', cursor);
            break;
        case 0x161:
            HandleSkyScatteringAttribute(m_SkyScattering[2], 'BCB', cursor);
            break;
        case 0x162:
            HandleSkyScatteringAttribute(m_SkyScattering[2], 'DC', cursor);
            break;
        case 0x163:
            HandleSkyScatteringAttribute(m_SkyScattering[2], 'DCB', cursor);
            break;
        case 0x164:
            HandleSkyScatteringAttribute(m_SkyScattering[2], 'SCB', cursor);
            break;
        case 0x165:
            HandleSkyScatteringAttribute(m_SkyScattering[3], 'AMB', cursor);
            break;
        case 0x166:
            HandleSkyScatteringAttribute(m_SkyScattering[3], 'BC', cursor);
            break;
        case 0x167:
            HandleSkyScatteringAttribute(m_SkyScattering[3], 'AMBF', cursor);
            break;
        case 0x168:
            HandleSkyScatteringAttribute(m_SkyScattering[3], 'BCF', cursor);
            break;
        case 0x169:
            HandleSkyScatteringAttribute(m_SkyScattering[3], 'AMBS', cursor);
            break;
        case 0x16A:
            HandleSkyScatteringAttribute(m_SkyScattering[3], 'BCS', cursor);
            break;
        case 0x16B:
            HandleSkyScatteringAttribute(m_SkyScattering[3], 'AMBM', cursor);
            break;
        case 0x16C:
            HandleSkyScatteringAttribute(m_SkyScattering[3], 'BCM', cursor);
            break;
        case 0x16D:
            HandleSkyScatteringAttribute(m_SkyScattering[3], 'BCB', cursor);
            break;
        case 0x16E:
            HandleSkyScatteringAttribute(m_SkyScattering[3], 'DC', cursor);
            break;
        case 0x16F:
            HandleSkyScatteringAttribute(m_SkyScattering[3], 'DCB', cursor);
            break;
        case 0x170:
            m_fUnknown1058 = ReadFloatAttribute(cursor);
            break;
        case 0x171:
            HandleSkyScatteringAttribute(m_SkyScattering[3], 'SCB', cursor);
            break;
        case 0x172:
            HandleSkyScatteringAttribute(m_SkyScattering[4], 'AMB', cursor);
            break;
        case 0x173:
            HandleSkyScatteringAttribute(m_SkyScattering[4], 'BC', cursor);
            break;
        case 0x174:
            HandleSkyScatteringAttribute(m_SkyScattering[4], 'AMBF', cursor);
            break;
        case 0x175:
            HandleSkyScatteringAttribute(m_SkyScattering[4], 'BCF', cursor);
            break;
        case 0x176:
            HandleSkyScatteringAttribute(m_SkyScattering[4], 'AMBS', cursor);
            break;
        case 0x177:
            HandleSkyScatteringAttribute(m_SkyScattering[4], 'BCS', cursor);
            break;
        case 0x178:
            HandleSkyScatteringAttribute(m_SkyScattering[4], 'AMBM', cursor);
            break;
        case 0x179:
            HandleSkyScatteringAttribute(m_SkyScattering[4], 'BCM', cursor);
            break;
        case 0x17A:
            HandleSkyScatteringAttribute(m_SkyScattering[4], 'BCB', cursor);
            break;
        case 0x17B:
            HandleSkyScatteringAttribute(m_SkyScattering[4], 'DC', cursor);
            break;
        case 0x17C:
            HandleSkyScatteringAttribute(m_SkyScattering[4], 'DCB', cursor);
            break;
        case 0x17D:
            HandleSkyScatteringAttribute(m_SkyScattering[4], 'SCB', cursor);
            break;
        case 0x17E:
            HandleSkyScatteringAttribute(m_SkyScattering[5], 'AMB', cursor);
            break;
        case 0x17F:
            HandleSkyScatteringAttribute(m_SkyScattering[5], 'BC', cursor);
            break;
        case 0x180:
            HandleSkyScatteringAttribute(m_SkyScattering[5], 'AMBF', cursor);
            break;
        case 0x181:
            HandleSkyScatteringAttribute(m_SkyScattering[5], 'BCF', cursor);
            break;
        case 0x182:
            HandleSkyScatteringAttribute(m_SkyScattering[5], 'AMBS', cursor);
            break;
        case 0x183:
            HandleSkyScatteringAttribute(m_SkyScattering[5], 'BCS', cursor);
            break;
        case 0x184:
            HandleSkyScatteringAttribute(m_SkyScattering[5], 'AMBM', cursor);
            break;
        case 0x185:
            HandleSkyScatteringAttribute(m_SkyScattering[5], 'BCM', cursor);
            break;
        case 0x186:
            HandleSkyScatteringAttribute(m_SkyScattering[5], 'BCB', cursor);
            break;
        case 0x187:
            HandleSkyScatteringAttribute(m_SkyScattering[5], 'DC', cursor);
            break;
        case 0x188:
            HandleSkyScatteringAttribute(m_SkyScattering[5], 'DCB', cursor);
            break;
        case 0x189:
            m_fUnknown105C = ReadFloatAttribute(cursor);
            break;
        case 0x18A:
            HandleSkyScatteringAttribute(m_SkyScattering[5], 'SCB', cursor);
            break;
        case 0x18B:
            HandleSkyScatteringAttribute(m_SkyScattering[6], 'AMB', cursor);
            break;
        case 0x18C:
            HandleSkyScatteringAttribute(m_SkyScattering[6], 'BC', cursor);
            break;
        case 0x18D:
            HandleSkyScatteringAttribute(m_SkyScattering[6], 'AMBF', cursor);
            break;
        case 0x18E:
            HandleSkyScatteringAttribute(m_SkyScattering[6], 'BCF', cursor);
            break;
        case 0x18F:
            HandleSkyScatteringAttribute(m_SkyScattering[6], 'AMBS', cursor);
            break;
        case 0x190:
            HandleSkyScatteringAttribute(m_SkyScattering[6], 'BCS', cursor);
            break;
        case 0x191:
            HandleSkyScatteringAttribute(m_SkyScattering[6], 'AMBM', cursor);
            break;
        case 0x192:
            HandleSkyScatteringAttribute(m_SkyScattering[6], 'BCM', cursor);
            break;
        case 0x193:
            HandleSkyScatteringAttribute(m_SkyScattering[6], 'BCB', cursor);
            break;
        case 0x194:
            HandleSkyScatteringAttribute(m_SkyScattering[6], 'DC', cursor);
            break;
        case 0x195:
            HandleSkyScatteringAttribute(m_SkyScattering[6], 'DCB', cursor);
            break;
        case 0x196:
            HandleSkyScatteringAttribute(m_SkyScattering[6], 'SCB', cursor);
            break;
        case 0x197:
            HandleSkyScatteringAttribute(m_SkyScattering[7], 'AMB', cursor);
            break;
        case 0x198:
            HandleSkyScatteringAttribute(m_SkyScattering[7], 'BC', cursor);
            break;
        case 0x199:
            HandleSkyScatteringAttribute(m_SkyScattering[7], 'AMBF', cursor);
            break;
        case 0x19A:
            HandleSkyScatteringAttribute(m_SkyScattering[7], 'BCF', cursor);
            break;
        case 0x19B:
            HandleSkyScatteringAttribute(m_SkyScattering[7], 'AMBS', cursor);
            break;
        case 0x19C:
            HandleSkyScatteringAttribute(m_SkyScattering[7], 'BCS', cursor);
            break;
        case 0x19D:
            HandleSkyScatteringAttribute(m_SkyScattering[7], 'AMBM', cursor);
            break;
        case 0x19E:
            HandleSkyScatteringAttribute(m_SkyScattering[7], 'BCM', cursor);
            break;
        case 0x19F:
            HandleSkyScatteringAttribute(m_SkyScattering[7], 'BCB', cursor);
            break;
        case 0x1A0:
            HandleSkyScatteringAttribute(m_SkyScattering[7], 'DC', cursor);
            break;
        case 0x1A1:
            HandleSkyScatteringAttribute(m_SkyScattering[7], 'DCB', cursor);
            break;
        case 0x1A2:
            m_fUnknown1060 = ReadFloatAttribute(cursor);
            break;
        case 0x1A3:
            HandleSkyScatteringAttribute(m_SkyScattering[7], 'SCB', cursor);
            break;
        case 0x1A4:
            HandleSkyScatteringAttribute(m_SkyScattering[0], 'AMB', cursor);
            break;
        case 0x1A5:
            HandleSkyScatteringAttribute(m_SkyScattering[0], 'BC', cursor);
            break;
        case 0x1A6:
            HandleSkyScatteringAttribute(m_SkyScattering[0], 'AMBF', cursor);
            break;
        case 0x1A7:
            HandleSkyScatteringAttribute(m_SkyScattering[0], 'BCF', cursor);
            break;
        case 0x1A8:
            HandleSkyScatteringAttribute(m_SkyScattering[0], 'AMBS', cursor);
            break;
        case 0x1A9:
            HandleSkyScatteringAttribute(m_SkyScattering[0], 'BCS', cursor);
            break;
        case 0x1AA:
            HandleSkyScatteringAttribute(m_SkyScattering[0], 'AMBM', cursor);
            break;
        case 0x1AB:
            HandleSkyScatteringAttribute(m_SkyScattering[0], 'BCM', cursor);
            break;
        case 0x1AC:
            HandleSkyScatteringAttribute(m_SkyScattering[0], 'BCB', cursor);
            break;
        case 0x1AD:
            HandleSkyScatteringAttribute(m_SkyScattering[0], 'DC', cursor);
            break;
        case 0x1AE:
            HandleSkyScatteringAttribute(m_SkyScattering[0], 'DCB', cursor);
            break;
        case 0x1AF:
            HandleSkyScatteringAttribute(m_SkyScattering[0], 'SCB', cursor);
            break;
        case 0x1B0:
            m_Clouds[1].HandleAttribute('GSS', cursor);
            break;
        case 0x1B1:
            m_Clouds[1].HandleAttribute('CSS', cursor);
            break;
        case 0x1B2:
            m_Clouds[1].HandleAttribute('CDA', cursor);
            break;
        case 0x1B3:
            m_Clouds[1].HandleAttribute('CDB', cursor);
            break;
        case 0x1B4:
            m_Clouds[1].HandleAttribute('CCS', cursor);
            break;
        case 0x1B5:
            m_Clouds[1].HandleAttribute('CDS', cursor);
            break;
        case 0x1B6:
            m_Clouds[1].HandleAttribute('COMN', cursor);
            break;
        case 0x1B7:
            m_Clouds[1].HandleAttribute('COMX', cursor);
            break;
        case 0x1B8:
            m_Clouds[1].HandleAttribute('COB', cursor);
            break;
        case 0x1B9:
            m_Clouds[1].HandleAttribute('SSB', cursor);
            break;
        case 0x1BA:
            m_Clouds[1].HandleAttribute('SSC', cursor);
            break;
        case 0x1BB:
            m_Clouds[1].HandleAttribute('CD', cursor);
            break;
        case 0x1BC:
            m_Clouds[1].HandleAttribute('MCB', cursor);
            break;
        case 0x1BD:
            m_Clouds[2].HandleAttribute('GSS', cursor);
            break;
        case 0x1BE:
            m_Clouds[2].HandleAttribute('CSS', cursor);
            break;
        case 0x1BF:
            m_Clouds[2].HandleAttribute('CDA', cursor);
            break;
        case 0x1C0:
            m_Clouds[2].HandleAttribute('CDB', cursor);
            break;
        case 0x1C1:
            m_Clouds[2].HandleAttribute('CCS', cursor);
            break;
        case 0x1C2:
            m_Clouds[2].HandleAttribute('CDS', cursor);
            break;
        case 0x1C3:
            m_Clouds[2].HandleAttribute('COMN', cursor);
            break;
        case 0x1C4:
            m_Clouds[2].HandleAttribute('COMX', cursor);
            break;
        case 0x1C5:
            m_Clouds[2].HandleAttribute('COB', cursor);
            break;
        case 0x1C6:
            m_Clouds[2].HandleAttribute('SSB', cursor);
            break;
        case 0x1C7:
            m_Clouds[2].HandleAttribute('SSC', cursor);
            break;
        case 0x1C8:
            m_Clouds[2].HandleAttribute('CD', cursor);
            break;
        case 0x1C9:
            m_Clouds[2].HandleAttribute('MCB', cursor);
            break;
        case 0x1CA:
            m_Clouds[3].HandleAttribute('GSS', cursor);
            break;
        case 0x1CB:
            m_Clouds[3].HandleAttribute('CSS', cursor);
            break;
        case 0x1CC:
            m_Clouds[3].HandleAttribute('CDA', cursor);
            break;
        case 0x1CD:
            m_Clouds[3].HandleAttribute('CDB', cursor);
            break;
        case 0x1CE:
            m_Clouds[3].HandleAttribute('CCS', cursor);
            break;
        case 0x1CF:
            m_Clouds[3].HandleAttribute('CDS', cursor);
            break;
        case 0x1D0:
            m_Clouds[3].HandleAttribute('COMN', cursor);
            break;
        case 0x1D1:
            m_Clouds[3].HandleAttribute('COMX', cursor);
            break;
        case 0x1D2:
            m_Clouds[3].HandleAttribute('COB', cursor);
            break;
        case 0x1D3:
            m_Clouds[3].HandleAttribute('SSB', cursor);
            break;
        case 0x1D4:
            m_Clouds[3].HandleAttribute('SSC', cursor);
            break;
        case 0x1D5:
            m_Clouds[3].HandleAttribute('CD', cursor);
            break;
        case 0x1D6:
            m_Clouds[3].HandleAttribute('MCB', cursor);
            break;
        case 0x1D7:
            m_Clouds[0].HandleAttribute('GSS', cursor);
            break;
        case 0x1D8:
            m_Clouds[0].HandleAttribute('CSS', cursor);
            break;
        case 0x1D9:
            m_Clouds[0].HandleAttribute('CDA', cursor);
            break;
        case 0x1DA:
            m_Clouds[0].HandleAttribute('CDB', cursor);
            break;
        case 0x1DB:
            m_Clouds[0].HandleAttribute('CCS', cursor);
            break;
        case 0x1DC:
            m_Clouds[0].HandleAttribute('CDS', cursor);
            break;
        case 0x1DD:
            m_Clouds[0].HandleAttribute('COMN', cursor);
            break;
        case 0x1DE:
            m_Clouds[0].HandleAttribute('COMX', cursor);
            break;
        case 0x1DF:
            m_Clouds[0].HandleAttribute('COB', cursor);
            break;
        case 0x1E0:
            m_Clouds[0].HandleAttribute('SSB', cursor);
            break;
        case 0x1E1:
            m_Clouds[0].HandleAttribute('SSC', cursor);
            break;
        case 0x1E2:
            m_Clouds[0].HandleAttribute('CD', cursor);
            break;
        case 0x1E3:
            m_Clouds[0].HandleAttribute('MCB', cursor);
            break;
        case 0x1E4:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[0]);
            break;
        case 0x1E5:
            m_fUnknown1254[0] = ReadFloatAttribute(cursor);
            break;
        case 0x1E6:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[0]);
            break;
        case 0x1E7:
            m_fUnknown13D4[0] = ReadFloatAttribute(cursor);
            break;
        case 0x1E8:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[1]);
            break;
        case 0x1E9:
            m_fUnknown1254[1] = ReadFloatAttribute(cursor);
            break;
        case 0x1EA:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[1]);
            break;
        case 0x1EB:
            m_fUnknown13D4[1] = ReadFloatAttribute(cursor);
            break;
        case 0x1EC:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[2]);
            break;
        case 0x1ED:
            m_fUnknown1254[2] = ReadFloatAttribute(cursor);
            break;
        case 0x1EE:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[2]);
            break;
        case 0x1EF:
            m_fUnknown13D4[2] = ReadFloatAttribute(cursor);
            break;
        case 0x1F0:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[3]);
            break;
        case 0x1F1:
            m_fUnknown1254[3] = ReadFloatAttribute(cursor);
            break;
        case 0x1F2:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[3]);
            break;
        case 0x1F3:
            m_fUnknown13D4[3] = ReadFloatAttribute(cursor);
            break;
        case 0x1F4:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[4]);
            break;
        case 0x1F5:
            m_fUnknown1254[4] = ReadFloatAttribute(cursor);
            break;
        case 0x1F6:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[4]);
            break;
        case 0x1F7:
            m_fUnknown13D4[4] = ReadFloatAttribute(cursor);
            break;
        case 0x1F8:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[5]);
            break;
        case 0x1F9:
            m_fUnknown1254[5] = ReadFloatAttribute(cursor);
            break;
        case 0x1FA:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[5]);
            break;
        case 0x1FB:
            m_fUnknown13D4[5] = ReadFloatAttribute(cursor);
            break;
        case 0x1FC:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[6]);
            break;
        case 0x1FD:
            m_fUnknown1254[6] = ReadFloatAttribute(cursor);
            break;
        case 0x1FE:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[6]);
            break;
        case 0x1FF:
            m_fUnknown13D4[6] = ReadFloatAttribute(cursor);
            break;
        case 0x200:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[7]);
            break;
        case 0x201:
            m_fUnknown1254[7] = ReadFloatAttribute(cursor);
            break;
        case 0x202:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[7]);
            break;
        case 0x203:
            m_fUnknown13D4[7] = ReadFloatAttribute(cursor);
            break;
        case 0x204:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[8]);
            break;
        case 0x205:
            m_fUnknown1254[8] = ReadFloatAttribute(cursor);
            break;
        case 0x206:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[8]);
            break;
        case 0x207:
            m_fUnknown13D4[8] = ReadFloatAttribute(cursor);
            break;
        case 0x208:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[9]);
            break;
        case 0x209:
            m_fUnknown1254[9] = ReadFloatAttribute(cursor);
            break;
        case 0x20A:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[9]);
            break;
        case 0x20B:
            m_fUnknown13D4[9] = ReadFloatAttribute(cursor);
            break;
        case 0x20C:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[10]);
            break;
        case 0x20D:
            m_fUnknown1254[10] = ReadFloatAttribute(cursor);
            break;
        case 0x20E:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[10]);
            break;
        case 0x20F:
            m_fUnknown13D4[10] = ReadFloatAttribute(cursor);
            break;
        case 0x210:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[11]);
            break;
        case 0x211:
            m_fUnknown1254[11] = ReadFloatAttribute(cursor);
            break;
        case 0x212:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[11]);
            break;
        case 0x213:
            m_fUnknown13D4[11] = ReadFloatAttribute(cursor);
            break;
        case 0x214:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[12]);
            break;
        case 0x215:
            m_fUnknown1254[12] = ReadFloatAttribute(cursor);
            break;
        case 0x216:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[12]);
            break;
        case 0x217:
            m_fUnknown13D4[12] = ReadFloatAttribute(cursor);
            break;
        case 0x218:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[13]);
            break;
        case 0x219:
            m_fUnknown1254[13] = ReadFloatAttribute(cursor);
            break;
        case 0x21A:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[13]);
            break;
        case 0x21B:
            m_fUnknown13D4[13] = ReadFloatAttribute(cursor);
            break;
        case 0x21C:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[14]);
            break;
        case 0x21D:
            m_fUnknown1254[14] = ReadFloatAttribute(cursor);
            break;
        case 0x21E:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[14]);
            break;
        case 0x21F:
            m_fUnknown13D4[14] = ReadFloatAttribute(cursor);
            break;
        case 0x220:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[15]);
            break;
        case 0x221:
            m_fUnknown1254[15] = ReadFloatAttribute(cursor);
            break;
        case 0x222:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[15]);
            break;
        case 0x223:
            m_fUnknown13D4[15] = ReadFloatAttribute(cursor);
            break;
        case 0x224:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[16]);
            break;
        case 0x225:
            m_fUnknown1254[16] = ReadFloatAttribute(cursor);
            break;
        case 0x226:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[16]);
            break;
        case 0x227:
            m_fUnknown13D4[16] = ReadFloatAttribute(cursor);
            break;
        case 0x228:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[17]);
            break;
        case 0x229:
            m_fUnknown1254[17] = ReadFloatAttribute(cursor);
            break;
        case 0x22A:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[17]);
            break;
        case 0x22B:
            m_fUnknown13D4[17] = ReadFloatAttribute(cursor);
            break;
        case 0x22C:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[18]);
            break;
        case 0x22D:
            m_fUnknown1254[18] = ReadFloatAttribute(cursor);
            break;
        case 0x22E:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[18]);
            break;
        case 0x22F:
            m_fUnknown13D4[18] = ReadFloatAttribute(cursor);
            break;
        case 0x230:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[19]);
            break;
        case 0x231:
            m_fUnknown1254[19] = ReadFloatAttribute(cursor);
            break;
        case 0x232:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[19]);
            break;
        case 0x233:
            m_fUnknown13D4[19] = ReadFloatAttribute(cursor);
            break;
        case 0x234:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[20]);
            break;
        case 0x235:
            m_fUnknown1254[20] = ReadFloatAttribute(cursor);
            break;
        case 0x236:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[20]);
            break;
        case 0x237:
            m_fUnknown13D4[20] = ReadFloatAttribute(cursor);
            break;
        case 0x238:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[21]);
            break;
        case 0x239:
            m_fUnknown1254[21] = ReadFloatAttribute(cursor);
            break;
        case 0x23A:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[21]);
            break;
        case 0x23B:
            m_fUnknown13D4[21] = ReadFloatAttribute(cursor);
            break;
        case 0x23C:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[22]);
            break;
        case 0x23D:
            m_fUnknown1254[22] = ReadFloatAttribute(cursor);
            break;
        case 0x23E:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[22]);
            break;
        case 0x23F:
            m_fUnknown13D4[22] = ReadFloatAttribute(cursor);
            break;
        case 0x240:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1134[23]);
            break;
        case 0x241:
            m_fUnknown1254[23] = ReadFloatAttribute(cursor);
            break;
        case 0x242:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown12B4[23]);
            break;
        case 0x243:
            m_fUnknown13D4[23] = ReadFloatAttribute(cursor);
            break;
        case 0x244:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1434[1]);
            break;
        case 0x245:
            m_fUnknown1494[1] = ReadFloatAttribute(cursor);
            break;
        case 0x246:
            m_fUnknown14B4[1] = ReadFloatAttribute(cursor);
            break;
        case 0x247:
            m_fUnknown14D4[1] = ReadFloatAttribute(cursor);
            break;
        case 0x248:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1434[2]);
            break;
        case 0x249:
            m_fUnknown1494[2] = ReadFloatAttribute(cursor);
            break;
        case 0x24A:
            m_fUnknown14B4[2] = ReadFloatAttribute(cursor);
            break;
        case 0x24B:
            m_fUnknown14D4[2] = ReadFloatAttribute(cursor);
            break;
        case 0x24C:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1434[3]);
            break;
        case 0x24D:
            m_fUnknown1494[3] = ReadFloatAttribute(cursor);
            break;
        case 0x24E:
            m_fUnknown14B4[3] = ReadFloatAttribute(cursor);
            break;
        case 0x24F:
            m_fUnknown14D4[3] = ReadFloatAttribute(cursor);
            break;
        case 0x250:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1434[4]);
            break;
        case 0x251:
            m_fUnknown1494[4] = ReadFloatAttribute(cursor);
            break;
        case 0x252:
            m_fUnknown14B4[4] = ReadFloatAttribute(cursor);
            break;
        case 0x253:
            m_fUnknown14D4[4] = ReadFloatAttribute(cursor);
            break;
        case 0x254:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1434[5]);
            break;
        case 0x255:
            m_fUnknown1494[5] = ReadFloatAttribute(cursor);
            break;
        case 0x256:
            m_fUnknown14B4[5] = ReadFloatAttribute(cursor);
            break;
        case 0x257:
            m_fUnknown14D4[5] = ReadFloatAttribute(cursor);
            break;
        case 0x258:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1434[6]);
            break;
        case 0x259:
            m_fUnknown1494[6] = ReadFloatAttribute(cursor);
            break;
        case 0x25A:
            m_fUnknown14B4[6] = ReadFloatAttribute(cursor);
            break;
        case 0x25B:
            m_fUnknown14D4[6] = ReadFloatAttribute(cursor);
            break;
        case 0x25C:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1434[7]);
            break;
        case 0x25D:
            m_fUnknown1494[7] = ReadFloatAttribute(cursor);
            break;
        case 0x25E:
            m_fUnknown14B4[7] = ReadFloatAttribute(cursor);
            break;
        case 0x25F:
            m_fUnknown14D4[7] = ReadFloatAttribute(cursor);
            break;
        case 0x260:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1434[0]);
            break;
        case 0x261:
            m_fUnknown1494[0] = ReadFloatAttribute(cursor);
            break;
        case 0x262:
            m_fUnknown14B4[0] = ReadFloatAttribute(cursor);
            break;
        case 0x263:
            m_fUnknown14D4[0] = ReadFloatAttribute(cursor);
            break;
        case 0x264:
            m_fUnknown14F4 = ReadFloatAttribute(cursor);
            break;
        case 0x265:
            m_fUnknown14F8 = ReadFloatAttribute(cursor);
            break;
        case 0x266:
            m_fUnknown14FC = ReadFloatAttribute(cursor);
            break;
        case 0x267:
            m_fUnknown1500 = ReadFloatAttribute(cursor);
            break;
        case 0x268:
            m_fUnknown1530 = ReadFloatAttribute(cursor);
            break;
        case 0x269:
            m_fUnknown1528 = ReadFloatAttribute(cursor);
            break;
        case 0x26A:
            m_fUnknown1538 = ReadFloatAttribute(cursor);
            break;
        case 0x26B:
            m_fUnknown152C = ReadFloatAttribute(cursor);
            break;
        case 0x26C:
            m_fUnknown1534 = ReadFloatAttribute(cursor);
            break;
        case 0x26D:
            m_fUnknown1544 = ReadFloatAttribute(cursor);
            break;
        case 0x26E:
            m_fUnknown153C = ReadFloatAttribute(cursor);
            break;
        case 0x26F:
            m_fUnknown1540 = ReadFloatAttribute(cursor);
            break;
        case 0x270:
            m_fUnknown1518 = ReadFloatAttribute(cursor);
            break;
        case 0x271:
            m_fUnknown151C = ReadFloatAttribute(cursor);
            break;
        case 0x272:
            m_fIntensityMode = ReadFloatAttribute(cursor);
            break;
        case 0x273:
            m_fUnknown1524 = ReadFloatAttribute(cursor);
            break;
        case 0x274:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1558[0]);
            break;
        case 0x275:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1558[1]);
            break;
        case 0x276:
            ColourToRGB(ReadColourAttribute(cursor), m_fUnknown1558[2]);
            break;
        case 0x277:
            m_fUnknown1548 = ReadFloatAttribute(cursor);
            break;
        case 0x278:
            m_fUnknown154C = ReadFloatAttribute(cursor);
            break;
        case 0x279:
            m_fUnknown1550 = ReadFloatAttribute(cursor);
            break;
        case 0x27A:
            m_fUnknown1554 = ReadFloatAttribute(cursor);
            break;
        case 0x27B:
            m_fUnknown157C[0] = ReadFloatAttribute(cursor);
            break;
        case 0x27C:
            m_fUnknown157C[1] = ReadFloatAttribute(cursor);
            break;
        case 0x27D:
            m_fUnknown157C[2] = ReadFloatAttribute(cursor);
            break;
        case 0x27E:
            m_fUnknown157C[3] = ReadFloatAttribute(cursor);
            break;
        case 0x27F:
            m_fUnknown157C[4] = ReadFloatAttribute(cursor);
            break;
        case 0x280:
            m_fUnknown157C[5] = ReadFloatAttribute(cursor);
            break;
        case 0x281:
            m_fUnknown157C[6] = ReadFloatAttribute(cursor);
            break;
        case 0x282:
            m_fUnknown157C[7] = ReadFloatAttribute(cursor);
            break;
        case 0x283:
            m_fUnknown157C[8] = ReadFloatAttribute(cursor);
            break;
        case 0x284:
            m_fUnknown157C[9] = ReadFloatAttribute(cursor);
            break;
        case 0x285:
            m_fUnknown157C[10] = ReadFloatAttribute(cursor);
            break;
        case 0x286:
            m_fUnknown157C[11] = ReadFloatAttribute(cursor);
            break;
        case 0x287:
            m_fUnknown157C[12] = ReadFloatAttribute(cursor);
            break;
        case 0x288:
            m_fUnknown157C[13] = ReadFloatAttribute(cursor);
            break;
        case 0x289:
            m_fUnknown157C[14] = ReadFloatAttribute(cursor);
            break;
        case 0x28A:
            m_fUnknown157C[15] = ReadFloatAttribute(cursor);
            break;
        case 0x28B:
            m_fUnknown157C[16] = ReadFloatAttribute(cursor);
            break;
        case 0x28C:
            m_fUnknown157C[17] = ReadFloatAttribute(cursor);
            break;
        case 0x28D:
            m_fUnknown157C[18] = ReadFloatAttribute(cursor);
            break;
        case 0x28E:
            m_fUnknown157C[19] = ReadFloatAttribute(cursor);
            break;
        case 0x28F:
            m_fUnknown157C[20] = ReadFloatAttribute(cursor);
            break;
        case 0x290:
            m_fUnknown157C[21] = ReadFloatAttribute(cursor);
            break;
        case 0x291:
            m_fUnknown157C[22] = ReadFloatAttribute(cursor);
            break;
        case 0x292:
            m_fUnknown157C[23] = ReadFloatAttribute(cursor);
            break;
        case 0x293:
            m_fUnknown157C[24] = ReadFloatAttribute(cursor);
            break;
        case 0x294:
            m_fUnknown157C[25] = ReadFloatAttribute(cursor);
            break;
        case 0x295:
            m_fUnknown157C[26] = ReadFloatAttribute(cursor);
            break;
        case 0x296:
            m_fUnknown157C[27] = ReadFloatAttribute(cursor);
            break;
        case 0x297:
            m_fUnknown157C[28] = ReadFloatAttribute(cursor);
            break;
        case 0x298:
            m_fUnknown157C[29] = ReadFloatAttribute(cursor);
            break;
        case 0x299:
            m_fUnknown157C[30] = ReadFloatAttribute(cursor);
            break;
        case 0x29A:
            m_fUnknown157C[31] = ReadFloatAttribute(cursor);
            break;
        case 0x29B:
            m_fUnknown157C[32] = ReadFloatAttribute(cursor);
            break;
        case 0x29C:
            m_fUnknown157C[33] = ReadFloatAttribute(cursor);
            break;
        case 0x29D:
            m_fUnknown157C[34] = ReadFloatAttribute(cursor);
            break;
        case 0x29E:
            m_fUnknown157C[35] = ReadFloatAttribute(cursor);
            break;
        case 0x29F:
            ColourToRGBA(ReadColourAttribute(cursor), g_afLightColourTable[0]);
            break;
        case 0x2A0:
            ColourToRGBA(ReadColourAttribute(cursor), g_afLightColourTable[1]);
            break;
        case 0x2A1:
            ColourToRGBA(ReadColourAttribute(cursor), g_afLightColourTable[2]);
            break;
        case 0x2A2:
            ColourToRGBA(ReadColourAttribute(cursor), g_afLightColourTable[3]);
            break;
        case 0x2A3:
            ColourToRGBA(ReadColourAttribute(cursor), g_afLightColourTable[4]);
            break;
        case 0x2A4:
            ColourToRGBA(ReadColourAttribute(cursor), g_afLightColourTable[5]);
            break;
        case 0x2A5:
            ColourToRGBA(ReadColourAttribute(cursor), g_afLightColourTable[6]);
            break;
        case 0x2A6:
            ColourToRGBA(ReadColourAttribute(cursor), g_afLightColourTable[7]);
            break;
        case 0x2A7:
            ColourToRGBA(ReadColourAttribute(cursor), g_afLightColourTable[8]);
            break;
        case 0x2A8:
            ColourToRGBA(ReadColourAttribute(cursor), g_afLightColourTable[9]);
            break;
        default:
            bHandled = false;
            break;
        }
        if (bHandled)
        {
            bChanged = true;
        }
        pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(pEntry) + pEntry->m_nNextOffset);
        cursor.Step(1);
    }
    if (bChanged)
    {
        float fPhase = g_pTimeOfDay != 0 ? *(float*)((char*)g_pTimeOfDay + 0x48) : 0.0f; // TODO typed member: cTimeOfDay::m_fPhase
        Update(fPhase);
    }
}

// retail 823B0048: recomputes the lighting for the time of day (0..1) and publishes the tuned values.
void cMovableLight::Update(float fTime)
{
    if (m_nInstanceIndex > 0)
    {
        return;
    }
    m_fTimeOfDay = fTime;
    UpdateLighting(fTime, m_Params, &m_Current, m_fUnknownC24, m_fUnknownC28, m_fUnknownC2C, m_fUnknownC30, m_Scattering,
                   m_SkyScattering, m_fUnknown1054, m_fUnknown1058, m_fUnknown105C, m_fUnknown1060, m_fUnknown1134,
                   m_fUnknown1254, m_fUnknown12B4, m_fUnknown13D4, m_fUnknown1434, m_fUnknown1494, m_fUnknown14B4,
                   m_fUnknown14D4, m_Clouds);
    if (g_pTestRenderer != 0)
    {
        // TODO typed member: cTestRenderer +0x88 points to a block holding a 16-byte-aligned direction at +0x20.
        unsigned int nBlock = *(unsigned int*)((char*)g_pTestRenderer + 0x88);
        Fun_Runtime::Vec3* pSunDirection = (Fun_Runtime::Vec3*)((nBlock + 0x20) & ~0xF);
        *pSunDirection = Fun_Runtime::Vec3(g_SunDirection.x, g_SunDirection.y, g_SunDirection.z);
    }
    g_fUnknown14F4 = m_fUnknown14F4;
    g_fUnknown14F8 = m_fUnknown14F8;
    g_fUnknown14FC = m_fUnknown14FC;
    g_fUnknown1500 = m_fUnknown1500;
    g_fUnknown1504 = m_fUnknown1504;
    g_fUnknown1508 = m_fUnknown1508;
    g_fUnknown150C = m_fUnknown150C;
    g_fUnknown1510 = m_fUnknown1510;
    g_fUnknown1514 = m_fUnknown1514;
    g_fUnknown1518 = m_fUnknown1518;
    g_fUnknown151C = m_fUnknown151C;
    g_fIntensityMode = m_fIntensityMode;
    g_fUnknown1524 = m_fUnknown1524;
    g_fUnknown1528 = m_fUnknown1528;
    g_fUnknown152C = m_fUnknown152C;
    g_fUnknown1530 = m_fUnknown1530;
    g_fUnknown1534 = m_fUnknown1534;
    g_fUnknown1538 = m_fUnknown1538;
    g_fUnknown153C = m_fUnknown153C;
    g_fUnknown1540 = m_fUnknown1540;
    g_fUnknown1544 = m_fUnknown1544;
    VFX::g_fUnknown1548 = m_fUnknown1548;
    VFX::g_fUnknown154C = m_fUnknown154C;
    VFX::g_fUnknown1550 = 0.18f; // retail stores this constant, not m_fUnknown1550
    VFX::g_fUnknown1554 = m_fUnknown1554;
    for (int i = 0; i < 3; ++i)
    {
        VFX::g_fUnknown1558[i][0] = m_fUnknown1558[i][0];
        VFX::g_fUnknown1558[i][1] = m_fUnknown1558[i][1];
        VFX::g_fUnknown1558[i][2] = m_fUnknown1558[i][2];
    }
}

// retail 823B02C0: dumps the tuned parameter blocks, raw, to <output dir>TODParams.dat.
void cMovableLight::SaveParams()
{
    Fun_Runtime::cString sPath;
    sPath = Fun_Runtime::G_Fundamental.RetOutputDir() + Fun_Runtime::cString("TODParams.dat");
    Fun_Runtime::cFile file;
    file.OpenForWrite(sPath.c_str(), GENERIC_WRITE);
    DWORD nWritten;
    WriteFile(file.m_Handle, m_Params, sizeof(m_Params), &nWritten, 0);
    WriteFile(file.m_Handle, &m_fUnknownC24, sizeof(m_fUnknownC24), &nWritten, 0);
    WriteFile(file.m_Handle, &m_fUnknownC28, sizeof(m_fUnknownC28), &nWritten, 0);
    WriteFile(file.m_Handle, &m_fUnknownC2C, sizeof(m_fUnknownC2C), &nWritten, 0);
    WriteFile(file.m_Handle, &m_fUnknownC30, sizeof(m_fUnknownC30), &nWritten, 0);
    WriteFile(file.m_Handle, m_Scattering, sizeof(m_Scattering), &nWritten, 0);
    WriteFile(file.m_Handle, m_SkyScattering, sizeof(m_SkyScattering), &nWritten, 0);
    WriteFile(file.m_Handle, &m_fUnknown1054, sizeof(m_fUnknown1054), &nWritten, 0);
    WriteFile(file.m_Handle, &m_fUnknown1058, sizeof(m_fUnknown1058), &nWritten, 0);
    WriteFile(file.m_Handle, &m_fUnknown105C, sizeof(m_fUnknown105C), &nWritten, 0);
    WriteFile(file.m_Handle, &m_fUnknown1060, sizeof(m_fUnknown1060), &nWritten, 0);
    WriteFile(file.m_Handle, &m_Clouds[0], sizeof(m_Clouds[0]), &nWritten, 0);
}

// retail 823A4170
bool cMovableLight::Unknown823A4170() const
{
    const float* pf = reinterpret_cast<const float*>(this);
    float f = pf[0x48 / 4];
    return f > pf[0x54 / 4] && f < pf[0x58 / 4];
}

} // namespace GameRenderer

// retail 823A4160 (no .pdata)
const char* GameRenderer::cMovableLight::RetName() const
{
    return "cMovableLight";
}

extern void sub_823AABC0(void* pThis, unsigned nFlags); // retail 823AABC0 (cMovableLight scalar deleting destructor)

// retail 823C1290 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cMovableLight_Slot0_823C1290(char* pThis, unsigned nFlags)
{
    sub_823AABC0(pThis - 0x18, nFlags);
}

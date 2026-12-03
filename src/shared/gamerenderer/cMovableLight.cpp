// z:\rtw\depts\prog\libraries\shared\gamerenderer\cMovableLight.cpp (path from the retail assert in 823A5480)
// GameRenderer::cMovableLight: the time-of-day light direction/colour model, with its "Game Renderer" debug console
// tuning (sun/specular/backlight/shadow/flare angles and terrain colour scales per time of day).
#include "physics/vehiclepartnames.h" // header statics: this TU's initialiser run includes them
#include "character/characterconsts.h" // header statics: this TU's initialiser run includes them
#include "core/datadrive.h" // header statics: this TU's initialiser run includes them
#include "gamerenderer/cMovableLight.h"
#include "graphicaldebug/console.h"
#include "fundamental/Fundamental.h"
#include "fundamental/cFile.h"
#include "fundamental/cString.h"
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

// retail 823A42C0
cMovableLight::LightParams::LightParams()
    : m_fUnknown00(0.25f), m_fUnknown04(0.0f), m_fUnknown08(0.0f), m_fUnknown0C(0.95f), m_fUnknown10(0.9f),
      m_fUnknown14(0.9f),
      m_fUnknown30(0.0f), m_fUnknown34(0.0f), m_fUnknown38(0.0f), m_fUnknown3C(0.0f), m_fUnknown40(0.0f),
      m_fUnknown44(0.0f), m_fUnknown48(0.0f), m_fUnknown4C(1.0f), m_fUnknown50(1.0f), m_fUnknown54(1.0f),
      m_fUnknown58(1.0f), m_fUnknown5C(1.0f), m_fUnknown60(0.0f), m_fUnknown64(0.0f), m_fUnknown68(0.25f),
      m_fUnknown6C(0.0f), m_fUnknown70(0.0f), m_fUnknown74(0.95f), m_fUnknown78(0.9f), m_fUnknown7C(0.9f),
      m_fUnknown80(0.5f), m_fUnknown84(0.5f), m_fUnknown88(0.5f), m_fUnknown8C(0.0f), m_fUnknown90(0.0f),
      m_fUnknown94(0.0f), m_fUnknown98(0.0f), m_fUnknown9C(0.0f), m_fUnknownA0(0.0f), m_fUnknownA4(1.0f),
      m_fUnknownA8(0.25f), m_fUnknownAC(0.0f), m_fUnknownB0(0.0f), m_fUnknownB4(0.95f), m_fUnknownB8(0.9f),
      m_fUnknownBC(0.9f), m_fUnknownC0(0.0f), m_fUnknownC4(0.0f), m_fUnknownC8(0.0f), m_fUnknownCC(0.0f),
      m_fUnknownD0(0.0f), m_fUnknownD4(0.0f), m_fUnknownD8(0.0f), m_fUnknownDC(0.25f), m_fUnknownE0(0.0f),
      m_fUnknownE4(0.0f), m_fUnknownE8(0.95f), m_fUnknownEC(0.9f), m_fUnknownF0(0.9f), m_fUnknownF4(0.0f),
      m_fUnknownF8(0.0f), m_fUnknownFC(0.0f), m_fUnknown100(0.0f), m_fUnknown104(0.0f), m_fUnknown108(0.25f),
      m_fUnknown10C(0.0f), m_fUnknown110(0.0f), m_fUnknown114(0.95f), m_fUnknown118(0.9f), m_fUnknown11C(0.9f),
      m_fUnknown120(0.0f), m_fUnknown124(0.0f), m_fUnknown128(0.0f), m_fUnknown12C(0.0f), m_fUnknown130(0.95f),
      m_fUnknown134(0.9f), m_fUnknown138(0.9f), m_fUnknown13C(0.0f), m_fUnknown140(0.0f), m_fUnknown144(0.0f),
      m_fUnknown148(0.0f), m_fUnknown14C(0.0f), m_fUnknown150(0.0f)
{
}

// An attribute entry's payload as a float (the stream is big-endian).
static inline float ReadFloatAttribute(const RWS::CAttributeCursor& cursor)
{
    unsigned int raw = cursor.m_pEntry->m_Data[0];
    RwMemNative32(&raw, 4);
    return *(float*)&raw;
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
    m_fUnknown1520 = -1.8f;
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
    WriteFile(file.m_Handle, m_fUnknown1064, sizeof(m_fUnknown1064), &nWritten, 0);
}

} // namespace GameRenderer

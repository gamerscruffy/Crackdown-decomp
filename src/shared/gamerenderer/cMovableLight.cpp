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

// z:\rtw\depts\prog\libraries\shared\gamerenderer\cMovableLight.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "physics/vehiclepartnames.h" // header statics: this TU's initialiser run includes them
#include "character/characterconsts.h" // header statics: this TU's initialiser run includes them
#include "core/datadrive.h" // header statics: this TU's initialiser run includes them
#include "cMovableLight.h"

// retail 82B22AD8: static initialiser registering the class with the RWS class factory (object 8307635A).
RWS_REGISTERCLASS(cMovableLight, 0x1B14);

// Debug console tuning for the light direction model (sun/specular/backlight/shadow/flare angles and terrain
// colour scales per time of day). Registered as "Game Renderer" console commands by retail 823A9898 (not yet
// decompiled; its TU is a guess from its neighbours cMovableLight::MakeNew and cScreenCapture::MakeNew).
#include <stdlib.h>
#include <wchar.h>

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


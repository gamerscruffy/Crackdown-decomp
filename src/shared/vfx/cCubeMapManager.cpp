// z:\rtw\depts\prog\libraries\shared\vfx\cCubeMapManager.cpp (part: only the "cm" debug console command callbacks so far)
// Registered by retail 825DB500 (not yet decompiled; called from core init 82322F28) with the manager as pObject.
// "cmfilter" (825DCB68) rebuilds the gaussian blur shaders and is not decompiled yet.
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>

// Partial layout: only the members the console commands touch. Total size not known yet.
class cCubeMapManager
{
public:
    unsigned char m_Unknown000[0xDC];
    int m_nEnable;               // 0xDC "cmenable": 0=off, 1=dynamic only, 2=dynamic+env
    int m_nFilterWidth;          // 0xE0 "cmfilter"
    unsigned int m_uDynFlags;    // 0xE4 bit 0 = low detail, bit 1 = all (cleared by "cmenvonly x 1"); map 0 = dynamic
    unsigned int m_uEnvFlags;    // 0xE8 same bits for map 1 = env
    float m_fEnvYOffset;         // 0xEC "cmyoffset"
    float m_fDynFarClip;         // 0xF0 "cmfarclip 0 <distance>"
    float m_fEnvFarClip;         // 0xF4 "cmfarclip 1 <distance>"
};

// retail 825DCB30: console command "cmenable".
void ConsoleCmd_cmenable(void* pObject, wchar_t* pArgs)
{
    ((cCubeMapManager*)pObject)->m_nEnable = _wtoi(pArgs);
}

// retail 825DCC30: console command "cmyoffset".
void ConsoleCmd_cmyoffset(void* pObject, wchar_t* pArgs)
{
    ((cCubeMapManager*)pObject)->m_fEnvYOffset = (float)_wtof(pArgs);
}

// retail 825DCC68: console command "cmdetail" (params [0=dyn 1=env],[0=low 1=high]; format L"%d %d" at 820B1384).
void ConsoleCmd_cmdetail(void* pObject, wchar_t* pArgs)
{
    cCubeMapManager* pManager = (cCubeMapManager*)pObject;
    int nMap;
    int nHigh;
    swscanf(pArgs, L"%d %d", &nMap, &nHigh);
    unsigned int& uFlags = nMap ? pManager->m_uEnvFlags : pManager->m_uDynFlags;
    if (nHigh)
        uFlags &= ~1u;
    else
        uFlags |= 1;
}

// retail 825DCCE0: console command "cmenvonly" (params [0=dyn 1=env],[0=all 1=envonly]; format L"%d %d").
void ConsoleCmd_cmenvonly(void* pObject, wchar_t* pArgs)
{
    cCubeMapManager* pManager = (cCubeMapManager*)pObject;
    int nMap;
    int nEnvOnly;
    swscanf(pArgs, L"%d %d", &nMap, &nEnvOnly);
    unsigned int& uFlags = nMap ? pManager->m_uEnvFlags : pManager->m_uDynFlags;
    if (nEnvOnly)
        uFlags &= ~2u;
    else
        uFlags |= 2;
}

// retail 825DCD58: console command "cmfarclip" (params [0=dyn 1=env],distance; format L"%d %f" at 820D64A0).
void ConsoleCmd_cmfarclip(void* pObject, wchar_t* pArgs)
{
    cCubeMapManager* pManager = (cCubeMapManager*)pObject;
    int nMap;
    float fFarClip;
    swscanf(pArgs, L"%d %f", &nMap, &fFarClip);
    if (nMap)
        pManager->m_fEnvFarClip = fFarClip;
    else
        pManager->m_fDynFarClip = fFarClip;
}

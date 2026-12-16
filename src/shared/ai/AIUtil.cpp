// z:\rtw\depts\prog\libraries\shared\ai\AIUtil.cpp (part)
#include "fundamental/cNumbers.h"
#include "ai/AIUtil.h"
#include "physics/vehiclepartnames.h"
#include "script/cScriptFile.h"
#include "script/cScriptHost.h"
#include "fundamental/Memory.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/GOMManager.h"
#include "gameobjectmanager/cObjectPrototype.h"
#include "gameobjectmanager/cSpawner.h"
#include "fundamental/cClass.h"
#include "fundamental/Matrix.h"
#include "ai/cInfo.h"
#include "ai/cCharacterEntityIF.h"
#include "gameobjectmanager/cNonGameBase.h"
#include <math.h>

extern bool g_bUseFixedTime; // retail 82DE3FB0 (game/GameSpew.cpp)
extern DWORD g_nFixedTime;   // retail 82D9912C
extern Fun_Runtime::Vec3 g_vUnknown8306F4A0; // retail 8306F4A0 PROVISIONAL name: the axis Spawn rotates about
extern bool g_bUnknown82BAAA45; // retail 82BAAA45 PROVISIONAL name: enables the substitute prototypes below
extern Fun_Runtime::cClass* g_pClass_cVehicle;  // retail 8309E218 (cVehicle.cpp)
extern Fun_Runtime::cClass* g_pClass_cProp;     // retail 830A771C (cProp.cpp)
extern Fun_Runtime::cClass* g_pClass_cAiPlayer; // retail 82DEC6BC (cAiPlayer.cpp)

namespace AI
{

// Dot product of the x, y and z components (inlined; vmsum3fp in retail).
static inline float Dot3(const __vector4& a, const __vector4& b)
{
    return __vmsum3fp(a, b).x;
}

// retail 82141018 ("Dist"): the distance between two points.
float Dist(Fun_Runtime::Vec3 vecA, Fun_Runtime::Vec3 vecB)
{
    __vector4 d = __vsubfp(vecA.m_Vector, vecB.m_Vector);
    return sqrtf(Dot3(d, d));
}

// retail 82141088 ("AngleInRad"): the angle between two vectors, the cosine clamped to [-1, 1]. The dot product of
// the two uses copies with w = 1.
float AngleInRad(const Fun_Runtime::Vec3& vecA, const Fun_Runtime::Vec3& vecB)
{
    __declspec(align(16)) float afA[4];
    __declspec(align(16)) float afB[4];
    afB[0] = vecB.X();
    afB[1] = vecB.Y();
    afB[3] = 1.0f;
    afB[2] = vecB.Z();
    afA[3] = 1.0f;
    afA[0] = vecA.X();
    afA[1] = vecA.Y();
    afA[2] = vecA.Z();
    float fLengthSqA = Dot3(vecA.m_Vector, vecA.m_Vector);
    float fLengthSqB = Dot3(vecB.m_Vector, vecB.m_Vector);
    float fCos = Dot3(__lvx(afA, 0), __lvx(afB, 0)) / (sqrtf(fLengthSqB) * sqrtf(fLengthSqA));
    float fMax = Fun_Runtime::g_Numbers.m_f1;
    float fMin = -fMax;
    fCos = (float)__fsel(fCos - fMin, fCos, fMin);
    fCos = (float)__fsel(fCos - fMax, fMax, fCos);
    return acosf(fCos);
}

// retail 82141170 ("CharacterDist"): the distance between two script objects' positions.
float CharacterDist(cScriptHost* pA, cScriptHost* pB)
{
    Fun_Runtime::Vec3 vecA = pA->RetScriptPosition();
    Fun_Runtime::Vec3 vecB = pB->RetScriptPosition();
    __vector4 d = __vsubfp(vecB.m_Vector, vecA.m_Vector);
    return sqrtf(Dot3(d, d));
}

// retail 821411F8 ("CharacterPosDist"): the distance between a script object's position and a point.
float CharacterPosDist(cScriptHost* pHost, Fun_Runtime::Vec3 vecPosition)
{
    Fun_Runtime::Vec3 vecHost = pHost->RetScriptPosition();
    float dx = vecPosition.X() - vecHost.X();
    float dy = vecPosition.Y() - vecHost.Y();
    float dz = vecPosition.Z() - vecHost.Z();
    return sqrtf(dz * dz + dy * dy + dx * dx);
}

// retail 82141500 ("VecToYaw"): the heading of a direction in degrees, [0, 360).
float VecToYaw(Fun_Runtime::Vec3 vecDirection)
{
    float fYaw = atan2f(vecDirection.X(), vecDirection.Z());
    if (fYaw < Fun_Runtime::g_Numbers.m_f0)
        fYaw += Fun_Runtime::g_f2Pi;
    return fYaw * 57.2958f;
}

// retail 82141660 ("FileCreate"): a new script file opened through cScriptFile::Open, or null when it cannot open.
cScriptFile* FileCreate(const char* pFileName, bool bCreate)
{
    cScriptFile* pFile = new((eMemType)0x26, __FILE__, 245) cScriptFile;
    if (pFile)
    {
        if (pFile->Open(pFileName, bCreate))
            return pFile;
        delete pFile;
    }
    return 0;
}

// retail 82141730 ("FileWriteLine"): writes the line and CR LF when the file is open.
void FileWriteLine(cScriptFile* pFile, const char* pLine)
{
    if (pFile->m_File.IsOpen())
        pFile->m_File.Printf("%s\r\n", pLine);
}

// retail 82141780 ("FileClose"): closes the file, then deletes the script object.
void FileClose(cScriptFile* pFile)
{
    if (pFile->m_File.IsOpen())
        pFile->m_File.Close();
    delete pFile;
}

// retail 82141808 PROVISIONAL name (7 callers, the AILib Spawn* functions): spawns the prototype at the location. When
// that fails (and the 82BAAA45 switch is on and nUnknown10 is 0), it spawns a stock prototype of the same kind instead:
// a car, a prop or an AI character.
cNonGameBase* SpawnPrototype(GOM::cObjectPrototype* pPrototype, const Fun_Runtime::Mtx* pLocation, int nUnknown10)
{
    GOM::cSpawner spawner;
    spawner.m_pObject = 0;
    spawner.m_pPrototype = pPrototype;
    spawner.m_pLocation = pLocation;
    spawner.m_pOwner = 0;
    spawner.m_nUnknown10 = nUnknown10;
    spawner.m_nUniqueID = 0;
    spawner.m_fUnknown18 = 0.0f;
    spawner.m_bUnknown1C = false;
    spawner.m_bUnknown1D = true;
    cNonGameBase* pObject = GOM::g_pGameObjectManager->Spawn(spawner);
    if (g_bUnknown82BAAA45 && pObject == 0 && nUnknown10 == 0)
    {
        const char* pName;
        if (pPrototype->m_pClass->IsA(*g_pClass_cVehicle))
            pName = "CIV_007_HatchBack";
        else if (pPrototype->m_pClass->IsA(*g_pClass_cProp))
            pName = "PROP_Barrel_Blue_001";
        else if (pPrototype->m_pClass->IsA(*g_pClass_cAiPlayer))
            pName = "AIStreetSoldier1";
        else
            return pObject;
        GOM::cObjectPrototype* pStock = GOM::g_pGameObjectManager->FindPrototype(pName, Fun_Runtime::cClass::ms_NullClass);
        if (pStock != 0)
        {
            GOM::cSpawner stockSpawner;
            stockSpawner.m_pObject = 0;
            stockSpawner.m_pPrototype = pStock;
            stockSpawner.m_pLocation = pLocation;
            stockSpawner.m_pOwner = 0;
            stockSpawner.m_nUnknown10 = 0;
            stockSpawner.m_nUniqueID = 0;
            stockSpawner.m_fUnknown18 = 0.0f;
            stockSpawner.m_bUnknown1C = false;
            stockSpawner.m_bUnknown1D = true;
            return GOM::g_pGameObjectManager->Spawn(stockSpawner);
        }
    }
    return pObject;
}

// retail 82141A60 ("Spawn"): spawns the named prototype at a position, rotated about an axis by fYaw degrees.
cNonGameBase* Spawn(const char* pName, int nUnknown10, float fYaw, Fun_Runtime::Vec3 vecPosition)
{
    Fun_Runtime::Mtx mtxLocation;
    mtxLocation.RotateSet(g_vUnknown8306F4A0, fYaw);
    mtxLocation.m_Matrix.r[3].x += vecPosition.X();
    mtxLocation.m_Matrix.r[3].y += vecPosition.Y();
    mtxLocation.m_Matrix.r[3].z += vecPosition.Z();
    return SpawnPrototype(GOM::g_pGameObjectManager->FindPrototype(pName, Fun_Runtime::cClass::ms_NullClass), &mtxLocation, nUnknown10);
}

// retail 82141B40 ("SpawnWithMatrix"): spawns the named prototype at a location.
cNonGameBase* SpawnWithMatrix(const char* pName, int nUnknown10, const Fun_Runtime::Mtx* pLocation)
{
    return SpawnPrototype(GOM::g_pGameObjectManager->FindPrototype(pName, Fun_Runtime::cClass::ms_NullClass), pLocation, nUnknown10);
}

// retail 82141B98 ("SpawnAtNamedLocation"): spawns the named prototype at the position of the named info; null when
// there is no such info.
cNonGameBase* SpawnAtNamedLocation(const char* pName, int nUnknown10, const char* pLocationName)
{
    cInfo* pInfo = cInfo::RetInfoByName(pLocationName);
    if (pInfo == 0)
    {
        return 0;
    }
    Fun_Runtime::Mtx mtxLocation = pInfo->RetMatrix();
    return SpawnPrototype(GOM::g_pGameObjectManager->FindPrototype(pName, Fun_Runtime::cClass::ms_NullClass), &mtxLocation, nUnknown10);
}

// retail 82141C08 ("SpawnNPC"): Spawn, then hands the new character its mission.
cNonGameBase* SpawnNPC(const char* pName, int nUnknown10, float fYaw, Fun_Runtime::Vec3 vecPosition, cMission* pMission)
{
    Fun_Runtime::Mtx mtxLocation;
    mtxLocation.RotateSet(g_vUnknown8306F4A0, fYaw);
    mtxLocation.m_Matrix.r[3].x += vecPosition.X();
    mtxLocation.m_Matrix.r[3].y += vecPosition.Y();
    mtxLocation.m_Matrix.r[3].z += vecPosition.Z();
    cNonGameBase* pObject = SpawnPrototype(GOM::g_pGameObjectManager->FindPrototype(pName, Fun_Runtime::cClass::ms_NullClass), &mtxLocation, nUnknown10);
    if (pObject != 0 && pMission != 0)
        reinterpret_cast<cCharacterEntityIF*>(pObject)->SetMission(pMission);
    return pObject;
}

// retail 82141CF8 ("SpawnNPCWithMatrix"): SpawnWithMatrix, then hands the new character its mission.
cNonGameBase* SpawnNPCWithMatrix(const char* pName, int nUnknown10, const Fun_Runtime::Mtx* pLocation, cMission* pMission)
{
    cNonGameBase* pObject = SpawnPrototype(GOM::g_pGameObjectManager->FindPrototype(pName, Fun_Runtime::cClass::ms_NullClass), pLocation, nUnknown10);
    if (pObject != 0 && pMission != 0)
        reinterpret_cast<cCharacterEntityIF*>(pObject)->SetMission(pMission);
    return pObject;
}

// retail 82141D60 ("SpawnNPCAtNamedLocation"): SpawnAtNamedLocation, then hands the new character its mission.
cNonGameBase* SpawnNPCAtNamedLocation(const char* pName, int nUnknown10, const char* pLocationName, cMission* pMission)
{
    cNonGameBase* pObject = 0;
    cInfo* pInfo = cInfo::RetInfoByName(pLocationName);
    if (pInfo != 0)
    {
        Fun_Runtime::Mtx mtxLocation = pInfo->RetMatrix();
        pObject = SpawnPrototype(GOM::g_pGameObjectManager->FindPrototype(pName, Fun_Runtime::cClass::ms_NullClass), &mtxLocation, nUnknown10);
        if (pObject != 0 && pMission != 0)
            reinterpret_cast<cCharacterEntityIF*>(pObject)->SetMission(pMission);
    }
    return pObject;
}

// retail 82141DE8 ("SpawnNPCWithScript"): SpawnNPC, then runs the script on the new character.
cNonGameBase* SpawnNPCWithScript(const char* pName, int nUnknown10, float fYaw, Fun_Runtime::Vec3 vecPosition, const char* pScriptName, cMission* pMission)
{
    cNonGameBase* pObject = SpawnNPC(pName, nUnknown10, fYaw, vecPosition, pMission);
    if (pObject != 0)
        pObject->RunScript(pScriptName, "");
    return pObject;
}

// retail 82141E48 ("SpawnNPCAtNamedLocationWithScript"): SpawnNPCAtNamedLocation, then runs the script on the new character.
cNonGameBase* SpawnNPCAtNamedLocationWithScript(const char* pName, int nUnknown10, const char* pLocationName, const char* pScriptName, cMission* pMission)
{
    cNonGameBase* pObject = SpawnNPCAtNamedLocation(pName, nUnknown10, pLocationName, pMission);
    if (pObject != 0)
        pObject->RunScript(pScriptName, "");
    return pObject;
}

// retail 821422D0 ("RetGameTimeSecs_DebugUseOnly"): the tick count in seconds (the fixed time when it is set).
float RetGameTimeSecs_DebugUseOnly()
{
    return (float)(g_bUseFixedTime ? g_nFixedTime : GetTickCount()) * 0.001f;
}

// retail 82142330 ("RetGameTime"): the game timer in seconds.
float RetGameTime()
{
    return cGameManager::ms_fGameTimerSecs;
}

} // namespace AI

// The shared copy of the constant table (see cNumbers.h).
Fun_Runtime::sNumbers Fun_Runtime::g_Numbers =
    { 0, 1, 2, 100, 0.0f, 1.0f, 2.0f, 100.0f, 3.1415927f, 1.0e-6f, 0.25f, -1 };
float Fun_Runtime::g_f2Pi = 6.2831855f;
float Fun_Runtime::g_fHalfPi = 1.5707964f;

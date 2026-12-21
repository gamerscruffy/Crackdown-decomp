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
#include "character/cCharacterInterface.h"
#include <math.h>
#include <float.h>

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

extern Fun_Runtime::cClass* g_pClass82E523F0; // retail 82E523F0 (CHARACTER::cCharacter)
extern Fun_Runtime::cClass* g_pClass830A33AC; // retail 830A33AC
extern float g_f8207047C;                     // retail 8207047C

namespace AI
{

// IsA through the registered-class base of an object.
inline bool IsOfClass(void* pRegisteredClass, Fun_Runtime::cClass* pClass)
{
    typedef bool (*tIsA)(void*, Fun_Runtime::cClass*);
    return (*(tIsA**)pRegisteredClass)[1](pRegisteredClass, pClass);
}

// A character inside a vehicle (+0x141C) stands for that vehicle.
inline cScriptHost* ResolveVehicleHost(cScriptHost* pHost)
{
    if (pHost && IsOfClass(reinterpret_cast<char*>(pHost) + 0x14, g_pClass82E523F0))
    {
        char* pVehicle = *reinterpret_cast<char**>(reinterpret_cast<char*>(pHost) - 0x20 + 0x141C);
        if (pVehicle && pVehicle - 0x20)
            pHost = reinterpret_cast<cScriptHost*>(pVehicle);
    }
    return pHost;
}

// retail 82141560 ("IsSameObject")
bool IsSameObject(cScriptHost* pA, cScriptHost* pB)
{
    pA = ResolveVehicleHost(pA);
    pB = ResolveVehicleHost(pB);
    return pA == pB;
}

// retail 82141EA8 ("SpawnNPCIntoVehicle")
cNonGameBase* SpawnNPCIntoVehicle(const char* pName, int nUnknown10, cNonGameBase* pVehicle, int nSeat, int nTeamSide, cMission* pMission)
{
    typedef const Fun_Runtime::Mtx& (*tRetMatrix)(void*);
    Fun_Runtime::Mtx mtx = (*(tRetMatrix**)pVehicle)[0x150 / 4](pVehicle);
    cNonGameBase* pNPC = SpawnNPCWithMatrix(pName, nUnknown10, &mtx, pMission);
    if (pNPC)
    {
        reinterpret_cast<cCharacterInterface*>(pNPC)->SetTeamSide(nTeamSide);
        typedef void (*tEnter)(void*, void*, int);
        (*(tEnter**)pNPC)[0x178 / 4](pNPC, pVehicle, nSeat);
    }
    return pNPC;
}

// retail 821424D0 ("ShouldScaleSpeedWithDistance")
bool ShouldScaleSpeedWithDistance(cScriptHost* pHost, cNonGameBase* pTarget)
{
    if (pTarget && !IsOfClass(reinterpret_cast<char*>(pTarget) + 0x34, g_pClass830A33AC))
        return true;
    if (pHost)
    {
        char* pCharacterHost = *reinterpret_cast<char**>(reinterpret_cast<char*>(pHost) + 0x124);
        if (pCharacterHost && pCharacterHost - 0x20)
        {
            const Fun_Runtime::Vec3& v = pTarget->Virtual_BC();
            float fSpeedSquared = v.X() * v.X() + v.Y() * v.Y() + v.Z() * v.Z();
            char* pObject = pCharacterHost - 0x20;
            typedef float (*tRetSpeed)(void*);
            return fSpeedSquared < (*(tRetSpeed**)pObject)[0x494 / 4](pObject) * g_f8207047C;
        }
    }
    return false;
}

} // namespace AI

extern void* g_p82DE2368;   // retail 82DE2368 (cAiManager instance; +0x158 the navigation manager)
extern float g_f82BAAE94;   // retail 82BAAE94
void* sub_821C4E78(void* pNavigation, const Fun_Runtime::Vec3* pPosition, float fRadius);
void* sub_8215C6F8(void* pGraph, const Fun_Runtime::Vec3* pPosition, float fUnknownA, int nFlags, float fUnknownB);
bool sub_8213F1A8(Fun_Runtime::Vec3* pPosition, const Fun_Runtime::Vec3* pExtent, float* pfOffset, int nFlags);

namespace AI
{

// retail 82142090
Fun_Runtime::Vec3 RetNearestVertexPosition(Fun_Runtime::Vec3 vecPosition)
{
    Fun_Runtime::Vec3 aPosition(vecPosition.X(), vecPosition.Y(), vecPosition.Z());
    void* pVertex = sub_821C4E78(*(void**)((char*)g_p82DE2368 + 0x158), &aPosition, 2.0f);
    if (pVertex)
    {
        const float* pPosition = (const float*)((char*)pVertex + 4);
        return Fun_Runtime::Vec3(pPosition[0], pPosition[1], pPosition[2]);
    }
    Fun_Runtime::Vec3 aZero(g_vZero8306F480.X(), g_vZero8306F480.Y(), g_vZero8306F480.Z());
    aZero.m_Vector.w = 1.0f;
    return aZero;
}

// retail 82142158
Fun_Runtime::Vec3 RetNearestPedestrianVertexPosition(Fun_Runtime::Vec3 vecPosition)
{
    Fun_Runtime::Vec3 aPosition(vecPosition.X(), vecPosition.Y(), vecPosition.Z());
    aPosition.m_Vector.w = 1.0f;
    char* pNavigation = *(char**)((char*)g_p82DE2368 + 0x158);
    void* pGraph = *(void**)(*(char**)(pNavigation + 0x50) + 4);
    void* pVertex = sub_8215C6F8(pGraph, &aPosition, FLT_MAX, 2, 30.0f);
    if (pVertex)
    {
        const float* pPosition = (const float*)((char*)pVertex + 4);
        return Fun_Runtime::Vec3(pPosition[0], pPosition[1], pPosition[2]);
    }
    return Fun_Runtime::Vec3(vecPosition.X(), vecPosition.Y(), vecPosition.Z());
}

// retail 82142228
Fun_Runtime::Vec3 FindPositionOnGround(Fun_Runtime::Vec3 vecPosition)
{
    Fun_Runtime::Vec3 aResult(vecPosition.X(), vecPosition.Y(), vecPosition.Z());
    float fOffset = g_f82BAAE94;
    Fun_Runtime::Vec3 aExtent(0.4f, 0.9f, 0.4f);
    if (sub_8213F1A8(&aResult, &aExtent, &fOffset, 0x1a))
        aResult.Y() += fOffset;
    return aResult;
}

} // namespace AI

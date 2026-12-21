// z:\rtw\depts\prog\libraries\shared\ai\AIUtil.h
// AI utility functions exposed to Lua under the "AILib" library (names: the script registrations in
// ExposedFunctionRegistrations.cpp; namespace AI from RuffKing's PDB AI/Utility/AIUtil.h).
#ifndef AIUTIL_H
#define AIUTIL_H

#include "fundamental/Vector.h"

class cScriptFile;
class cScriptHost;
class cNonGameBase;
class cMission;
namespace GOM { class cObjectPrototype; }
namespace Fun_Runtime { class Mtx; }

namespace AI
{

float Dist(Fun_Runtime::Vec3 vecA, Fun_Runtime::Vec3 vecB);                       // retail 82141018 (no .pdata row)
float AngleInRad(const Fun_Runtime::Vec3& vecA, const Fun_Runtime::Vec3& vecB); // retail 82141088
float CharacterDist(cScriptHost* pA, cScriptHost* pB);                           // retail 82141170
float CharacterPosDist(cScriptHost* pHost, Fun_Runtime::Vec3 vecPosition);       // retail 821411F8
float VecToYaw(Fun_Runtime::Vec3 vecDirection);                                  // retail 82141500
cScriptFile* FileCreate(const char* pFileName, bool bCreate); // retail 82141660
void FileWriteLine(cScriptFile* pFile, const char* pLine);    // retail 82141730
void FileClose(cScriptFile* pFile);                           // retail 82141780
cNonGameBase* SpawnPrototype(GOM::cObjectPrototype* pPrototype, const Fun_Runtime::Mtx* pLocation, int nUnknown10); // retail 82141808 PROVISIONAL name
cNonGameBase* Spawn(const char* pName, int nUnknown10, float fYaw, Fun_Runtime::Vec3 vecPosition); // retail 82141A60
cNonGameBase* SpawnWithMatrix(const char* pName, int nUnknown10, const Fun_Runtime::Mtx* pLocation);    // retail 82141B40
cNonGameBase* SpawnAtNamedLocation(const char* pName, int nUnknown10, const char* pLocationName); // retail 82141B98
cNonGameBase* SpawnNPC(const char* pName, int nUnknown10, float fYaw, Fun_Runtime::Vec3 vecPosition, cMission* pMission); // retail 82141C08
cNonGameBase* SpawnNPCWithMatrix(const char* pName, int nUnknown10, const Fun_Runtime::Mtx* pLocation, cMission* pMission); // retail 82141CF8
cNonGameBase* SpawnNPCAtNamedLocation(const char* pName, int nUnknown10, const char* pLocationName, cMission* pMission); // retail 82141D60
cNonGameBase* SpawnNPCWithScript(const char* pName, int nUnknown10, float fYaw, Fun_Runtime::Vec3 vecPosition, const char* pScriptName, cMission* pMission); // retail 82141DE8
cNonGameBase* SpawnNPCAtNamedLocationWithScript(const char* pName, int nUnknown10, const char* pLocationName, const char* pScriptName, cMission* pMission); // retail 82141E48
float RetGameTimeSecs_DebugUseOnly();                         // retail 821422D0
float RetGameTime();                                          // retail 82142330 (no .pdata row)
bool IsSameObject(cScriptHost* pA, cScriptHost* pB);        // retail 82141560
cNonGameBase* SpawnNPCIntoVehicle(const char* pName, int nUnknown10, cNonGameBase* pVehicle, int nSeat, int nTeamSide, cMission* pMission); // retail 82141EA8
bool ShouldScaleSpeedWithDistance(cScriptHost* pHost, cNonGameBase* pTarget); // retail 821424D0

Fun_Runtime::Vec3 RetNearestVertexPosition(Fun_Runtime::Vec3 vecPosition);           // retail 82142090
Fun_Runtime::Vec3 RetNearestPedestrianVertexPosition(Fun_Runtime::Vec3 vecPosition); // retail 82142158
Fun_Runtime::Vec3 FindPositionOnGround(Fun_Runtime::Vec3 vecPosition);               // retail 82142228

} // namespace AI

#endif // AIUTIL_H

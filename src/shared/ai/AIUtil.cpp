// z:\rtw\depts\prog\libraries\shared\ai\AIUtil.cpp (part)
#include "ai/AIUtil.h"
#include "script/cScriptFile.h"
#include "script/cScriptHost.h"
#include "fundamental/Memory.h"
#include "gamemanager/cGameManager.h"
#include <math.h>

extern bool g_bUseFixedTime; // retail 82DE3FB0 (game/GameSpew.cpp)
extern DWORD g_nFixedTime;   // retail 82D9912C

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
    __vector4 vA = vecA.m_Vector;
    vA.w = 1.0f;
    __vector4 vB = vecB.m_Vector;
    vB.w = 1.0f;
    float fLengthSqA = Dot3(vecA.m_Vector, vecA.m_Vector);
    float fLengthSqB = Dot3(vecB.m_Vector, vecB.m_Vector);
    float fCos = Dot3(vA, vB) / (sqrtf(fLengthSqB) * sqrtf(fLengthSqA));
    if (fCos < -1.0f)
        fCos = -1.0f;
    if (!(fCos < 1.0f))
        fCos = 1.0f;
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
    if (fYaw < 0.0f)
        fYaw = 6.2831855f + fYaw;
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

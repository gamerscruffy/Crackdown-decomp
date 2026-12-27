// PROVISIONAL class name (see cBulletSoundEvent.h). Vtable 8209B77C.
#include <math.h>
#include "ai/aieventmanager/cBulletSoundEvent.h"
#include "ai/cAiPlayer.h"
#include "character/cCharacterInterface.h"

extern float sub_82140ED0(const Fun_Runtime::Vec3* pPoint, const void* pStart, const void* pEnd); // retail 82140ED0 (unmodelled: point-to-segment distance)

// retail 82358190 (no .pdata): copies x/y/z from +0x60..+0x68 (the w component is a constant, 820722CC)
Fun_Runtime::Vec3 cBulletSoundEvent::RetScriptPosition() const
{
    const float* pPos = reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x60);
    return Fun_Runtime::Vec3(pPos[0], pPos[1], pPos[2]);
}

// retail 821E72B8 (no .pdata)
float cBulletSoundEvent::RetDistance(const Fun_Runtime::Vec3& vecPosition)
{
    const char* pThis = reinterpret_cast<const char*>(this);
    return sub_82140ED0(&vecPosition, pThis + 0x60, pThis + 0x70);
}

// retail 821E72D0 (no .pdata): the source or the object at +0x50
bool cBulletSoundEvent::Concerns(cNonGameBase* pObject)
{
    const char* pThis = reinterpret_cast<const char*>(this);
    return *reinterpret_cast<void* const*>(pThis + 0x38) == reinterpret_cast<void*>(pObject)
        || *reinterpret_cast<void* const*>(pThis + 0x50) == reinterpret_cast<void*>(pObject);
}

// Object whose +4 slot tests a class (PROVISIONAL stand-in: the +0x14 sub-object of a cCharacterEntityIF).
struct cBulletEventClassQuery
{
    virtual void Slot00();
    virtual bool IsA(const Fun_Runtime::cClass* pClass);
};

// retail 821E7310 (no .pdata): cSoundEvent::CanHearThisSound with the deafness test made conditional.
bool cBulletSoundEvent::CanHearThisSound(cCharacterEntityIF* pListener)
{
    char* pListenerChar = reinterpret_cast<char*>(pListener);
    if (*(pListenerChar + 0xA04) != 0)
    {
        char* pHost = *reinterpret_cast<char**>(pListenerChar + 0x124);
        char* pHostObject = (pHost != 0) ? pHost - 0x20 : 0;
        // ORIGINAL BUG: a null host at +0x124 is not checked; the byte is read from address 0x234B.
        int nDeafness = *reinterpret_cast<unsigned char*>(pHostObject + 0x234B);
        if (!(nDeafness < RetDeafnessLODLevel()))
        {
            return false;
        }
    }
    char* pListenerSub = (pListener != 0) ? pListenerChar + 0x20 : 0;
    if (((*reinterpret_cast<unsigned char*>(pListenerChar + 0xBB) & 1) == 0) || pListenerSub == reinterpret_cast<char*>(m_pSource.m_pPtr))
    {
        return false;
    }
    char* pSource = reinterpret_cast<char*>(m_pSource.m_pPtr);
    if (pSource != 0 && reinterpret_cast<cBulletEventClassQuery*>(pSource + 0x14)->IsA(g_pClass_cCharacterEntityIF)
        && reinterpret_cast<cCharacterEntityIF*>(pSource - 0x20) != 0)
    {
        if (static_cast<cAiPlayer*>(pListener)->Unknown82155980(reinterpret_cast<cCharacterInterface*>(pSource - 0x20)))
        {
            return false;
        }
    }
    char* pViewPoint = *reinterpret_cast<char**>(pListenerChar + 0x9D4);
    float fRange = *reinterpret_cast<float*>(pViewPoint + 0xF4);
    float fDistance = RetDistance(*reinterpret_cast<const Fun_Runtime::Vec3*>(pViewPoint + 0x110));
    float fVolume = m_fVolume;
    if (fVolume < 0.0f)
    {
        fVolume = 0.0f;
    }
    return fDistance <= fVolume * fRange;
}

// retail 82140ED0 - PROVISIONAL name: distance from pPoint to the segment pStart..pEnd
float sub_82140ED0(const Fun_Runtime::Vec3* pPoint, const void* pStart, const void* pEnd)
{
    const float* p = (const float*)pPoint;
    const float* a = (const float*)pStart;
    const float* b = (const float*)pEnd;
    float wx = p[0] - a[0], wy = p[1] - a[1], wz = p[2] - a[2];
    float vx = b[0] - a[0], vy = b[1] - a[1], vz = b[2] - a[2];
    float c1 = wx * vx + wy * vy + wz * vz;
    if (c1 <= 0.0f)
        return sqrtf(wx * wx + wy * wy + wz * wz);
    float c2 = vx * vx + vy * vy + vz * vz;
    if (c2 <= c1)
    {
        float dx = p[0] - b[0], dy = p[1] - b[1], dz = p[2] - b[2];
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
    float t = c1 / c2;
    float dx = p[0] - (a[0] + vx * t), dy = p[1] - (a[1] + vy * t), dz = p[2] - (a[2] + vz * t);
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

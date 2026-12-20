// PROVISIONAL file (see cInterestingObjectEvent.h)
#include "ai/aieventmanager/cInterestingObjectEvent.h"
#include "fundamental/cString.h"
#include "gameobjectmanager/cNonGameBase.h"

// retail 821E5840: cAIEvent's string plus the object's value
Fun_Runtime::cString cInterestingObjectEvent::RetDebugString()
{
    Fun_Runtime::cString sResult = cAIEvent::RetDebugString();
    char* pObject = *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x4C);
    if (pObject)
    {
        sResult += L", Type: ";
        sResult += Fun_Runtime::cString(*reinterpret_cast<unsigned int*>(pObject + 0x20));
    }
    return sResult;
}

extern Fun_Runtime::cClass* g_pClass_cDynamicInterestingObject;

// retail 821E58C0
bool cInterestingObjectEvent::HasSource() const
{
    char* pObject = *reinterpret_cast<char* const*>(reinterpret_cast<const char*>(this) + 0x4C);
    if (!pObject)
        return false;
    if (reinterpret_cast<cScriptHost*>(pObject + 0x14)->IsA(*g_pClass_cDynamicInterestingObject))
    {
        char* pInner = *reinterpret_cast<char**>(pObject + 0x4C);
        char* pSub = pInner ? pInner - 0x20 : 0;
        if (pSub == 0 || pObject[0x5D] != 0)
            return false;
    }
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x38) != 0;
}

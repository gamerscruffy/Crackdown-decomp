#include "hkClass.h"

// Havok's library is not part of the game's LTCG link, so retail never inlines this into the
// 209 generated `<Name>Class` initialisers; noinline keeps that.
__declspec(noinline) hkClass::hkClass(const char* className, const hkClass* parentClass, int objectSizeInBytes,
                                      const hkClass** implementedInterfaces, int numImplementedInterfaces,
                                      const hkClassEnum* declaredEnums, int numDeclaredEnums,
                                      const hkClassMember* declaredMembers, int numDeclaredMembers,
                                      const void* defaults)
{
    m_objectSize = objectSizeInBytes;
    m_name = className;
    m_parent = parentClass;
    m_numImplementedInterfaces = numImplementedInterfaces;
    m_declaredEnums = declaredEnums;
    m_numDeclaredEnums = numDeclaredEnums;
    m_declaredMembers = declaredMembers;
    m_numDeclaredMembers = numDeclaredMembers;
    m_defaults = defaults;
}

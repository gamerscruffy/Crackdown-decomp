#include "network/cNetRoleObject.h"

namespace Network
{

static int s_nNetRoleObjects; // retail 82CFF13C PROVISIONAL name

// retail 8231BB08
cNetRoleObject::cNetRoleObject()
{
    m_Unknown28 = ++s_nNetRoleObjects;
    InitNetState();
}

} // namespace Network

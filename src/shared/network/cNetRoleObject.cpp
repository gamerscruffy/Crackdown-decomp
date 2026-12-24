#include "network/cNetRoleObject.h"

extern int g_n82DE25A0; // retail 82DE25A0 PROVISIONAL name

namespace Network
{

static int s_nNetRoleObjects; // retail 82CFF13C PROVISIONAL name

// retail 8231BB08
cNetRoleObject::cNetRoleObject()
{
    m_Unknown28 = ++s_nNetRoleObjects;
    InitNetState();
}

// retail 8231BBD8
extern float g_f82BAAC2C; // retail 82BAAC2C

void cNetRoleObject::ResetNetTickTime() // retail 8213AE38 PROVISIONAL name
{
    m_Unknown38 = g_f82BAAC2C;
}

void cNetRoleObject::Unknown8231BBD8(int nUnused, unsigned char bForceFlag, int nUnused2)
{
    unsigned char bSaved50 = m_Unknown50;
    g_n82DE25A0 = 0;
    if (bForceFlag != 0)
    {
        m_Unknown50 = 1;
    }
    unsigned char bSaved51 = m_Unknown51;
    m_Unknown48 = 0;
    m_Unknown4A = 0;
    void (*pfn)(cNetRoleObject*) = (void (*)(cNetRoleObject*))(*(void***)this)[0x0C / 4];
    ((int*)&m_Unknown38)[0] = 0;
    ((int*)&m_Unknown38)[1] = 0;
    pfn(this);
    m_Unknown50 = bSaved50;
    m_Unknown51 = bSaved51;
    m_Unknown52 = 0;
    m_Unknown53 = 0;
}

} // namespace Network

// PROVISIONAL class name (see cGrenadeSoundEvent.h). Vtable 8209B7B4.
#include "ai/aieventmanager/cGrenadeSoundEvent.h"

// retail 823581C8
cGrenadeSoundEvent::cGrenadeSoundEvent(cScriptHost* pSource, cGameBase* pGrenade, float fVolume)
    : cSoundEvent(AIE_GRENADE_SOUND, pSource, fVolume),
      m_pGrenade(pGrenade)
{
}

// retail 82358288 (no .pdata): the grenade's object (its sub-object pointer minus 0x20), or 0
cCharacterEntityIF* cGrenadeSoundEvent::RetInstigator()
{
    char* pGrenade = reinterpret_cast<char*>(m_pGrenade.m_pPtr);
    if (pGrenade == 0)
    {
        return 0;
    }
    return reinterpret_cast<cCharacterEntityIF*>(pGrenade - 0x20);
}

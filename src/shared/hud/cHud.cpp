// PROVISIONAL file name (see cHud.h).
#include "hud/cHud.h"

// retail 8258D0F0
void cHud::PostMessage(const sHudMessage& message)
{
    std::list<cHudMessageListener*>& listeners = m_aListeners[message.nID];
    for (std::list<cHudMessageListener*>::iterator it = listeners.begin(); it != listeners.end(); it++)
    {
        (*it)->OnHudMessage(message);
    }
}

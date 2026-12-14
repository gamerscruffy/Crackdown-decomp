// PROVISIONAL class and file names: only the message post the game code calls is declared.
#ifndef CHUD_H
#define CHUD_H

#include <list>

struct sHudMessage { int nID; int nParam; };

// PROVISIONAL name: what PostMessage 8258D0F0 calls (vtable slot +0x10) for each registered object.
class cHudMessageListener
{
public:
    virtual void Virtual_00();
    virtual void Virtual_04();
    virtual void Virtual_08();
    virtual void Virtual_0C();
    virtual void OnHudMessage(const sHudMessage& message); // +0x10
};

class cHud
{
public:
    void PostMessage(const sHudMessage& message); // retail 8258D0F0

    unsigned char m_Unknown00[0x80];
    std::list<cHudMessageListener*> m_aListeners[1]; // +0x80, one list per message ID; count unknown
};

#endif // CHUD_H

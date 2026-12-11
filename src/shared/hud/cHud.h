// PROVISIONAL class and file names: only the message post the game code calls is declared.
#ifndef CHUD_H
#define CHUD_H

struct sHudMessage { int nID; int nParam; };

class cHud
{
public:
    void PostMessage(const sHudMessage& message); // retail 8258D0F0
};

#endif // CHUD_H

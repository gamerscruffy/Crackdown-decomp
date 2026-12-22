// z:\rtw\depts\prog\libraries\shared\input\xenon\tactilefeedback\ctactilefeedbackmanager.cpp
// Tactile (rumble) feedback manager. Not modeled yet.
#include <string.h>

extern int* g_pTactileListEnd_82C434C0; // retail 82C434C0 (end pointer of a global int vector)

// retail 82416590 (PROVISIONAL name, caller 82414BC8): erases the range [pFirst, pFirst + nCount) from the global vector by sliding the tail down.
void cTactileFeedBackManager_EraseRange_82416590(void* pUnused, int* pFirst, int nCount)
{
    int* pTail = pFirst + nCount;
    int nTail = (int)(g_pTactileListEnd_82C434C0 - pTail);
    if (nTail > 0)
        memmove_s(pFirst, nTail * 4, pTail, nTail * 4);
    g_pTactileListEnd_82C434C0 = pFirst + nTail;
}

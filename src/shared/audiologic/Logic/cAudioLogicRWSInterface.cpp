// z:\rtw\depts\prog\libraries\shared\audiologic\logic\cAudioLogicRWSInterface.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cAudioLogicRWSInterface.h"

// retail 82B116F0: static initialiser registering the class with the RWS class factory (object 82E4E31C).
RWS_REGISTERCLASS(cAudioLogicRWSScriptObjectInterface, 0x18);

extern void sub_8224DE40(const void* pData, void* pA, void* pB, void* pC); // retail 8224DE40 (AudioInterface.cpp)
extern float g_aafScriptVectors[10][3]; // retail 82E4E320 PROVISIONAL name
extern unsigned int g_anScriptValues[10]; // retail 82D7A630 PROVISIONAL name

// retail 82274FA8. Even types fill a vector slot, odd types the matching value slot.
void cAudioLogicRWSScriptObjectInterface::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cAudioLogicRWSScriptObjectInterface";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        unsigned int nType = cursor.m_pEntry->m_nType;
        if (nType < 0x14)
        {
            if ((nType & 1) == 0)
                sub_8224DE40(&cursor.m_pEntry->m_Data, &g_aafScriptVectors[nType >> 1][0], &g_aafScriptVectors[nType >> 1][1], &g_aafScriptVectors[nType >> 1][2]);
            else
                g_anScriptValues[nType >> 1] = SwapU32(&cursor.m_pEntry->m_Data);
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

extern char g_Unknown82D72268[];  // retail 82D72268, 0xA8 per sound bank (+0x88 the bank's cue table, 0x30 per cue)
extern char g_Unknown82D57968[];  // retail 82D57968
extern int g_nUnknown82BAA61C;    // retail 82BAA61C
extern float g_fUnknown82BAE4C4;  // retail 82BAE4C4
extern float g_Unknown82C3E430[]; // retail 82C3E430 PROVISIONAL name: the identity matrix

void sub_8224F580(int nCue, void* pBank, void* pCue, int nUnknownA, int nUnknownB, void* pUnknown, float f1, float f2,
                  float f3, bool bUnknownC, float f4, int nUnknownD, bool bUnknownE);
bool sub_82258440(const char* pBankName, int* pnBank, int* pnUnknown);
int sub_822584D0(int nBank, const char* pCueName);
void sub_8213C980(void* pMatrix, const void* pSource);
void cAudioLogic_QueuePositionalSound_822580A0(int nUnknownA, void* pMatrix, int nUnknownB, int nSound);

// Positional-sound request queue (PROVISIONAL names).
struct sQueuedSound
{
    int m_nUnknown00;      // +0x00
    char m_Unknown04[0xC];
    XMMATRIX m_Matrix;     // +0x10
    int m_nSound;          // +0x50
    char m_Unknown54[0x15];
    char m_bUnknown69;     // +0x69
    char m_Unknown6A[6];
};
extern char g_bUnknown82DE239E;                    // retail 82DE239E
extern int g_nQueuedSounds_82DE2458;               // retail 82DE2458
extern sQueuedSound g_aQueuedSounds_82E437F0[50];  // retail 82E437F0

// retail 822580A0
void cAudioLogic_QueuePositionalSound_822580A0(int nUnknownA, void* pMatrix, int /*nUnknownB*/, int nSound)
{
    if (g_bUnknown82DE239E && g_nQueuedSounds_82DE2458 < 50)
    {
        sQueuedSound& entry = g_aQueuedSounds_82E437F0[g_nQueuedSounds_82DE2458++];
        entry.m_nUnknown00 = nUnknownA;
        entry.m_Matrix = *static_cast<const XMMATRIX*>(pMatrix);
        entry.m_bUnknown69 = 0;
        entry.m_nSound = nSound;
    }
}

inline void TestSoundCue(int nBank, int nCue)
{
    if (nCue >= 0 && nBank >= 0)
    {
        char* pBank = g_Unknown82D72268 + nBank * 0xa8;
        float fUnknown = g_fUnknown82BAE4C4;
        sub_8224F580(nCue, pBank, *(char**)(pBank + 0x88) + nCue * 0x30, 2, 2,
                     *(void**)(g_Unknown82D57968 + 0x68 + g_nUnknown82BAA61C * 0x88), fUnknown, fUnknown, fUnknown, true,
                     0.0f, 0, false);
    }
}

extern char g_bUnknown82D57966; // retail 82D57966
extern void sub_82257E20(int nA, int nB, float fA, int nC); // retail 82257E20 (plays a UI sound/effect)

// retail 82264328: script "PlaySound".
void cAudioLogicRWSScriptObjectInterface::PlaySound(int nA, int nB, float fA, int nC)
{
    g_bUnknown82D57966 = 0;
    sub_82257E20(nA, nB, fA, nC);
}

extern float g_f820722DC; // retail 820722DC (float constant)
extern void sub_8227C3F0(Fun_Runtime::Vec3* pPosition, int nVocal, int nUnknownA, void* pOut, float fVolume); // retail 8227C3F0 (VMX-heavy), declared only

// retail 82264340: script "PlayVocal". Clears 82D57966 (like PlaySound) and starts the vocal at the given position.
void cAudioLogicRWSScriptObjectInterface::PlayVocal(Fun_Runtime::Vec3 vecPosition, int nVocal)
{
    char aFlags[0x10];
    char aOut[0x10];
    aFlags[7] = 0;
    aFlags[15] = 1;
    g_bUnknown82D57966 = 0;
    sub_8227C3F0(&vecPosition, nVocal, 1, aOut, g_f820722DC);
}

// retail 822643B0
void cAudioLogicRWSScriptObjectInterface::TestSound(int nBank, int nCue)
{
    TestSoundCue(nBank, nCue);
}

// retail 82264478
void cAudioLogicRWSScriptObjectInterface::TestSoundByName(const char* pBankName, const char* pCueName)
{
    int nBank;
    int nUnknown;
    if (sub_82258440(pBankName, &nBank, &nUnknown) && (unsigned int)nBank < 70)
        TestSoundCue(nBank, sub_822584D0(nBank, pCueName));
}

// retail 82264568
void cAudioLogicRWSScriptObjectInterface::PlaySoundFromPosition(const char* pBankName, const char* pCueName,
                                                                Fun_Runtime::Vec3 vecPosition)
{
    int nBank;
    int nUnknown;
    if (sub_82258440(pBankName, &nBank, &nUnknown))
    {
        int nCue = (unsigned int)nBank < 70 ? sub_822584D0(nBank, pCueName) : -6;
        __declspec(align(16)) float aMatrix[16];
        sub_8213C980(aMatrix, g_Unknown82C3E430);
        aMatrix[12] = vecPosition.X();
        aMatrix[13] = vecPosition.Y();
        aMatrix[14] = vecPosition.Z();
        cAudioLogic_QueuePositionalSound_822580A0(0, aMatrix, 0, (nBank << 16) | (nCue & 0xffff));
    }
}

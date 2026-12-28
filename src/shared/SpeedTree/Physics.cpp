// \Rtw\Depts\Prog\Libraries\Shared\SpeedTree\Physics.cpp (part: the body-slot table helpers; the collision-shape builder 82569B28 is deferred)
// Evidence: retail 82569B28 carries the L"\Rtw\Depts\Prog\Libraries\Shared\SpeedTree\Physics.cpp" assert path; the two helpers below
// sit directly before it, after the cStaticTree accessors (<= 82569360), and are only called together with it
// (825683A0 / 826A5CB8). Class name is PROVISIONAL.

// Slot table embedded in the SpeedTree forest object: 32 rows x 20 body pointers (+0x08), 32 row-indices lists (+0xA08),
// 32 row counters (+0x1408) and 0x1000 one-byte flags at stride 0x20 (+0x1491).
struct cSpeedTreeBodySlots // PROVISIONAL name
{
    int m_nUnknown00;                // +0x00
    char m_bUnknown04;               // +0x04
    char m_Pad05[3];
    void* m_pBodies[32][20];         // +0x08
    int m_nIndices[32][20];          // +0xA08
    int m_nRowCounts[32];            // +0x1408
    char m_Unknown1488[0x1491 - 0x1488];
    // flags at +0x1491 + i*0x20 (i < 0x1000) are accessed through raw bytes

    void Reset();      // retail 82569370 PROVISIONAL name
    void ReleaseAll(); // retail 82569440 PROVISIONAL name
};

#include "fundamental/result.h"
struct cObjectPrototypeUnknown;
extern Fun_Runtime::RetVal sub_824817B8(void* pThis, cObjectPrototypeUnknown* pPrototype); // retail 824817B8 (cBody::Init; same declaration as cDynamicBody.cpp; here called on the 830C72F0 node with a null prototype, result unused)
extern void sub_82981920(void* pResult, void* pWorld, void* pBody); // retail 82981920 (remove body from world)
extern void sub_82987B38(void* pBody);                              // retail 82987B38 (destroy body)
extern void* g_pWorld82DE3EEC;                                      // retail 82DE3EEC
extern int g_nSlotResets82BA9AA0;                                   // retail 82BA9AA0 PROVISIONAL name
extern char g_ProfileNode830C72F0[];                                // retail 830C72F0 (0xC0 holds a word cleared here)

// retail 82569370
void cSpeedTreeBodySlots::Reset()
{
    sub_824817B8(g_ProfileNode830C72F0, 0);
    *(int*)(g_ProfileNode830C72F0 + 0xC0) = 0;
    m_nUnknown00 = 0;
    m_bUnknown04 = 0;
    ++g_nSlotResets82BA9AA0;
    for (int i = 0; i < 32; ++i)
    {
        for (int j = 0; j < 20; ++j)
        {
            m_pBodies[i][j] = 0;
            m_nIndices[i][j] = j;
        }
        m_nRowCounts[i] = 0;
    }
    char* p = (char*)this + 0x1491;
    for (unsigned int n = 0x1000; n != 0; --n)
    {
        *p = (char)-1;
        p += 0x20;
    }
}

// retail 82569440
void cSpeedTreeBodySlots::ReleaseAll()
{
    void* pWorld = g_pWorld82DE3EEC;
    if (pWorld != 0)
    {
        for (int i = 0; i < 32; ++i)
        {
            for (int j = 0; j < 20; ++j)
            {
                void* pBody = m_pBodies[i][j];
                if (pBody != 0)
                {
                    char result[0x40];
                    if (*(int*)((char*)pBody + 8) != 0)
                        sub_82981920(result, pWorld, pBody);
                    sub_82987B38(pBody);
                    m_pBodies[i][j] = 0;
                }
                m_nIndices[i][j] = j;
            }
            m_nRowCounts[i] = 0;
        }
        Reset();
    }
}

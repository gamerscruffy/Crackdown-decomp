// z:\rtw\depts\prog\libraries\shared\live\Achievements/cAchievementSetCache.cpp (path from retail string at 820AC578)
// Raw-offset pass; class layouts not yet modelled.
#include "fundamental/Memory.h"

namespace Live
{

extern void* sub_82457FA0(void* pThis, int nArg);          // constructs the refcounted 0x18-byte set
extern int* sub_8244A368(void* pMap, int nKey);            // map lookup/insert, returns the value slot
extern void sub_8245B9B8(int* pSlot);                      // releases the value previously held in the slot

// PROVISIONAL name: cache of achievement sets keyed by id, the map being at +0x4.
struct cAchievementSetCache
{
    unsigned char m_Unknown00[4];
    unsigned char m_Map[1]; // +0x04

    void Store(int nKey, char* pSource); // retail 8243F5C0
};

// retail 8243F5C0: clone the source set (built from its +0x4) and put the clone, refcount incremented, under nKey
void cAchievementSetCache::Store(int nKey, char* pSource)
{
    char* pSet = new (eMem_XboxLive, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\Achievements/cAchievementSetCache.cpp", 0x87) char[0x18];
    char* pNew = 0;
    if (pSet != 0)
        pNew = (char*)sub_82457FA0(pSet, *(int*)(pSource + 4));
    int* pSlot = sub_8244A368(m_Map, nKey);
    sub_8245B9B8(pSlot);
    pSlot[1] = (int)pNew;
    if (pNew != 0)
        *(int*)(pNew + 4) = *(int*)(pNew + 4) + 1;
}

} // namespace Live

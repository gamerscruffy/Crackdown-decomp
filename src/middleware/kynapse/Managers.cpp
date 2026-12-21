// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Managers.
#include <stddef.h>

extern "C" void* sub_82185520(size_t nSize); // Kynapse's allocator (retail 82185520)

// Constructor 82A0E890 (not decompiled yet).
class CPathWayManager
{
public:
    CPathWayManager();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CPathWayManager* Create();

    unsigned char m_Unknown00[0x10];
};

// retail 82A0E980
CPathWayManager* CPathWayManager::Create()
{
    return new CPathWayManager();
}

// Constructor 82A20960 (not decompiled yet).
class CGraphManager
{
public:
    CGraphManager();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CGraphManager* Create();

    unsigned char m_Unknown00[0x24];
};

// retail 82A20F78
CGraphManager* CGraphManager::Create()
{
    return new CGraphManager();
}

// Constructor 82A2FDD0 (not decompiled yet).
class CPathObjectManager
{
public:
    CPathObjectManager();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CPathObjectManager* Create();

    unsigned char m_Unknown00[0x24];
};

// retail 82A302A8
CPathObjectManager* CPathObjectManager::Create()
{
    return new CPathObjectManager();
}

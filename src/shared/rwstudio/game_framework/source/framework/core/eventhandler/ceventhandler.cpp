// z:\rtw\depts\prog\libraries\shared\rwstudio\game_framework\source\framework\core\eventhandler\ceventhandler.cpp (part)

#include "fundamental/Memory.h"

extern void D3DResource_Release(void* pResource);

// retail 8270D4A8 (PROVISIONAL): sEventLink deleting destructor body - frees the +0x00 block, releases the D3D resource at +0x28,
// frees the +0x34 block, then the link itself (the flags argument is ignored)
void* sub_8270D4A8(void* pLink, int nFlags)
{
    char* p = reinterpret_cast<char*>(pLink);
    if (*reinterpret_cast<void**>(p + 0x00) != 0)
    {
        Fun_Runtime::cMemoryBlock blk(*reinterpret_cast<void**>(p + 0x00), (Fun_Runtime::eMemCtorType)0);
        blk.Deallocate();
    }
    if (*reinterpret_cast<void**>(p + 0x28) != 0)
        D3DResource_Release(*reinterpret_cast<void**>(p + 0x28));
    if (*reinterpret_cast<void**>(p + 0x34) != 0)
    {
        Fun_Runtime::cMemoryBlock blk(*reinterpret_cast<void**>(p + 0x34), (Fun_Runtime::eMemCtorType)0);
        blk.Deallocate();
    }
    Fun_Runtime::cMemoryBlock blk(p, (Fun_Runtime::eMemCtorType)0);
    blk.Deallocate();
    return p;
}

struct sEventLink
{
    char m_Unknown00[0x3C];
    sEventLink* m_pNext;
};

class cEventHandler
{
public:
    virtual ~cEventHandler();

    sEventLink* m_apLinks[0x11];
    int m_Unknown48;
    int m_Unknown4C;
    int m_Unknown50;
    int m_Unknown54;
    int m_Unknown58;
    int m_Unknown5C;
};

// retail 8270D430
cEventHandler::~cEventHandler()
{
    for (int i = 0; i < 0x11; ++i)
    {
        sEventLink* pLink = m_apLinks[i];
        if (pLink)
        {
            do
            {
                sEventLink* pNext = pLink->m_pNext;
                sub_8270D4A8(pLink, 1);
                pLink = pNext;
            } while (pLink);
        }
        m_apLinks[i] = 0;
    }
    m_Unknown48 = 0;
    m_Unknown4C = 0;
    m_Unknown54 = 0;
    m_Unknown5C = 0;
}

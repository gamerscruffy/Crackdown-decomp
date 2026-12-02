// Destructor thunks of global containers (PROVISIONAL names): run the instantiation's tidy helper, release the head block
// through a cMemoryBlock and zero the head pointer.
extern void StaticCall_82380BC0(void* pTemp, void* pBuf, int n); // retail 82380BC0
extern void StaticCall_82380C78(void* pTemp); // retail 82380C78
struct cStaticContainer { int m_Unused; void* m_pHead; };

extern cStaticContainer g_StaticContainer_82DE6D20; // retail 82DE6D20
extern cStaticContainer g_StaticContainer_82DF3D68; // retail 82DF3D68
extern cStaticContainer g_StaticContainer_82E03CBC; // retail 82E03CBC
extern cStaticContainer g_StaticContainer_835AC710; // retail 835AC710
extern void ContainerTidy_821398F8(cStaticContainer* pThis); // retail 821398F8
extern void ContainerTidy_821CFF60(cStaticContainer* pThis); // retail 821CFF60
extern void ContainerTidy_821F9B40(cStaticContainer* pThis); // retail 821F9B40
extern void ContainerTidy_8253EFC8(cStaticContainer* pThis); // retail 8253EFC8

void StaticContainerDtor_821CFF00() // retail 821CFF00
{
    ContainerTidy_821CFF60(&g_StaticContainer_82DF3D68);
    if (g_StaticContainer_82DF3D68.m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, g_StaticContainer_82DF3D68.m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    g_StaticContainer_82DF3D68.m_pHead = 0;
}

void StaticContainerDtor_821F9AE0() // retail 821F9AE0
{
    ContainerTidy_821F9B40(&g_StaticContainer_82E03CBC);
    if (g_StaticContainer_82E03CBC.m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, g_StaticContainer_82E03CBC.m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    g_StaticContainer_82E03CBC.m_pHead = 0;
}

void StaticContainerDtor_82383548() // retail 82383548
{
    ContainerTidy_8253EFC8(&g_StaticContainer_835AC710);
    if (g_StaticContainer_835AC710.m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, g_StaticContainer_835AC710.m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    g_StaticContainer_835AC710.m_pHead = 0;
}

void StaticContainerDtor_82B52300() // retail 82B52300
{
    ContainerTidy_821398F8(&g_StaticContainer_82DE6D20);
    if (g_StaticContainer_82DE6D20.m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, g_StaticContainer_82DE6D20.m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    g_StaticContainer_82DE6D20.m_pHead = 0;
}


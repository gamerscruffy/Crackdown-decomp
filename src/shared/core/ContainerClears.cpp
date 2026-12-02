// Tree/list container "clear" bodies (PROVISIONAL names): erase the whole range [first node, head] through the instantiation's
// erase helper, free the head node through a cMemoryBlock, then zero the head pointer and element count.
extern void StaticCall_82380BC0(void* pTemp, void* pBuf, int n); // retail 82380BC0
extern void StaticCall_82380C78(void* pTemp); // retail 82380C78
struct cNodeContainer { int m_Unused; void* m_pHead; int m_nSize; };

extern void* ContainerErase_82175AD8(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82175AD8
extern void* ContainerErase_821D6D68(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 821D6D68
extern void* ContainerErase_82249BD8(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82249BD8
extern void* ContainerErase_82282178(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82282178
extern void* ContainerErase_82451E18(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82451E18
extern void* ContainerErase_82452588(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82452588
extern void* ContainerErase_82452B70(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82452B70
extern void* ContainerErase_82452FF8(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82452FF8
extern void* ContainerErase_82453528(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82453528
extern void* ContainerErase_82453BF8(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82453BF8
extern void* ContainerErase_8245A850(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 8245A850
extern void* ContainerErase_82553218(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82553218
extern void* ContainerErase_82563F60(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82563F60
extern void* ContainerErase_82567940(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82567940
extern void* ContainerErase_82571250(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82571250
extern void* ContainerErase_825715A0(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 825715A0
extern void* ContainerErase_82572DC0(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82572DC0
extern void* ContainerErase_82572F48(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82572F48
extern void* ContainerErase_82590220(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82590220
extern void* ContainerErase_825FBC28(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 825FBC28
extern void* ContainerErase_82684C88(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82684C88
extern void* ContainerErase_826851C8(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 826851C8
extern void* ContainerErase_82685828(void* pIter, cNodeContainer* pThis, void* pFirst, void* pLast); // retail 82685828

void ContainerClear_82174AB0(cNodeContainer* pThis) // retail 82174AB0
{
    char it[0x10];
    ContainerErase_82175AD8(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_821D4060(cNodeContainer* pThis) // retail 821D4060
{
    char it[0x10];
    ContainerErase_821D6D68(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_8220F338(cNodeContainer* pThis) // retail 8220F338
{
    char it[0x10];
    ContainerErase_82572F48(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_82281558(cNodeContainer* pThis) // retail 82281558
{
    char it[0x10];
    ContainerErase_82282178(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_82415D00(cNodeContainer* pThis) // retail 82415D00
{
    char it[0x10];
    ContainerErase_825FBC28(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_82447028(cNodeContainer* pThis) // retail 82447028
{
    char it[0x10];
    ContainerErase_82451E18(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_82447CC0(cNodeContainer* pThis) // retail 82447CC0
{
    char it[0x10];
    ContainerErase_82452588(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_82449238(cNodeContainer* pThis) // retail 82449238
{
    char it[0x10];
    ContainerErase_82452B70(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_8244A488(cNodeContainer* pThis) // retail 8244A488
{
    char it[0x10];
    ContainerErase_82452FF8(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_8244A670(cNodeContainer* pThis) // retail 8244A670
{
    char it[0x10];
    ContainerErase_82553218(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_8244A6D8(cNodeContainer* pThis) // retail 8244A6D8
{
    char it[0x10];
    ContainerErase_82453528(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_824511D0(cNodeContainer* pThis) // retail 824511D0
{
    char it[0x10];
    ContainerErase_82453BF8(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_8245A0A8(cNodeContainer* pThis) // retail 8245A0A8
{
    char it[0x10];
    ContainerErase_8245A850(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_82563558(cNodeContainer* pThis) // retail 82563558
{
    char it[0x10];
    ContainerErase_82563F60(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_825672D8(cNodeContainer* pThis) // retail 825672D8
{
    char it[0x10];
    ContainerErase_82567940(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_82570130(cNodeContainer* pThis) // retail 82570130
{
    char it[0x10];
    ContainerErase_82571250(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_82570478(cNodeContainer* pThis) // retail 82570478
{
    char it[0x10];
    ContainerErase_825715A0(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_82571BE0(cNodeContainer* pThis) // retail 82571BE0
{
    char it[0x10];
    ContainerErase_82572DC0(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_8258E160(cNodeContainer* pThis) // retail 8258E160
{
    char it[0x10];
    ContainerErase_82249BD8(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_8258E300(cNodeContainer* pThis) // retail 8258E300
{
    char it[0x10];
    ContainerErase_82590220(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_8267DF38(cNodeContainer* pThis) // retail 8267DF38
{
    char it[0x10];
    ContainerErase_82684C88(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_8267E0C0(cNodeContainer* pThis) // retail 8267E0C0
{
    char it[0x10];
    ContainerErase_826851C8(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

void ContainerClear_8267F5F8(cNodeContainer* pThis) // retail 8267F5F8
{
    char it[0x10];
    ContainerErase_82685828(it, pThis, *(void**)pThis->m_pHead, pThis->m_pHead);
    if (pThis->m_pHead != 0)
    {
        char tmp[0x40];
        StaticCall_82380BC0(tmp, pThis->m_pHead, 0);
        StaticCall_82380C78(tmp);
    }
    pThis->m_pHead = 0;
    pThis->m_nSize = 0;
}

// XL_cStatistics.h inlines (raw-offset pass)

extern void sub_82453FF0(void* pNode, int bDelete);

// retail 8244D9E0: PROVISIONAL name; delete every node of the two singly linked lists headed at +0 and +4
void XL_cStatistics_ClearLists_8244D9E0(int* pThis)
{
    while (pThis[0] != 0)
    {
        int* pNode = (int*)pThis[0];
        int pNext = pNode[0];
        if (pNode != 0)
        {
            sub_82453FF0(pNode, 1);
            pThis[0] = 0;
        }
        pThis[0] = pNext;
    }
    while (pThis[1] != 0)
    {
        int* pNode = (int*)pThis[1];
        int pNext = pNode[0];
        if (pNode != 0)
        {
            sub_82453FF0(pNode, 1);
            pThis[1] = 0;
        }
        pThis[1] = pNext;
    }
}

// Container "destroy and release" bodies (PROVISIONAL names): destroy the element range [m_pFirst, m_pLast) through the
// instantiation's helper, release the buffer through a cMemoryBlock, then zero the three buffer pointers.
extern void StaticCall_82380BC0(void* pTemp, void* pBuf, int n); // retail 82380BC0
extern void StaticCall_82380C78(void* pTemp); // retail 82380C78
struct cVectorBuf { int m_Unused; void* m_pFirst; void* m_pLast; void* m_pEnd; };

extern void VectorDestroyRange_82175F90(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 82175F90
extern void VectorDestroyRange_821D3C28(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 821D3C28
extern void VectorDestroyRange_821D4CF0(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 821D4CF0
extern void VectorDestroyRange_821D5410(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 821D5410
extern void VectorDestroyRange_821D6688(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 821D6688
extern void VectorDestroyRange_821D68E0(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 821D68E0
extern void VectorDestroyRange_8220FFA8(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 8220FFA8
extern void VectorDestroyRange_8244CB30(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 8244CB30
extern void VectorDestroyRange_8244F638(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 8244F638
extern void VectorDestroyRange_82452E40(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 82452E40
extern void VectorDestroyRange_82540270(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 82540270
extern void VectorDestroyRange_826833B0(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 826833B0
extern void VectorDestroyRange_82684900(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 82684900
extern void VectorDestroyRange_82685730(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 82685730
extern void VectorDestroyRange_826859C8(cVectorBuf* pThis, void* pFirst, void* pLast); // retail 826859C8

void VectorTidy_82174FD0(cVectorBuf* pThis) // retail 82174FD0
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_82175F90(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_821CF7E0(cVectorBuf* pThis) // retail 821CF7E0
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_821D3C28(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_821D0A98(cVectorBuf* pThis) // retail 821D0A98
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_821D4CF0(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_821D12B0(cVectorBuf* pThis) // retail 821D12B0
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_821D5410(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_821D32D8(cVectorBuf* pThis) // retail 821D32D8
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_821D68E0(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_821D6700(cVectorBuf* pThis) // retail 821D6700
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_821D6688(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_824463B8(cVectorBuf* pThis) // retail 824463B8
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_8244CB30(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_824498D8(cVectorBuf* pThis) // retail 824498D8
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_8244F638(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_8253F360(cVectorBuf* pThis) // retail 8253F360
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_82540270(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_825634E8(cVectorBuf* pThis) // retail 825634E8
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_8220FFA8(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_8267C378(cVectorBuf* pThis) // retail 8267C378
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_82684900(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_8267E1E0(cVectorBuf* pThis) // retail 8267E1E0
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_82452E40(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_8267F350(cVectorBuf* pThis) // retail 8267F350
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_82685730(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_8267FEE8(cVectorBuf* pThis) // retail 8267FEE8
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_826859C8(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}

void VectorTidy_82694C80(cVectorBuf* pThis) // retail 82694C80
{
    if (pThis->m_pFirst != 0)
    {
        VectorDestroyRange_826833B0(pThis, pThis->m_pFirst, pThis->m_pLast);
        if (pThis->m_pFirst != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, pThis->m_pFirst, 0);
            StaticCall_82380C78(tmp);
        }
    }
    pThis->m_pFirst = 0;
    pThis->m_pLast = 0;
    pThis->m_pEnd = 0;
}


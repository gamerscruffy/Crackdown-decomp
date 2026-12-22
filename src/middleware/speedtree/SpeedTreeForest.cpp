// rtw\depts\prog\libraries\middleware\speedtree\xenon\speedtreeforest.cpp
// Memory buffer helper used by the SpeedTree forest loader. Layout (PROVISIONAL, raw offsets):
//   +0x00 bool bOwned, +0x04 int nPos, +0x08 int nSize/capacity, +0x0C char* pData
#include <string.h>

extern bool sub_8271F550(void* pA, void* pB, char** ppData, int* pSize); // retail 8271F550, declared only

// retail 8271EDE0 (PROVISIONAL name): grows the forest bounding box (+0x2134 min xyz, +0x2140 max xyz) to include a point;
// if the list at +0x20 holds exactly one entry the box is first initialised from the entry's box at (+0x30)+0x1068.
void SpeedTreeForest_ExpandBounds_8271EDE0(char* pThis, float x, float y, float z)
{
    int nBytes = *(int*)(pThis + 0x20) - (int)(pThis + 0x20) - 0x10;
    if ((nBytes & ~3) == 4)
    {
        memcpy(pThis + 0x2134, *(char**)(pThis + 0x30) + 0x1068, 0x18);
        return;
    }
    float* pBox = (float*)(pThis + 0x2134);
    pBox[0] = (pBox[0] < x) ? pBox[0] : x;
    pBox[1] = (pBox[1] < y) ? pBox[1] : y;
    pBox[2] = (pBox[2] < z) ? pBox[2] : z;
    pBox[3] = (pBox[3] > x) ? pBox[3] : x;
    pBox[4] = (pBox[4] > y) ? pBox[4] : y;
    pBox[5] = (pBox[5] > z) ? pBox[5] : z;
}

// retail 8271F700 (PROVISIONAL name): resets the buffer and loads it via 8271F550; true if data of non-zero size was produced.
bool SpeedTreeForest_BufferLoad_8271F700(char* pThis, void* pA, void* pB)
{
    bool bResult = false;
    pThis[0] = 0;
    *(int*)(pThis + 4) = 0;
    *(int*)(pThis + 8) = 0;
    *(char**)(pThis + 0xC) = 0;
    if (!sub_8271F550(pA, pB, (char**)(pThis + 0xC), (int*)(pThis + 8)))
        return false;
    if (*(int*)(pThis + 8) > 0)
        bResult = true;
    return bResult;
}

// retail 8271F788 (PROVISIONAL name): frees the data if owned and clears the buffer; always returns true.
bool SpeedTreeForest_BufferRelease_8271F788(char* pThis)
{
    if (pThis[0] != 0)
        delete[] *(char**)(pThis + 0xC);
    *(int*)(pThis + 4) = 0;
    *(int*)(pThis + 8) = 0;
    *(char**)(pThis + 0xC) = 0;
    return true;
}

// retail 8271F7D8 (PROVISIONAL name): copies nCount bytes from the read position into pDst; on overrun clamps the position to the size and fails.
bool SpeedTreeForest_BufferRead_8271F7D8(char* pThis, void* pDst, int nCount)
{
    int nPos = *(int*)(pThis + 4);
    int nSize = *(int*)(pThis + 8);
    if (nPos + nCount > nSize)
    {
        *(int*)(pThis + 4) = nSize;
        return false;
    }
    memcpy(pDst, *(char**)(pThis + 0xC) + nPos, nCount);
    *(int*)(pThis + 4) += nCount;
    return true;
}

// z:\rtw\depts\prog\libraries\shared\ai\streaming\cLocalGraphGrid.cpp
// Owner evidence: allocation path strings cLocalGraphGrid.cpp (82080E80, line 0x27) and
// cLocalGraphGridCell.cpp (82080EC8, line 0x1b) in the retail constructor 821E9040.
// Cell (0x30) and child (0x68) classes are unmodelled: raw offsets.
#include "fundamental/cString.h"

extern void* cAllocator_Allocate_821FA238(void* pThis, unsigned n);
extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine);
extern void sub_821EA5C0(void* pObj, int n);
extern void sub_821EA798(void* pObj, void* pName);

extern const char Glob_82080E80[]; // z:\...\cLocalGraphGrid.cpp
extern const char Glob_82080EC8[]; // z:\...\cLocalGraphGridCell.cpp
extern void* g_vtLocalGraphGridCell_82081004[]; // vtable 82081004
extern void* g_vtLocalGraphGridCellChild_82081008[]; // vtable 82081008
extern float g_fGridCellY_82BAD578;

// retail 821E9040 (PROVISIONAL name): 20 x 22 grid of cells, 200 units apart, pointer array at this+0,
// cell list head at this+0x6E0.
char* cLocalGraphGrid_Construct_821E9040(char* pThis)
{
    int* pNode = (int*)cAllocator_Allocate_821FA238(pThis + 0x6E0, 1);
    if (pNode != 0)
        pNode[0] = (int)pNode;
    if (pNode + 1 != 0)
        pNode[1] = (int)pNode;
    *(int**)(pThis + 0x6E4) = pNode;
    *(int*)(pThis + 0x6E8) = 0;

    int** pGrid = (int**)pThis;
    int iy = 0;
    for (unsigned x = 0; x < 4000; x += 200)
    {
        unsigned ix = 0;
        int y = -4000;
        do
        {
            int* pCell = (int*)sub_82381650(0x30, 0x26, Glob_82080E80, 0x27);
            if (pCell != 0)
            {
                pCell[0] = (int)g_vtLocalGraphGridCell_82081004;
                pCell[4] = 0;
                pCell[5] = -1;
                pCell[6] = -1;
                ((float*)pCell)[8] = 0.0f;
                ((float*)pCell)[9] = 0.0f;
                ((float*)pCell)[10] = 0.0f;
                int* pChild = (int*)sub_82381650(0x68, 0x26, Glob_82080EC8, 0x1b);
                if (pChild == 0)
                {
                    pCell[4] = 0;
                }
                else
                {
                    sub_821EA5C0(pChild, 0);
                    pChild[0x19] = (int)pCell;
                    pChild[0] = (int)g_vtLocalGraphGridCellChild_82081008;
                    pCell[4] = (int)pChild;
                }
            }
            *pGrid = pCell;
            pCell[5] = iy;
            pCell[6] = (int)ix;

            Fun_Runtime::cString str;
            str.Printf(L"veh_%i_%i", x, y);
            sub_821EA798((void*)pCell[4], &str);
            str.Printf(L"chr_%i_%i", x, y);

            float* pVec = (float*)(((unsigned)(pCell + 8)) & 0xFFFFFFF0);
            pVec[0] = (float)x;
            pVec[1] = g_fGridCellY_82BAD578;
            pVec[2] = (float)(y + 4000 - 4000);
            ix++;
            pGrid++;
            y += 200;
        } while (ix < 0x16);
        iy++;
    }
    return pThis;
}

// z:\rtw\depts\prog\libraries\shared\ai\agents\vehicleagents\cVehicleSensing.cpp (part)

extern void sub_821BDE98(void* pCell);
extern void sub_8253EFC8(void* pList); // std::list<...>::clear

// retail 821BDDA8 - PROVISIONAL name: reset the 9x11 sensing grid (0x50-byte cells from +0xA0; cell index fields at +0x10/+0x14/+0x18), then clear the list at +0x60.
void AI_cVehicleSensing_ResetGrid_821BDDA8(char* pThis)
{
    int iRow = 0;
    int* pCell = (int*)(pThis + 0xB0);
    do
    {
        int iCol = 0;
        int nIndex = iRow;
        do
        {
            sub_821BDE98(pCell - 0x10);
            pCell[0] = iRow;
            int iNext = iCol + 1;
            pCell[1] = iCol;
            pCell[2] = nIndex;
            pCell += 0x14;
            iCol = iNext;
            nIndex += 9;
        } while (iCol != 0xB);
        iRow++;
    } while (iRow != 9);
    *(int*)(pThis + 8) = 0;
    sub_8253EFC8(pThis + 0x60);
}

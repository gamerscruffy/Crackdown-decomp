// z:\rtw\depts\prog\libraries\shared\ai\agents\vehicleagents\cVehicleSensing.cpp (part)

extern float g_f82BAB4F8; // retail 82BAB4F8
extern void sub_8253EFC8(void* pList); // std::list<...>::clear

// retail 821BDE98 - sensing cell reset: sets the four floats at +0x10..+0x1C to the default, clears the safe pointer at +4 (unlinks it
// from its ring when set) and clears +0x20.
void sub_821BDE98(void* pCell)
{
    char* p = (char*)pCell;
    *(float*)(p + 0x1C) = g_f82BAB4F8;
    *(float*)(p + 0x18) = g_f82BAB4F8;
    *(float*)(p + 0x14) = g_f82BAB4F8;
    *(float*)(p + 0x10) = g_f82BAB4F8;
    if (*(char**)(p + 0xC) != 0)
    {
        *(char**)(*(char**)(p + 8) + 4) = *(char**)(p + 4);
        *(char**)(*(char**)(p + 4) + 8) = *(char**)(p + 8);
    }
    *(char**)(p + 0xC) = 0;
    *(int*)(p + 0x20) = 0;
}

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

extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine); // operator new (file/line)
extern void* cVehicleTrainer_ConstructMember(void* pThis);                // retail 821B9EB8 area, base-constructs the 0x2E0 trainer object
extern float g_f82C626C4;  // retail 82C626C4 (g_Defaults82C626B0 + 0x14)
extern float g_f820722DC;  // retail 820722DC
extern float g_f82072F40;  // retail 82072F40
extern float g_f82072D20;  // retail 82072D20
extern float g_f82072DDC;  // retail 82072DDC
extern float g_f82072DD8;  // retail 82072DD8
extern float g_f82070C00;  // retail 82070C00
extern float g_f820704AC;  // retail 820704AC
extern void* g_Vtbl820B81E0[]; // retail 820B81E0 PROVISIONAL name: vtable of the 0x2E0-byte trainer object

typedef void (*TrainerFn64)(void* pOut, void* pThis, void* pEntry, float f1, float f2, float f3, float f4, int a6, int a7, int a8, int nFlags);

// retail 821BA138 - PROVISIONAL name: creates the 0x2E0-byte trainer object, stores it at +0xDC and issues its virtual 0x64 request for the first entry of the list at +0xD8.
void AI_cVehicleSensing_CreateTrainer_821BA138(char* pThis)
{
    char* pTrainer = (char*)sub_82381650(0x2E0, 5, "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\agents\\vehicleagents\\cVehicleSensing.cpp", 0x66);
    if (pTrainer != 0)
    {
        pTrainer = (char*)cVehicleTrainer_ConstructMember(pTrainer);
        *(void***)pTrainer = g_Vtbl820B81E0;
        *(int*)(pTrainer + 0x2B0) = 0;
        *(float*)(pTrainer + 0x2B4) = g_f82C626C4;
        *(float*)(pTrainer + 0x2C0) = g_f820722DC;
        *(float*)(pTrainer + 0x2C4) = g_f820722DC;
        *(float*)(pTrainer + 0x2C8) = g_f820722DC;
    }
    *(char**)(pThis + 0xDC) = pTrainer;

    char* pList = *(char**)(pThis + 0xD8);
    char* pEntry = (pList != 0) ? pList - 0x20 : 0;
    float vOut[3];
    TrainerFn64 pfn = (TrainerFn64)(*(void***)pTrainer)[0x64 / 4];
    if ((unsigned)(*(int*)(pThis + 0xC4) - 1) > 1)
    {
        pfn(&vOut[1], pTrainer, pEntry, g_f82072DD8, g_f82070C00, g_f82072F40, g_f820704AC, 0, 0, 0, 7);
    }
    else
    {
        char* pData = *(char**)(pEntry + 0x98);
        float fDiff = *(float*)(pData + 0x68) - *(float*)(pData + 0x58);
        pfn(&vOut[0], pTrainer, pEntry, fDiff * g_f82072F40, g_f82072DDC, g_f82072F40, g_f82072D20, 0, 0, 0, 7);
    }
}

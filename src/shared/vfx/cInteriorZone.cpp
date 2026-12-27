// z:\rtw\depts\prog\libraries\shared\vfx\cInteriorZone.cpp (part: the one-shot loader trigger only so far)

#include <stdio.h>

extern void* sub_82381650(unsigned int nSize, unsigned int nType, const char* pFile, unsigned int nLine); // operator_new
extern void sub_82AB7FD0(void* pFile);                                                                      // ftell (result unused)

namespace VFX
{


extern char g_Data_82DE4097;       // retail 82DE4097 "loaded" flag (PROVISIONAL name)
extern char g_Data_82DE420C[];     // retail 82DE420C
extern char g_Data_82DE4210[];     // retail 82DE4210
extern char g_Data_82DE4214[];     // retail 82DE4214
extern char g_Data_82DE4218[];     // retail 82DE4218
extern char g_Data_82DDD940[];     // retail 82DDD940
extern char g_Data_82DDD930[];     // retail 82DDD930
extern char g_Data_82DDD920[];     // retail 82DDD920
extern char g_Data_82DE421C[];     // retail 82DE421C
extern char g_Data_82DE4220[];     // retail 82DE4220
extern float g_fInteriorZero_820722CC; // retail 820722CC

// retail 825AEE30 PROVISIONAL name: loads game:\VFX\InteriorLightZone.dat: bounds (min/max), a w*h grid of ints and a table of 16-byte zones,
// and derives the grid scale (w / extentX, h / extentZ). The 8 incoming args are unused by the retail body.
bool LoadInteriorLightZoneFile_825AEE30(const char*, void*, void*, void*, void*, void*, void*, void*)
{
    FILE* f = fopen("game:\\VFX\\InteriorLightZone.dat", "rb");
    if (!f)
        return false;
    fseek(f, 0, SEEK_END);
    sub_82AB7FD0(f);
    fseek(f, 0, SEEK_SET);

    int nUnused = 0;
    float aBounds[8]; // min xyz+pad, max xyz+pad
    int nWidth = 0;
    int nHeight = 0;
    fread(&nUnused, 4, 1, f);
    fread(aBounds, 0x20, 1, f);
    fread(&nWidth, 4, 1, f);
    fread(&nHeight, 4, 1, f);
    unsigned int nCells = (unsigned int)nHeight * (unsigned int)nWidth;
    unsigned int nBytes = nCells <= 0x3fffffff ? nCells * 4 : (unsigned int)-1;
    void* pGrid = sub_82381650(nBytes, 0x2c, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\cInteriorZone.cpp", 0x74);
    fread(pGrid, 4, nCells, f);
    int nZones = 0;
    fread(&nZones, 4, 1, f);
    unsigned int nZoneBytes = (unsigned int)nZones <= 0x0fffffff ? (unsigned int)nZones * 16 : (unsigned int)-1;
    void* pZones = sub_82381650(nZoneBytes, 0x2c, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\cInteriorZone.cpp", 0x79);
    fread(pZones, (unsigned int)nZones * 16, 1, f);
    fclose(f);

    float fExtentX = aBounds[4] - aBounds[0];
    float fExtentZ = aBounds[6] - aBounds[2];
    *(void**)g_Data_82DE420C = pGrid;
    *(void**)g_Data_82DE4214 = pZones;
    *(int*)g_Data_82DE4210 = (int)nCells;
    *(int*)g_Data_82DE4218 = nZones;
    *(int*)g_Data_82DE421C = nWidth;
    *(int*)g_Data_82DE4220 = nHeight;
    ((float*)g_Data_82DDD930)[0] = aBounds[0];
    ((float*)g_Data_82DDD930)[1] = aBounds[1];
    ((float*)g_Data_82DDD930)[2] = aBounds[2];
    ((float*)g_Data_82DDD930)[3] = aBounds[3];
    ((float*)g_Data_82DDD940)[0] = aBounds[4];
    ((float*)g_Data_82DDD940)[1] = aBounds[5];
    ((float*)g_Data_82DDD940)[2] = aBounds[6];
    ((float*)g_Data_82DDD940)[3] = aBounds[7];
    ((float*)g_Data_82DDD920)[0] = (float)nWidth / fExtentX;
    ((float*)g_Data_82DDD920)[1] = (float)nHeight / fExtentZ;
    ((float*)g_Data_82DDD920)[2] = g_fInteriorZero_820722CC;
    ((float*)g_Data_82DDD920)[3] = g_fInteriorZero_820722CC;
    return true;
}

// retail 825AF188 PROVISIONAL name: loads the interior light zone file once
bool LoadInteriorLightZones()
{
    if (g_Data_82DE4097 == 0)
    {
        g_Data_82DE4097 = 1;
        LoadInteriorLightZoneFile_825AEE30("game:\\VFX\\InteriorLightZone.dat", g_Data_82DE420C, g_Data_82DE4210, g_Data_82DE4214,
                     g_Data_82DE4218, g_Data_82DDD940, g_Data_82DDD930, g_Data_82DDD920);
    }
    return true;
}

} // namespace VFX

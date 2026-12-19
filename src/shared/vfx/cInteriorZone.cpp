// z:\rtw\depts\prog\libraries\shared\vfx\cInteriorZone.cpp (part: the one-shot loader trigger only so far)

namespace VFX
{

// retail 825AEE30: loads game:\VFX\InteriorLightZone.dat into the given tables (argument types not yet known).
extern void sub_825AEE30(const char* pFile, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, void* p7);

extern char g_Data_82DE4097;       // retail 82DE4097 "loaded" flag (PROVISIONAL name)
extern char g_Data_82DE420C[];     // retail 82DE420C
extern char g_Data_82DE4210[];     // retail 82DE4210
extern char g_Data_82DE4214[];     // retail 82DE4214
extern char g_Data_82DE4218[];     // retail 82DE4218
extern char g_Data_82DDD940[];     // retail 82DDD940
extern char g_Data_82DDD930[];     // retail 82DDD930
extern char g_Data_82DDD920[];     // retail 82DDD920

// retail 825AF188 PROVISIONAL name: loads the interior light zone file once
bool LoadInteriorLightZones()
{
    if (g_Data_82DE4097 == 0)
    {
        g_Data_82DE4097 = 1;
        sub_825AEE30("game:\\VFX\\InteriorLightZone.dat", g_Data_82DE420C, g_Data_82DE4210, g_Data_82DE4214,
                     g_Data_82DE4218, g_Data_82DDD940, g_Data_82DDD930, g_Data_82DDD920);
    }
    return true;
}

} // namespace VFX

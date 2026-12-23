// cRayCast.cpp - z:\rtw\depts\prog\libraries\shared\physics\craycast.cpp
// Ray-cast entry points. The "TtcRayCast::..." strings are profiler-zone names: each function pushes a
// (name, timebase, counter-hi) record onto the per-thread profiler ring (inlined in retail).

extern int g_n82DE3EE8;   // retail 82DE3EE8: ray-cast helper object (+0x9C/+0xA0/+0xA4/+0xB9 used here)
extern int g_n82DE3EEC;   // retail 82DE3EEC: physics universe / collision world
extern const char g_sZoneEnd_82089B7C[]; // retail 82089B7C, profiler-zone end record text

extern void sub_8248C0B0(void* pHelper);        // retail 8248C0B0, declared only
extern void sub_8248B660(void* pHelper);        // retail 8248B660, declared only
extern void sub_82980D40(int nWorld, void* pRay, void* pResult); // retail 82980D40, declared only

// Inlined profiler record push (retail inlines this at every zone begin/end); declared only.
extern void Profiler_PushZone(const char* pName);

// retail 82493FF8 - PROVISIONAL name (profiler zone "TtcRayCast::CastThatRay")
void TtcRayCast_CastThatRay(int nOwner, int unused, void* pRay, void* pResult)
{
    Profiler_PushZone("TtcRayCast::CastThatRay");
    char* pHelper = (char*)g_n82DE3EE8;
    *(int*)(pHelper + 0xA4) = nOwner;
    sub_8248C0B0(pHelper);
    pHelper[0xB9] = 1;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_82980D40(g_n82DE3EEC, pRay, pResult);
    pHelper[0xB9] = 0;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_8248B660(pHelper);
    Profiler_PushZone(g_sZoneEnd_82089B7C);
}

extern int g_n82D1CB5C;   // retail 82D1CB5C
extern void sub_829F1768(int nObj, void* pFrom, void* pTo, unsigned int nMask, int nFlags); // retail 829F1768, declared only
extern void sub_82980770(int nWorld, void* pRay, void* pResult); // retail 82980770, declared only

// retail 82C627F0: result block of the boolean cast (+4 float, +8 hit flag)
struct sRayHitResult
{
    int m_Unknown00;
    float fFraction;
    bool bHit;
};
extern sRayHitResult g_RayHitResult_82C627F0;

// retail 82494178 - PROVISIONAL name (profiler zone "TtcRayCast::CastThatRayBoolian")
bool TtcRayCast_CastThatRayBoolian(int nOwner, int unused, char* pRay)
{
    Profiler_PushZone("TtcRayCast::CastThatRayBoolian");
    char* pHelper = (char*)g_n82DE3EE8;
    g_RayHitResult_82C627F0.fFraction = 1.0f;
    g_RayHitResult_82C627F0.bHit = false;
    *(int*)(pHelper + 0xA4) = nOwner;
    sub_8248C0B0(pHelper);
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    pHelper[0xB9] = 1;
    sub_829F1768(g_n82D1CB5C, pRay, pRay + 0x10, 0xFF00FFFF, 0);
    sub_82980770(g_n82DE3EEC, pRay, &g_RayHitResult_82C627F0);
    pHelper[0xB9] = 0;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_8248B660(pHelper);
    Profiler_PushZone(g_sZoneEnd_82089B7C);
    return g_RayHitResult_82C627F0.bHit;
}

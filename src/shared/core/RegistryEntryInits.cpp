// Static initialisers that look a named entry up in a global registry (82D1CB60) with a callback and store the result
// (PROVISIONAL names; the registry global and the callbacks keep their retail addresses).
extern void* g_pRegistry_82D1CB60; // retail 82D1CB60
extern void* RegistryLookup(void* pRegistry, const char* pName, void* pCallback); // retail 829F31D0

extern void RegistryCallback_829DE0B0(); // retail 829DE0B0
extern void RegistryCallback_829DE588(); // retail 829DE588
extern void RegistryCallback_829DEC50(); // retail 829DEC50
extern void RegistryCallback_829DFCC8(); // retail 829DFCC8
extern void RegistryCallback_829E0D90(); // retail 829E0D90
extern void RegistryCallback_829E1C58(); // retail 829E1C58
extern void RegistryCallback_829E2B70(); // retail 829E2B70
extern void RegistryCallback_829E38B8(); // retail 829E38B8
extern void RegistryCallback_829E3EE0(); // retail 829E3EE0
extern void RegistryCallback_829E4E28(); // retail 829E4E28
extern void RegistryCallback_829E5518(); // retail 829E5518
extern void RegistryCallback_829E5D30(); // retail 829E5D30
extern void RegistryCallback_829E6030(); // retail 829E6030
extern void RegistryCallback_829FAF58(); // retail 829FAF58
extern void RegistryCallback_829FC0B8(); // retail 829FC0B8
extern void RegistryCallback_829FC468(); // retail 829FC468
extern void* g_RegistryEntry_82D1C38C; // retail 82D1C38C
extern void* g_RegistryEntry_82D1C390; // retail 82D1C390
extern void* g_RegistryEntry_82D1C394; // retail 82D1C394
extern void* g_RegistryEntry_82D1C398; // retail 82D1C398
extern void* g_RegistryEntry_82D1C39C; // retail 82D1C39C
extern void* g_RegistryEntry_82D1C3A8; // retail 82D1C3A8
extern void* g_RegistryEntry_82D1C3B4; // retail 82D1C3B4
extern void* g_RegistryEntry_82D1C3C0; // retail 82D1C3C0
extern void* g_RegistryEntry_82D1C3C8; // retail 82D1C3C8
extern void* g_RegistryEntry_82D1C3D0; // retail 82D1C3D0
extern void* g_RegistryEntry_82D1C3D4; // retail 82D1C3D4
extern void* g_RegistryEntry_82D1C3D8; // retail 82D1C3D8
extern void* g_RegistryEntry_82D1C3DC; // retail 82D1C3DC
extern void* g_RegistryEntry_82D1CB68; // retail 82D1CB68
extern void* g_RegistryEntry_82D1CB6C; // retail 82D1CB6C
extern void* g_RegistryEntry_82D1CB70; // retail 82D1CB70

void RegistryEntryInit_829DE260() // retail 829DE260
{
    g_RegistryEntry_82D1C38C = RegistryLookup(g_pRegistry_82D1CB60, "WorldMemory", (void*)RegistryCallback_829DE0B0);
}

void RegistryEntryInit_829DE5F0() // retail 829DE5F0
{
    g_RegistryEntry_82D1C390 = RegistryLookup(g_pRegistry_82D1CB60, "MousePicking", (void*)RegistryCallback_829DE588);
}

void RegistryEntryInit_829DECB8() // retail 829DECB8
{
    g_RegistryEntry_82D1C394 = RegistryLookup(g_pRegistry_82D1CB60, "Islands", (void*)RegistryCallback_829DEC50);
}

void RegistryEntryInit_829DFD30() // retail 829DFD30
{
    g_RegistryEntry_82D1C398 = RegistryLookup(g_pRegistry_82D1CB60, "Tensor", (void*)RegistryCallback_829DFCC8);
}

void RegistryEntryInit_829E0DF8() // retail 829E0DF8
{
    g_RegistryEntry_82D1C39C = RegistryLookup(g_pRegistry_82D1CB60, "SweptTransforms", (void*)RegistryCallback_829E0D90);
}

void RegistryEntryInit_829E1CC0() // retail 829E1CC0
{
    g_RegistryEntry_82D1C3A8 = RegistryLookup(g_pRegistry_82D1CB60, "ConvexRadius", (void*)RegistryCallback_829E1C58);
}

void RegistryEntryInit_829E2BD8() // retail 829E2BD8
{
    g_RegistryEntry_82D1C3B4 = RegistryLookup(g_pRegistry_82D1CB60, "Shapes", (void*)RegistryCallback_829E2B70);
}

void RegistryEntryInit_829E3920() // retail 829E3920
{
    g_RegistryEntry_82D1C3C0 = RegistryLookup(g_pRegistry_82D1CB60, "CentreOfMass", (void*)RegistryCallback_829E38B8);
}

void RegistryEntryInit_829E4278() // retail 829E4278
{
    g_RegistryEntry_82D1C3C8 = RegistryLookup(g_pRegistry_82D1CB60, "Phantoms", (void*)RegistryCallback_829E3EE0);
}

void RegistryEntryInit_829E4EF8() // retail 829E4EF8
{
    g_RegistryEntry_82D1C3D0 = RegistryLookup(g_pRegistry_82D1CB60, "ForcedContactPoints (See Docs For Usage)", (void*)RegistryCallback_829E4E28);
}

void RegistryEntryInit_829E55E8() // retail 829E55E8
{
    g_RegistryEntry_82D1C3D4 = RegistryLookup(g_pRegistry_82D1CB60, "ContactPoints", (void*)RegistryCallback_829E5518);
}

void RegistryEntryInit_829E5E00() // retail 829E5E00
{
    g_RegistryEntry_82D1C3D8 = RegistryLookup(g_pRegistry_82D1CB60, "Constraint", (void*)RegistryCallback_829E5D30);
}

void RegistryEntryInit_829E6100() // retail 829E6100
{
    g_RegistryEntry_82D1C3DC = RegistryLookup(g_pRegistry_82D1CB60, "Broadphase", (void*)RegistryCallback_829E6030);
}

void RegistryEntryInit_829FAFC0() // retail 829FAFC0
{
    g_RegistryEntry_82D1CB68 = RegistryLookup(g_pRegistry_82D1CB60, "ObjectInspection", (void*)RegistryCallback_829FAF58);
}

void RegistryEntryInit_829FC120() // retail 829FC120
{
    g_RegistryEntry_82D1CB6C = RegistryLookup(g_pRegistry_82D1CB60, "Statistics", (void*)RegistryCallback_829FC0B8);
}

void RegistryEntryInit_829FC528() // retail 829FC528
{
    g_RegistryEntry_82D1CB70 = RegistryLookup(g_pRegistry_82D1CB60, "DebugDisplay", (void*)RegistryCallback_829FC468);
}


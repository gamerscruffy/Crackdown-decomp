// Static thread-sync events (cThreadSyncEvent objects at 82BAE0xx.., PROVISIONAL names): the initialiser creates the event
// handle (stored at +4) and registers the destructor with atexit (82AB55D8); the destructor resets the vtable around
// CloseHandle (82742480) as the class destructor chain does. Vtables 8209EE24 (derived) / 8209EE18 (base) keep retail addresses.
typedef void* HANDLE_;
struct sStaticEvent { void* m_pVTable; HANDLE_ m_hEvent; };
extern void* const g_vtblEventDerived[]; // retail 8209EE24
extern void* const g_vtblEventBase[]; // retail 8209EE18
extern HANDLE_ CreateEventW_82743C10(void*, int bManualReset, int bInitial, void*); // retail 82743C10
extern void CloseHandle_82742480(HANDLE_ h); // retail 82742480
extern int AtExit_82AB55D8(void (*pFn)()); // retail 82AB55D8

extern sStaticEvent g_Event_82BAE0C0; // retail 82BAE0C0
extern sStaticEvent g_Event_82BAE0C8; // retail 82BAE0C8
extern sStaticEvent g_Event_82BAE0D0; // retail 82BAE0D0
extern sStaticEvent g_Event_82BAEFA4; // retail 82BAEFA4
extern sStaticEvent g_Event_82BAEFAC; // retail 82BAEFAC
extern sStaticEvent g_Event_835CBC2C; // retail 835CBC2C
extern sStaticEvent g_Event_835CBC20; // retail 835CBC20
extern sStaticEvent g_Event_82C632C4; // retail 82C632C4
extern sStaticEvent g_Event_82C632CC; // retail 82C632CC
extern sStaticEvent g_Event_82C632D4; // retail 82C632D4
extern sStaticEvent g_Event_82CFE524; // retail 82CFE524
extern sStaticEvent g_Event_82CFE52C; // retail 82CFE52C
extern sStaticEvent g_Event_82CFE534; // retail 82CFE534
extern sStaticEvent g_Event_82CFE5B8; // retail 82CFE5B8
extern sStaticEvent g_Event_82CFE5C0; // retail 82CFE5C0

void StaticDtor_Event_82B55EE8() // retail 82B55EE8
{
    g_Event_82BAE0C0.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_82BAE0C0.m_hEvent);
    g_Event_82BAE0C0.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B55F38() // retail 82B55F38
{
    g_Event_82BAE0C8.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_82BAE0C8.m_hEvent);
    g_Event_82BAE0C8.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B55F88() // retail 82B55F88
{
    g_Event_82BAE0D0.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_82BAE0D0.m_hEvent);
    g_Event_82BAE0D0.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B59900() // retail 82B59900
{
    g_Event_82BAEFA4.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_82BAEFA4.m_hEvent);
    g_Event_82BAEFA4.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B59950() // retail 82B59950
{
    g_Event_82BAEFAC.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_82BAEFAC.m_hEvent);
    g_Event_82BAEFAC.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B5B248() // retail 82B5B248
{
    g_Event_835CBC2C.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_835CBC2C.m_hEvent);
    g_Event_835CBC2C.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B5B298() // retail 82B5B298
{
    g_Event_835CBC20.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_835CBC20.m_hEvent);
    g_Event_835CBC20.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B612D0() // retail 82B612D0
{
    g_Event_82C632C4.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_82C632C4.m_hEvent);
    g_Event_82C632C4.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B61320() // retail 82B61320
{
    g_Event_82C632CC.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_82C632CC.m_hEvent);
    g_Event_82C632CC.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B61370() // retail 82B61370
{
    g_Event_82C632D4.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_82C632D4.m_hEvent);
    g_Event_82C632D4.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B64ED8() // retail 82B64ED8
{
    g_Event_82CFE524.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_82CFE524.m_hEvent);
    g_Event_82CFE524.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B64F28() // retail 82B64F28
{
    g_Event_82CFE52C.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_82CFE52C.m_hEvent);
    g_Event_82CFE52C.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B64F78() // retail 82B64F78
{
    g_Event_82CFE534.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_82CFE534.m_hEvent);
    g_Event_82CFE534.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B65048() // retail 82B65048
{
    g_Event_82CFE5B8.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_82CFE5B8.m_hEvent);
    g_Event_82CFE5B8.m_pVTable = (void*)g_vtblEventBase;
}

void StaticDtor_Event_82B65098() // retail 82B65098
{
    g_Event_82CFE5C0.m_pVTable = (void*)g_vtblEventDerived;
    CloseHandle_82742480(g_Event_82CFE5C0.m_hEvent);
    g_Event_82CFE5C0.m_pVTable = (void*)g_vtblEventBase;
}

void StaticInit_Event_82B0FA08() // retail 82B0FA08
{
    g_Event_82BAE0C0.m_hEvent = CreateEventW_82743C10(0, 0, 0, 0);
    AtExit_82AB55D8(StaticDtor_Event_82B55EE8);
}

void StaticInit_Event_82B0FA50() // retail 82B0FA50
{
    g_Event_82BAE0C8.m_hEvent = CreateEventW_82743C10(0, 0, 0, 0);
    AtExit_82AB55D8(StaticDtor_Event_82B55F38);
}

void StaticInit_Event_82B0FA98() // retail 82B0FA98
{
    g_Event_82BAE0D0.m_hEvent = CreateEventW_82743C10(0, 0, 0, 0);
    AtExit_82AB55D8(StaticDtor_Event_82B55F88);
}

void StaticInit_Event_82B192E8() // retail 82B192E8
{
    g_Event_82BAEFA4.m_hEvent = CreateEventW_82743C10(0, 0, 0, 0);
    AtExit_82AB55D8(StaticDtor_Event_82B59900);
}

void StaticInit_Event_82B19330() // retail 82B19330
{
    g_Event_82BAEFAC.m_hEvent = CreateEventW_82743C10(0, 0, 0, 0);
    AtExit_82AB55D8(StaticDtor_Event_82B59950);
}

void StaticInit_Event_82B35598() // retail 82B35598
{
    g_Event_82C632C4.m_hEvent = CreateEventW_82743C10(0, 1, 0, 0);
    AtExit_82AB55D8(StaticDtor_Event_82B612D0);
}

void StaticInit_Event_82B355E0() // retail 82B355E0
{
    g_Event_82C632CC.m_hEvent = CreateEventW_82743C10(0, 1, 0, 0);
    AtExit_82AB55D8(StaticDtor_Event_82B61320);
}

void StaticInit_Event_82B35628() // retail 82B35628
{
    g_Event_82C632D4.m_hEvent = CreateEventW_82743C10(0, 1, 0, 0);
    AtExit_82AB55D8(StaticDtor_Event_82B61370);
}

void StaticInit_Event_82B46240() // retail 82B46240
{
    g_Event_82CFE524.m_hEvent = CreateEventW_82743C10(0, 0, 0, 0);
    AtExit_82AB55D8(StaticDtor_Event_82B64ED8);
}

void StaticInit_Event_82B46288() // retail 82B46288
{
    g_Event_82CFE52C.m_hEvent = CreateEventW_82743C10(0, 0, 0, 0);
    AtExit_82AB55D8(StaticDtor_Event_82B64F28);
}

void StaticInit_Event_82B462D0() // retail 82B462D0
{
    g_Event_82CFE534.m_hEvent = CreateEventW_82743C10(0, 1, 0, 0);
    AtExit_82AB55D8(StaticDtor_Event_82B64F78);
}

void StaticInit_Event_82B463F8() // retail 82B463F8
{
    g_Event_82CFE5B8.m_hEvent = CreateEventW_82743C10(0, 1, 0, 0);
    AtExit_82AB55D8(StaticDtor_Event_82B65048);
}

void StaticInit_Event_82B46440() // retail 82B46440
{
    g_Event_82CFE5C0.m_hEvent = CreateEventW_82743C10(0, 0, 0, 0);
    AtExit_82AB55D8(StaticDtor_Event_82B65098);
}

// Atexit destructors of static objects derived from the base at 8234E560 (PROVISIONAL grouping and names): set the vtable,
// run the own destructor body, then the base destructor. Statics and vtables keep their retail addresses.
struct sStaticDerived { void* m_pVTable; };
extern void BaseDtor_8234E560(sStaticDerived* pThis); // retail 8234E560

extern sStaticDerived g_Static_82BAF1C0; // retail 82BAF1C0
extern void* const g_vtbl_82096EC4[]; // retail 82096EC4
extern void VehicleDamageManager_ReleaseAll_8234F300(char* pPool); // retail 8234F300
extern sStaticDerived g_Static_82BCE5E0; // retail 82BCE5E0
extern void* const g_vtbl_82096FBC[]; // retail 82096FBC
extern void VehicleDamageManager_ReleaseAll_8234F3F8(char* pPool); // retail 8234F3F8
extern sStaticDerived g_Static_82BD3000; // retail 82BD3000
extern void* const g_vtbl_82096FC0[]; // retail 82096FC0
extern void VehicleDamageManager_ReleaseAll_8234F548(char* pPool); // retail 8234F548
extern sStaticDerived g_Static_82BE0C20; // retail 82BE0C20
extern void* const g_vtbl_82096FC4[]; // retail 82096FC4
extern void VehicleDamageManager_ReleaseAll_8234F7A0(char* pPool); // retail 8234F7A0
extern sStaticDerived g_Static_82BE1AC0; // retail 82BE1AC0
extern void* const g_vtbl_82096FC4[]; // retail 82096FC4
extern sStaticDerived g_Static_82BE2960; // retail 82BE2960
extern void* const g_vtbl_82096FC8[]; // retail 82096FC8
extern void VehicleDamageManager_ReleaseAll_8234F900(char* pPool); // retail 8234F900
extern sStaticDerived g_Static_82BE9D00; // retail 82BE9D00
extern void* const g_vtbl_82096FCC[]; // retail 82096FCC
extern void VehicleDamageManager_ReleaseAll_8234FB40(char* pPool); // retail 8234FB40
extern sStaticDerived g_Static_82BEA620; // retail 82BEA620
extern void* const g_vtbl_82096FD0[]; // retail 82096FD0
extern void VehicleDamageManager_ReleaseAll_8234FD48(char* pPool); // retail 8234FD48
extern sStaticDerived g_Static_82BEF640; // retail 82BEF640
extern void* const g_vtbl_82096FD4[]; // retail 82096FD4
extern void VehicleDamageManager_ReleaseAll_82350028(char* pPool); // retail 82350028
extern sStaticDerived g_Static_82BF3660; // retail 82BF3660
extern void* const g_vtbl_82096FD8[]; // retail 82096FD8
extern void VehicleDamageManager_ReleaseAll_82350290(char* pPool); // retail 82350290
extern sStaticDerived g_Static_82C03680; // retail 82C03680
extern void* const g_vtbl_82096FDC[]; // retail 82096FDC
extern void VehicleDamageManager_ReleaseAll_823504F8(char* pPool); // retail 823504F8
extern sStaticDerived g_Static_82C640B0; // retail 82C640B0
extern void* const g_vtbl_820D95A0[]; // retail 820D95A0
extern void BodyDtor_825FA170(sStaticDerived* pThis); // retail 825FA170
extern sStaticDerived g_Static_82C70C40; // retail 82C70C40
extern void* const g_vtbl_820D95B4[]; // retail 820D95B4
extern void BodyDtor_825FA970(sStaticDerived* pThis); // retail 825FA970
extern sStaticDerived g_Static_82CF7870; // retail 82CF7870
extern void* const g_vtbl_820DAC6C[]; // retail 820DAC6C
extern void BodyDtor_825FAC98(sStaticDerived* pThis); // retail 825FAC98
extern sStaticDerived g_Static_82CFA290; // retail 82CFA290
extern void* const g_vtbl_820DAC70[]; // retail 820DAC70
extern void BodyDtor_825FADE8(sStaticDerived* pThis); // retail 825FADE8

void StaticDtor_Derived_82B5A1F8() // retail 82B5A1F8
{
    g_Static_82BAF1C0.m_pVTable = (void*)g_vtbl_82096EC4;
    VehicleDamageManager_ReleaseAll_8234F300(reinterpret_cast<char*>(&g_Static_82BAF1C0));
    BaseDtor_8234E560(&g_Static_82BAF1C0);
}

void StaticDtor_Derived_82B5A2B8() // retail 82B5A2B8
{
    g_Static_82BCE5E0.m_pVTable = (void*)g_vtbl_82096FBC;
    VehicleDamageManager_ReleaseAll_8234F3F8(reinterpret_cast<char*>(&g_Static_82BCE5E0));
    BaseDtor_8234E560(&g_Static_82BCE5E0);
}

void StaticDtor_Derived_82B5A300() // retail 82B5A300
{
    g_Static_82BD3000.m_pVTable = (void*)g_vtbl_82096FC0;
    VehicleDamageManager_ReleaseAll_8234F548(reinterpret_cast<char*>(&g_Static_82BD3000));
    BaseDtor_8234E560(&g_Static_82BD3000);
}

void StaticDtor_Derived_82B5A348() // retail 82B5A348
{
    g_Static_82BE0C20.m_pVTable = (void*)g_vtbl_82096FC4;
    VehicleDamageManager_ReleaseAll_8234F7A0(reinterpret_cast<char*>(&g_Static_82BE0C20));
    BaseDtor_8234E560(&g_Static_82BE0C20);
}

void StaticDtor_Derived_82B5A390() // retail 82B5A390
{
    g_Static_82BE1AC0.m_pVTable = (void*)g_vtbl_82096FC4;
    VehicleDamageManager_ReleaseAll_8234F7A0(reinterpret_cast<char*>(&g_Static_82BE1AC0));
    BaseDtor_8234E560(&g_Static_82BE1AC0);
}

void StaticDtor_Derived_82B5A3D8() // retail 82B5A3D8
{
    g_Static_82BE2960.m_pVTable = (void*)g_vtbl_82096FC8;
    VehicleDamageManager_ReleaseAll_8234F900(reinterpret_cast<char*>(&g_Static_82BE2960));
    BaseDtor_8234E560(&g_Static_82BE2960);
}

void StaticDtor_Derived_82B5A420() // retail 82B5A420
{
    g_Static_82BE9D00.m_pVTable = (void*)g_vtbl_82096FCC;
    VehicleDamageManager_ReleaseAll_8234FB40(reinterpret_cast<char*>(&g_Static_82BE9D00));
    BaseDtor_8234E560(&g_Static_82BE9D00);
}

void StaticDtor_Derived_82B5A468() // retail 82B5A468
{
    g_Static_82BEA620.m_pVTable = (void*)g_vtbl_82096FD0;
    VehicleDamageManager_ReleaseAll_8234FD48(reinterpret_cast<char*>(&g_Static_82BEA620));
    BaseDtor_8234E560(&g_Static_82BEA620);
}

void StaticDtor_Derived_82B5A4B0() // retail 82B5A4B0
{
    g_Static_82BEF640.m_pVTable = (void*)g_vtbl_82096FD4;
    VehicleDamageManager_ReleaseAll_82350028(reinterpret_cast<char*>(&g_Static_82BEF640));
    BaseDtor_8234E560(&g_Static_82BEF640);
}

void StaticDtor_Derived_82B5A4F8() // retail 82B5A4F8
{
    g_Static_82BF3660.m_pVTable = (void*)g_vtbl_82096FD8;
    VehicleDamageManager_ReleaseAll_82350290(reinterpret_cast<char*>(&g_Static_82BF3660));
    BaseDtor_8234E560(&g_Static_82BF3660);
}

void StaticDtor_Derived_82B5A558() // retail 82B5A558
{
    g_Static_82C03680.m_pVTable = (void*)g_vtbl_82096FDC;
    VehicleDamageManager_ReleaseAll_823504F8(reinterpret_cast<char*>(&g_Static_82C03680));
    BaseDtor_8234E560(&g_Static_82C03680);
}

void StaticDtor_Derived_82B638D8() // retail 82B638D8
{
    g_Static_82C640B0.m_pVTable = (void*)g_vtbl_820D95A0;
    BodyDtor_825FA170(&g_Static_82C640B0);
    BaseDtor_8234E560(&g_Static_82C640B0);
}

void StaticDtor_Derived_82B63960() // retail 82B63960
{
    g_Static_82C70C40.m_pVTable = (void*)g_vtbl_820D95B4;
    BodyDtor_825FA970(&g_Static_82C70C40);
    BaseDtor_8234E560(&g_Static_82C70C40);
}

void StaticDtor_Derived_82B63AC0() // retail 82B63AC0
{
    g_Static_82CF7870.m_pVTable = (void*)g_vtbl_820DAC6C;
    BodyDtor_825FAC98(&g_Static_82CF7870);
    BaseDtor_8234E560(&g_Static_82CF7870);
}

void StaticDtor_Derived_82B63B08() // retail 82B63B08
{
    g_Static_82CFA290.m_pVTable = (void*)g_vtbl_820DAC70;
    BodyDtor_825FADE8(&g_Static_82CFA290);
    BaseDtor_8234E560(&g_Static_82CFA290);
}

// Per-TU static objects derived from a base with an out-of-line constructor: construct, install the derived vtable, register
// the destructor thunk with atexit (retail 82AFC3C0 family; PROVISIONAL names).
extern "C" int atexit(void (__cdecl*)(void));
struct sStaticObj { void* vtbl; };

extern sStaticObj g_StaticObj_82DEC6C4; // retail 82DEC6C4
extern sStaticObj g_StaticObj_82DEC6C8; // retail 82DEC6C8
extern sStaticObj g_StaticObj_82DEC6CC; // retail 82DEC6CC
extern sStaticObj g_StaticObj_82DEC6E8; // retail 82DEC6E8
extern sStaticObj g_StaticObj_82DEC6EC; // retail 82DEC6EC
extern sStaticObj g_StaticObj_82DEC6F0; // retail 82DEC6F0
extern sStaticObj g_StaticObj_82DEC6F4; // retail 82DEC6F4
extern sStaticObj g_StaticObj_82DEC6F8; // retail 82DEC6F8
extern sStaticObj g_StaticObj_82DEE414; // retail 82DEE414
extern sStaticObj g_StaticObj_82DF02AC; // retail 82DF02AC
extern sStaticObj g_StaticObj_82DF204C; // retail 82DF204C
extern sStaticObj g_StaticObj_82DF2070; // retail 82DF2070
extern sStaticObj g_StaticObj_82DF2074; // retail 82DF2074
extern sStaticObj g_StaticObj_82DF58A0; // retail 82DF58A0
extern sStaticObj g_StaticObj_82DF58C8; // retail 82DF58C8
extern sStaticObj g_StaticObj_82DF62D0; // retail 82DF62D0
extern sStaticObj g_StaticObj_82DF62D4; // retail 82DF62D4
extern sStaticObj g_StaticObj_82DF62D8; // retail 82DF62D8
extern sStaticObj g_StaticObj_82DF62DC; // retail 82DF62DC
extern sStaticObj g_StaticObj_82DFB47C; // retail 82DFB47C
extern sStaticObj g_StaticObj_82DFB480; // retail 82DFB480
extern sStaticObj g_StaticObj_82E057E4; // retail 82E057E4
extern sStaticObj g_StaticObj_82E057E8; // retail 82E057E8
extern sStaticObj g_StaticObj_82E0732C; // retail 82E0732C
extern sStaticObj g_StaticObj_82E07330; // retail 82E07330
extern sStaticObj g_StaticObj_82E07348; // retail 82E07348
extern sStaticObj g_StaticObj_82E4C0D4; // retail 82E4C0D4
extern sStaticObj g_StaticObj_82E4E8F4; // retail 82E4E8F4
extern sStaticObj g_StaticObj_82E4E8F8; // retail 82E4E8F8
extern sStaticObj g_StaticObj_82E523EC; // retail 82E523EC
extern sStaticObj g_StaticObj_82E523F8; // retail 82E523F8
extern sStaticObj g_StaticObj_82E52534; // retail 82E52534
extern sStaticObj g_StaticObj_830747D0; // retail 830747D0
extern sStaticObj g_StaticObj_830811F8; // retail 830811F8
extern sStaticObj g_StaticObj_830811FC; // retail 830811FC
extern sStaticObj g_StaticObj_830A33B4; // retail 830A33B4
extern sStaticObj g_StaticObj_831A2A90; // retail 831A2A90
extern sStaticObj g_StaticObj_831A2AAC; // retail 831A2AAC
extern void StaticBaseCtor_82564DB0(void* pObj); // retail 82564DB0
extern void StaticDtorThunk_82B52FE8(); // retail 82B52FE8
extern void StaticDtorThunk_82B53000(); // retail 82B53000
extern void StaticDtorThunk_82B53018(); // retail 82B53018
extern void StaticDtorThunk_82B53068(); // retail 82B53068
extern void StaticDtorThunk_82B53080(); // retail 82B53080
extern void StaticDtorThunk_82B53098(); // retail 82B53098
extern void StaticDtorThunk_82B530B0(); // retail 82B530B0
extern void StaticDtorThunk_82B530C8(); // retail 82B530C8
extern void StaticDtorThunk_82B53410(); // retail 82B53410
extern void StaticDtorThunk_82B537C8(); // retail 82B537C8
extern void StaticDtorThunk_82B53A08(); // retail 82B53A08
extern void StaticDtorThunk_82B53A20(); // retail 82B53A20
extern void StaticDtorThunk_82B53A38(); // retail 82B53A38
extern void StaticDtorThunk_82B53F90(); // retail 82B53F90
extern void StaticDtorThunk_82B540A8(); // retail 82B540A8
extern void StaticDtorThunk_82B54450(); // retail 82B54450
extern void StaticDtorThunk_82B54528(); // retail 82B54528
extern void StaticDtorThunk_82B54540(); // retail 82B54540
extern void StaticDtorThunk_82B54558(); // retail 82B54558
extern void StaticDtorThunk_82B54B20(); // retail 82B54B20
extern void StaticDtorThunk_82B54B38(); // retail 82B54B38
extern void StaticDtorThunk_82B55718(); // retail 82B55718
extern void StaticDtorThunk_82B55730(); // retail 82B55730
extern void StaticDtorThunk_82B55940(); // retail 82B55940
extern void StaticDtorThunk_82B55968(); // retail 82B55968
extern void StaticDtorThunk_82B559C0(); // retail 82B559C0
extern void StaticDtorThunk_82B566A0(); // retail 82B566A0
extern void StaticDtorThunk_82B56860(); // retail 82B56860
extern void StaticDtorThunk_82B56878(); // retail 82B56878
extern void StaticDtorThunk_82B56EC0(); // retail 82B56EC0
extern void StaticDtorThunk_82B56F00(); // retail 82B56F00
extern void StaticDtorThunk_82B56F58(); // retail 82B56F58
extern void StaticDtorThunk_82B5BB28(); // retail 82B5BB28
extern void StaticDtorThunk_82B5C620(); // retail 82B5C620
extern void StaticDtorThunk_82B5C638(); // retail 82B5C638
extern void StaticDtorThunk_82B5ED68(); // retail 82B5ED68
extern void StaticDtorThunk_82B64C20(); // retail 82B64C20
extern void StaticDtorThunk_82B64C68(); // retail 82B64C68
extern void* g_StaticVtbl_8207C08C[]; // retail 8207C08C
extern void* g_StaticVtbl_8207C098[]; // retail 8207C098
extern void* g_StaticVtbl_8207C0A4[]; // retail 8207C0A4
extern void* g_StaticVtbl_8207C0B0[]; // retail 8207C0B0
extern void* g_StaticVtbl_8207C0BC[]; // retail 8207C0BC
extern void* g_StaticVtbl_8207C118[]; // retail 8207C118
extern void* g_StaticVtbl_8207C124[]; // retail 8207C124
extern void* g_StaticVtbl_8207C130[]; // retail 8207C130
extern void* g_StaticVtbl_8207C8A0[]; // retail 8207C8A0
extern void* g_StaticVtbl_8207E598[]; // retail 8207E598
extern void* g_StaticVtbl_8207EBE8[]; // retail 8207EBE8
extern void* g_StaticVtbl_8207EBF4[]; // retail 8207EBF4
extern void* g_StaticVtbl_8207EC90[]; // retail 8207EC90
extern void* g_StaticVtbl_82080CC4[]; // retail 82080CC4
extern void* g_StaticVtbl_82080CF0[]; // retail 82080CF0
extern void* g_StaticVtbl_82080D54[]; // retail 82080D54
extern void* g_StaticVtbl_82080DC4[]; // retail 82080DC4
extern void* g_StaticVtbl_82080DD0[]; // retail 82080DD0
extern void* g_StaticVtbl_82080DDC[]; // retail 82080DDC
extern void* g_StaticVtbl_82081CCC[]; // retail 82081CCC
extern void* g_StaticVtbl_82081CD8[]; // retail 82081CD8
extern void* g_StaticVtbl_82082EEC[]; // retail 82082EEC
extern void* g_StaticVtbl_82082F00[]; // retail 82082F00
extern void* g_StaticVtbl_820840F0[]; // retail 820840F0
extern void* g_StaticVtbl_82084160[]; // retail 82084160
extern void* g_StaticVtbl_8208417C[]; // retail 8208417C
extern void* g_StaticVtbl_82087DC0[]; // retail 82087DC0
extern void* g_StaticVtbl_820880E4[]; // retail 820880E4
extern void* g_StaticVtbl_820880F0[]; // retail 820880F0
extern void* g_StaticVtbl_8208A6D4[]; // retail 8208A6D4
extern void* g_StaticVtbl_8208B234[]; // retail 8208B234
extern void* g_StaticVtbl_8208B274[]; // retail 8208B274
extern void* g_StaticVtbl_820A1A98[]; // retail 820A1A98
extern void* g_StaticVtbl_820A51AC[]; // retail 820A51AC
extern void* g_StaticVtbl_820A51B8[]; // retail 820A51B8
extern void* g_StaticVtbl_820BC67C[]; // retail 820BC67C
extern void* g_StaticVtbl_820E7FBC[]; // retail 820E7FBC
extern void* g_StaticVtbl_820E80B4[]; // retail 820E80B4

void StaticInit_DerivedObject_82AFC3C0() // retail 82AFC3C0
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DEC6C4);
    g_StaticObj_82DEC6C4.vtbl = g_StaticVtbl_8207C118;
    atexit(StaticDtorThunk_82B52FE8);
}

void StaticInit_DerivedObject_82AFC410() // retail 82AFC410
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DEC6C8);
    g_StaticObj_82DEC6C8.vtbl = g_StaticVtbl_8207C124;
    atexit(StaticDtorThunk_82B53000);
}

void StaticInit_DerivedObject_82AFC460() // retail 82AFC460
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DEC6CC);
    g_StaticObj_82DEC6CC.vtbl = g_StaticVtbl_8207C130;
    atexit(StaticDtorThunk_82B53018);
}

void StaticInit_DerivedObject_82AFC6C8() // retail 82AFC6C8
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DEC6E8);
    g_StaticObj_82DEC6E8.vtbl = g_StaticVtbl_8207C08C;
    atexit(StaticDtorThunk_82B53068);
}

void StaticInit_DerivedObject_82AFC718() // retail 82AFC718
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DEC6EC);
    g_StaticObj_82DEC6EC.vtbl = g_StaticVtbl_8207C098;
    atexit(StaticDtorThunk_82B53080);
}

void StaticInit_DerivedObject_82AFC768() // retail 82AFC768
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DEC6F0);
    g_StaticObj_82DEC6F0.vtbl = g_StaticVtbl_8207C0A4;
    atexit(StaticDtorThunk_82B53098);
}

void StaticInit_DerivedObject_82AFC7B8() // retail 82AFC7B8
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DEC6F4);
    g_StaticObj_82DEC6F4.vtbl = g_StaticVtbl_8207C0BC;
    atexit(StaticDtorThunk_82B530B0);
}

void StaticInit_DerivedObject_82AFC808() // retail 82AFC808
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DEC6F8);
    g_StaticObj_82DEC6F8.vtbl = g_StaticVtbl_8207C0B0;
    atexit(StaticDtorThunk_82B530C8);
}

void StaticInit_DerivedObject_82AFE068() // retail 82AFE068
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DEE414);
    g_StaticObj_82DEE414.vtbl = g_StaticVtbl_8207C8A0;
    atexit(StaticDtorThunk_82B53410);
}

void StaticInit_DerivedObject_82AFFC48() // retail 82AFFC48
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DF02AC);
    g_StaticObj_82DF02AC.vtbl = g_StaticVtbl_8207E598;
    atexit(StaticDtorThunk_82B537C8);
}

void StaticInit_DerivedObject_82B00740() // retail 82B00740
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DF204C);
    g_StaticObj_82DF204C.vtbl = g_StaticVtbl_8207EBF4;
    atexit(StaticDtorThunk_82B53A08);
}

void StaticInit_DerivedObject_82B007C8() // retail 82B007C8
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DF2070);
    g_StaticObj_82DF2070.vtbl = g_StaticVtbl_8207EBE8;
    atexit(StaticDtorThunk_82B53A20);
}

void StaticInit_DerivedObject_82B00818() // retail 82B00818
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DF2074);
    g_StaticObj_82DF2074.vtbl = g_StaticVtbl_8207EC90;
    atexit(StaticDtorThunk_82B53A38);
}

void StaticInit_DerivedObject_82B01CA0() // retail 82B01CA0
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DF58A0);
    g_StaticObj_82DF58A0.vtbl = g_StaticVtbl_82080CC4;
    atexit(StaticDtorThunk_82B53F90);
}

void StaticInit_DerivedObject_82B03208() // retail 82B03208
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DF58C8);
    g_StaticObj_82DF58C8.vtbl = g_StaticVtbl_82080CF0;
    atexit(StaticDtorThunk_82B540A8);
}

void StaticInit_DerivedObject_82B05948() // retail 82B05948
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DF62D0);
    g_StaticObj_82DF62D0.vtbl = g_StaticVtbl_82080D54;
    atexit(StaticDtorThunk_82B54450);
}

void StaticInit_DerivedObject_82B06358() // retail 82B06358
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DF62D4);
    g_StaticObj_82DF62D4.vtbl = g_StaticVtbl_82080DC4;
    atexit(StaticDtorThunk_82B54528);
}

void StaticInit_DerivedObject_82B063A8() // retail 82B063A8
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DF62D8);
    g_StaticObj_82DF62D8.vtbl = g_StaticVtbl_82080DD0;
    atexit(StaticDtorThunk_82B54540);
}

void StaticInit_DerivedObject_82B063F8() // retail 82B063F8
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DF62DC);
    g_StaticObj_82DF62DC.vtbl = g_StaticVtbl_82080DDC;
    atexit(StaticDtorThunk_82B54558);
}

void StaticInit_DerivedObject_82B08458() // retail 82B08458
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DFB47C);
    g_StaticObj_82DFB47C.vtbl = g_StaticVtbl_82081CCC;
    atexit(StaticDtorThunk_82B54B20);
}

void StaticInit_DerivedObject_82B084A8() // retail 82B084A8
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82DFB480);
    g_StaticObj_82DFB480.vtbl = g_StaticVtbl_82081CD8;
    atexit(StaticDtorThunk_82B54B38);
}

void StaticInit_DerivedObject_82B0CD58() // retail 82B0CD58
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82E057E4);
    g_StaticObj_82E057E4.vtbl = g_StaticVtbl_82082EEC;
    atexit(StaticDtorThunk_82B55718);
}

void StaticInit_DerivedObject_82B0CDA8() // retail 82B0CDA8
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82E057E8);
    g_StaticObj_82E057E8.vtbl = g_StaticVtbl_82082F00;
    atexit(StaticDtorThunk_82B55730);
}

void StaticInit_DerivedObject_82B0DA20() // retail 82B0DA20
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82E0732C);
    g_StaticObj_82E0732C.vtbl = g_StaticVtbl_820840F0;
    atexit(StaticDtorThunk_82B55940);
}

void StaticInit_DerivedObject_82B0DB40() // retail 82B0DB40
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82E07330);
    g_StaticObj_82E07330.vtbl = g_StaticVtbl_82084160;
    atexit(StaticDtorThunk_82B55968);
}

void StaticInit_DerivedObject_82B0E090() // retail 82B0E090
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82E07348);
    g_StaticObj_82E07348.vtbl = g_StaticVtbl_8208417C;
    atexit(StaticDtorThunk_82B559C0);
}

void StaticInit_DerivedObject_82B10D10() // retail 82B10D10
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82E4C0D4);
    g_StaticObj_82E4C0D4.vtbl = g_StaticVtbl_82087DC0;
    atexit(StaticDtorThunk_82B566A0);
}

void StaticInit_DerivedObject_82B11F88() // retail 82B11F88
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82E4E8F4);
    g_StaticObj_82E4E8F4.vtbl = g_StaticVtbl_820880E4;
    atexit(StaticDtorThunk_82B56860);
}

void StaticInit_DerivedObject_82B11FD8() // retail 82B11FD8
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82E4E8F8);
    g_StaticObj_82E4E8F8.vtbl = g_StaticVtbl_820880F0;
    atexit(StaticDtorThunk_82B56878);
}

void StaticInit_DerivedObject_82B13C78() // retail 82B13C78
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82E523EC);
    g_StaticObj_82E523EC.vtbl = g_StaticVtbl_8208A6D4;
    atexit(StaticDtorThunk_82B56EC0);
}

void StaticInit_DerivedObject_82B13ED0() // retail 82B13ED0
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82E523F8);
    g_StaticObj_82E523F8.vtbl = g_StaticVtbl_8208B234;
    atexit(StaticDtorThunk_82B56F00);
}

void StaticInit_DerivedObject_82B14250() // retail 82B14250
{
    StaticBaseCtor_82564DB0(&g_StaticObj_82E52534);
    g_StaticObj_82E52534.vtbl = g_StaticVtbl_8208B274;
    atexit(StaticDtorThunk_82B56F58);
}

void StaticInit_DerivedObject_82B21978() // retail 82B21978
{
    StaticBaseCtor_82564DB0(&g_StaticObj_830747D0);
    g_StaticObj_830747D0.vtbl = g_StaticVtbl_820A1A98;
    atexit(StaticDtorThunk_82B5BB28);
}

void StaticInit_DerivedObject_82B24498() // retail 82B24498
{
    StaticBaseCtor_82564DB0(&g_StaticObj_830811F8);
    g_StaticObj_830811F8.vtbl = g_StaticVtbl_820A51AC;
    atexit(StaticDtorThunk_82B5C620);
}

void StaticInit_DerivedObject_82B244E8() // retail 82B244E8
{
    StaticBaseCtor_82564DB0(&g_StaticObj_830811FC);
    g_StaticObj_830811FC.vtbl = g_StaticVtbl_820A51B8;
    atexit(StaticDtorThunk_82B5C638);
}

void StaticInit_DerivedObject_82B2D9D8() // retail 82B2D9D8
{
    StaticBaseCtor_82564DB0(&g_StaticObj_830A33B4);
    g_StaticObj_830A33B4.vtbl = g_StaticVtbl_820BC67C;
    atexit(StaticDtorThunk_82B5ED68);
}

void StaticInit_DerivedObject_82B44EC0() // retail 82B44EC0
{
    StaticBaseCtor_82564DB0(&g_StaticObj_831A2A90);
    g_StaticObj_831A2A90.vtbl = g_StaticVtbl_820E80B4;
    atexit(StaticDtorThunk_82B64C20);
}

void StaticInit_DerivedObject_82B453C8() // retail 82B453C8
{
    StaticBaseCtor_82564DB0(&g_StaticObj_831A2AAC);
    g_StaticObj_831A2AAC.vtbl = g_StaticVtbl_820E7FBC;
    atexit(StaticDtorThunk_82B64C68);
}

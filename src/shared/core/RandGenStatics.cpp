// Per-TU header-static cRandGen instances (characterconsts.h gRandGen) whose owning TU has no src file yet.
// Each object is constructed inline (Create/Register) and its destructor thunk is registered with atexit.
// PROVISIONAL names; objects and thunks keep their retail addresses.
#include "fundamental/cRandGen.h"
extern "C" int atexit(void (__cdecl*)(void));
// Inline cRandGen() minus the zero stores: a static object is already zero (BSS), so the compiler drops them.
static inline void RegisterRandGen(cRandGen* p)
{
    if (g_pRandManager == 0)
        cRandManager::Create();
    g_pRandManager->Register(p);
}

extern char g_RandGen_82DE8878[]; // retail 82DE8878
void StaticDtorThunk_82B52530() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82DE8878)); } // retail 82B52530
extern char g_RandGen_82DE8920[]; // retail 82DE8920
void StaticDtorThunk_82B525A8() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82DE8920)); } // retail 82B525A8
extern char g_RandGen_82DEE778[]; // retail 82DEE778
void StaticDtorThunk_82B53630() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82DEE778)); } // retail 82B53630
extern char g_RandGen_82DF04F0[]; // retail 82DF04F0
void StaticDtorThunk_82B53840() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82DF04F0)); } // retail 82B53840
extern char g_RandGen_82DF0510[]; // retail 82DF0510
void StaticDtorThunk_82B53858() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82DF0510)); } // retail 82B53858
extern char g_RandGen_82DF3D94[]; // retail 82DF3D94
void StaticDtorThunk_82B53E10() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82DF3D94)); } // retail 82B53E10
extern char g_RandGen_82DF62EC[]; // retail 82DF62EC
void StaticDtorThunk_82B54640() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82DF62EC)); } // retail 82B54640
extern char g_RandGen_82DFB4AC[]; // retail 82DFB4AC
void StaticDtorThunk_82B54D18() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82DFB4AC)); } // retail 82B54D18
extern char g_RandGen_82E32910[]; // retail 82E32910
void StaticDtorThunk_82B55C38() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82E32910)); } // retail 82B55C38
extern char g_RandGen_82E34428[]; // retail 82E34428
void StaticDtorThunk_82B55DD0() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82E34428)); } // retail 82B55DD0
extern char g_RandGen_82E506BC[]; // retail 82E506BC
void StaticDtorThunk_82B56AD8() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82E506BC)); } // retail 82B56AD8
extern char g_RandGen_82E545E8[]; // retail 82E545E8
void StaticDtorThunk_82B57640() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82E545E8)); } // retail 82B57640
extern char g_RandGen_82E56114[]; // retail 82E56114
void StaticDtorThunk_82B577D8() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82E56114)); } // retail 82B577D8
extern char g_RandGen_82E56140[]; // retail 82E56140
void StaticDtorThunk_82B577F0() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82E56140)); } // retail 82B577F0
extern char g_RandGen_82E57C70[]; // retail 82E57C70
void StaticDtorThunk_82B57990() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82E57C70)); } // retail 82B57990
extern char g_RandGen_82E57C98[]; // retail 82E57C98
void StaticDtorThunk_82B579A8() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82E57C98)); } // retail 82B579A8
extern char g_RandGen_82E597C4[]; // retail 82E597C4
void StaticDtorThunk_82B57B40() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82E597C4)); } // retail 82B57B40
extern char g_RandGen_82E5B3D0[]; // retail 82E5B3D0
void StaticDtorThunk_82B57DB0() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82E5B3D0)); } // retail 82B57DB0
extern char g_RandGen_82E61CF8[]; // retail 82E61CF8
void StaticDtorThunk_82B59898() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82E61CF8)); } // retail 82B59898
extern char g_RandGen_8305DF4C[]; // retail 8305DF4C
void StaticDtorThunk_82B59A30() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_8305DF4C)); } // retail 82B59A30
extern char g_RandGen_8305FA60[]; // retail 8305FA60
void StaticDtorThunk_82B59BB0() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_8305FA60)); } // retail 82B59BB0
extern char g_RandGen_8306158C[]; // retail 8306158C
void StaticDtorThunk_82B59D48() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_8306158C)); } // retail 82B59D48
extern char g_RandGen_83064BB0[]; // retail 83064BB0
void StaticDtorThunk_82B5A048() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_83064BB0)); } // retail 82B5A048
extern char g_RandGen_83064BE4[]; // retail 83064BE4
void StaticDtorThunk_82B5A1E0() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_83064BE4)); } // retail 82B5A1E0
extern char g_RandGen_8306678C[]; // retail 8306678C
void StaticDtorThunk_82B5A5B0() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_8306678C)); } // retail 82B5A5B0
extern char g_RandGen_8306BCA0[]; // retail 8306BCA0
void StaticDtorThunk_82B5AD50() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_8306BCA0)); } // retail 82B5AD50
extern char g_RandGen_8306D7D8[]; // retail 8306D7D8
void StaticDtorThunk_82B5AF08() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_8306D7D8)); } // retail 82B5AF08
extern char g_RandGen_83071120[]; // retail 83071120
void StaticDtorThunk_82B5B700() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_83071120)); } // retail 82B5B700
extern char g_RandGen_830762E8[]; // retail 830762E8
void StaticDtorThunk_82B5BCA8() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_830762E8)); } // retail 82B5BCA8
extern char g_RandGen_8307DB28[]; // retail 8307DB28
void StaticDtorThunk_82B5C260() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_8307DB28)); } // retail 82B5C260
extern char g_RandGen_83081220[]; // retail 83081220
void StaticDtorThunk_82B5C668() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_83081220)); } // retail 82B5C668
extern char g_RandGen_83083B48[]; // retail 83083B48
void StaticDtorThunk_82B5C9C8() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_83083B48)); } // retail 82B5C9C8
extern char g_RandGen_83085690[]; // retail 83085690
void StaticDtorThunk_82B5CC30() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_83085690)); } // retail 82B5CC30
extern char g_RandGen_830871A0[]; // retail 830871A0
void StaticDtorThunk_82B5CDB0() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_830871A0)); } // retail 82B5CDB0
extern char g_RandGen_8308A808[]; // retail 8308A808
void StaticDtorThunk_82B5D108() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_8308A808)); } // retail 82B5D108
extern char g_RandGen_8308C354[]; // retail 8308C354
void StaticDtorThunk_82B5D2B8() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_8308C354)); } // retail 82B5D2B8
extern char g_RandGen_8308FA18[]; // retail 8308FA18
void StaticDtorThunk_82B5D628() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_8308FA18)); } // retail 82B5D628
extern char g_RandGen_83091528[]; // retail 83091528
void StaticDtorThunk_82B5D7A8() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_83091528)); } // retail 82B5D7A8
extern char g_RandGen_830A1868[]; // retail 830A1868
void StaticDtorThunk_82B5EB90() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_830A1868)); } // retail 82B5EB90
extern char g_RandGen_830A5C10[]; // retail 830A5C10
void StaticDtorThunk_82B5FC38() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_830A5C10)); } // retail 82B5FC38
extern char g_RandGen_830B3930[]; // retail 830B3930
void StaticDtorThunk_82B60EE8() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_830B3930)); } // retail 82B60EE8
extern char g_RandGen_830B8C20[]; // retail 830B8C20
void StaticDtorThunk_82B61618() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_830B8C20)); } // retail 82B61618
extern char g_RandGen_830BC3E8[]; // retail 830BC3E8
void StaticDtorThunk_82B61978() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_830BC3E8)); } // retail 82B61978
extern char g_RandGen_830C3C70[]; // retail 830C3C70
void StaticDtorThunk_82B62590() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_830C3C70)); } // retail 82B62590
extern char g_RandGen_830C75EC[]; // retail 830C75EC
void StaticDtorThunk_82B628D8() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_830C75EC)); } // retail 82B628D8
extern char g_RandGen_830CCAB4[]; // retail 830CCAB4
void StaticDtorThunk_82B63150() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_830CCAB4)); } // retail 82B63150
extern char g_RandGen_82CFDF48[]; // retail 82CFDF48
void StaticDtorThunk_82B64098() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_82CFDF48)); } // retail 82B64098
extern char g_RandGen_831984B0[]; // retail 831984B0
void StaticDtorThunk_82B640C0() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_831984B0)); } // retail 82B640C0
extern char g_RandGen_8319D70C[]; // retail 8319D70C
void StaticDtorThunk_82B64688() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_8319D70C)); } // retail 82B64688
extern char g_RandGen_831A2B24[]; // retail 831A2B24
void StaticDtorThunk_82B64D18() { g_pRandManager->Unregister(reinterpret_cast<cRandGen*>(g_RandGen_831A2B24)); } // retail 82B64D18

void StaticInit_RandGen_82AF9DD8() // retail 82AF9DD8
{
    RegisterRandGen((cRandGen*)g_RandGen_82DE8878);
    atexit(StaticDtorThunk_82B52530);
}

void StaticInit_RandGen_82AF9FE8() // retail 82AF9FE8
{
    RegisterRandGen((cRandGen*)g_RandGen_82DE8920);
    atexit(StaticDtorThunk_82B525A8);
}

void StaticInit_RandGen_82AFF680() // retail 82AFF680
{
    RegisterRandGen((cRandGen*)g_RandGen_82DEE778);
    atexit(StaticDtorThunk_82B53630);
}

void StaticInit_RandGen_82B00078() // retail 82B00078
{
    RegisterRandGen((cRandGen*)g_RandGen_82DF04F0);
    atexit(StaticDtorThunk_82B53840);
}

void StaticInit_RandGen_82B00130() // retail 82B00130
{
    RegisterRandGen((cRandGen*)g_RandGen_82DF0510);
    atexit(StaticDtorThunk_82B53858);
}

void StaticInit_RandGen_82B01788() // retail 82B01788
{
    RegisterRandGen((cRandGen*)g_RandGen_82DF3D94);
    atexit(StaticDtorThunk_82B53E10);
}

void StaticInit_RandGen_82B07170() // retail 82B07170
{
    RegisterRandGen((cRandGen*)g_RandGen_82DF62EC);
    atexit(StaticDtorThunk_82B54640);
}

void StaticInit_RandGen_82B0A290() // retail 82B0A290
{
    RegisterRandGen((cRandGen*)g_RandGen_82DFB4AC);
    atexit(StaticDtorThunk_82B54D18);
}

void StaticInit_RandGen_82B0F108() // retail 82B0F108
{
    RegisterRandGen((cRandGen*)g_RandGen_82E32910);
    atexit(StaticDtorThunk_82B55C38);
}

void StaticInit_RandGen_82B0F660() // retail 82B0F660
{
    RegisterRandGen((cRandGen*)g_RandGen_82E34428);
    atexit(StaticDtorThunk_82B55DD0);
}

void StaticInit_RandGen_82B13238() // retail 82B13238
{
    RegisterRandGen((cRandGen*)g_RandGen_82E506BC);
    atexit(StaticDtorThunk_82B56AD8);
}

void StaticInit_RandGen_82B15A40() // retail 82B15A40
{
    RegisterRandGen((cRandGen*)g_RandGen_82E545E8);
    atexit(StaticDtorThunk_82B57640);
}

void StaticInit_RandGen_82B15FC8() // retail 82B15FC8
{
    RegisterRandGen((cRandGen*)g_RandGen_82E56114);
    atexit(StaticDtorThunk_82B577D8);
}

void StaticInit_RandGen_82B16080() // retail 82B16080
{
    RegisterRandGen((cRandGen*)g_RandGen_82E56140);
    atexit(StaticDtorThunk_82B577F0);
}

void StaticInit_RandGen_82B16618() // retail 82B16618
{
    RegisterRandGen((cRandGen*)g_RandGen_82E57C70);
    atexit(StaticDtorThunk_82B57990);
}

void StaticInit_RandGen_82B166F8() // retail 82B166F8
{
    RegisterRandGen((cRandGen*)g_RandGen_82E57C98);
    atexit(StaticDtorThunk_82B579A8);
}

void StaticInit_RandGen_82B16C80() // retail 82B16C80
{
    RegisterRandGen((cRandGen*)g_RandGen_82E597C4);
    atexit(StaticDtorThunk_82B57B40);
}

void StaticInit_RandGen_82B172E0() // retail 82B172E0
{
    RegisterRandGen((cRandGen*)g_RandGen_82E5B3D0);
    atexit(StaticDtorThunk_82B57DB0);
}

void StaticInit_RandGen_82B190C8() // retail 82B190C8
{
    RegisterRandGen((cRandGen*)g_RandGen_82E61CF8);
    atexit(StaticDtorThunk_82B59898);
}

void StaticInit_RandGen_82B194D8() // retail 82B194D8
{
    RegisterRandGen((cRandGen*)g_RandGen_8305DF4C);
    atexit(StaticDtorThunk_82B59A30);
}

void StaticInit_RandGen_82B19A20() // retail 82B19A20
{
    RegisterRandGen((cRandGen*)g_RandGen_8305FA60);
    atexit(StaticDtorThunk_82B59BB0);
}

void StaticInit_RandGen_82B19FA8() // retail 82B19FA8
{
    RegisterRandGen((cRandGen*)g_RandGen_8306158C);
    atexit(StaticDtorThunk_82B59D48);
}

void StaticInit_RandGen_82B1A998() // retail 82B1A998
{
    RegisterRandGen((cRandGen*)g_RandGen_83064BB0);
    atexit(StaticDtorThunk_82B5A048);
}

void StaticInit_RandGen_82B1AF20() // retail 82B1AF20
{
    RegisterRandGen((cRandGen*)g_RandGen_83064BE4);
    atexit(StaticDtorThunk_82B5A1E0);
}

void StaticInit_RandGen_82B1B488() // retail 82B1B488
{
    RegisterRandGen((cRandGen*)g_RandGen_8306678C);
    atexit(StaticDtorThunk_82B5A5B0);
}

void StaticInit_RandGen_82B1E520() // retail 82B1E520
{
    RegisterRandGen((cRandGen*)g_RandGen_8306BCA0);
    atexit(StaticDtorThunk_82B5AD50);
}

void StaticInit_RandGen_82B1EB38() // retail 82B1EB38
{
    RegisterRandGen((cRandGen*)g_RandGen_8306D7D8);
    atexit(StaticDtorThunk_82B5AF08);
}

void StaticInit_RandGen_82B20A58() // retail 82B20A58
{
    RegisterRandGen((cRandGen*)g_RandGen_83071120);
    atexit(StaticDtorThunk_82B5B700);
}

void StaticInit_RandGen_82B21F70() // retail 82B21F70
{
    RegisterRandGen((cRandGen*)g_RandGen_830762E8);
    atexit(StaticDtorThunk_82B5BCA8);
}

void StaticInit_RandGen_82B234F8() // retail 82B234F8
{
    RegisterRandGen((cRandGen*)g_RandGen_8307DB28);
    atexit(StaticDtorThunk_82B5C260);
}

void StaticInit_RandGen_82B245D0() // retail 82B245D0
{
    RegisterRandGen((cRandGen*)g_RandGen_83081220);
    atexit(StaticDtorThunk_82B5C668);
}

void StaticInit_RandGen_82B25248() // retail 82B25248
{
    RegisterRandGen((cRandGen*)g_RandGen_83083B48);
    atexit(StaticDtorThunk_82B5C9C8);
}

void StaticInit_RandGen_82B25818() // retail 82B25818
{
    RegisterRandGen((cRandGen*)g_RandGen_83085690);
    atexit(StaticDtorThunk_82B5CC30);
}

void StaticInit_RandGen_82B25D60() // retail 82B25D60
{
    RegisterRandGen((cRandGen*)g_RandGen_830871A0);
    atexit(StaticDtorThunk_82B5CDB0);
}

void StaticInit_RandGen_82B26900() // retail 82B26900
{
    RegisterRandGen((cRandGen*)g_RandGen_8308A808);
    atexit(StaticDtorThunk_82B5D108);
}

void StaticInit_RandGen_82B26F18() // retail 82B26F18
{
    RegisterRandGen((cRandGen*)g_RandGen_8308C354);
    atexit(StaticDtorThunk_82B5D2B8);
}

void StaticInit_RandGen_82B27CB8() // retail 82B27CB8
{
    RegisterRandGen((cRandGen*)g_RandGen_8308FA18);
    atexit(StaticDtorThunk_82B5D628);
}

void StaticInit_RandGen_82B28200() // retail 82B28200
{
    RegisterRandGen((cRandGen*)g_RandGen_83091528);
    atexit(StaticDtorThunk_82B5D7A8);
}

void StaticInit_RandGen_82B2D130() // retail 82B2D130
{
    RegisterRandGen((cRandGen*)g_RandGen_830A1868);
    atexit(StaticDtorThunk_82B5EB90);
}

void StaticInit_RandGen_82B2EBC0() // retail 82B2EBC0
{
    RegisterRandGen((cRandGen*)g_RandGen_830A5C10);
    atexit(StaticDtorThunk_82B5FC38);
}

void StaticInit_RandGen_82B34828() // retail 82B34828
{
    RegisterRandGen((cRandGen*)g_RandGen_830B3930);
    atexit(StaticDtorThunk_82B60EE8);
}

void StaticInit_RandGen_82B360C0() // retail 82B360C0
{
    RegisterRandGen((cRandGen*)g_RandGen_830B8C20);
    atexit(StaticDtorThunk_82B61618);
}

void StaticInit_RandGen_82B36D30() // retail 82B36D30
{
    RegisterRandGen((cRandGen*)g_RandGen_830BC3E8);
    atexit(StaticDtorThunk_82B61978);
}

void StaticInit_RandGen_82B39848() // retail 82B39848
{
    RegisterRandGen((cRandGen*)g_RandGen_830C3C70);
    atexit(StaticDtorThunk_82B62590);
}

void StaticInit_RandGen_82B3A630() // retail 82B3A630
{
    RegisterRandGen((cRandGen*)g_RandGen_830C75EC);
    atexit(StaticDtorThunk_82B628D8);
}

void StaticInit_RandGen_82B3C028() // retail 82B3C028
{
    RegisterRandGen((cRandGen*)g_RandGen_830CCAB4);
    atexit(StaticDtorThunk_82B63150);
}

void StaticInit_RandGen_82B41B78() // retail 82B41B78
{
    RegisterRandGen((cRandGen*)g_RandGen_82CFDF48);
    atexit(StaticDtorThunk_82B64098);
}

void StaticInit_RandGen_82B41C60() // retail 82B41C60
{
    RegisterRandGen((cRandGen*)g_RandGen_831984B0);
    atexit(StaticDtorThunk_82B640C0);
}

void StaticInit_RandGen_82B43788() // retail 82B43788
{
    RegisterRandGen((cRandGen*)g_RandGen_8319D70C);
    atexit(StaticDtorThunk_82B64688);
}

void StaticInit_RandGen_82B45CA0() // retail 82B45CA0
{
    RegisterRandGen((cRandGen*)g_RandGen_831A2B24);
    atexit(StaticDtorThunk_82B64D18);
}

// Per-TU script-expose tables (retail 82AFC0E8 family; PROVISIONAL names): a static object holding two std::set-style
// containers (header node allocated through the cAllocator instance, node links to itself) that registers itself in the
// cExposeManager's third registry and installs its own destructor with atexit. Ctor bodies stay inline literals.
struct sSetNode { int* left; int* parent; };
struct sExposeSet { int proxy; int* head; int size; };
struct sExposeTables { void* vtbl; int pad[2]; sExposeSet a; sExposeSet b; };
struct sExposeManagerView { char pad[0x20]; void** pRegistry3End; };
extern sExposeManagerView* sub_825608A8(); // retail 825608A8 = cExposeManager::Instance
extern "C" int atexit(void (__cdecl*)(void));

extern int* sub_825640B0(void* pProxy, int n); // retail 825640B0
extern sExposeTables g_ExposeTables_82BAAEF0; // retail 82BAAEF0
extern sExposeTables g_ExposeTables_82BAAF14; // retail 82BAAF14
extern sExposeTables g_ExposeTables_82BAAF38; // retail 82BAAF38
extern sExposeTables g_ExposeTables_82BAAF5C; // retail 82BAAF5C
extern sExposeTables g_ExposeTables_82BAAF80; // retail 82BAAF80
extern sExposeTables g_ExposeTables_82BAAFA4; // retail 82BAAFA4
extern sExposeTables g_ExposeTables_82BAAFC8; // retail 82BAAFC8
extern sExposeTables g_ExposeTables_82BAAFEC; // retail 82BAAFEC
extern sExposeTables g_ExposeTables_82BAB010; // retail 82BAB010
extern sExposeTables g_ExposeTables_82BAB038; // retail 82BAB038
extern sExposeTables g_ExposeTables_82BAB05C; // retail 82BAB05C
extern sExposeTables g_ExposeTables_82BAB080; // retail 82BAB080
extern sExposeTables g_ExposeTables_82BAB0A4; // retail 82BAB0A4
extern sExposeTables g_ExposeTables_82BAB130; // retail 82BAB130
extern sExposeTables g_ExposeTables_82BAB154; // retail 82BAB154
extern sExposeTables g_ExposeTables_82BAB178; // retail 82BAB178
extern sExposeTables g_ExposeTables_82BAB19C; // retail 82BAB19C
extern sExposeTables g_ExposeTables_82BAB1C0; // retail 82BAB1C0
extern sExposeTables g_ExposeTables_82BAB1E4; // retail 82BAB1E4
extern sExposeTables g_ExposeTables_82BAB208; // retail 82BAB208
extern sExposeTables g_ExposeTables_82BAB22C; // retail 82BAB22C
extern sExposeTables g_ExposeTables_82BAB250; // retail 82BAB250
extern sExposeTables g_ExposeTables_82BAB274; // retail 82BAB274
extern sExposeTables g_ExposeTables_82BAB298; // retail 82BAB298
extern sExposeTables g_ExposeTables_82BAB2BC; // retail 82BAB2BC
extern sExposeTables g_ExposeTables_82BAB2E4; // retail 82BAB2E4
extern sExposeTables g_ExposeTables_82BAB308; // retail 82BAB308
extern sExposeTables g_ExposeTables_82BAB32C; // retail 82BAB32C
extern sExposeTables g_ExposeTables_82BAB3BC; // retail 82BAB3BC
extern sExposeTables g_ExposeTables_82BAB3E0; // retail 82BAB3E0
extern sExposeTables g_ExposeTables_82BAB404; // retail 82BAB404
extern sExposeTables g_ExposeTables_82BAC860; // retail 82BAC860
extern sExposeTables g_ExposeTables_82BAC8B8; // retail 82BAC8B8
extern sExposeTables g_ExposeTables_82BAC8DC; // retail 82BAC8DC
extern sExposeTables g_ExposeTables_82BAC900; // retail 82BAC900
extern sExposeTables g_ExposeTables_82BAC98C; // retail 82BAC98C
extern sExposeTables g_ExposeTables_82BAC9B0; // retail 82BAC9B0
extern sExposeTables g_ExposeTables_82BAC9D4; // retail 82BAC9D4
extern sExposeTables g_ExposeTables_82BAC9F8; // retail 82BAC9F8
extern sExposeTables g_ExposeTables_82BACA1C; // retail 82BACA1C
extern sExposeTables g_ExposeTables_82BACA40; // retail 82BACA40
extern sExposeTables g_ExposeTables_82BACA64; // retail 82BACA64
extern sExposeTables g_ExposeTables_82BACA88; // retail 82BACA88
extern sExposeTables g_ExposeTables_82BACAAC; // retail 82BACAAC
extern sExposeTables g_ExposeTables_82BACAD0; // retail 82BACAD0
extern sExposeTables g_ExposeTables_82BACAF4; // retail 82BACAF4
extern sExposeTables g_ExposeTables_82BACB18; // retail 82BACB18
extern sExposeTables g_ExposeTables_82BACB3C; // retail 82BACB3C
extern sExposeTables g_ExposeTables_82BACB60; // retail 82BACB60
extern sExposeTables g_ExposeTables_82BACB84; // retail 82BACB84
extern sExposeTables g_ExposeTables_82BACBA8; // retail 82BACBA8
extern sExposeTables g_ExposeTables_82BACBCC; // retail 82BACBCC
extern sExposeTables g_ExposeTables_82BACBF0; // retail 82BACBF0
extern sExposeTables g_ExposeTables_82BACC14; // retail 82BACC14
extern sExposeTables g_ExposeTables_82BACC38; // retail 82BACC38
extern sExposeTables g_ExposeTables_82BACC5C; // retail 82BACC5C
extern sExposeTables g_ExposeTables_82BACC80; // retail 82BACC80
extern sExposeTables g_ExposeTables_82BACCA4; // retail 82BACCA4
extern sExposeTables g_ExposeTables_82BACCC8; // retail 82BACCC8
extern sExposeTables g_ExposeTables_82BACCEC; // retail 82BACCEC
extern sExposeTables g_ExposeTables_82BACD10; // retail 82BACD10
extern sExposeTables g_ExposeTables_82BACD34; // retail 82BACD34
extern sExposeTables g_ExposeTables_82BACD58; // retail 82BACD58
extern sExposeTables g_ExposeTables_82BACD7C; // retail 82BACD7C
extern sExposeTables g_ExposeTables_82BACDA0; // retail 82BACDA0
extern sExposeTables g_ExposeTables_82BACDC4; // retail 82BACDC4
extern sExposeTables g_ExposeTables_82BACDE8; // retail 82BACDE8
extern sExposeTables g_ExposeTables_82BACE0C; // retail 82BACE0C
extern sExposeTables g_ExposeTables_82BACE30; // retail 82BACE30
extern sExposeTables g_ExposeTables_82BACE54; // retail 82BACE54
extern sExposeTables g_ExposeTables_82BACE78; // retail 82BACE78
extern sExposeTables g_ExposeTables_82BACE9C; // retail 82BACE9C
extern sExposeTables g_ExposeTables_82BACEC0; // retail 82BACEC0
extern sExposeTables g_ExposeTables_82BACEE4; // retail 82BACEE4
extern sExposeTables g_ExposeTables_82BACF08; // retail 82BACF08
extern sExposeTables g_ExposeTables_82BACF2C; // retail 82BACF2C
extern sExposeTables g_ExposeTables_82BACF50; // retail 82BACF50
extern sExposeTables g_ExposeTables_82BACFAC; // retail 82BACFAC
extern sExposeTables g_ExposeTables_82BACFD0; // retail 82BACFD0
extern sExposeTables g_ExposeTables_82BACFF4; // retail 82BACFF4
extern sExposeTables g_ExposeTables_82BAD018; // retail 82BAD018
extern sExposeTables g_ExposeTables_82BAD03C; // retail 82BAD03C
extern sExposeTables g_ExposeTables_82BAD060; // retail 82BAD060
extern sExposeTables g_ExposeTables_82BAD084; // retail 82BAD084
extern sExposeTables g_ExposeTables_82BAD0A8; // retail 82BAD0A8
extern sExposeTables g_ExposeTables_82BAD0CC; // retail 82BAD0CC
extern sExposeTables g_ExposeTables_82BAD0F0; // retail 82BAD0F0
extern sExposeTables g_ExposeTables_82BAD114; // retail 82BAD114
extern sExposeTables g_ExposeTables_82BAD138; // retail 82BAD138
extern sExposeTables g_ExposeTables_82BAD15C; // retail 82BAD15C
extern sExposeTables g_ExposeTables_82BAD180; // retail 82BAD180
extern sExposeTables g_ExposeTables_82BAD1A4; // retail 82BAD1A4
extern sExposeTables g_ExposeTables_82BAD1C8; // retail 82BAD1C8
extern sExposeTables g_ExposeTables_82BAD1EC; // retail 82BAD1EC
extern sExposeTables g_ExposeTables_82BAD210; // retail 82BAD210
extern sExposeTables g_ExposeTables_82BAD234; // retail 82BAD234
extern sExposeTables g_ExposeTables_82BAD258; // retail 82BAD258
extern sExposeTables g_ExposeTables_82BAD27C; // retail 82BAD27C
extern sExposeTables g_ExposeTables_82BAD2A0; // retail 82BAD2A0
extern sExposeTables g_ExposeTables_82BAD2C4; // retail 82BAD2C4
extern sExposeTables g_ExposeTables_82BAD2E8; // retail 82BAD2E8
extern sExposeTables g_ExposeTables_82BAD30C; // retail 82BAD30C
extern sExposeTables g_ExposeTables_82BAD330; // retail 82BAD330
extern sExposeTables g_ExposeTables_82BAD354; // retail 82BAD354
extern sExposeTables g_ExposeTables_82BAD378; // retail 82BAD378
extern sExposeTables g_ExposeTables_82BAD39C; // retail 82BAD39C
extern sExposeTables g_ExposeTables_82BAD3C0; // retail 82BAD3C0
extern sExposeTables g_ExposeTables_82BAD3E4; // retail 82BAD3E4
extern sExposeTables g_ExposeTables_82BAD408; // retail 82BAD408
extern sExposeTables g_ExposeTables_82BAD42C; // retail 82BAD42C
extern sExposeTables g_ExposeTables_82BAD450; // retail 82BAD450
extern sExposeTables g_ExposeTables_82BAD474; // retail 82BAD474
extern sExposeTables g_ExposeTables_82BAD498; // retail 82BAD498
extern sExposeTables g_ExposeTables_82BAD4BC; // retail 82BAD4BC
extern sExposeTables g_ExposeTables_82BAD4E0; // retail 82BAD4E0
extern sExposeTables g_ExposeTables_82BAD634; // retail 82BAD634
extern sExposeTables g_ExposeTables_82BAD65C; // retail 82BAD65C
extern sExposeTables g_ExposeTables_82BAD680; // retail 82BAD680
extern sExposeTables g_ExposeTables_82BAD6A4; // retail 82BAD6A4
extern sExposeTables g_ExposeTables_82BAD6C8; // retail 82BAD6C8
extern sExposeTables g_ExposeTables_82BAD6EC; // retail 82BAD6EC
extern sExposeTables g_ExposeTables_82BAD710; // retail 82BAD710
extern sExposeTables g_ExposeTables_82BAD734; // retail 82BAD734
extern sExposeTables g_ExposeTables_82BAD758; // retail 82BAD758
extern sExposeTables g_ExposeTables_82BAD77C; // retail 82BAD77C
extern sExposeTables g_ExposeTables_82BAD7A0; // retail 82BAD7A0
extern sExposeTables g_ExposeTables_82BAD7C4; // retail 82BAD7C4
extern sExposeTables g_ExposeTables_82BAD7E8; // retail 82BAD7E8
extern sExposeTables g_ExposeTables_82BAD80C; // retail 82BAD80C
extern sExposeTables g_ExposeTables_82BAD830; // retail 82BAD830
extern sExposeTables g_ExposeTables_82BAD854; // retail 82BAD854
extern sExposeTables g_ExposeTables_82BAD878; // retail 82BAD878
extern sExposeTables g_ExposeTables_82BAD89C; // retail 82BAD89C
extern sExposeTables g_ExposeTables_82BAD8C0; // retail 82BAD8C0
extern sExposeTables g_ExposeTables_82BAD8E4; // retail 82BAD8E4
extern sExposeTables g_ExposeTables_82BAD908; // retail 82BAD908
extern sExposeTables g_ExposeTables_82BAD92C; // retail 82BAD92C
extern sExposeTables g_ExposeTables_82BAD950; // retail 82BAD950
extern sExposeTables g_ExposeTables_82BAD974; // retail 82BAD974
extern sExposeTables g_ExposeTables_82BAD998; // retail 82BAD998
extern sExposeTables g_ExposeTables_82BAD9BC; // retail 82BAD9BC
extern sExposeTables g_ExposeTables_82BAD9E0; // retail 82BAD9E0
extern sExposeTables g_ExposeTables_82BADA04; // retail 82BADA04
extern sExposeTables g_ExposeTables_82BADAF0; // retail 82BADAF0
extern sExposeTables g_ExposeTables_82BADB7C; // retail 82BADB7C
extern sExposeTables g_ExposeTables_82BADC68; // retail 82BADC68
extern sExposeTables g_ExposeTables_82BADC8C; // retail 82BADC8C
extern sExposeTables g_ExposeTables_82BADCB0; // retail 82BADCB0
extern sExposeTables g_ExposeTables_82BADD38; // retail 82BADD38
extern sExposeTables g_ExposeTables_82BADD5C; // retail 82BADD5C
extern sExposeTables g_ExposeTables_82BADD80; // retail 82BADD80
extern sExposeTables g_ExposeTables_82BADDA4; // retail 82BADDA4
extern sExposeTables g_ExposeTables_82BADE2C; // retail 82BADE2C
extern sExposeTables g_ExposeTables_82BADE50; // retail 82BADE50
extern sExposeTables g_ExposeTables_82BADE74; // retail 82BADE74
extern sExposeTables g_ExposeTables_82BADE98; // retail 82BADE98
extern sExposeTables g_ExposeTables_82BADEBC; // retail 82BADEBC
extern sExposeTables g_ExposeTables_82BADEE0; // retail 82BADEE0
extern sExposeTables g_ExposeTables_82BADF04; // retail 82BADF04
extern sExposeTables g_ExposeTables_82BADF28; // retail 82BADF28
extern sExposeTables g_ExposeTables_82BADF80; // retail 82BADF80
extern sExposeTables g_ExposeTables_82BAE580; // retail 82BAE580
extern sExposeTables g_ExposeTables_82BAE5A4; // retail 82BAE5A4
extern sExposeTables g_ExposeTables_82BAE674; // retail 82BAE674
extern sExposeTables g_ExposeTables_82BAE710; // retail 82BAE710
extern sExposeTables g_ExposeTables_82BAE7F8; // retail 82BAE7F8
extern sExposeTables g_ExposeTables_82BAE834; // retail 82BAE834
extern sExposeTables g_ExposeTables_82BAE858; // retail 82BAE858
extern sExposeTables g_ExposeTables_82C3E184; // retail 82C3E184
extern sExposeTables g_ExposeTables_82C3E1A8; // retail 82C3E1A8
extern sExposeTables g_ExposeTables_82C3E1CC; // retail 82C3E1CC
extern sExposeTables g_ExposeTables_82C3E200; // retail 82C3E200
extern sExposeTables g_ExposeTables_82C3E228; // retail 82C3E228
extern sExposeTables g_ExposeTables_82C3E24C; // retail 82C3E24C
extern sExposeTables g_ExposeTables_82C3E270; // retail 82C3E270
extern sExposeTables g_ExposeTables_82C3E294; // retail 82C3E294
extern sExposeTables g_ExposeTables_82C3E2B8; // retail 82C3E2B8
extern sExposeTables g_ExposeTables_82C3E2DC; // retail 82C3E2DC
extern sExposeTables g_ExposeTables_82C3E3CC; // retail 82C3E3CC
extern sExposeTables g_ExposeTables_82C3E5FC; // retail 82C3E5FC
extern sExposeTables g_ExposeTables_82C3E620; // retail 82C3E620
extern sExposeTables g_ExposeTables_82C43218; // retail 82C43218
extern sExposeTables g_ExposeTables_82C4323C; // retail 82C4323C
extern sExposeTables g_ExposeTables_82C43260; // retail 82C43260
extern sExposeTables g_ExposeTables_82C4331C; // retail 82C4331C
extern sExposeTables g_ExposeTables_82C4336C; // retail 82C4336C
extern sExposeTables g_ExposeTables_82C6268C; // retail 82C6268C
extern sExposeTables g_ExposeTables_82C62774; // retail 82C62774
extern sExposeTables g_ExposeTables_82C62798; // retail 82C62798
extern sExposeTables g_ExposeTables_82C62844; // retail 82C62844
extern sExposeTables g_ExposeTables_82C62AFC; // retail 82C62AFC
extern sExposeTables g_ExposeTables_82C62B90; // retail 82C62B90
extern sExposeTables g_ExposeTables_82C62C24; // retail 82C62C24
extern sExposeTables g_ExposeTables_82C62C48; // retail 82C62C48
extern sExposeTables g_ExposeTables_82C62C6C; // retail 82C62C6C
extern sExposeTables g_ExposeTables_82C62CB0; // retail 82C62CB0
extern sExposeTables g_ExposeTables_82C62CD4; // retail 82C62CD4
extern sExposeTables g_ExposeTables_82C62CF8; // retail 82C62CF8
extern sExposeTables g_ExposeTables_82C62D1C; // retail 82C62D1C
extern sExposeTables g_ExposeTables_82C62D40; // retail 82C62D40
extern sExposeTables g_ExposeTables_82C62D64; // retail 82C62D64
extern sExposeTables g_ExposeTables_82C62D88; // retail 82C62D88
extern sExposeTables g_ExposeTables_82C62DAC; // retail 82C62DAC
extern sExposeTables g_ExposeTables_82C635BC; // retail 82C635BC
extern sExposeTables g_ExposeTables_82C635E0; // retail 82C635E0
extern sExposeTables g_ExposeTables_82C63744; // retail 82C63744
extern sExposeTables g_ExposeTables_82C63768; // retail 82C63768
extern sExposeTables g_ExposeTables_82C638A4; // retail 82C638A4
extern sExposeTables g_ExposeTables_82C63958; // retail 82C63958
extern sExposeTables g_ExposeTables_82C6397C; // retail 82C6397C
extern sExposeTables g_ExposeTables_82C639A0; // retail 82C639A0
extern sExposeTables g_ExposeTables_82C639C4; // retail 82C639C4
extern sExposeTables g_ExposeTables_82C639E8; // retail 82C639E8
extern sExposeTables g_ExposeTables_82C63A0C; // retail 82C63A0C
extern sExposeTables g_ExposeTables_82C63C18; // retail 82C63C18
extern sExposeTables g_ExposeTables_82C70BF0; // retail 82C70BF0
extern sExposeTables g_ExposeTables_82C70C14; // retail 82C70C14
extern sExposeTables g_ExposeTables_82CF6E60; // retail 82CF6E60
extern sExposeTables g_ExposeTables_82CFE024; // retail 82CFE024
extern sExposeTables g_ExposeTables_82CFE0AC; // retail 82CFE0AC
extern sExposeTables g_ExposeTables_82CFE230; // retail 82CFE230
extern sExposeTables g_ExposeTables_82CFE254; // retail 82CFE254
extern sExposeTables g_ExposeTables_82CFE278; // retail 82CFE278
extern sExposeTables g_ExposeTables_82CFE29C; // retail 82CFE29C
extern sExposeTables g_ExposeTables_82CFE2C4; // retail 82CFE2C4
extern sExposeTables g_ExposeTables_82CFE2E8; // retail 82CFE2E8
extern sExposeTables g_ExposeTables_82CFE30C; // retail 82CFE30C
extern sExposeTables g_ExposeTables_82CFE330; // retail 82CFE330
extern sExposeTables g_ExposeTables_82CFE354; // retail 82CFE354
extern sExposeTables g_ExposeTables_82CFE378; // retail 82CFE378
extern sExposeTables g_ExposeTables_82CFE39C; // retail 82CFE39C
extern void ExposeTablesDtor_82B52FB0(); // retail 82B52FB0
extern void ExposeTablesDtor_82B52FD8(); // retail 82B52FD8
extern void ExposeTablesDtor_82B53058(); // retail 82B53058
extern void ExposeTablesDtor_82B532E0(); // retail 82B532E0
extern void ExposeTablesDtor_82B532F0(); // retail 82B532F0
extern void ExposeTablesDtor_82B53300(); // retail 82B53300
extern void ExposeTablesDtor_82B53310(); // retail 82B53310
extern void ExposeTablesDtor_82B53398(); // retail 82B53398
extern void ExposeTablesDtor_82B533A8(); // retail 82B533A8
extern void ExposeTablesDtor_82B53400(); // retail 82B53400
extern void ExposeTablesDtor_82B53458(); // retail 82B53458
extern void ExposeTablesDtor_82B53468(); // retail 82B53468
extern void ExposeTablesDtor_82B53478(); // retail 82B53478
extern void ExposeTablesDtor_82B53498(); // retail 82B53498
extern void ExposeTablesDtor_82B534A8(); // retail 82B534A8
extern void ExposeTablesDtor_82B534B8(); // retail 82B534B8
extern void ExposeTablesDtor_82B534C8(); // retail 82B534C8
extern void ExposeTablesDtor_82B534D8(); // retail 82B534D8
extern void ExposeTablesDtor_82B534E8(); // retail 82B534E8
extern void ExposeTablesDtor_82B534F8(); // retail 82B534F8
extern void ExposeTablesDtor_82B53508(); // retail 82B53508
extern void ExposeTablesDtor_82B53518(); // retail 82B53518
extern void ExposeTablesDtor_82B53528(); // retail 82B53528
extern void ExposeTablesDtor_82B53538(); // retail 82B53538
extern void ExposeTablesDtor_82B53548(); // retail 82B53548
extern void ExposeTablesDtor_82B53558(); // retail 82B53558
extern void ExposeTablesDtor_82B53568(); // retail 82B53568
extern void ExposeTablesDtor_82B53578(); // retail 82B53578
extern void ExposeTablesDtor_82B53810(); // retail 82B53810
extern void ExposeTablesDtor_82B53820(); // retail 82B53820
extern void ExposeTablesDtor_82B53830(); // retail 82B53830
extern void ExposeTablesDtor_82B53D48(); // retail 82B53D48
extern void ExposeTablesDtor_82B53DB0(); // retail 82B53DB0
extern void ExposeTablesDtor_82B53DC0(); // retail 82B53DC0
extern void ExposeTablesDtor_82B53DD0(); // retail 82B53DD0
extern void ExposeTablesDtor_82B53FA8(); // retail 82B53FA8
extern void ExposeTablesDtor_82B53FB8(); // retail 82B53FB8
extern void ExposeTablesDtor_82B53FC8(); // retail 82B53FC8
extern void ExposeTablesDtor_82B53FD8(); // retail 82B53FD8
extern void ExposeTablesDtor_82B53FE8(); // retail 82B53FE8
extern void ExposeTablesDtor_82B53FF8(); // retail 82B53FF8
extern void ExposeTablesDtor_82B54008(); // retail 82B54008
extern void ExposeTablesDtor_82B54018(); // retail 82B54018
extern void ExposeTablesDtor_82B54028(); // retail 82B54028
extern void ExposeTablesDtor_82B54038(); // retail 82B54038
extern void ExposeTablesDtor_82B54048(); // retail 82B54048
extern void ExposeTablesDtor_82B54058(); // retail 82B54058
extern void ExposeTablesDtor_82B54068(); // retail 82B54068
extern void ExposeTablesDtor_82B54078(); // retail 82B54078
extern void ExposeTablesDtor_82B54088(); // retail 82B54088
extern void ExposeTablesDtor_82B54098(); // retail 82B54098
extern void ExposeTablesDtor_82B540C0(); // retail 82B540C0
extern void ExposeTablesDtor_82B540D0(); // retail 82B540D0
extern void ExposeTablesDtor_82B540E0(); // retail 82B540E0
extern void ExposeTablesDtor_82B540F0(); // retail 82B540F0
extern void ExposeTablesDtor_82B54100(); // retail 82B54100
extern void ExposeTablesDtor_82B54110(); // retail 82B54110
extern void ExposeTablesDtor_82B54120(); // retail 82B54120
extern void ExposeTablesDtor_82B54130(); // retail 82B54130
extern void ExposeTablesDtor_82B54140(); // retail 82B54140
extern void ExposeTablesDtor_82B54150(); // retail 82B54150
extern void ExposeTablesDtor_82B54160(); // retail 82B54160
extern void ExposeTablesDtor_82B54170(); // retail 82B54170
extern void ExposeTablesDtor_82B54180(); // retail 82B54180
extern void ExposeTablesDtor_82B54190(); // retail 82B54190
extern void ExposeTablesDtor_82B541A0(); // retail 82B541A0
extern void ExposeTablesDtor_82B541B0(); // retail 82B541B0
extern void ExposeTablesDtor_82B541C0(); // retail 82B541C0
extern void ExposeTablesDtor_82B541D0(); // retail 82B541D0
extern void ExposeTablesDtor_82B541E0(); // retail 82B541E0
extern void ExposeTablesDtor_82B541F0(); // retail 82B541F0
extern void ExposeTablesDtor_82B54200(); // retail 82B54200
extern void ExposeTablesDtor_82B54210(); // retail 82B54210
extern void ExposeTablesDtor_82B54220(); // retail 82B54220
extern void ExposeTablesDtor_82B54230(); // retail 82B54230
extern void ExposeTablesDtor_82B54240(); // retail 82B54240
extern void ExposeTablesDtor_82B54250(); // retail 82B54250
extern void ExposeTablesDtor_82B54380(); // retail 82B54380
extern void ExposeTablesDtor_82B54390(); // retail 82B54390
extern void ExposeTablesDtor_82B543A0(); // retail 82B543A0
extern void ExposeTablesDtor_82B543B0(); // retail 82B543B0
extern void ExposeTablesDtor_82B543C0(); // retail 82B543C0
extern void ExposeTablesDtor_82B543D0(); // retail 82B543D0
extern void ExposeTablesDtor_82B543E0(); // retail 82B543E0
extern void ExposeTablesDtor_82B543F0(); // retail 82B543F0
extern void ExposeTablesDtor_82B54400(); // retail 82B54400
extern void ExposeTablesDtor_82B54410(); // retail 82B54410
extern void ExposeTablesDtor_82B54420(); // retail 82B54420
extern void ExposeTablesDtor_82B54430(); // retail 82B54430
extern void ExposeTablesDtor_82B54440(); // retail 82B54440
extern void ExposeTablesDtor_82B54468(); // retail 82B54468
extern void ExposeTablesDtor_82B54478(); // retail 82B54478
extern void ExposeTablesDtor_82B54488(); // retail 82B54488
extern void ExposeTablesDtor_82B54498(); // retail 82B54498
extern void ExposeTablesDtor_82B544A8(); // retail 82B544A8
extern void ExposeTablesDtor_82B544B8(); // retail 82B544B8
extern void ExposeTablesDtor_82B544C8(); // retail 82B544C8
extern void ExposeTablesDtor_82B544D8(); // retail 82B544D8
extern void ExposeTablesDtor_82B544E8(); // retail 82B544E8
extern void ExposeTablesDtor_82B544F8(); // retail 82B544F8
extern void ExposeTablesDtor_82B54508(); // retail 82B54508
extern void ExposeTablesDtor_82B54518(); // retail 82B54518
extern void ExposeTablesDtor_82B54570(); // retail 82B54570
extern void ExposeTablesDtor_82B54580(); // retail 82B54580
extern void ExposeTablesDtor_82B54590(); // retail 82B54590
extern void ExposeTablesDtor_82B545A0(); // retail 82B545A0
extern void ExposeTablesDtor_82B545B0(); // retail 82B545B0
extern void ExposeTablesDtor_82B545C0(); // retail 82B545C0
extern void ExposeTablesDtor_82B545D0(); // retail 82B545D0
extern void ExposeTablesDtor_82B545E0(); // retail 82B545E0
extern void ExposeTablesDtor_82B545F0(); // retail 82B545F0
extern void ExposeTablesDtor_82B54600(); // retail 82B54600
extern void ExposeTablesDtor_82B54610(); // retail 82B54610
extern void ExposeTablesDtor_82B54620(); // retail 82B54620
extern void ExposeTablesDtor_82B54630(); // retail 82B54630
extern void ExposeTablesDtor_82B54B10(); // retail 82B54B10
extern void ExposeTablesDtor_82B54B68(); // retail 82B54B68
extern void ExposeTablesDtor_82B54B78(); // retail 82B54B78
extern void ExposeTablesDtor_82B54B88(); // retail 82B54B88
extern void ExposeTablesDtor_82B54B98(); // retail 82B54B98
extern void ExposeTablesDtor_82B54BA8(); // retail 82B54BA8
extern void ExposeTablesDtor_82B54BB8(); // retail 82B54BB8
extern void ExposeTablesDtor_82B54BC8(); // retail 82B54BC8
extern void ExposeTablesDtor_82B54BD8(); // retail 82B54BD8
extern void ExposeTablesDtor_82B54BE8(); // retail 82B54BE8
extern void ExposeTablesDtor_82B54BF8(); // retail 82B54BF8
extern void ExposeTablesDtor_82B54C08(); // retail 82B54C08
extern void ExposeTablesDtor_82B54C18(); // retail 82B54C18
extern void ExposeTablesDtor_82B54C28(); // retail 82B54C28
extern void ExposeTablesDtor_82B54C38(); // retail 82B54C38
extern void ExposeTablesDtor_82B54C48(); // retail 82B54C48
extern void ExposeTablesDtor_82B54C58(); // retail 82B54C58
extern void ExposeTablesDtor_82B54C68(); // retail 82B54C68
extern void ExposeTablesDtor_82B54C78(); // retail 82B54C78
extern void ExposeTablesDtor_82B54C88(); // retail 82B54C88
extern void ExposeTablesDtor_82B54C98(); // retail 82B54C98
extern void ExposeTablesDtor_82B54CA8(); // retail 82B54CA8
extern void ExposeTablesDtor_82B54CB8(); // retail 82B54CB8
extern void ExposeTablesDtor_82B54CC8(); // retail 82B54CC8
extern void ExposeTablesDtor_82B54CD8(); // retail 82B54CD8
extern void ExposeTablesDtor_82B54CE8(); // retail 82B54CE8
extern void ExposeTablesDtor_82B54CF8(); // retail 82B54CF8
extern void ExposeTablesDtor_82B54D08(); // retail 82B54D08
extern void ExposeTablesDtor_82B55030(); // retail 82B55030
extern void ExposeTablesDtor_82B551D8(); // retail 82B551D8
extern void ExposeTablesDtor_82B55500(); // retail 82B55500
extern void ExposeTablesDtor_82B55528(); // retail 82B55528
extern void ExposeTablesDtor_82B55578(); // retail 82B55578
extern void ExposeTablesDtor_82B55708(); // retail 82B55708
extern void ExposeTablesDtor_82B55748(); // retail 82B55748
extern void ExposeTablesDtor_82B55758(); // retail 82B55758
extern void ExposeTablesDtor_82B55778(); // retail 82B55778
extern void ExposeTablesDtor_82B55920(); // retail 82B55920
extern void ExposeTablesDtor_82B55930(); // retail 82B55930
extern void ExposeTablesDtor_82B55958(); // retail 82B55958
extern void ExposeTablesDtor_82B55980(); // retail 82B55980
extern void ExposeTablesDtor_82B55990(); // retail 82B55990
extern void ExposeTablesDtor_82B559A0(); // retail 82B559A0
extern void ExposeTablesDtor_82B559D8(); // retail 82B559D8
extern void ExposeTablesDtor_82B559E8(); // retail 82B559E8
extern void ExposeTablesDtor_82B55A08(); // retail 82B55A08
extern void ExposeTablesDtor_82B56690(); // retail 82B56690
extern void ExposeTablesDtor_82B566F8(); // retail 82B566F8
extern void ExposeTablesDtor_82B56AA0(); // retail 82B56AA0
extern void ExposeTablesDtor_82B56AC8(); // retail 82B56AC8
extern void ExposeTablesDtor_82B56EF0(); // retail 82B56EF0
extern void ExposeTablesDtor_82B56F48(); // retail 82B56F48
extern void ExposeTablesDtor_82B56F88(); // retail 82B56F88
extern void ExposeTablesDtor_82B5AAB8(); // retail 82B5AAB8
extern void ExposeTablesDtor_82B5AB10(); // retail 82B5AB10
extern void ExposeTablesDtor_82B5AB68(); // retail 82B5AB68
extern void ExposeTablesDtor_82B5AB90(); // retail 82B5AB90
extern void ExposeTablesDtor_82B5ABB8(); // retail 82B5ABB8
extern void ExposeTablesDtor_82B5AC10(); // retail 82B5AC10
extern void ExposeTablesDtor_82B5AC38(); // retail 82B5AC38
extern void ExposeTablesDtor_82B5ACC0(); // retail 82B5ACC0
extern void ExposeTablesDtor_82B5ACE8(); // retail 82B5ACE8
extern void ExposeTablesDtor_82B5AD10(); // retail 82B5AD10
extern void ExposeTablesDtor_82B5B0E8(); // retail 82B5B0E8
extern void ExposeTablesDtor_82B5BAF0(); // retail 82B5BAF0
extern void ExposeTablesDtor_82B5BB18(); // retail 82B5BB18
extern void ExposeTablesDtor_82B5C5F0(); // retail 82B5C5F0
extern void ExposeTablesDtor_82B5C600(); // retail 82B5C600
extern void ExposeTablesDtor_82B5C610(); // retail 82B5C610
extern void ExposeTablesDtor_82B5C7E8(); // retail 82B5C7E8
extern void ExposeTablesDtor_82B5C870(); // retail 82B5C870
extern void ExposeTablesDtor_82B5DCA8(); // retail 82B5DCA8
extern void ExposeTablesDtor_82B5DE98(); // retail 82B5DE98
extern void ExposeTablesDtor_82B5DED8(); // retail 82B5DED8
extern void ExposeTablesDtor_82B5E7F8(); // retail 82B5E7F8
extern void ExposeTablesDtor_82B5ED58(); // retail 82B5ED58
extern void ExposeTablesDtor_82B5FC00(); // retail 82B5FC00
extern void ExposeTablesDtor_82B5FDE8(); // retail 82B5FDE8
extern void ExposeTablesDtor_82B5FED0(); // retail 82B5FED0
extern void ExposeTablesDtor_82B5FF28(); // retail 82B5FF28
extern void ExposeTablesDtor_82B5FF68(); // retail 82B5FF68
extern void ExposeTablesDtor_82B60210(); // retail 82B60210
extern void ExposeTablesDtor_82B60238(); // retail 82B60238
extern void ExposeTablesDtor_82B60260(); // retail 82B60260
extern void ExposeTablesDtor_82B602A0(); // retail 82B602A0
extern void ExposeTablesDtor_82B602B0(); // retail 82B602B0
extern void ExposeTablesDtor_82B602C0(); // retail 82B602C0
extern void ExposeTablesDtor_82B602D0(); // retail 82B602D0
extern void ExposeTablesDtor_82B617D8(); // retail 82B617D8
extern void ExposeTablesDtor_82B617E8(); // retail 82B617E8
extern void ExposeTablesDtor_82B61B28(); // retail 82B61B28
extern void ExposeTablesDtor_82B61B70(); // retail 82B61B70
extern void ExposeTablesDtor_82B61F60(); // retail 82B61F60
extern void ExposeTablesDtor_82B62148(); // retail 82B62148
extern void ExposeTablesDtor_82B62158(); // retail 82B62158
extern void ExposeTablesDtor_82B62168(); // retail 82B62168
extern void ExposeTablesDtor_82B62178(); // retail 82B62178
extern void ExposeTablesDtor_82B621C0(); // retail 82B621C0
extern void ExposeTablesDtor_82B621D0(); // retail 82B621D0
extern void ExposeTablesDtor_82B62B18(); // retail 82B62B18
extern void ExposeTablesDtor_82B63930(); // retail 82B63930
extern void ExposeTablesDtor_82B63950(); // retail 82B63950
extern void ExposeTablesDtor_82B63A10(); // retail 82B63A10
extern void ExposeTablesDtor_82B64410(); // retail 82B64410
extern void ExposeTablesDtor_82B645F8(); // retail 82B645F8
extern void ExposeTablesDtor_82B64BD0(); // retail 82B64BD0
extern void ExposeTablesDtor_82B64BF0(); // retail 82B64BF0
extern void ExposeTablesDtor_82B64C10(); // retail 82B64C10
extern void ExposeTablesDtor_82B64C48(); // retail 82B64C48
extern void ExposeTablesDtor_82B64C80(); // retail 82B64C80
extern void ExposeTablesDtor_82B64C90(); // retail 82B64C90
extern void ExposeTablesDtor_82B64CA0(); // retail 82B64CA0
extern void ExposeTablesDtor_82B64CB0(); // retail 82B64CB0
extern void ExposeTablesDtor_82B64CC0(); // retail 82B64CC0
extern void ExposeTablesDtor_82B64CD0(); // retail 82B64CD0
extern void ExposeTablesDtor_82B64CE0(); // retail 82B64CE0
extern void* g_ExposeVtbl_8207B5AC[]; // retail 8207B5AC
extern void* g_ExposeVtbl_8207B5E0[]; // retail 8207B5E0
extern void* g_ExposeVtbl_8207B630[]; // retail 8207B630
extern void* g_ExposeVtbl_8207B738[]; // retail 8207B738
extern void* g_ExposeVtbl_8207B788[]; // retail 8207B788
extern void* g_ExposeVtbl_8207C084[]; // retail 8207C084
extern void* g_ExposeVtbl_8207C110[]; // retail 8207C110
extern void* g_ExposeVtbl_8207C684[]; // retail 8207C684
extern void* g_ExposeVtbl_8207C7A4[]; // retail 8207C7A4
extern void* g_ExposeVtbl_8207C844[]; // retail 8207C844
extern void* g_ExposeVtbl_8207C898[]; // retail 8207C898
extern void* g_ExposeVtbl_8207C8BC[]; // retail 8207C8BC
extern void* g_ExposeVtbl_8207C8C4[]; // retail 8207C8C4
extern void* g_ExposeVtbl_8207CA10[]; // retail 8207CA10
extern void* g_ExposeVtbl_8207CA3C[]; // retail 8207CA3C
extern void* g_ExposeVtbl_8207CA68[]; // retail 8207CA68
extern void* g_ExposeVtbl_8207CA70[]; // retail 8207CA70
extern void* g_ExposeVtbl_8207CA98[]; // retail 8207CA98
extern void* g_ExposeVtbl_8207CAA0[]; // retail 8207CAA0
extern void* g_ExposeVtbl_8207F790[]; // retail 8207F790
extern void* g_ExposeVtbl_8207F798[]; // retail 8207F798
extern void* g_ExposeVtbl_8207FB7C[]; // retail 8207FB7C
extern void* g_ExposeVtbl_8207FBCC[]; // retail 8207FBCC
extern void* g_ExposeVtbl_82080CD0[]; // retail 82080CD0
extern void* g_ExposeVtbl_82080CD8[]; // retail 82080CD8
extern void* g_ExposeVtbl_82080CE0[]; // retail 82080CE0
extern void* g_ExposeVtbl_82080CE8[]; // retail 82080CE8
extern void* g_ExposeVtbl_82080CFC[]; // retail 82080CFC
extern void* g_ExposeVtbl_82080D04[]; // retail 82080D04
extern void* g_ExposeVtbl_82080D0C[]; // retail 82080D0C
extern void* g_ExposeVtbl_82080D14[]; // retail 82080D14
extern void* g_ExposeVtbl_82080D1C[]; // retail 82080D1C
extern void* g_ExposeVtbl_82080D24[]; // retail 82080D24
extern void* g_ExposeVtbl_82080D2C[]; // retail 82080D2C
extern void* g_ExposeVtbl_82080D34[]; // retail 82080D34
extern void* g_ExposeVtbl_82080D3C[]; // retail 82080D3C
extern void* g_ExposeVtbl_82080D44[]; // retail 82080D44
extern void* g_ExposeVtbl_82080D4C[]; // retail 82080D4C
extern void* g_ExposeVtbl_82080D60[]; // retail 82080D60
extern void* g_ExposeVtbl_82080D68[]; // retail 82080D68
extern void* g_ExposeVtbl_82080D70[]; // retail 82080D70
extern void* g_ExposeVtbl_82080D78[]; // retail 82080D78
extern void* g_ExposeVtbl_82080DB4[]; // retail 82080DB4
extern void* g_ExposeVtbl_82080DBC[]; // retail 82080DBC
extern void* g_ExposeVtbl_82080DE8[]; // retail 82080DE8
extern void* g_ExposeVtbl_82080DF0[]; // retail 82080DF0
extern void* g_ExposeVtbl_82080DF8[]; // retail 82080DF8
extern void* g_ExposeVtbl_82080E00[]; // retail 82080E00
extern void* g_ExposeVtbl_82081CC4[]; // retail 82081CC4
extern void* g_ExposeVtbl_82082120[]; // retail 82082120
extern void* g_ExposeVtbl_82082358[]; // retail 82082358
extern void* g_ExposeVtbl_820827AC[]; // retail 820827AC
extern void* g_ExposeVtbl_82082904[]; // retail 82082904
extern void* g_ExposeVtbl_8208290C[]; // retail 8208290C
extern void* g_ExposeVtbl_82082EF8[]; // retail 82082EF8
extern void* g_ExposeVtbl_82082F30[]; // retail 82082F30
extern void* g_ExposeVtbl_82082FA8[]; // retail 82082FA8
extern void* g_ExposeVtbl_82082FB4[]; // retail 82082FB4
extern void* g_ExposeVtbl_820840E0[]; // retail 820840E0
extern void* g_ExposeVtbl_820840E8[]; // retail 820840E8
extern void* g_ExposeVtbl_82084158[]; // retail 82084158
extern void* g_ExposeVtbl_8208416C[]; // retail 8208416C
extern void* g_ExposeVtbl_82084174[]; // retail 82084174
extern void* g_ExposeVtbl_82084190[]; // retail 82084190
extern void* g_ExposeVtbl_82084198[]; // retail 82084198
extern void* g_ExposeVtbl_820841A0[]; // retail 820841A0
extern void* g_ExposeVtbl_82084A2C[]; // retail 82084A2C
extern void* g_ExposeVtbl_82087DB8[]; // retail 82087DB8
extern void* g_ExposeVtbl_8208806C[]; // retail 8208806C
extern void* g_ExposeVtbl_82088F0C[]; // retail 82088F0C
extern void* g_ExposeVtbl_8208906C[]; // retail 8208906C
extern void* g_ExposeVtbl_8208B22C[]; // retail 8208B22C
extern void* g_ExposeVtbl_8208B26C[]; // retail 8208B26C
extern void* g_ExposeVtbl_82098C34[]; // retail 82098C34
extern void* g_ExposeVtbl_82099DE4[]; // retail 82099DE4
extern void* g_ExposeVtbl_8209A3E4[]; // retail 8209A3E4
extern void* g_ExposeVtbl_8209B084[]; // retail 8209B084
extern void* g_ExposeVtbl_8209C3C4[]; // retail 8209C3C4
extern void* g_ExposeVtbl_8209DCB4[]; // retail 8209DCB4
extern void* g_ExposeVtbl_8209E01C[]; // retail 8209E01C
extern void* g_ExposeVtbl_820A1A90[]; // retail 820A1A90
extern void* g_ExposeVtbl_820A1AA4[]; // retail 820A1AA4
extern void* g_ExposeVtbl_820A51A4[]; // retail 820A51A4
extern void* g_ExposeVtbl_820A51C4[]; // retail 820A51C4
extern void* g_ExposeVtbl_820A51CC[]; // retail 820A51CC
extern void* g_ExposeVtbl_820A7FC0[]; // retail 820A7FC0
extern void* g_ExposeVtbl_820A8584[]; // retail 820A8584
extern void* g_ExposeVtbl_820AFCA4[]; // retail 820AFCA4
extern void* g_ExposeVtbl_820B4B3C[]; // retail 820B4B3C
extern void* g_ExposeVtbl_820B5068[]; // retail 820B5068
extern void* g_ExposeVtbl_820B50F4[]; // retail 820B50F4
extern void* g_ExposeVtbl_820BC674[]; // retail 820BC674
extern void* g_ExposeVtbl_820BCED4[]; // retail 820BCED4
extern void* g_ExposeVtbl_820BEA24[]; // retail 820BEA24
extern void* g_ExposeVtbl_820C0528[]; // retail 820C0528
extern void* g_ExposeVtbl_820C10BC[]; // retail 820C10BC
extern void* g_ExposeVtbl_820C1918[]; // retail 820C1918
extern void* g_ExposeVtbl_820C2540[]; // retail 820C2540
extern void* g_ExposeVtbl_820C7CE8[]; // retail 820C7CE8
extern void* g_ExposeVtbl_820C7D18[]; // retail 820C7D18
extern void* g_ExposeVtbl_820C9260[]; // retail 820C9260
extern void* g_ExposeVtbl_820C9280[]; // retail 820C9280
extern void* g_ExposeVtbl_820C9824[]; // retail 820C9824
extern void* g_ExposeVtbl_820C98B4[]; // retail 820C98B4
extern void* g_ExposeVtbl_820C9928[]; // retail 820C9928
extern void* g_ExposeVtbl_820CA478[]; // retail 820CA478
extern void* g_ExposeVtbl_820D95A4[]; // retail 820D95A4
extern void* g_ExposeVtbl_820D95AC[]; // retail 820D95AC
extern void* g_ExposeVtbl_820D9E48[]; // retail 820D9E48
extern void* g_ExposeVtbl_820DBD60[]; // retail 820DBD60
extern void* g_ExposeVtbl_820E6E44[]; // retail 820E6E44
extern void* g_ExposeVtbl_820E7EBC[]; // retail 820E7EBC
extern void* g_ExposeVtbl_820E7F88[]; // retail 820E7F88
extern void* g_ExposeVtbl_820E7FB4[]; // retail 820E7FB4
extern void* g_ExposeVtbl_820E80A4[]; // retail 820E80A4
extern void* g_ExposeVtbl_820E80AC[]; // retail 820E80AC

void StaticInit_ExposeTables_82AFC0E8() // retail 82AFC0E8
{
    sExposeTables& o = g_ExposeTables_82BAAEF0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207C684;
    atexit(ExposeTablesDtor_82B52FB0);
}

void StaticInit_ExposeTables_82AFC2F0() // retail 82AFC2F0
{
    sExposeTables& o = g_ExposeTables_82BAAF14;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207C110;
    atexit(ExposeTablesDtor_82B52FD8);
}

void StaticInit_ExposeTables_82AFC5F8() // retail 82AFC5F8
{
    sExposeTables& o = g_ExposeTables_82BAAF38;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207C084;
    atexit(ExposeTablesDtor_82B53058);
}

void StaticInit_ExposeTables_82AFD7F0() // retail 82AFD7F0
{
    sExposeTables& o = g_ExposeTables_82BAAF5C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CA10;
    atexit(ExposeTablesDtor_82B532E0);
}

void StaticInit_ExposeTables_82AFD8C0() // retail 82AFD8C0
{
    sExposeTables& o = g_ExposeTables_82BAAF80;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CA3C;
    atexit(ExposeTablesDtor_82B532F0);
}

void StaticInit_ExposeTables_82AFD990() // retail 82AFD990
{
    sExposeTables& o = g_ExposeTables_82BAAFA4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CA68;
    atexit(ExposeTablesDtor_82B53300);
}

void StaticInit_ExposeTables_82AFDA60() // retail 82AFDA60
{
    sExposeTables& o = g_ExposeTables_82BAAFC8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CA70;
    atexit(ExposeTablesDtor_82B53310);
}

void StaticInit_ExposeTables_82AFDCE0() // retail 82AFDCE0
{
    sExposeTables& o = g_ExposeTables_82BAAFEC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207C844;
    atexit(ExposeTablesDtor_82B53398);
}

void StaticInit_ExposeTables_82AFDE40() // retail 82AFDE40
{
    sExposeTables& o = g_ExposeTables_82BAB010;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207B5AC;
    atexit(ExposeTablesDtor_82B533A8);
}

void StaticInit_ExposeTables_82AFDF98() // retail 82AFDF98
{
    sExposeTables& o = g_ExposeTables_82BAB038;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207C898;
    atexit(ExposeTablesDtor_82B53400);
}

void StaticInit_ExposeTables_82AFE1F8() // retail 82AFE1F8
{
    sExposeTables& o = g_ExposeTables_82BAB05C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CAA0;
    atexit(ExposeTablesDtor_82B53458);
}

void StaticInit_ExposeTables_82AFE358() // retail 82AFE358
{
    sExposeTables& o = g_ExposeTables_82BAB080;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207B5E0;
    atexit(ExposeTablesDtor_82B53468);
}

void StaticInit_ExposeTables_82AFE4B8() // retail 82AFE4B8
{
    sExposeTables& o = g_ExposeTables_82BAB0A4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CA98;
    atexit(ExposeTablesDtor_82B53478);
}

void StaticInit_ExposeTables_82AFE7A0() // retail 82AFE7A0
{
    sExposeTables& o = g_ExposeTables_82BAB130;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207B630;
    atexit(ExposeTablesDtor_82B53498);
}

void StaticInit_ExposeTables_82AFE870() // retail 82AFE870
{
    sExposeTables& o = g_ExposeTables_82BAB154;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207B630;
    atexit(ExposeTablesDtor_82B534A8);
}

void StaticInit_ExposeTables_82AFE940() // retail 82AFE940
{
    sExposeTables& o = g_ExposeTables_82BAB178;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CA3C;
    atexit(ExposeTablesDtor_82B534B8);
}

void StaticInit_ExposeTables_82AFEA10() // retail 82AFEA10
{
    sExposeTables& o = g_ExposeTables_82BAB19C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CA3C;
    atexit(ExposeTablesDtor_82B534C8);
}

void StaticInit_ExposeTables_82AFEAE0() // retail 82AFEAE0
{
    sExposeTables& o = g_ExposeTables_82BAB1C0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CA3C;
    atexit(ExposeTablesDtor_82B534D8);
}

void StaticInit_ExposeTables_82AFEBB0() // retail 82AFEBB0
{
    sExposeTables& o = g_ExposeTables_82BAB1E4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CA3C;
    atexit(ExposeTablesDtor_82B534E8);
}

void StaticInit_ExposeTables_82AFEC80() // retail 82AFEC80
{
    sExposeTables& o = g_ExposeTables_82BAB208;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CA3C;
    atexit(ExposeTablesDtor_82B534F8);
}

void StaticInit_ExposeTables_82AFED50() // retail 82AFED50
{
    sExposeTables& o = g_ExposeTables_82BAB22C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CA3C;
    atexit(ExposeTablesDtor_82B53508);
}

void StaticInit_ExposeTables_82AFEE20() // retail 82AFEE20
{
    sExposeTables& o = g_ExposeTables_82BAB250;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B53518);
}

void StaticInit_ExposeTables_82AFEEF0() // retail 82AFEEF0
{
    sExposeTables& o = g_ExposeTables_82BAB274;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207C7A4;
    atexit(ExposeTablesDtor_82B53528);
}

void StaticInit_ExposeTables_82AFF0B8() // retail 82AFF0B8
{
    sExposeTables& o = g_ExposeTables_82BAB298;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207C8BC;
    atexit(ExposeTablesDtor_82B53538);
}

void StaticInit_ExposeTables_82AFF1C0() // retail 82AFF1C0
{
    sExposeTables& o = g_ExposeTables_82BAB2BC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207B738;
    atexit(ExposeTablesDtor_82B53548);
}

void StaticInit_ExposeTables_82AFF320() // retail 82AFF320
{
    sExposeTables& o = g_ExposeTables_82BAB2E4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207C8C4;
    atexit(ExposeTablesDtor_82B53558);
}

void StaticInit_ExposeTables_82AFF460() // retail 82AFF460
{
    sExposeTables& o = g_ExposeTables_82BAB308;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207B788;
    atexit(ExposeTablesDtor_82B53568);
}

void StaticInit_ExposeTables_82AFF530() // retail 82AFF530
{
    sExposeTables& o = g_ExposeTables_82BAB32C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207B788;
    atexit(ExposeTablesDtor_82B53578);
}

void StaticInit_ExposeTables_82AFFDD8() // retail 82AFFDD8
{
    sExposeTables& o = g_ExposeTables_82BAB3BC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B53810);
}

void StaticInit_ExposeTables_82AFFEA8() // retail 82AFFEA8
{
    sExposeTables& o = g_ExposeTables_82BAB3E0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B53820);
}

void StaticInit_ExposeTables_82AFFF78() // retail 82AFFF78
{
    sExposeTables& o = g_ExposeTables_82BAB404;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B53830);
}

void StaticInit_ExposeTables_82B00E88() // retail 82B00E88
{
    sExposeTables& o = g_ExposeTables_82BAC860;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207F798;
    atexit(ExposeTablesDtor_82B53D48);
}

void StaticInit_ExposeTables_82B011F8() // retail 82B011F8
{
    sExposeTables& o = g_ExposeTables_82BAC8B8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207FB7C;
    atexit(ExposeTablesDtor_82B53DB0);
}

void StaticInit_ExposeTables_82B01358() // retail 82B01358
{
    sExposeTables& o = g_ExposeTables_82BAC8DC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207FBCC;
    atexit(ExposeTablesDtor_82B53DC0);
}

void StaticInit_ExposeTables_82B014B8() // retail 82B014B8
{
    sExposeTables& o = g_ExposeTables_82BAC900;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207F790;
    atexit(ExposeTablesDtor_82B53DD0);
}

void StaticInit_ExposeTables_82B02508() // retail 82B02508
{
    sExposeTables& o = g_ExposeTables_82BAC98C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080CD0;
    atexit(ExposeTablesDtor_82B53FA8);
}

void StaticInit_ExposeTables_82B025D8() // retail 82B025D8
{
    sExposeTables& o = g_ExposeTables_82BAC9B0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B53FB8);
}

void StaticInit_ExposeTables_82B026A8() // retail 82B026A8
{
    sExposeTables& o = g_ExposeTables_82BAC9D4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B53FC8);
}

void StaticInit_ExposeTables_82B02778() // retail 82B02778
{
    sExposeTables& o = g_ExposeTables_82BAC9F8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B53FD8);
}

void StaticInit_ExposeTables_82B02848() // retail 82B02848
{
    sExposeTables& o = g_ExposeTables_82BACA1C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B53FE8);
}

void StaticInit_ExposeTables_82B02918() // retail 82B02918
{
    sExposeTables& o = g_ExposeTables_82BACA40;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B53FF8);
}

void StaticInit_ExposeTables_82B029E8() // retail 82B029E8
{
    sExposeTables& o = g_ExposeTables_82BACA64;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B54008);
}

void StaticInit_ExposeTables_82B02AB8() // retail 82B02AB8
{
    sExposeTables& o = g_ExposeTables_82BACA88;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B54018);
}

void StaticInit_ExposeTables_82B02B88() // retail 82B02B88
{
    sExposeTables& o = g_ExposeTables_82BACAAC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54028);
}

void StaticInit_ExposeTables_82B02C58() // retail 82B02C58
{
    sExposeTables& o = g_ExposeTables_82BACAD0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54038);
}

void StaticInit_ExposeTables_82B02D28() // retail 82B02D28
{
    sExposeTables& o = g_ExposeTables_82BACAF4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54048);
}

void StaticInit_ExposeTables_82B02DF8() // retail 82B02DF8
{
    sExposeTables& o = g_ExposeTables_82BACB18;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54058);
}

void StaticInit_ExposeTables_82B02EC8() // retail 82B02EC8
{
    sExposeTables& o = g_ExposeTables_82BACB3C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54068);
}

void StaticInit_ExposeTables_82B02F98() // retail 82B02F98
{
    sExposeTables& o = g_ExposeTables_82BACB60;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080CD8;
    atexit(ExposeTablesDtor_82B54078);
}

void StaticInit_ExposeTables_82B03068() // retail 82B03068
{
    sExposeTables& o = g_ExposeTables_82BACB84;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080CD8;
    atexit(ExposeTablesDtor_82B54088);
}

void StaticInit_ExposeTables_82B03138() // retail 82B03138
{
    sExposeTables& o = g_ExposeTables_82BACBA8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080CE0;
    atexit(ExposeTablesDtor_82B54098);
}

void StaticInit_ExposeTables_82B03258() // retail 82B03258
{
    sExposeTables& o = g_ExposeTables_82BACBCC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080CE8;
    atexit(ExposeTablesDtor_82B540C0);
}

void StaticInit_ExposeTables_82B03328() // retail 82B03328
{
    sExposeTables& o = g_ExposeTables_82BACBF0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B540D0);
}

void StaticInit_ExposeTables_82B033F8() // retail 82B033F8
{
    sExposeTables& o = g_ExposeTables_82BACC14;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080CFC;
    atexit(ExposeTablesDtor_82B540E0);
}

void StaticInit_ExposeTables_82B034C8() // retail 82B034C8
{
    sExposeTables& o = g_ExposeTables_82BACC38;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D04;
    atexit(ExposeTablesDtor_82B540F0);
}

void StaticInit_ExposeTables_82B03598() // retail 82B03598
{
    sExposeTables& o = g_ExposeTables_82BACC5C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54100);
}

void StaticInit_ExposeTables_82B03668() // retail 82B03668
{
    sExposeTables& o = g_ExposeTables_82BACC80;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D0C;
    atexit(ExposeTablesDtor_82B54110);
}

void StaticInit_ExposeTables_82B03738() // retail 82B03738
{
    sExposeTables& o = g_ExposeTables_82BACCA4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54120);
}

void StaticInit_ExposeTables_82B03808() // retail 82B03808
{
    sExposeTables& o = g_ExposeTables_82BACCC8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D14;
    atexit(ExposeTablesDtor_82B54130);
}

void StaticInit_ExposeTables_82B038D8() // retail 82B038D8
{
    sExposeTables& o = g_ExposeTables_82BACCEC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54140);
}

void StaticInit_ExposeTables_82B039A8() // retail 82B039A8
{
    sExposeTables& o = g_ExposeTables_82BACD10;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54150);
}

void StaticInit_ExposeTables_82B03A78() // retail 82B03A78
{
    sExposeTables& o = g_ExposeTables_82BACD34;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54160);
}

void StaticInit_ExposeTables_82B03B48() // retail 82B03B48
{
    sExposeTables& o = g_ExposeTables_82BACD58;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D1C;
    atexit(ExposeTablesDtor_82B54170);
}

void StaticInit_ExposeTables_82B03C18() // retail 82B03C18
{
    sExposeTables& o = g_ExposeTables_82BACD7C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54180);
}

void StaticInit_ExposeTables_82B03CE8() // retail 82B03CE8
{
    sExposeTables& o = g_ExposeTables_82BACDA0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54190);
}

void StaticInit_ExposeTables_82B03DB8() // retail 82B03DB8
{
    sExposeTables& o = g_ExposeTables_82BACDC4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B541A0);
}

void StaticInit_ExposeTables_82B03E88() // retail 82B03E88
{
    sExposeTables& o = g_ExposeTables_82BACDE8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D24;
    atexit(ExposeTablesDtor_82B541B0);
}

void StaticInit_ExposeTables_82B03F58() // retail 82B03F58
{
    sExposeTables& o = g_ExposeTables_82BACE0C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B541C0);
}

void StaticInit_ExposeTables_82B04028() // retail 82B04028
{
    sExposeTables& o = g_ExposeTables_82BACE30;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B541D0);
}

void StaticInit_ExposeTables_82B040F8() // retail 82B040F8
{
    sExposeTables& o = g_ExposeTables_82BACE54;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B541E0);
}

void StaticInit_ExposeTables_82B041C8() // retail 82B041C8
{
    sExposeTables& o = g_ExposeTables_82BACE78;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D34;
    atexit(ExposeTablesDtor_82B541F0);
}

void StaticInit_ExposeTables_82B04298() // retail 82B04298
{
    sExposeTables& o = g_ExposeTables_82BACE9C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D3C;
    atexit(ExposeTablesDtor_82B54200);
}

void StaticInit_ExposeTables_82B04368() // retail 82B04368
{
    sExposeTables& o = g_ExposeTables_82BACEC0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D3C;
    atexit(ExposeTablesDtor_82B54210);
}

void StaticInit_ExposeTables_82B04438() // retail 82B04438
{
    sExposeTables& o = g_ExposeTables_82BACEE4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D44;
    atexit(ExposeTablesDtor_82B54220);
}

void StaticInit_ExposeTables_82B04508() // retail 82B04508
{
    sExposeTables& o = g_ExposeTables_82BACF08;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CA3C;
    atexit(ExposeTablesDtor_82B54230);
}

void StaticInit_ExposeTables_82B045D8() // retail 82B045D8
{
    sExposeTables& o = g_ExposeTables_82BACF2C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54240);
}

void StaticInit_ExposeTables_82B046A8() // retail 82B046A8
{
    sExposeTables& o = g_ExposeTables_82BACF50;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54250);
}

void StaticInit_ExposeTables_82B04C18() // retail 82B04C18
{
    sExposeTables& o = g_ExposeTables_82BACFAC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B54380);
}

void StaticInit_ExposeTables_82B04CE8() // retail 82B04CE8
{
    sExposeTables& o = g_ExposeTables_82BACFD0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B54390);
}

void StaticInit_ExposeTables_82B04DB8() // retail 82B04DB8
{
    sExposeTables& o = g_ExposeTables_82BACFF4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B543A0);
}

void StaticInit_ExposeTables_82B04E88() // retail 82B04E88
{
    sExposeTables& o = g_ExposeTables_82BAD018;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B543B0);
}

void StaticInit_ExposeTables_82B04F58() // retail 82B04F58
{
    sExposeTables& o = g_ExposeTables_82BAD03C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B543C0);
}

void StaticInit_ExposeTables_82B05028() // retail 82B05028
{
    sExposeTables& o = g_ExposeTables_82BAD060;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B543D0);
}

void StaticInit_ExposeTables_82B050F8() // retail 82B050F8
{
    sExposeTables& o = g_ExposeTables_82BAD084;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B543E0);
}

void StaticInit_ExposeTables_82B051C8() // retail 82B051C8
{
    sExposeTables& o = g_ExposeTables_82BAD0A8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B543F0);
}

void StaticInit_ExposeTables_82B05298() // retail 82B05298
{
    sExposeTables& o = g_ExposeTables_82BAD0CC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B54400);
}

void StaticInit_ExposeTables_82B05368() // retail 82B05368
{
    sExposeTables& o = g_ExposeTables_82BAD0F0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B54410);
}

void StaticInit_ExposeTables_82B05438() // retail 82B05438
{
    sExposeTables& o = g_ExposeTables_82BAD114;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B54420);
}

void StaticInit_ExposeTables_82B05508() // retail 82B05508
{
    sExposeTables& o = g_ExposeTables_82BAD138;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B54430);
}

void StaticInit_ExposeTables_82B055D8() // retail 82B055D8
{
    sExposeTables& o = g_ExposeTables_82BAD15C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DB4;
    atexit(ExposeTablesDtor_82B54440);
}

void StaticInit_ExposeTables_82B05998() // retail 82B05998
{
    sExposeTables& o = g_ExposeTables_82BAD180;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D4C;
    atexit(ExposeTablesDtor_82B54468);
}

void StaticInit_ExposeTables_82B05A68() // retail 82B05A68
{
    sExposeTables& o = g_ExposeTables_82BAD1A4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54478);
}

void StaticInit_ExposeTables_82B05B38() // retail 82B05B38
{
    sExposeTables& o = g_ExposeTables_82BAD1C8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D60;
    atexit(ExposeTablesDtor_82B54488);
}

void StaticInit_ExposeTables_82B05C08() // retail 82B05C08
{
    sExposeTables& o = g_ExposeTables_82BAD1EC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D60;
    atexit(ExposeTablesDtor_82B54498);
}

void StaticInit_ExposeTables_82B05CD8() // retail 82B05CD8
{
    sExposeTables& o = g_ExposeTables_82BAD210;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B544A8);
}

void StaticInit_ExposeTables_82B05DA8() // retail 82B05DA8
{
    sExposeTables& o = g_ExposeTables_82BAD234;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B544B8);
}

void StaticInit_ExposeTables_82B05E78() // retail 82B05E78
{
    sExposeTables& o = g_ExposeTables_82BAD258;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B544C8);
}

void StaticInit_ExposeTables_82B05F48() // retail 82B05F48
{
    sExposeTables& o = g_ExposeTables_82BAD27C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B544D8);
}

void StaticInit_ExposeTables_82B06018() // retail 82B06018
{
    sExposeTables& o = g_ExposeTables_82BAD2A0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B544E8);
}

void StaticInit_ExposeTables_82B060E8() // retail 82B060E8
{
    sExposeTables& o = g_ExposeTables_82BAD2C4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D68;
    atexit(ExposeTablesDtor_82B544F8);
}

void StaticInit_ExposeTables_82B061B8() // retail 82B061B8
{
    sExposeTables& o = g_ExposeTables_82BAD2E8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D70;
    atexit(ExposeTablesDtor_82B54508);
}

void StaticInit_ExposeTables_82B06288() // retail 82B06288
{
    sExposeTables& o = g_ExposeTables_82BAD30C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D78;
    atexit(ExposeTablesDtor_82B54518);
}

void StaticInit_ExposeTables_82B06608() // retail 82B06608
{
    sExposeTables& o = g_ExposeTables_82BAD330;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DBC;
    atexit(ExposeTablesDtor_82B54570);
}

void StaticInit_ExposeTables_82B066D8() // retail 82B066D8
{
    sExposeTables& o = g_ExposeTables_82BAD354;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DE8;
    atexit(ExposeTablesDtor_82B54580);
}

void StaticInit_ExposeTables_82B067A8() // retail 82B067A8
{
    sExposeTables& o = g_ExposeTables_82BAD378;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54590);
}

void StaticInit_ExposeTables_82B06878() // retail 82B06878
{
    sExposeTables& o = g_ExposeTables_82BAD39C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B545A0);
}

void StaticInit_ExposeTables_82B06948() // retail 82B06948
{
    sExposeTables& o = g_ExposeTables_82BAD3C0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B545B0);
}

void StaticInit_ExposeTables_82B06A18() // retail 82B06A18
{
    sExposeTables& o = g_ExposeTables_82BAD3E4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B545C0);
}

void StaticInit_ExposeTables_82B06AE8() // retail 82B06AE8
{
    sExposeTables& o = g_ExposeTables_82BAD408;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B545D0);
}

void StaticInit_ExposeTables_82B06BB8() // retail 82B06BB8
{
    sExposeTables& o = g_ExposeTables_82BAD42C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DF0;
    atexit(ExposeTablesDtor_82B545E0);
}

void StaticInit_ExposeTables_82B06C88() // retail 82B06C88
{
    sExposeTables& o = g_ExposeTables_82BAD450;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D3C;
    atexit(ExposeTablesDtor_82B545F0);
}

void StaticInit_ExposeTables_82B06D58() // retail 82B06D58
{
    sExposeTables& o = g_ExposeTables_82BAD474;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54600);
}

void StaticInit_ExposeTables_82B06ED0() // retail 82B06ED0
{
    sExposeTables& o = g_ExposeTables_82BAD498;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080DF8;
    atexit(ExposeTablesDtor_82B54610);
}

void StaticInit_ExposeTables_82B06FA0() // retail 82B06FA0
{
    sExposeTables& o = g_ExposeTables_82BAD4BC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8207CA70;
    atexit(ExposeTablesDtor_82B54620);
}

void StaticInit_ExposeTables_82B07070() // retail 82B07070
{
    sExposeTables& o = g_ExposeTables_82BAD4E0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080E00;
    atexit(ExposeTablesDtor_82B54630);
}

void StaticInit_ExposeTables_82B08388() // retail 82B08388
{
    sExposeTables& o = g_ExposeTables_82BAD634;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82081CC4;
    atexit(ExposeTablesDtor_82B54B10);
}

void StaticInit_ExposeTables_82B08BE0() // retail 82B08BE0
{
    sExposeTables& o = g_ExposeTables_82BAD65C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54B68);
}

void StaticInit_ExposeTables_82B08CB0() // retail 82B08CB0
{
    sExposeTables& o = g_ExposeTables_82BAD680;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54B78);
}

void StaticInit_ExposeTables_82B08D80() // retail 82B08D80
{
    sExposeTables& o = g_ExposeTables_82BAD6A4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54B88);
}

void StaticInit_ExposeTables_82B08E50() // retail 82B08E50
{
    sExposeTables& o = g_ExposeTables_82BAD6C8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54B98);
}

void StaticInit_ExposeTables_82B08F20() // retail 82B08F20
{
    sExposeTables& o = g_ExposeTables_82BAD6EC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54BA8);
}

void StaticInit_ExposeTables_82B08FF0() // retail 82B08FF0
{
    sExposeTables& o = g_ExposeTables_82BAD710;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54BB8);
}

void StaticInit_ExposeTables_82B090C0() // retail 82B090C0
{
    sExposeTables& o = g_ExposeTables_82BAD734;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54BC8);
}

void StaticInit_ExposeTables_82B09190() // retail 82B09190
{
    sExposeTables& o = g_ExposeTables_82BAD758;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54BD8);
}

void StaticInit_ExposeTables_82B09260() // retail 82B09260
{
    sExposeTables& o = g_ExposeTables_82BAD77C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54BE8);
}

void StaticInit_ExposeTables_82B09330() // retail 82B09330
{
    sExposeTables& o = g_ExposeTables_82BAD7A0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54BF8);
}

void StaticInit_ExposeTables_82B09400() // retail 82B09400
{
    sExposeTables& o = g_ExposeTables_82BAD7C4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54C08);
}

void StaticInit_ExposeTables_82B094D0() // retail 82B094D0
{
    sExposeTables& o = g_ExposeTables_82BAD7E8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54C18);
}

void StaticInit_ExposeTables_82B095A0() // retail 82B095A0
{
    sExposeTables& o = g_ExposeTables_82BAD80C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54C28);
}

void StaticInit_ExposeTables_82B09670() // retail 82B09670
{
    sExposeTables& o = g_ExposeTables_82BAD830;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54C38);
}

void StaticInit_ExposeTables_82B09740() // retail 82B09740
{
    sExposeTables& o = g_ExposeTables_82BAD854;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54C48);
}

void StaticInit_ExposeTables_82B09810() // retail 82B09810
{
    sExposeTables& o = g_ExposeTables_82BAD878;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54C58);
}

void StaticInit_ExposeTables_82B098E0() // retail 82B098E0
{
    sExposeTables& o = g_ExposeTables_82BAD89C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54C68);
}

void StaticInit_ExposeTables_82B099B0() // retail 82B099B0
{
    sExposeTables& o = g_ExposeTables_82BAD8C0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54C78);
}

void StaticInit_ExposeTables_82B09A80() // retail 82B09A80
{
    sExposeTables& o = g_ExposeTables_82BAD8E4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54C88);
}

void StaticInit_ExposeTables_82B09B50() // retail 82B09B50
{
    sExposeTables& o = g_ExposeTables_82BAD908;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54C98);
}

void StaticInit_ExposeTables_82B09C20() // retail 82B09C20
{
    sExposeTables& o = g_ExposeTables_82BAD92C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54CA8);
}

void StaticInit_ExposeTables_82B09CF0() // retail 82B09CF0
{
    sExposeTables& o = g_ExposeTables_82BAD950;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54CB8);
}

void StaticInit_ExposeTables_82B09DC0() // retail 82B09DC0
{
    sExposeTables& o = g_ExposeTables_82BAD974;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54CC8);
}

void StaticInit_ExposeTables_82B09E90() // retail 82B09E90
{
    sExposeTables& o = g_ExposeTables_82BAD998;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54CD8);
}

void StaticInit_ExposeTables_82B09F60() // retail 82B09F60
{
    sExposeTables& o = g_ExposeTables_82BAD9BC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54CE8);
}

void StaticInit_ExposeTables_82B0A030() // retail 82B0A030
{
    sExposeTables& o = g_ExposeTables_82BAD9E0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B54CF8);
}

void StaticInit_ExposeTables_82B0A100() // retail 82B0A100
{
    sExposeTables& o = g_ExposeTables_82BADA04;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82082120;
    atexit(ExposeTablesDtor_82B54D08);
}

void StaticInit_ExposeTables_82B0ADF8() // retail 82B0ADF8
{
    sExposeTables& o = g_ExposeTables_82BADAF0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B55030);
}

void StaticInit_ExposeTables_82B0B550() // retail 82B0B550
{
    sExposeTables& o = g_ExposeTables_82BADB7C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82082358;
    atexit(ExposeTablesDtor_82B551D8);
}

void StaticInit_ExposeTables_82B0C210() // retail 82B0C210
{
    sExposeTables& o = g_ExposeTables_82BADC68;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820827AC;
    atexit(ExposeTablesDtor_82B55500);
}

void StaticInit_ExposeTables_82B0C320() // retail 82B0C320
{
    sExposeTables& o = g_ExposeTables_82BADC8C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82082904;
    atexit(ExposeTablesDtor_82B55528);
}

void StaticInit_ExposeTables_82B0C5E0() // retail 82B0C5E0
{
    sExposeTables& o = g_ExposeTables_82BADCB0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8208290C;
    atexit(ExposeTablesDtor_82B55578);
}

void StaticInit_ExposeTables_82B0CBF8() // retail 82B0CBF8
{
    sExposeTables& o = g_ExposeTables_82BADD38;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82082FA8;
    atexit(ExposeTablesDtor_82B55708);
}

void StaticInit_ExposeTables_82B0CDF8() // retail 82B0CDF8
{
    sExposeTables& o = g_ExposeTables_82BADD5C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82082EF8;
    atexit(ExposeTablesDtor_82B55748);
}

void StaticInit_ExposeTables_82B0CEC8() // retail 82B0CEC8
{
    sExposeTables& o = g_ExposeTables_82BADD80;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82082FB4;
    atexit(ExposeTablesDtor_82B55758);
}

void StaticInit_ExposeTables_82B0D108() // retail 82B0D108
{
    sExposeTables& o = g_ExposeTables_82BADDA4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82082F30;
    atexit(ExposeTablesDtor_82B55778);
}

void StaticInit_ExposeTables_82B0D7F0() // retail 82B0D7F0
{
    sExposeTables& o = g_ExposeTables_82BADE2C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820840E0;
    atexit(ExposeTablesDtor_82B55920);
}

void StaticInit_ExposeTables_82B0D950() // retail 82B0D950
{
    sExposeTables& o = g_ExposeTables_82BADE50;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820840E8;
    atexit(ExposeTablesDtor_82B55930);
}

void StaticInit_ExposeTables_82B0DA70() // retail 82B0DA70
{
    sExposeTables& o = g_ExposeTables_82BADE74;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82084158;
    atexit(ExposeTablesDtor_82B55958);
}

void StaticInit_ExposeTables_82B0DC20() // retail 82B0DC20
{
    sExposeTables& o = g_ExposeTables_82BADE98;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820841A0;
    atexit(ExposeTablesDtor_82B55980);
}

void StaticInit_ExposeTables_82B0DD80() // retail 82B0DD80
{
    sExposeTables& o = g_ExposeTables_82BADEBC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82084198;
    atexit(ExposeTablesDtor_82B55990);
}

void StaticInit_ExposeTables_82B0DEE0() // retail 82B0DEE0
{
    sExposeTables& o = g_ExposeTables_82BADEE0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8208416C;
    atexit(ExposeTablesDtor_82B559A0);
}

void StaticInit_ExposeTables_82B0E0E0() // retail 82B0E0E0
{
    sExposeTables& o = g_ExposeTables_82BADF04;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82084174;
    atexit(ExposeTablesDtor_82B559D8);
}

void StaticInit_ExposeTables_82B0E240() // retail 82B0E240
{
    sExposeTables& o = g_ExposeTables_82BADF28;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82084190;
    atexit(ExposeTablesDtor_82B559E8);
}

void StaticInit_ExposeTables_82B0E420() // retail 82B0E420
{
    sExposeTables& o = g_ExposeTables_82BADF80;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82084A2C;
    atexit(ExposeTablesDtor_82B55A08);
}

void StaticInit_ExposeTables_82B10C40() // retail 82B10C40
{
    sExposeTables& o = g_ExposeTables_82BAE580;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82087DB8;
    atexit(ExposeTablesDtor_82B56690);
}

void StaticInit_ExposeTables_82B110E0() // retail 82B110E0
{
    sExposeTables& o = g_ExposeTables_82BAE5A4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8208806C;
    atexit(ExposeTablesDtor_82B566F8);
}

void StaticInit_ExposeTables_82B12F40() // retail 82B12F40
{
    sExposeTables& o = g_ExposeTables_82BAE674;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8208906C;
    atexit(ExposeTablesDtor_82B56AA0);
}

void StaticInit_ExposeTables_82B13168() // retail 82B13168
{
    sExposeTables& o = g_ExposeTables_82BAE710;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82088F0C;
    atexit(ExposeTablesDtor_82B56AC8);
}

void StaticInit_ExposeTables_82B13E00() // retail 82B13E00
{
    sExposeTables& o = g_ExposeTables_82BAE7F8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8208B22C;
    atexit(ExposeTablesDtor_82B56EF0);
}

void StaticInit_ExposeTables_82B14180() // retail 82B14180
{
    sExposeTables& o = g_ExposeTables_82BAE834;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8208B26C;
    atexit(ExposeTablesDtor_82B56F48);
}

void StaticInit_ExposeTables_82B14330() // retail 82B14330
{
    sExposeTables& o = g_ExposeTables_82BAE858;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B56F88);
}

void StaticInit_ExposeTables_82B1C9E8() // retail 82B1C9E8
{
    sExposeTables& o = g_ExposeTables_82C3E184;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82098C34;
    atexit(ExposeTablesDtor_82B5AAB8);
}

void StaticInit_ExposeTables_82B1CD80() // retail 82B1CD80
{
    sExposeTables& o = g_ExposeTables_82C3E1A8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B5AB10);
}

void StaticInit_ExposeTables_82B1CF88() // retail 82B1CF88
{
    sExposeTables& o = g_ExposeTables_82C3E1CC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B5AB68);
}

void StaticInit_ExposeTables_82B1D1C0() // retail 82B1D1C0
{
    sExposeTables& o = g_ExposeTables_82C3E200;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B5AB90);
}

void StaticInit_ExposeTables_82B1D438() // retail 82B1D438
{
    sExposeTables& o = g_ExposeTables_82C3E228;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8209B084;
    atexit(ExposeTablesDtor_82B5ABB8);
}

void StaticInit_ExposeTables_82B1D6F0() // retail 82B1D6F0
{
    sExposeTables& o = g_ExposeTables_82C3E24C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8209A3E4;
    atexit(ExposeTablesDtor_82B5AC10);
}

void StaticInit_ExposeTables_82B1D8F8() // retail 82B1D8F8
{
    sExposeTables& o = g_ExposeTables_82C3E270;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B5AC38);
}

void StaticInit_ExposeTables_82B1DD70() // retail 82B1DD70
{
    sExposeTables& o = g_ExposeTables_82C3E294;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8209DCB4;
    atexit(ExposeTablesDtor_82B5ACC0);
}

void StaticInit_ExposeTables_82B1DF78() // retail 82B1DF78
{
    sExposeTables& o = g_ExposeTables_82C3E2B8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8209C3C4;
    atexit(ExposeTablesDtor_82B5ACE8);
}

void StaticInit_ExposeTables_82B1E288() // retail 82B1E288
{
    sExposeTables& o = g_ExposeTables_82C3E2DC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82099DE4;
    atexit(ExposeTablesDtor_82B5AD10);
}

void StaticInit_ExposeTables_82B1F2C8() // retail 82B1F2C8
{
    sExposeTables& o = g_ExposeTables_82C3E3CC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_8209E01C;
    atexit(ExposeTablesDtor_82B5B0E8);
}

void StaticInit_ExposeTables_82B216A0() // retail 82B216A0
{
    sExposeTables& o = g_ExposeTables_82C3E5FC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820A1AA4;
    atexit(ExposeTablesDtor_82B5BAF0);
}

void StaticInit_ExposeTables_82B218A8() // retail 82B218A8
{
    sExposeTables& o = g_ExposeTables_82C3E620;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820A1A90;
    atexit(ExposeTablesDtor_82B5BB18);
}

void StaticInit_ExposeTables_82B24108() // retail 82B24108
{
    sExposeTables& o = g_ExposeTables_82C43218;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820A51CC;
    atexit(ExposeTablesDtor_82B5C5F0);
}

void StaticInit_ExposeTables_82B24268() // retail 82B24268
{
    sExposeTables& o = g_ExposeTables_82C4323C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820A51C4;
    atexit(ExposeTablesDtor_82B5C600);
}

void StaticInit_ExposeTables_82B243C8() // retail 82B243C8
{
    sExposeTables& o = g_ExposeTables_82C43260;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820A51A4;
    atexit(ExposeTablesDtor_82B5C610);
}

void StaticInit_ExposeTables_82B24AE8() // retail 82B24AE8
{
    sExposeTables& o = g_ExposeTables_82C4331C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820A7FC0;
    atexit(ExposeTablesDtor_82B5C7E8);
}

void StaticInit_ExposeTables_82B24BF8() // retail 82B24BF8
{
    sExposeTables& o = g_ExposeTables_82C4336C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820A8584;
    atexit(ExposeTablesDtor_82B5C870);
}

void StaticInit_ExposeTables_82B298F0() // retail 82B298F0
{
    sExposeTables& o = g_ExposeTables_82C6268C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820AFCA4;
    atexit(ExposeTablesDtor_82B5DCA8);
}

void StaticInit_ExposeTables_82B2A450() // retail 82B2A450
{
    sExposeTables& o = g_ExposeTables_82C62774;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820B4B3C;
    atexit(ExposeTablesDtor_82B5DE98);
}

void StaticInit_ExposeTables_82B2A698() // retail 82B2A698
{
    sExposeTables& o = g_ExposeTables_82C62798;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820B5068;
    atexit(ExposeTablesDtor_82B5DED8);
}

void StaticInit_ExposeTables_82B2C040() // retail 82B2C040
{
    sExposeTables& o = g_ExposeTables_82C62844;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820B50F4;
    atexit(ExposeTablesDtor_82B5E7F8);
}

void StaticInit_ExposeTables_82B2D908() // retail 82B2D908
{
    sExposeTables& o = g_ExposeTables_82C62AFC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820BC674;
    atexit(ExposeTablesDtor_82B5ED58);
}

void StaticInit_ExposeTables_82B2E930() // retail 82B2E930
{
    sExposeTables& o = g_ExposeTables_82C62B90;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820BCED4;
    atexit(ExposeTablesDtor_82B5FC00);
}

void StaticInit_ExposeTables_82B2F2D8() // retail 82B2F2D8
{
    sExposeTables& o = g_ExposeTables_82C62C24;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820BEA24;
    atexit(ExposeTablesDtor_82B5FDE8);
}

void StaticInit_ExposeTables_82B2F8D0() // retail 82B2F8D0
{
    sExposeTables& o = g_ExposeTables_82C62C48;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820C0528;
    atexit(ExposeTablesDtor_82B5FED0);
}

void StaticInit_ExposeTables_82B2FFB0() // retail 82B2FFB0
{
    sExposeTables& o = g_ExposeTables_82C62C6C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820C10BC;
    atexit(ExposeTablesDtor_82B5FF28);
}

void StaticInit_ExposeTables_82B30500() // retail 82B30500
{
    sExposeTables& o = g_ExposeTables_82C62CB0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820C1918;
    atexit(ExposeTablesDtor_82B5FF68);
}

void StaticInit_ExposeTables_82B309A8() // retail 82B309A8
{
    sExposeTables& o = g_ExposeTables_82C62CD4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B60210);
}

void StaticInit_ExposeTables_82B30C60() // retail 82B30C60
{
    sExposeTables& o = g_ExposeTables_82C62CF8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820C2540;
    atexit(ExposeTablesDtor_82B60238);
}

void StaticInit_ExposeTables_82B30EC0() // retail 82B30EC0
{
    sExposeTables& o = g_ExposeTables_82C62D1C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B60260);
}

void StaticInit_ExposeTables_82B31390() // retail 82B31390
{
    sExposeTables& o = g_ExposeTables_82C62D40;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B602A0);
}

void StaticInit_ExposeTables_82B31460() // retail 82B31460
{
    sExposeTables& o = g_ExposeTables_82C62D64;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B602B0);
}

void StaticInit_ExposeTables_82B31530() // retail 82B31530
{
    sExposeTables& o = g_ExposeTables_82C62D88;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B602C0);
}

void StaticInit_ExposeTables_82B31600() // retail 82B31600
{
    sExposeTables& o = g_ExposeTables_82C62DAC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B602D0);
}

void StaticInit_ExposeTables_82B366E8() // retail 82B366E8
{
    sExposeTables& o = g_ExposeTables_82C635BC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820C7CE8;
    atexit(ExposeTablesDtor_82B617D8);
}

void StaticInit_ExposeTables_82B367B8() // retail 82B367B8
{
    sExposeTables& o = g_ExposeTables_82C635E0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820C7D18;
    atexit(ExposeTablesDtor_82B617E8);
}

void StaticInit_ExposeTables_82B37798() // retail 82B37798
{
    sExposeTables& o = g_ExposeTables_82C63744;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820C9280;
    atexit(ExposeTablesDtor_82B61B28);
}

void StaticInit_ExposeTables_82B379A8() // retail 82B379A8
{
    sExposeTables& o = g_ExposeTables_82C63768;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820C9260;
    atexit(ExposeTablesDtor_82B61B70);
}

void StaticInit_ExposeTables_82B37FD8() // retail 82B37FD8
{
    sExposeTables& o = g_ExposeTables_82C638A4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B61F60);
}

void StaticInit_ExposeTables_82B38790() // retail 82B38790
{
    sExposeTables& o = g_ExposeTables_82C63958;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B62148);
}

void StaticInit_ExposeTables_82B38860() // retail 82B38860
{
    sExposeTables& o = g_ExposeTables_82C6397C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B62158);
}

void StaticInit_ExposeTables_82B38930() // retail 82B38930
{
    sExposeTables& o = g_ExposeTables_82C639A0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820C9928;
    atexit(ExposeTablesDtor_82B62168);
}

void StaticInit_ExposeTables_82B38A00() // retail 82B38A00
{
    sExposeTables& o = g_ExposeTables_82C639C4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B62178);
}

void StaticInit_ExposeTables_82B38D08() // retail 82B38D08
{
    sExposeTables& o = g_ExposeTables_82C639E8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820C9824;
    atexit(ExposeTablesDtor_82B621C0);
}

void StaticInit_ExposeTables_82B38DD8() // retail 82B38DD8
{
    sExposeTables& o = g_ExposeTables_82C63A0C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820C98B4;
    atexit(ExposeTablesDtor_82B621D0);
}

void StaticInit_ExposeTables_82B3AB98() // retail 82B3AB98
{
    sExposeTables& o = g_ExposeTables_82C63C18;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820CA478;
    atexit(ExposeTablesDtor_82B62B18);
}

void StaticInit_ExposeTables_82B40270() // retail 82B40270
{
    sExposeTables& o = g_ExposeTables_82C70BF0;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820D95A4;
    atexit(ExposeTablesDtor_82B63930);
}

void StaticInit_ExposeTables_82B40420() // retail 82B40420
{
    sExposeTables& o = g_ExposeTables_82C70C14;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820D95AC;
    atexit(ExposeTablesDtor_82B63950);
}

void StaticInit_ExposeTables_82B40B48() // retail 82B40B48
{
    sExposeTables& o = g_ExposeTables_82CF6E60;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820D9E48;
    atexit(ExposeTablesDtor_82B63A10);
}

void StaticInit_ExposeTables_82B42938() // retail 82B42938
{
    sExposeTables& o = g_ExposeTables_82CFE024;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820DBD60;
    atexit(ExposeTablesDtor_82B64410);
}

void StaticInit_ExposeTables_82B431F0() // retail 82B431F0
{
    sExposeTables& o = g_ExposeTables_82CFE0AC;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820E6E44;
    atexit(ExposeTablesDtor_82B645F8);
}

void StaticInit_ExposeTables_82B44A00() // retail 82B44A00
{
    sExposeTables& o = g_ExposeTables_82CFE230;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820E7EBC;
    atexit(ExposeTablesDtor_82B64BD0);
}

void StaticInit_ExposeTables_82B44BB0() // retail 82B44BB0
{
    sExposeTables& o = g_ExposeTables_82CFE254;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820E80A4;
    atexit(ExposeTablesDtor_82B64BF0);
}

void StaticInit_ExposeTables_82B44DF0() // retail 82B44DF0
{
    sExposeTables& o = g_ExposeTables_82CFE278;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820E80AC;
    atexit(ExposeTablesDtor_82B64C10);
}

void StaticInit_ExposeTables_82B45110() // retail 82B45110
{
    sExposeTables& o = g_ExposeTables_82CFE29C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820E7F88;
    atexit(ExposeTablesDtor_82B64C48);
}

void StaticInit_ExposeTables_82B45418() // retail 82B45418
{
    sExposeTables& o = g_ExposeTables_82CFE2C4;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_820E7FB4;
    atexit(ExposeTablesDtor_82B64C80);
}

void StaticInit_ExposeTables_82B454E8() // retail 82B454E8
{
    sExposeTables& o = g_ExposeTables_82CFE2E8;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B64C90);
}

void StaticInit_ExposeTables_82B455B8() // retail 82B455B8
{
    sExposeTables& o = g_ExposeTables_82CFE30C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B64CA0);
}

void StaticInit_ExposeTables_82B45688() // retail 82B45688
{
    sExposeTables& o = g_ExposeTables_82CFE330;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B64CB0);
}

void StaticInit_ExposeTables_82B45758() // retail 82B45758
{
    sExposeTables& o = g_ExposeTables_82CFE354;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B64CC0);
}

void StaticInit_ExposeTables_82B45828() // retail 82B45828
{
    sExposeTables& o = g_ExposeTables_82CFE378;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B64CD0);
}

void StaticInit_ExposeTables_82B458F8() // retail 82B458F8
{
    sExposeTables& o = g_ExposeTables_82CFE39C;
    unsigned ha = (unsigned)sub_825640B0(&o.a, 1);
    if (ha) *(unsigned*)ha = ha;
    unsigned* qa = (unsigned*)(ha + 4); if (qa) *qa = ha;
    o.a.head = (int*)ha;
    o.a.size = 0;
    unsigned hb = (unsigned)sub_825640B0(&o.b, 1);
    if (hb) *(unsigned*)hb = hb;
    unsigned* qb = (unsigned*)(hb + 4); if (qb) *qb = hb;
    o.b.head = (int*)hb;
    o.b.size = 0;
    sExposeManagerView* m = sub_825608A8();
    if (m->pRegistry3End) *m->pRegistry3End = &o;
    m->pRegistry3End = m->pRegistry3End + 1;
    o.vtbl = g_ExposeVtbl_82080D2C;
    atexit(ExposeTablesDtor_82B64CE0);
}

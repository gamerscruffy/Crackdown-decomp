// Vehicle part-name string arrays (cString[N]); a header static of an unknown vehicle/part-name header, one copy per including TU.
// BYTE BLOCKER: our loop pointer anchors at the length field (addi r11,r31,+0x10 higher than retail); everything else matches.
// Wide literals are built with basic_string<wchar_t>(const wchar_t*) 8213BF98, narrow ones with cString(const char*) 8213C638;
// the remaining slots are default-constructed (empty string, capacity 7). PROVISIONAL names; objects keep their retail addresses.
extern "C" int atexit(void (__cdecl*)(void));
extern void* StaticCall_8213BF98(void*, void*); // retail 8213BF98
extern void* StaticCall_8213C638(void*, void*); // retail 8213C638
struct PartNameSlot { short m_Chars; char pad[14]; int m_Len; int m_Cap; int m_Tail; }; // anchored at the _Bx buffer (string +4)

extern char g_PartLit_82073CEC[]; // retail 82073CEC
extern char g_PartLit_82073D08[]; // retail 82073D08
extern char g_PartLit_82073DE4[]; // retail 82073DE4
extern char g_PartLit_82073E08[]; // retail 82073E08
extern char g_PartLit_82073E20[]; // retail 82073E20
extern char g_PartLit_82073E38[]; // retail 82073E38
extern char g_PartLit_82073E50[]; // retail 82073E50
extern char g_PartLit_82073E68[]; // retail 82073E68
extern char g_PartLit_82073E80[]; // retail 82073E80
extern char g_PartLit_82073E98[]; // retail 82073E98
extern char g_PartLit_82073EB0[]; // retail 82073EB0
extern char g_PartLit_82073EC8[]; // retail 82073EC8
extern char g_PartLit_82073EE0[]; // retail 82073EE0
extern char g_PartLit_82073F08[]; // retail 82073F08
extern char g_PartLit_82073F30[]; // retail 82073F30
extern char g_PartLit_82073F58[]; // retail 82073F58
extern char g_PartLit_82073F80[]; // retail 82073F80
extern char g_PartLit_82073FA4[]; // retail 82073FA4
extern char g_PartLit_82073FC8[]; // retail 82073FC8
extern char g_PartLit_82073FF0[]; // retail 82073FF0
extern char g_PartLit_82074018[]; // retail 82074018
extern char g_PartLit_82074040[]; // retail 82074040
extern char g_PartLit_82074068[]; // retail 82074068
extern char g_PartLit_82074090[]; // retail 82074090
extern char g_PartLit_820740B8[]; // retail 820740B8
extern char g_PartLit_820740DC[]; // retail 820740DC
extern char g_PartLit_82074100[]; // retail 82074100
extern char g_PartLit_82074128[]; // retail 82074128
extern char g_PartLit_82074150[]; // retail 82074150
extern char g_PartLit_82074178[]; // retail 82074178
extern char g_PartLit_820741A0[]; // retail 820741A0
extern char g_PartLit_820741C8[]; // retail 820741C8
extern char g_PartLit_820741F0[]; // retail 820741F0
extern char g_PartLit_82074214[]; // retail 82074214
extern char g_PartLit_82074238[]; // retail 82074238
extern char g_PartLit_82074260[]; // retail 82074260
extern char g_PartLit_82074288[]; // retail 82074288
extern char g_PartLit_820742B0[]; // retail 820742B0
extern char g_PartLit_820742D8[]; // retail 820742D8
extern char g_PartLit_82074300[]; // retail 82074300
extern char g_PartLit_82074328[]; // retail 82074328
extern char g_PartLit_8207434C[]; // retail 8207434C
extern char g_PartLit_82074370[]; // retail 82074370
extern char g_PartLit_82074398[]; // retail 82074398
extern char g_PartLit_820743C0[]; // retail 820743C0
extern char g_PartLit_820743D8[]; // retail 820743D8
extern char g_PartLit_820743F0[]; // retail 820743F0
extern char g_PartLit_82074404[]; // retail 82074404
extern char g_PartLit_82074410[]; // retail 82074410
extern char g_PartLit_82074418[]; // retail 82074418
extern char g_PartNames_82DE6D90[]; // retail 82DE6D90
extern char g_PartNames_82DE7308[]; // retail 82DE7308
extern char g_PartNames_82DE7DC0[]; // retail 82DE7DC0
extern char g_PartNames_82DE8948[]; // retail 82DE8948
extern char g_PartNames_82DE8EC0[]; // retail 82DE8EC0
extern char g_PartNames_82DE9978[]; // retail 82DE9978
extern char g_PartNames_82DEE7A0[]; // retail 82DEE7A0
extern char g_PartNames_82DEED18[]; // retail 82DEED18
extern char g_PartNames_82DEF7D0[]; // retail 82DEF7D0
extern char g_PartNames_82DF0530[]; // retail 82DF0530
extern char g_PartNames_82DF0AA8[]; // retail 82DF0AA8
extern char g_PartNames_82DF1560[]; // retail 82DF1560
extern char g_PartNames_82DF3DA8[]; // retail 82DF3DA8
extern char g_PartNames_82DF4330[]; // retail 82DF4330
extern char g_PartNames_82DF4DE8[]; // retail 82DF4DE8
extern char g_PartNames_82DF6318[]; // retail 82DF6318
extern char g_PartNames_82DF6890[]; // retail 82DF6890
extern char g_PartNames_82DF7348[]; // retail 82DF7348
extern char g_PartNames_82DFB4D8[]; // retail 82DFB4D8
extern char g_PartNames_82DFBA50[]; // retail 82DFBA50
extern char g_PartNames_82DFC508[]; // retail 82DFC508
extern char g_PartNames_82E32940[]; // retail 82E32940
extern char g_PartNames_82E32EB8[]; // retail 82E32EB8
extern char g_PartNames_82E33970[]; // retail 82E33970
extern char g_PartNames_82E54610[]; // retail 82E54610
extern char g_PartNames_82E54B88[]; // retail 82E54B88
extern char g_PartNames_82E55640[]; // retail 82E55640
extern char g_PartNames_82E56168[]; // retail 82E56168
extern char g_PartNames_82E566E0[]; // retail 82E566E0
extern char g_PartNames_82E57198[]; // retail 82E57198
extern char g_PartNames_82E57CC0[]; // retail 82E57CC0
extern char g_PartNames_82E58238[]; // retail 82E58238
extern char g_PartNames_82E58CF0[]; // retail 82E58CF0
extern char g_PartNames_82E597F0[]; // retail 82E597F0
extern char g_PartNames_82E59D68[]; // retail 82E59D68
extern char g_PartNames_82E5A820[]; // retail 82E5A820
extern char g_PartNames_82E5B400[]; // retail 82E5B400
extern char g_PartNames_82E5B978[]; // retail 82E5B978
extern char g_PartNames_82E5C430[]; // retail 82E5C430
extern char g_PartNames_82E60210[]; // retail 82E60210
extern char g_PartNames_82E60788[]; // retail 82E60788
extern char g_PartNames_82E61240[]; // retail 82E61240
extern char g_PartNames_8305DF78[]; // retail 8305DF78
extern char g_PartNames_8305E4F0[]; // retail 8305E4F0
extern char g_PartNames_8305EFA8[]; // retail 8305EFA8
extern char g_PartNames_8305FA88[]; // retail 8305FA88
extern char g_PartNames_83060000[]; // retail 83060000
extern char g_PartNames_83060AB8[]; // retail 83060AB8
extern char g_PartNames_830615D0[]; // retail 830615D0
extern char g_PartNames_83061B48[]; // retail 83061B48
extern char g_PartNames_83062600[]; // retail 83062600
extern char g_PartNames_830630B8[]; // retail 830630B8
extern char g_PartNames_83063640[]; // retail 83063640
extern char g_PartNames_830640F8[]; // retail 830640F8
extern char g_PartNames_83064C00[]; // retail 83064C00
extern char g_PartNames_83065178[]; // retail 83065178
extern char g_PartNames_83065C30[]; // retail 83065C30
extern char g_PartNames_830667D0[]; // retail 830667D0
extern char g_PartNames_83066D48[]; // retail 83066D48
extern char g_PartNames_83067800[]; // retail 83067800
extern char g_PartNames_8306BCE0[]; // retail 8306BCE0
extern char g_PartNames_8306C258[]; // retail 8306C258
extern char g_PartNames_8306CD10[]; // retail 8306CD10
extern char g_PartNames_83071138[]; // retail 83071138
extern char g_PartNames_830716B0[]; // retail 830716B0
extern char g_PartNames_83072168[]; // retail 83072168
extern char g_PartNames_83074800[]; // retail 83074800
extern char g_PartNames_83074D78[]; // retail 83074D78
extern char g_PartNames_83075830[]; // retail 83075830
extern char g_PartNames_8307DB50[]; // retail 8307DB50
extern char g_PartNames_8307E0C8[]; // retail 8307E0C8
extern char g_PartNames_8307EB80[]; // retail 8307EB80
extern char g_PartNames_83081248[]; // retail 83081248
extern char g_PartNames_830817C0[]; // retail 830817C0
extern char g_PartNames_83082278[]; // retail 83082278
extern char g_PartNames_83083B70[]; // retail 83083B70
extern char g_PartNames_830840E8[]; // retail 830840E8
extern char g_PartNames_83084BA0[]; // retail 83084BA0
extern char g_PartNames_830856A8[]; // retail 830856A8
extern char g_PartNames_83085C20[]; // retail 83085C20
extern char g_PartNames_830866D8[]; // retail 830866D8
extern char g_PartNames_830871B8[]; // retail 830871B8
extern char g_PartNames_83087730[]; // retail 83087730
extern char g_PartNames_830881E8[]; // retail 830881E8
extern char g_PartNames_8308A830[]; // retail 8308A830
extern char g_PartNames_8308ADA8[]; // retail 8308ADA8
extern char g_PartNames_8308B860[]; // retail 8308B860
extern char g_PartNames_8308C378[]; // retail 8308C378
extern char g_PartNames_8308C8F0[]; // retail 8308C8F0
extern char g_PartNames_8308D3A8[]; // retail 8308D3A8
extern char g_PartNames_8308FA40[]; // retail 8308FA40
extern char g_PartNames_8308FFB8[]; // retail 8308FFB8
extern char g_PartNames_83090A70[]; // retail 83090A70
extern char g_PartNames_83091570[]; // retail 83091570
extern char g_PartNames_83091AE8[]; // retail 83091AE8
extern char g_PartNames_830925A0[]; // retail 830925A0
extern char g_PartNames_8309E258[]; // retail 8309E258
extern char g_PartNames_8309E7E0[]; // retail 8309E7E0
extern char g_PartNames_8309F298[]; // retail 8309F298
extern char g_PartNames_8309FD80[]; // retail 8309FD80
extern char g_PartNames_830A02F8[]; // retail 830A02F8
extern char g_PartNames_830A0DB0[]; // retail 830A0DB0
extern char g_PartNames_830B3958[]; // retail 830B3958
extern char g_PartNames_830B3ED0[]; // retail 830B3ED0
extern char g_PartNames_830B4988[]; // retail 830B4988
extern char g_PartNames_830B5470[]; // retail 830B5470
extern char g_PartNames_830B59E8[]; // retail 830B59E8
extern char g_PartNames_830B64A0[]; // retail 830B64A0
extern char g_PartNames_830B8C48[]; // retail 830B8C48
extern char g_PartNames_830B91C0[]; // retail 830B91C0
extern char g_PartNames_830B9C78[]; // retail 830B9C78
extern char g_PartNames_830BA900[]; // retail 830BA900
extern char g_PartNames_830BAE78[]; // retail 830BAE78
extern char g_PartNames_830BB930[]; // retail 830BB930
extern char g_PartNames_830C0690[]; // retail 830C0690
extern char g_PartNames_830C0C08[]; // retail 830C0C08
extern char g_PartNames_830C16C0[]; // retail 830C16C0
extern char g_PartNames_830C2178[]; // retail 830C2178
extern char g_PartNames_830C2700[]; // retail 830C2700
extern char g_PartNames_830C31B8[]; // retail 830C31B8
extern char g_PartNames_830C5800[]; // retail 830C5800
extern char g_PartNames_830C5D78[]; // retail 830C5D78
extern char g_PartNames_830C6830[]; // retail 830C6830
extern char g_PartNames_830C7630[]; // retail 830C7630
extern char g_PartNames_830C7BA8[]; // retail 830C7BA8
extern char g_PartNames_830C8660[]; // retail 830C8660
extern char g_PartNames_831984D8[]; // retail 831984D8
extern char g_PartNames_83198A50[]; // retail 83198A50
extern char g_PartNames_83199508[]; // retail 83199508
extern char g_PartNames_8319D738[]; // retail 8319D738
extern char g_PartNames_8319DCB0[]; // retail 8319DCB0
extern char g_PartNames_8319E768[]; // retail 8319E768
extern char g_PartNames_831A2B48[]; // retail 831A2B48
extern char g_PartNames_831A30C0[]; // retail 831A30C0
extern char g_PartNames_831A3B78[]; // retail 831A3B78
extern void StaticDtorThunk_82B523C8(); // retail 82B523C8
extern void StaticDtorThunk_82B52440(); // retail 82B52440
extern void StaticDtorThunk_82B524B8(); // retail 82B524B8
extern void StaticDtorThunk_82B525C0(); // retail 82B525C0
extern void StaticDtorThunk_82B52638(); // retail 82B52638
extern void StaticDtorThunk_82B526B0(); // retail 82B526B0
extern void StaticDtorThunk_82B53648(); // retail 82B53648
extern void StaticDtorThunk_82B536C0(); // retail 82B536C0
extern void StaticDtorThunk_82B53738(); // retail 82B53738
extern void StaticDtorThunk_82B53870(); // retail 82B53870
extern void StaticDtorThunk_82B538E8(); // retail 82B538E8
extern void StaticDtorThunk_82B53960(); // retail 82B53960
extern void StaticDtorThunk_82B53E28(); // retail 82B53E28
extern void StaticDtorThunk_82B53EA0(); // retail 82B53EA0
extern void StaticDtorThunk_82B53F18(); // retail 82B53F18
extern void StaticDtorThunk_82B54658(); // retail 82B54658
extern void StaticDtorThunk_82B546D0(); // retail 82B546D0
extern void StaticDtorThunk_82B54748(); // retail 82B54748
extern void StaticDtorThunk_82B54D30(); // retail 82B54D30
extern void StaticDtorThunk_82B54DA8(); // retail 82B54DA8
extern void StaticDtorThunk_82B54E20(); // retail 82B54E20
extern void StaticDtorThunk_82B55C50(); // retail 82B55C50
extern void StaticDtorThunk_82B55CC8(); // retail 82B55CC8
extern void StaticDtorThunk_82B55D40(); // retail 82B55D40
extern void StaticDtorThunk_82B57658(); // retail 82B57658
extern void StaticDtorThunk_82B576D0(); // retail 82B576D0
extern void StaticDtorThunk_82B57748(); // retail 82B57748
extern void StaticDtorThunk_82B57808(); // retail 82B57808
extern void StaticDtorThunk_82B57880(); // retail 82B57880
extern void StaticDtorThunk_82B578F8(); // retail 82B578F8
extern void StaticDtorThunk_82B579C0(); // retail 82B579C0
extern void StaticDtorThunk_82B57A38(); // retail 82B57A38
extern void StaticDtorThunk_82B57AB0(); // retail 82B57AB0
extern void StaticDtorThunk_82B57B58(); // retail 82B57B58
extern void StaticDtorThunk_82B57BD0(); // retail 82B57BD0
extern void StaticDtorThunk_82B57C48(); // retail 82B57C48
extern void StaticDtorThunk_82B57DC8(); // retail 82B57DC8
extern void StaticDtorThunk_82B57E40(); // retail 82B57E40
extern void StaticDtorThunk_82B57EB8(); // retail 82B57EB8
extern void StaticDtorThunk_82B59730(); // retail 82B59730
extern void StaticDtorThunk_82B597A8(); // retail 82B597A8
extern void StaticDtorThunk_82B59820(); // retail 82B59820
extern void StaticDtorThunk_82B59A48(); // retail 82B59A48
extern void StaticDtorThunk_82B59AC0(); // retail 82B59AC0
extern void StaticDtorThunk_82B59B38(); // retail 82B59B38
extern void StaticDtorThunk_82B59BC8(); // retail 82B59BC8
extern void StaticDtorThunk_82B59C40(); // retail 82B59C40
extern void StaticDtorThunk_82B59CB8(); // retail 82B59CB8
extern void StaticDtorThunk_82B59D60(); // retail 82B59D60
extern void StaticDtorThunk_82B59DD8(); // retail 82B59DD8
extern void StaticDtorThunk_82B59E50(); // retail 82B59E50
extern void StaticDtorThunk_82B59EE0(); // retail 82B59EE0
extern void StaticDtorThunk_82B59F58(); // retail 82B59F58
extern void StaticDtorThunk_82B59FD0(); // retail 82B59FD0
extern void StaticDtorThunk_82B5A078(); // retail 82B5A078
extern void StaticDtorThunk_82B5A0F0(); // retail 82B5A0F0
extern void StaticDtorThunk_82B5A168(); // retail 82B5A168
extern void StaticDtorThunk_82B5A5C8(); // retail 82B5A5C8
extern void StaticDtorThunk_82B5A640(); // retail 82B5A640
extern void StaticDtorThunk_82B5A6B8(); // retail 82B5A6B8
extern void StaticDtorThunk_82B5AD80(); // retail 82B5AD80
extern void StaticDtorThunk_82B5ADF8(); // retail 82B5ADF8
extern void StaticDtorThunk_82B5AE70(); // retail 82B5AE70
extern void StaticDtorThunk_82B5B718(); // retail 82B5B718
extern void StaticDtorThunk_82B5B790(); // retail 82B5B790
extern void StaticDtorThunk_82B5B808(); // retail 82B5B808
extern void StaticDtorThunk_82B5BB40(); // retail 82B5BB40
extern void StaticDtorThunk_82B5BBB8(); // retail 82B5BBB8
extern void StaticDtorThunk_82B5BC30(); // retail 82B5BC30
extern void StaticDtorThunk_82B5C278(); // retail 82B5C278
extern void StaticDtorThunk_82B5C2F0(); // retail 82B5C2F0
extern void StaticDtorThunk_82B5C368(); // retail 82B5C368
extern void StaticDtorThunk_82B5C680(); // retail 82B5C680
extern void StaticDtorThunk_82B5C6F8(); // retail 82B5C6F8
extern void StaticDtorThunk_82B5C770(); // retail 82B5C770
extern void StaticDtorThunk_82B5C9E0(); // retail 82B5C9E0
extern void StaticDtorThunk_82B5CA58(); // retail 82B5CA58
extern void StaticDtorThunk_82B5CAD0(); // retail 82B5CAD0
extern void StaticDtorThunk_82B5CC48(); // retail 82B5CC48
extern void StaticDtorThunk_82B5CCC0(); // retail 82B5CCC0
extern void StaticDtorThunk_82B5CD38(); // retail 82B5CD38
extern void StaticDtorThunk_82B5CDC8(); // retail 82B5CDC8
extern void StaticDtorThunk_82B5CE40(); // retail 82B5CE40
extern void StaticDtorThunk_82B5CEB8(); // retail 82B5CEB8
extern void StaticDtorThunk_82B5D120(); // retail 82B5D120
extern void StaticDtorThunk_82B5D198(); // retail 82B5D198
extern void StaticDtorThunk_82B5D210(); // retail 82B5D210
extern void StaticDtorThunk_82B5D2D0(); // retail 82B5D2D0
extern void StaticDtorThunk_82B5D348(); // retail 82B5D348
extern void StaticDtorThunk_82B5D3C0(); // retail 82B5D3C0
extern void StaticDtorThunk_82B5D640(); // retail 82B5D640
extern void StaticDtorThunk_82B5D6B8(); // retail 82B5D6B8
extern void StaticDtorThunk_82B5D730(); // retail 82B5D730
extern void StaticDtorThunk_82B5D7D8(); // retail 82B5D7D8
extern void StaticDtorThunk_82B5D850(); // retail 82B5D850
extern void StaticDtorThunk_82B5D8C8(); // retail 82B5D8C8
extern void StaticDtorThunk_82B5E8C0(); // retail 82B5E8C0
extern void StaticDtorThunk_82B5E938(); // retail 82B5E938
extern void StaticDtorThunk_82B5E9B0(); // retail 82B5E9B0
extern void StaticDtorThunk_82B5EA28(); // retail 82B5EA28
extern void StaticDtorThunk_82B5EAA0(); // retail 82B5EAA0
extern void StaticDtorThunk_82B5EB18(); // retail 82B5EB18
extern void StaticDtorThunk_82B60F00(); // retail 82B60F00
extern void StaticDtorThunk_82B60F78(); // retail 82B60F78
extern void StaticDtorThunk_82B60FF0(); // retail 82B60FF0
extern void StaticDtorThunk_82B610D0(); // retail 82B610D0
extern void StaticDtorThunk_82B61148(); // retail 82B61148
extern void StaticDtorThunk_82B611C0(); // retail 82B611C0
extern void StaticDtorThunk_82B61630(); // retail 82B61630
extern void StaticDtorThunk_82B616A8(); // retail 82B616A8
extern void StaticDtorThunk_82B61720(); // retail 82B61720
extern void StaticDtorThunk_82B61810(); // retail 82B61810
extern void StaticDtorThunk_82B61888(); // retail 82B61888
extern void StaticDtorThunk_82B61900(); // retail 82B61900
extern void StaticDtorThunk_82B622C0(); // retail 82B622C0
extern void StaticDtorThunk_82B62338(); // retail 82B62338
extern void StaticDtorThunk_82B623B0(); // retail 82B623B0
extern void StaticDtorThunk_82B62428(); // retail 82B62428
extern void StaticDtorThunk_82B624A0(); // retail 82B624A0
extern void StaticDtorThunk_82B62518(); // retail 82B62518
extern void StaticDtorThunk_82B62748(); // retail 82B62748
extern void StaticDtorThunk_82B627C0(); // retail 82B627C0
extern void StaticDtorThunk_82B62838(); // retail 82B62838
extern void StaticDtorThunk_82B628F0(); // retail 82B628F0
extern void StaticDtorThunk_82B62968(); // retail 82B62968
extern void StaticDtorThunk_82B629E0(); // retail 82B629E0
extern void StaticDtorThunk_82B640D8(); // retail 82B640D8
extern void StaticDtorThunk_82B64150(); // retail 82B64150
extern void StaticDtorThunk_82B641C8(); // retail 82B641C8
extern void StaticDtorThunk_82B646A0(); // retail 82B646A0
extern void StaticDtorThunk_82B64718(); // retail 82B64718
extern void StaticDtorThunk_82B64790(); // retail 82B64790
extern void StaticDtorThunk_82B64D30(); // retail 82B64D30
extern void StaticDtorThunk_82B64DA8(); // retail 82B64DA8
extern void StaticDtorThunk_82B64E20(); // retail 82B64E20

void StaticInit_PartNames_82AF9970() // retail 82AF9970
{
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82DE6D90 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DE6D90 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B523C8);
}

void StaticInit_PartNames_82AFA098() // retail 82AFA098
{
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8948 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DE8948 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B525C0);
}

void StaticInit_PartNames_82AFF730() // retail 82AFF730
{
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82DEE7A0 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DEE7A0 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B53648);
}

void StaticInit_PartNames_82B001E8() // retail 82B001E8
{
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0530 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DF0530 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B53870);
}

void StaticInit_PartNames_82B01838() // retail 82B01838
{
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82DF3DA8 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DF3DA8 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B53E28);
}

void StaticInit_PartNames_82B07220() // retail 82B07220
{
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6318 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DF6318 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B54658);
}

void StaticInit_PartNames_82B0A340() // retail 82B0A340
{
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82DFB4D8 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DFB4D8 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B54D30);
}

void StaticInit_PartNames_82B0F1B8() // retail 82B0F1B8
{
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82E32940 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E32940 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B55C50);
}

void StaticInit_PartNames_82B15AF0() // retail 82B15AF0
{
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82E54610 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E54610 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B57658);
}

void StaticInit_PartNames_82B16130() // retail 82B16130
{
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82E56168 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E56168 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B57808);
}

void StaticInit_PartNames_82B167A8() // retail 82B167A8
{
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82E57CC0 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E57CC0 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B579C0);
}

void StaticInit_PartNames_82B16D30() // retail 82B16D30
{
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82E597F0 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E597F0 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B57B58);
}

void StaticInit_PartNames_82B17390() // retail 82B17390
{
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B400 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E5B400 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B57DC8);
}

void StaticInit_PartNames_82B18C60() // retail 82B18C60
{
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_82E60210 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E60210 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59730);
}

void StaticInit_PartNames_82B19588() // retail 82B19588
{
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_8305DF78 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8305DF78 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59A48);
}

void StaticInit_PartNames_82B19AD0() // retail 82B19AD0
{
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_8305FA88 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8305FA88 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59BC8);
}

void StaticInit_PartNames_82B1A058() // retail 82B1A058
{
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_830615D0 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830615D0 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59D60);
}

void StaticInit_PartNames_82B1A530() // retail 82B1A530
{
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_830630B8 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830630B8 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59EE0);
}

void StaticInit_PartNames_82B1AAB8() // retail 82B1AAB8
{
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_83064C00 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83064C00 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5A078);
}

void StaticInit_PartNames_82B1B538() // retail 82B1B538
{
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_830667D0 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830667D0 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5A5C8);
}

void StaticInit_PartNames_82B1E610() // retail 82B1E610
{
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_8306BCE0 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8306BCE0 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5AD80);
}

void StaticInit_PartNames_82B20B08() // retail 82B20B08
{
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_83071138 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83071138 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5B718);
}

void StaticInit_PartNames_82B21B08() // retail 82B21B08
{
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_83074800 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83074800 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5BB40);
}

void StaticInit_PartNames_82B235A8() // retail 82B235A8
{
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_8307DB50 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8307DB50 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5C278);
}

void StaticInit_PartNames_82B24680() // retail 82B24680
{
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_83081248 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83081248 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5C680);
}

void StaticInit_PartNames_82B252F8() // retail 82B252F8
{
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_83083B70 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83083B70 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5C9E0);
}

void StaticInit_PartNames_82B258C8() // retail 82B258C8
{
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_830856A8 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830856A8 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5CC48);
}

void StaticInit_PartNames_82B25E10() // retail 82B25E10
{
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_830871B8 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830871B8 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5CDC8);
}

void StaticInit_PartNames_82B269B0() // retail 82B269B0
{
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_8308A830 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8308A830 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5D120);
}

void StaticInit_PartNames_82B26FC8() // retail 82B26FC8
{
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_8308C378 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8308C378 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5D2D0);
}

void StaticInit_PartNames_82B27D68() // retail 82B27D68
{
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_8308FA40 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8308FA40 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5D640);
}

void StaticInit_PartNames_82B282F0() // retail 82B282F0
{
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_83091570 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83091570 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5D7D8);
}

void StaticInit_PartNames_82B2C798() // retail 82B2C798
{
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_8309E258 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8309E258 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5E8C0);
}

void StaticInit_PartNames_82B2CCC8() // retail 82B2CCC8
{
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_8309FD80 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8309FD80 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5EA28);
}

void StaticInit_PartNames_82B348D8() // retail 82B348D8
{
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_830B3958 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830B3958 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B60F00);
}

void StaticInit_PartNames_82B34E58() // retail 82B34E58
{
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_830B5470 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830B5470 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B610D0);
}

void StaticInit_PartNames_82B36170() // retail 82B36170
{
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_830B8C48 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830B8C48 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B61630);
}

void StaticInit_PartNames_82B368C8() // retail 82B368C8
{
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_830BA900 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830BA900 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B61810);
}

void StaticInit_PartNames_82B38F48() // retail 82B38F48
{
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_830C0690 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830C0690 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B622C0);
}

void StaticInit_PartNames_82B393E0() // retail 82B393E0
{
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_830C2178 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830C2178 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B62428);
}

void StaticInit_PartNames_82B3A000() // retail 82B3A000
{
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_830C5800 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830C5800 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B62748);
}

void StaticInit_PartNames_82B3A6E0() // retail 82B3A6E0
{
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_830C7630 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830C7630 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B628F0);
}

void StaticInit_PartNames_82B41D10() // retail 82B41D10
{
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_831984D8 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_831984D8 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B640D8);
}

void StaticInit_PartNames_82B43838() // retail 82B43838
{
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_8319D738 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8319D738 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B646A0);
}

void StaticInit_PartNames_82B45D50() // retail 82B45D50
{
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x0), (void*)g_PartLit_82074398);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x1C), (void*)g_PartLit_82074370);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x38), (void*)g_PartLit_8207434C);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x54), (void*)g_PartLit_82074328);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x70), (void*)g_PartLit_82074300);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x8C), (void*)g_PartLit_820742D8);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0xA8), (void*)g_PartLit_820742B0);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0xC4), (void*)g_PartLit_82074288);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0xE0), (void*)g_PartLit_82074260);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0xFC), (void*)g_PartLit_82074238);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x118), (void*)g_PartLit_82074214);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x134), (void*)g_PartLit_820741F0);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x150), (void*)g_PartLit_820741C8);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x16C), (void*)g_PartLit_820741A0);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x188), (void*)g_PartLit_82074178);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x1A4), (void*)g_PartLit_82074150);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x1C0), (void*)g_PartLit_82074128);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x1DC), (void*)g_PartLit_82074100);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x1F8), (void*)g_PartLit_820740DC);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x214), (void*)g_PartLit_820740B8);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x230), (void*)g_PartLit_82074090);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x24C), (void*)g_PartLit_82074068);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x268), (void*)g_PartLit_82074040);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x284), (void*)g_PartLit_82074018);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x2A0), (void*)g_PartLit_82073FF0);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x2BC), (void*)g_PartLit_82073FC8);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x2D8), (void*)g_PartLit_82073FA4);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x2F4), (void*)g_PartLit_82073F80);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x310), (void*)g_PartLit_82073F58);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x32C), (void*)g_PartLit_82073F30);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x348), (void*)g_PartLit_82073F08);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x364), (void*)g_PartLit_82073EE0);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x380), (void*)g_PartLit_82073EC8);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x39C), (void*)g_PartLit_82073EB0);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x3B8), (void*)g_PartLit_82073E98);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x3D4), (void*)g_PartLit_82073E80);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x3F0), (void*)g_PartLit_82073E68);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x40C), (void*)g_PartLit_82073E50);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x428), (void*)g_PartLit_82073E38);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x444), (void*)g_PartLit_82073E20);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x460), (void*)g_PartLit_82073E08);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x47C), (void*)g_PartLit_82073DE4);
    StaticCall_8213BF98((void*)(g_PartNames_831A2B48 + 0x498), (void*)g_PartLit_82073D08);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_831A2B48 + 0x4B8);
    for (int n = 6; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B64D30);
}

void StaticInit_PartNames_82AF9C88() // retail 82AF9C88
{
    StaticCall_8213BF98((void*)(g_PartNames_82DE7308 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DE7308 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82DE7308 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82DE7308 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE7308 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DE7308 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DE7308 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B52440);
}

void StaticInit_PartNames_82AFA3B0() // retail 82AFA3B0
{
    StaticCall_8213BF98((void*)(g_PartNames_82DE8EC0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DE8EC0 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8EC0 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8EC0 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8EC0 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DE8EC0 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DE8EC0 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B52638);
}

void StaticInit_PartNames_82AFFA48() // retail 82AFFA48
{
    StaticCall_8213BF98((void*)(g_PartNames_82DEED18 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DEED18 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82DEED18 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82DEED18 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DEED18 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DEED18 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DEED18 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B536C0);
}

void StaticInit_PartNames_82B00500() // retail 82B00500
{
    StaticCall_8213BF98((void*)(g_PartNames_82DF0AA8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DF0AA8 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0AA8 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0AA8 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0AA8 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF0AA8 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DF0AA8 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B538E8);
}

void StaticInit_PartNames_82B01B50() // retail 82B01B50
{
    StaticCall_8213BF98((void*)(g_PartNames_82DF4330 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DF4330 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82DF4330 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82DF4330 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF4330 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF4330 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DF4330 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B53EA0);
}

void StaticInit_PartNames_82B07538() // retail 82B07538
{
    StaticCall_8213BF98((void*)(g_PartNames_82DF6890 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DF6890 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6890 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6890 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6890 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DF6890 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DF6890 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B546D0);
}

void StaticInit_PartNames_82B0A658() // retail 82B0A658
{
    StaticCall_8213BF98((void*)(g_PartNames_82DFBA50 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DFBA50 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82DFBA50 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82DFBA50 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82DFBA50 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82DFBA50 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DFBA50 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B54DA8);
}

void StaticInit_PartNames_82B0F4D0() // retail 82B0F4D0
{
    StaticCall_8213BF98((void*)(g_PartNames_82E32EB8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E32EB8 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82E32EB8 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82E32EB8 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E32EB8 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E32EB8 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E32EB8 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B55CC8);
}

void StaticInit_PartNames_82B15E08() // retail 82B15E08
{
    StaticCall_8213BF98((void*)(g_PartNames_82E54B88 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E54B88 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82E54B88 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82E54B88 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E54B88 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E54B88 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E54B88 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B576D0);
}

void StaticInit_PartNames_82B16448() // retail 82B16448
{
    StaticCall_8213BF98((void*)(g_PartNames_82E566E0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E566E0 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82E566E0 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82E566E0 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E566E0 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E566E0 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E566E0 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B57880);
}

void StaticInit_PartNames_82B16AC0() // retail 82B16AC0
{
    StaticCall_8213BF98((void*)(g_PartNames_82E58238 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E58238 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82E58238 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82E58238 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E58238 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E58238 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E58238 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B57A38);
}

void StaticInit_PartNames_82B17048() // retail 82B17048
{
    StaticCall_8213BF98((void*)(g_PartNames_82E59D68 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E59D68 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82E59D68 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82E59D68 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E59D68 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E59D68 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E59D68 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B57BD0);
}

void StaticInit_PartNames_82B176A8() // retail 82B176A8
{
    StaticCall_8213BF98((void*)(g_PartNames_82E5B978 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E5B978 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B978 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B978 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B978 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E5B978 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E5B978 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B57E40);
}

void StaticInit_PartNames_82B18F78() // retail 82B18F78
{
    StaticCall_8213BF98((void*)(g_PartNames_82E60788 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E60788 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_82E60788 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_82E60788 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_82E60788 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_82E60788 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E60788 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B597A8);
}

void StaticInit_PartNames_82B198A0() // retail 82B198A0
{
    StaticCall_8213BF98((void*)(g_PartNames_8305E4F0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8305E4F0 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_8305E4F0 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_8305E4F0 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_8305E4F0 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_8305E4F0 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8305E4F0 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59AC0);
}

void StaticInit_PartNames_82B19DE8() // retail 82B19DE8
{
    StaticCall_8213BF98((void*)(g_PartNames_83060000 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83060000 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_83060000 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_83060000 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_83060000 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_83060000 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83060000 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59C40);
}

void StaticInit_PartNames_82B1A370() // retail 82B1A370
{
    StaticCall_8213BF98((void*)(g_PartNames_83061B48 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83061B48 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_83061B48 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_83061B48 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_83061B48 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_83061B48 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83061B48 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59DD8);
}

void StaticInit_PartNames_82B1A848() // retail 82B1A848
{
    StaticCall_8213BF98((void*)(g_PartNames_83063640 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83063640 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_83063640 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_83063640 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_83063640 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_83063640 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83063640 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59F58);
}

void StaticInit_PartNames_82B1ADD0() // retail 82B1ADD0
{
    StaticCall_8213BF98((void*)(g_PartNames_83065178 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83065178 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_83065178 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_83065178 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_83065178 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_83065178 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83065178 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5A0F0);
}

void StaticInit_PartNames_82B1B850() // retail 82B1B850
{
    StaticCall_8213BF98((void*)(g_PartNames_83066D48 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83066D48 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_83066D48 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_83066D48 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_83066D48 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_83066D48 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83066D48 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5A640);
}

void StaticInit_PartNames_82B1E928() // retail 82B1E928
{
    StaticCall_8213BF98((void*)(g_PartNames_8306C258 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8306C258 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_8306C258 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_8306C258 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_8306C258 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_8306C258 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8306C258 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5ADF8);
}

void StaticInit_PartNames_82B20E20() // retail 82B20E20
{
    StaticCall_8213BF98((void*)(g_PartNames_830716B0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830716B0 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_830716B0 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_830716B0 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_830716B0 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_830716B0 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830716B0 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5B790);
}

void StaticInit_PartNames_82B21E20() // retail 82B21E20
{
    StaticCall_8213BF98((void*)(g_PartNames_83074D78 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83074D78 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_83074D78 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_83074D78 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_83074D78 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_83074D78 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83074D78 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5BBB8);
}

void StaticInit_PartNames_82B238C0() // retail 82B238C0
{
    StaticCall_8213BF98((void*)(g_PartNames_8307E0C8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8307E0C8 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_8307E0C8 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_8307E0C8 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_8307E0C8 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_8307E0C8 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8307E0C8 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5C2F0);
}

void StaticInit_PartNames_82B24998() // retail 82B24998
{
    StaticCall_8213BF98((void*)(g_PartNames_830817C0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830817C0 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_830817C0 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_830817C0 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_830817C0 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_830817C0 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830817C0 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5C6F8);
}

void StaticInit_PartNames_82B25610() // retail 82B25610
{
    StaticCall_8213BF98((void*)(g_PartNames_830840E8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830840E8 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_830840E8 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_830840E8 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_830840E8 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_830840E8 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830840E8 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5CA58);
}

void StaticInit_PartNames_82B25BE0() // retail 82B25BE0
{
    StaticCall_8213BF98((void*)(g_PartNames_83085C20 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83085C20 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_83085C20 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_83085C20 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_83085C20 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_83085C20 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83085C20 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5CCC0);
}

void StaticInit_PartNames_82B26128() // retail 82B26128
{
    StaticCall_8213BF98((void*)(g_PartNames_83087730 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83087730 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_83087730 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_83087730 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_83087730 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_83087730 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83087730 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5CE40);
}

void StaticInit_PartNames_82B26CC8() // retail 82B26CC8
{
    StaticCall_8213BF98((void*)(g_PartNames_8308ADA8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8308ADA8 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_8308ADA8 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_8308ADA8 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_8308ADA8 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_8308ADA8 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8308ADA8 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5D198);
}

void StaticInit_PartNames_82B272E0() // retail 82B272E0
{
    StaticCall_8213BF98((void*)(g_PartNames_8308C8F0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8308C8F0 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_8308C8F0 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_8308C8F0 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_8308C8F0 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_8308C8F0 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8308C8F0 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5D348);
}

void StaticInit_PartNames_82B28080() // retail 82B28080
{
    StaticCall_8213BF98((void*)(g_PartNames_8308FFB8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8308FFB8 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_8308FFB8 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_8308FFB8 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_8308FFB8 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_8308FFB8 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8308FFB8 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5D6B8);
}

void StaticInit_PartNames_82B28608() // retail 82B28608
{
    StaticCall_8213BF98((void*)(g_PartNames_83091AE8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83091AE8 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_83091AE8 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_83091AE8 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_83091AE8 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_83091AE8 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83091AE8 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5D850);
}

void StaticInit_PartNames_82B2CAB0() // retail 82B2CAB0
{
    StaticCall_8213BF98((void*)(g_PartNames_8309E7E0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8309E7E0 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_8309E7E0 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_8309E7E0 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_8309E7E0 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_8309E7E0 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8309E7E0 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5E938);
}

void StaticInit_PartNames_82B2CFE0() // retail 82B2CFE0
{
    StaticCall_8213BF98((void*)(g_PartNames_830A02F8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830A02F8 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_830A02F8 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_830A02F8 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_830A02F8 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_830A02F8 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830A02F8 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5EAA0);
}

void StaticInit_PartNames_82B34BF0() // retail 82B34BF0
{
    StaticCall_8213BF98((void*)(g_PartNames_830B3ED0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830B3ED0 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_830B3ED0 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_830B3ED0 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_830B3ED0 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_830B3ED0 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830B3ED0 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B60F78);
}

void StaticInit_PartNames_82B35170() // retail 82B35170
{
    StaticCall_8213BF98((void*)(g_PartNames_830B59E8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830B59E8 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_830B59E8 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_830B59E8 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_830B59E8 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_830B59E8 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830B59E8 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B61148);
}

void StaticInit_PartNames_82B36488() // retail 82B36488
{
    StaticCall_8213BF98((void*)(g_PartNames_830B91C0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830B91C0 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_830B91C0 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_830B91C0 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_830B91C0 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_830B91C0 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830B91C0 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B616A8);
}

void StaticInit_PartNames_82B36BE0() // retail 82B36BE0
{
    StaticCall_8213BF98((void*)(g_PartNames_830BAE78 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830BAE78 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_830BAE78 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_830BAE78 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_830BAE78 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_830BAE78 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830BAE78 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B61888);
}

void StaticInit_PartNames_82B39260() // retail 82B39260
{
    StaticCall_8213BF98((void*)(g_PartNames_830C0C08 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830C0C08 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_830C0C08 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_830C0C08 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_830C0C08 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_830C0C08 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830C0C08 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B62338);
}

void StaticInit_PartNames_82B396F8() // retail 82B396F8
{
    StaticCall_8213BF98((void*)(g_PartNames_830C2700 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830C2700 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_830C2700 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_830C2700 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_830C2700 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_830C2700 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830C2700 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B624A0);
}

void StaticInit_PartNames_82B3A318() // retail 82B3A318
{
    StaticCall_8213BF98((void*)(g_PartNames_830C5D78 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830C5D78 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_830C5D78 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_830C5D78 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_830C5D78 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_830C5D78 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830C5D78 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B627C0);
}

void StaticInit_PartNames_82B3A9F8() // retail 82B3A9F8
{
    StaticCall_8213BF98((void*)(g_PartNames_830C7BA8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830C7BA8 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_830C7BA8 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_830C7BA8 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_830C7BA8 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_830C7BA8 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830C7BA8 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B62968);
}

void StaticInit_PartNames_82B42028() // retail 82B42028
{
    StaticCall_8213BF98((void*)(g_PartNames_83198A50 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83198A50 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_83198A50 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_83198A50 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_83198A50 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_83198A50 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83198A50 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B64150);
}

void StaticInit_PartNames_82B43B50() // retail 82B43B50
{
    StaticCall_8213BF98((void*)(g_PartNames_8319DCB0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8319DCB0 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_8319DCB0 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_8319DCB0 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_8319DCB0 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_8319DCB0 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8319DCB0 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B64718);
}

void StaticInit_PartNames_82B46068() // retail 82B46068
{
    StaticCall_8213BF98((void*)(g_PartNames_831A30C0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_831A30C0 + 0x1C), (void*)g_PartLit_82074410);
    StaticCall_8213BF98((void*)(g_PartNames_831A30C0 + 0x38), (void*)g_PartLit_82074404);
    StaticCall_8213BF98((void*)(g_PartNames_831A30C0 + 0x54), (void*)g_PartLit_820743F0);
    StaticCall_8213BF98((void*)(g_PartNames_831A30C0 + 0x70), (void*)g_PartLit_820743D8);
    StaticCall_8213BF98((void*)(g_PartNames_831A30C0 + 0x8C), (void*)g_PartLit_820743C0);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_831A30C0 + 0xAC);
    for (int n = 91; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B64DA8);
}

void StaticInit_PartNames_82AF9D50() // retail 82AF9D50
{
    StaticCall_8213BF98((void*)(g_PartNames_82DE7DC0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DE7DC0 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DE7DC0 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B524B8);
}

void StaticInit_PartNames_82AFA478() // retail 82AFA478
{
    StaticCall_8213BF98((void*)(g_PartNames_82DE9978 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DE9978 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DE9978 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B526B0);
}

void StaticInit_PartNames_82AFFB10() // retail 82AFFB10
{
    StaticCall_8213BF98((void*)(g_PartNames_82DEF7D0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DEF7D0 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DEF7D0 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B53738);
}

void StaticInit_PartNames_82B005C8() // retail 82B005C8
{
    StaticCall_8213BF98((void*)(g_PartNames_82DF1560 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DF1560 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DF1560 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B53960);
}

void StaticInit_PartNames_82B01C18() // retail 82B01C18
{
    StaticCall_8213BF98((void*)(g_PartNames_82DF4DE8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DF4DE8 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DF4DE8 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B53F18);
}

void StaticInit_PartNames_82B07600() // retail 82B07600
{
    StaticCall_8213BF98((void*)(g_PartNames_82DF7348 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DF7348 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DF7348 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B54748);
}

void StaticInit_PartNames_82B0A720() // retail 82B0A720
{
    StaticCall_8213BF98((void*)(g_PartNames_82DFC508 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82DFC508 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82DFC508 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B54E20);
}

void StaticInit_PartNames_82B0F598() // retail 82B0F598
{
    StaticCall_8213BF98((void*)(g_PartNames_82E33970 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E33970 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E33970 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B55D40);
}

void StaticInit_PartNames_82B15ED0() // retail 82B15ED0
{
    StaticCall_8213BF98((void*)(g_PartNames_82E55640 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E55640 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E55640 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B57748);
}

void StaticInit_PartNames_82B16510() // retail 82B16510
{
    StaticCall_8213BF98((void*)(g_PartNames_82E57198 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E57198 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E57198 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B578F8);
}

void StaticInit_PartNames_82B16B88() // retail 82B16B88
{
    StaticCall_8213BF98((void*)(g_PartNames_82E58CF0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E58CF0 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E58CF0 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B57AB0);
}

void StaticInit_PartNames_82B17110() // retail 82B17110
{
    StaticCall_8213BF98((void*)(g_PartNames_82E5A820 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E5A820 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E5A820 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B57C48);
}

void StaticInit_PartNames_82B17770() // retail 82B17770
{
    StaticCall_8213BF98((void*)(g_PartNames_82E5C430 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E5C430 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E5C430 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B57EB8);
}

void StaticInit_PartNames_82B19040() // retail 82B19040
{
    StaticCall_8213BF98((void*)(g_PartNames_82E61240 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_82E61240 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_82E61240 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59820);
}

void StaticInit_PartNames_82B19968() // retail 82B19968
{
    StaticCall_8213BF98((void*)(g_PartNames_8305EFA8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8305EFA8 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8305EFA8 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59B38);
}

void StaticInit_PartNames_82B19EB0() // retail 82B19EB0
{
    StaticCall_8213BF98((void*)(g_PartNames_83060AB8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83060AB8 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83060AB8 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59CB8);
}

void StaticInit_PartNames_82B1A438() // retail 82B1A438
{
    StaticCall_8213BF98((void*)(g_PartNames_83062600 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83062600 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83062600 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59E50);
}

void StaticInit_PartNames_82B1A910() // retail 82B1A910
{
    StaticCall_8213BF98((void*)(g_PartNames_830640F8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830640F8 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830640F8 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B59FD0);
}

void StaticInit_PartNames_82B1AE98() // retail 82B1AE98
{
    StaticCall_8213BF98((void*)(g_PartNames_83065C30 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83065C30 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83065C30 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5A168);
}

void StaticInit_PartNames_82B1B918() // retail 82B1B918
{
    StaticCall_8213BF98((void*)(g_PartNames_83067800 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83067800 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83067800 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5A6B8);
}

void StaticInit_PartNames_82B1E9F0() // retail 82B1E9F0
{
    StaticCall_8213BF98((void*)(g_PartNames_8306CD10 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8306CD10 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8306CD10 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5AE70);
}

void StaticInit_PartNames_82B20EE8() // retail 82B20EE8
{
    StaticCall_8213BF98((void*)(g_PartNames_83072168 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83072168 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83072168 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5B808);
}

void StaticInit_PartNames_82B21EE8() // retail 82B21EE8
{
    StaticCall_8213BF98((void*)(g_PartNames_83075830 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83075830 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83075830 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5BC30);
}

void StaticInit_PartNames_82B23988() // retail 82B23988
{
    StaticCall_8213BF98((void*)(g_PartNames_8307EB80 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8307EB80 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8307EB80 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5C368);
}

void StaticInit_PartNames_82B24A60() // retail 82B24A60
{
    StaticCall_8213BF98((void*)(g_PartNames_83082278 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83082278 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83082278 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5C770);
}

void StaticInit_PartNames_82B256D8() // retail 82B256D8
{
    StaticCall_8213BF98((void*)(g_PartNames_83084BA0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83084BA0 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83084BA0 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5CAD0);
}

void StaticInit_PartNames_82B25CA8() // retail 82B25CA8
{
    StaticCall_8213BF98((void*)(g_PartNames_830866D8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830866D8 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830866D8 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5CD38);
}

void StaticInit_PartNames_82B261F0() // retail 82B261F0
{
    StaticCall_8213BF98((void*)(g_PartNames_830881E8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830881E8 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830881E8 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5CEB8);
}

void StaticInit_PartNames_82B26D90() // retail 82B26D90
{
    StaticCall_8213BF98((void*)(g_PartNames_8308B860 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8308B860 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8308B860 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5D210);
}

void StaticInit_PartNames_82B273A8() // retail 82B273A8
{
    StaticCall_8213BF98((void*)(g_PartNames_8308D3A8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8308D3A8 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8308D3A8 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5D3C0);
}

void StaticInit_PartNames_82B28148() // retail 82B28148
{
    StaticCall_8213BF98((void*)(g_PartNames_83090A70 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83090A70 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83090A70 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5D730);
}

void StaticInit_PartNames_82B286D0() // retail 82B286D0
{
    StaticCall_8213BF98((void*)(g_PartNames_830925A0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830925A0 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830925A0 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5D8C8);
}

void StaticInit_PartNames_82B2CB78() // retail 82B2CB78
{
    StaticCall_8213BF98((void*)(g_PartNames_8309F298 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8309F298 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8309F298 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5E9B0);
}

void StaticInit_PartNames_82B2D0A8() // retail 82B2D0A8
{
    StaticCall_8213BF98((void*)(g_PartNames_830A0DB0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830A0DB0 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830A0DB0 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B5EB18);
}

void StaticInit_PartNames_82B34CB8() // retail 82B34CB8
{
    StaticCall_8213BF98((void*)(g_PartNames_830B4988 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830B4988 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830B4988 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B60FF0);
}

void StaticInit_PartNames_82B35238() // retail 82B35238
{
    StaticCall_8213BF98((void*)(g_PartNames_830B64A0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830B64A0 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830B64A0 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B611C0);
}

void StaticInit_PartNames_82B36550() // retail 82B36550
{
    StaticCall_8213BF98((void*)(g_PartNames_830B9C78 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830B9C78 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830B9C78 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B61720);
}

void StaticInit_PartNames_82B36CA8() // retail 82B36CA8
{
    StaticCall_8213BF98((void*)(g_PartNames_830BB930 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830BB930 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830BB930 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B61900);
}

void StaticInit_PartNames_82B39328() // retail 82B39328
{
    StaticCall_8213BF98((void*)(g_PartNames_830C16C0 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830C16C0 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830C16C0 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B623B0);
}

void StaticInit_PartNames_82B397C0() // retail 82B397C0
{
    StaticCall_8213BF98((void*)(g_PartNames_830C31B8 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830C31B8 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830C31B8 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B62518);
}

void StaticInit_PartNames_82B3A3E0() // retail 82B3A3E0
{
    StaticCall_8213BF98((void*)(g_PartNames_830C6830 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830C6830 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830C6830 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B62838);
}

void StaticInit_PartNames_82B3AAC0() // retail 82B3AAC0
{
    StaticCall_8213BF98((void*)(g_PartNames_830C8660 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_830C8660 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_830C8660 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B629E0);
}

void StaticInit_PartNames_82B420F0() // retail 82B420F0
{
    StaticCall_8213BF98((void*)(g_PartNames_83199508 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_83199508 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_83199508 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B641C8);
}

void StaticInit_PartNames_82B43C18() // retail 82B43C18
{
    StaticCall_8213BF98((void*)(g_PartNames_8319E768 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_8319E768 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_8319E768 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B64790);
}

void StaticInit_PartNames_82B46130() // retail 82B46130
{
    StaticCall_8213BF98((void*)(g_PartNames_831A3B78 + 0x0), (void*)g_PartLit_82073CEC);
    StaticCall_8213C638((void*)(g_PartNames_831A3B78 + 0x1C), (void*)g_PartLit_82074418);
    PartNameSlot* p = (PartNameSlot*)(g_PartNames_831A3B78 + 0x3C);
    for (int n = 95; n >= 0; n--)
    {
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
        p++;
    }
    atexit(StaticDtorThunk_82B64E20);
}

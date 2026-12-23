// Call-through wrappers recovered mechanically from straight-line code (PROVISIONAL grouping and names).
// Callees keep their retail names; word-sized values stand in for pointers.
int sub_8213BFF8(int, int, int);
int sub_8213C638(int, int);
int sub_82155BB8(int, int, int);
int sub_8216E598(int);
int sub_82185520(int);
int sub_82191FC0(int);
int sub_821FA3D8(int);
int sub_8226F7A0(int, int);
int sub_823216B0(int);
int sub_8232ED50(int);
int sub_823508F8(int);
int sub_823508F8(int, int);
int sub_823960F0(int);
int sub_823C65A0(int);
int sub_823E2170(int);
int sub_823E9C30(int);
int sub_823ECE08(int);
int Preference_QueueWrite_82419108(char*);
int sub_82419FF8(int);
int sub_8241C460(int);
int sub_82460250(int);
int sub_82481BB8(int, int);
int sub_82488670(int, int);
int sub_825DCF68(int);
int sub_826243F8(int, int, int, int, int, int);
int sub_826282F8(int, int);
int sub_82628628(int, int);
int sub_82628918(int, int, int, int, int);
int sub_82656E88(int, int);
int sub_82656EF0(int, int);
int sub_82662700(int, int);
int sub_82662918(int, int);
int sub_826629C8(int);
int sub_82662B78(int);
int sub_8266D488(int);
int sub_82672DD8(int, int);
int sub_8268C720(int);
int sub_8268CB70(int);
int sub_8268D168(int);
int sub_8268D318(int);
int sub_8268D880(int);
int sub_8268DB70(int);
int sub_8268E4A8(int);
int sub_82691308(int);
int sub_826935E0(int);
int sub_82697E68(int);
int sub_8269B320(int, int, int);
int sub_826AE288(int, int);
int sub_826B3458(int);
int sub_826B3848(int);
int sub_826BD1B8(int);
int sub_826C03E0(int, int, int, int, int, int, int, int);
int sub_8270B268(int, int);
int sub_827437C0(int, int, int);
int sub_82744CA8(int, int, int);
int sub_827BCD60(int);
int sub_8281D208(int, int, int, int, int, int, int, int);
int sub_828325A0(int);
int sub_829191E8(int, int, int);
int sub_82931728(int);
int sub_82931AA0(int);
int sub_829328F0(int);
int sub_82939440(int);
int sub_8293A9C8(int);
int sub_8293BFD8(int);
int sub_8293C268(int);
int sub_8293CDC0(int);
int sub_8293FA80(int);
int sub_8293FC18(int);
int sub_82943008(int);
int sub_82943188(int);
int sub_82943210(int);
int sub_82943520(int);
int sub_8294E390(int);
int sub_8294E990(int);
int sub_82980870(int, int, int);
int sub_829A92B8(int, int, int, int);
int sub_829A9B50(int, int, int, int, int, int);
int sub_829DE260(int);
int sub_829DE5F0(int);
int sub_829DECB8(int);
int sub_829DFD30(int);
int sub_829E0DF8(int);
int sub_829E1CC0(int);
int sub_829E2BD8(int);
int sub_829E3920(int);
int sub_829E4278(int);
int sub_829E4EF8(int);
int sub_829E55E8(int);
int sub_829E5E00(int);
int sub_829E6100(int);
int sub_829FAFC0(int);
int sub_829FC120(int);
int sub_829FC528(int);
int sub_82A19350(int);
int sub_82A1CD08(int);
int sub_82A1F2D0(int);
int sub_82A26C90(int);
int sub_82A271F0(int);
int sub_82A6F250(int);
int sub_82AA99B0(int);
int sub_82AA99F0(int);
int sub_82AA9A28(int);
int sub_82AA9B68(int);
int sub_82AB7C88(int);
int sub_82AB81A0(int);
int sub_82AEFEF0(int, int, int, int, int, int);

int SL_8241A6C0(int p0) // retail 8241A6C0
{
    int t1 = Preference_QueueWrite_82419108((char*)p0);
    int t2 = sub_82419FF8(t1);
    return t2;
}

int SL_82485438(int p0) // retail 82485438
{
    int t1 = *(int*)((char*)p0 + 368);
    int t2 = sub_82488670(p0, t1);
    return 1;
}

int SL_8258C948(int p0) // retail 8258C948
{
    int t1 = sub_823ECE08(p0);
    *(unsigned char*)((char*)t1 + 332) = 1;
    return t1;
}

int SL_825E6098(int p0, int p1, int p2) // retail 825E6098
{
    int t1 = sub_825DCF68(p2);
    return 1;
}

int SL_8260F1B8(int p0) // retail 8260F1B8
{
    int t1 = sub_826935E0(p0);
    *(unsigned char*)((char*)t1 + 52) = 1;
    return t1;
}

int SL_8260F1E0(int p0) // retail 8260F1E0
{
    int t1 = sub_826935E0(p0);
    *(unsigned char*)((char*)t1 + 52) = 0;
    return t1;
}

int SL_8261BB88(int p0) // retail 8261BB88
{
    int t1 = *(int*)((char*)p0 + 4);
    int t2 = sub_826B3848(t1);
    return 0;
}

int SL_8261BBB0(int p0) // retail 8261BBB0
{
    int t1 = *(int*)((char*)p0 + 4);
    int t2 = sub_826B3458(t1);
    return 0;
}

int SL_8262EB10(int p0) // retail 8262EB10
{
    int t1 = sub_82656E88(0, 0);
    return 1;
}

int SL_8262EB40(int p0) // retail 8262EB40
{
    int t1 = sub_82656E88(76, 0);
    return 1;
}

int SL_82642890(int p0) // retail 82642890
{
    int t1 = sub_8268D168(p0);
    *(int*)((char*)t1 + 4) = 1;
    int t2 = sub_823508F8(t1);
    int t3 = sub_82628918(t2, 65, 0, 0, 0);
    return 0;
}

int SL_82643930(int p0) // retail 82643930
{
    int t1 = sub_8232ED50(p0);
    *(int*)((char*)t1 + 16) = 2;
    int t2 = sub_823508F8(t1);
    int t3 = sub_82628918(t2, 80, 0, 0, 0);
    return 1;
}

int SL_82643978(int p0) // retail 82643978
{
    int t1 = sub_823508F8(p0);
    int t2 = sub_82628628(t1, 0);
    return 1;
}

int SL_8264DB40(int p0) // retail 8264DB40
{
    int t1 = sub_8268E4A8(p0);
    *(unsigned char*)((char*)t1 + 12) = 0;
    int t2 = sub_823508F8(t1);
    int t3 = sub_826282F8(t2, 1);
    return 1;
}

int SL_82656E58(int p0) // retail 82656E58
{
    int t1 = sub_82656EF0(26, 0);
    return 1;
}

int SL_826586B0(int p0) // retail 826586B0
{
    int t1 = sub_823508F8(p0);
    int t2 = sub_826282F8(t1, 1);
    return 1;
}

int SL_82658C48(int p0) // retail 82658C48
{
    int t1 = sub_82656E88(28, 0);
    return 1;
}

int SL_8265B968(int p0) // retail 8265B968
{
    int t1 = sub_8268C720(p0);
    int t2 = sub_82662918(t1, 0);
    return 1;
}

int SL_8265B998(int p0) // retail 8265B998
{
    int t1 = sub_8268C720(p0);
    int t2 = sub_82662918(t1, 1);
    return 1;
}

int SL_8265C610(int p0) // retail 8265C610
{
    int t1 = sub_823508F8(p0);
    int t2 = sub_82628918(t1, 70, 0, 0, 0);
    return 1;
}

int SL_8265E6F0(int p0) // retail 8265E6F0
{
    int t1 = sub_8268C720(p0);
    int t2 = sub_826629C8(t1);
    return 1;
}

int SL_8265E718(int p0) // retail 8265E718
{
    int t1 = sub_82697E68(((int)((char*)p0 + 228)));
    return 0;
}

int SL_8265EFE0(int p0) // retail 8265EFE0
{
    int t1 = sub_8268C720(p0);
    int t2 = sub_82662B78(t1);
    return 1;
}

int SL_82663B38(int p0) // retail 82663B38
{
    int t1 = sub_8268CB70(p0);
    *(int*)((char*)t1 + 4) = 0;
    int t2 = sub_823508F8(t1);
    int t3 = sub_82628918(t2, 47, 0, 0, 0);
    return 1;
}

int SL_82663C30(int p0) // retail 82663C30
{
    int t1 = sub_823508F8(p0);
    int t2 = sub_82628918(t1, 35, 0, 0, 0);
    return 1;
}

int SL_82663C68(int p0) // retail 82663C68
{
    int t1 = sub_823508F8(p0);
    int t2 = sub_82628918(t1, 34, 0, 0, 0);
    return 1;
}

int SL_82669000(int p0) // retail 82669000
{
    int t1 = sub_82691308(p0);
    int t2 = sub_82672DD8(t1, 5);
    return 1;
}

int SL_82669030(int p0) // retail 82669030
{
    int t1 = sub_82691308(p0);
    int t2 = sub_82672DD8(t1, 6);
    return 1;
}

int SL_82669060(int p0) // retail 82669060
{
    int t1 = sub_82691308(p0);
    int t2 = sub_82672DD8(t1, 1);
    return 1;
}

int SL_826696B0(int p0) // retail 826696B0
{
    int t1 = sub_823508F8(p0);
    int t2 = sub_82628918(t1, 48, 0, 0, 0);
    return 0;
}

int SL_826723A8(int p0) // retail 826723A8
{
    int t1 = sub_8268D880(p0);
    *(unsigned char*)((char*)t1 + 204) = 0;
    int t2 = sub_8268D880(t1);
    int t3 = sub_8266D488(t2);
    return 0;
}

int SL_82678738(int p0) // retail 82678738
{
    int t1 = sub_8268C720(p0);
    int t2 = sub_82662700(t1, 0);
    return 1;
}

int SL_82678768(int p0) // retail 82678768
{
    int t1 = sub_8268D318(p0);
    *(int*)((char*)t1 + 4) = 0;
    int t2 = sub_823508F8(t1);
    int t3 = sub_82628918(t2, 76, 0, 0, 0);
    return 1;
}

int SL_826787B0(int p0) // retail 826787B0
{
    int t1 = sub_8268D318(p0);
    *(int*)((char*)t1 + 4) = 1;
    int t2 = sub_823508F8(t1);
    int t3 = sub_82628918(t2, 76, 0, 0, 0);
    return 1;
}

int SL_82678FD8(int p0) // retail 82678FD8
{
    int t1 = sub_823508F8(p0);
    int t2 = sub_82628918(t1, 56, 0, 0, 0);
    return 1;
}

int SL_82679010(int p0) // retail 82679010
{
    int t1 = sub_8232ED50(p0);
    *(int*)((char*)t1 + 16) = 3;
    int t2 = sub_823508F8(t1);
    int t3 = sub_82628918(t2, 80, 0, 0, 0);
    return 1;
}

int SL_826E2F48(int p0, int p1, int p2) // retail 826E2F48
{
    int t1 = *(int*)((char*)p2 + 0);
    int t2 = *(int*)((char*)p1 + 0);
    *(int*)((char*)p1 + 4) = t1;
    int t3 = *(int*)((char*)p2 + 4);
    *(int*)((char*)p1 + 8) = t3;
    int t4 = *(int*)((char*)p2 + 8);
    *(int*)((char*)p1 + 12) = t4;
    int t5 = *(int*)((char*)p2 + 4);
    int t6 = sub_8270B268(t2, t5);
    return 0;
}

int SL_8270CED0(int p0, int p1, int p2, int p3, int p4, int p5, int p6) // retail 8270CED0
{
    int t1 = *(int*)((char*)p0 + 12);
    int t2 = sub_826C03E0(t1, p1, p2, p3, p4, p5, p6, 0);
    return 0;
}

int SL_8270CFA0(int p0) // retail 8270CFA0
{
    int t1 = *(int*)((char*)p0 + 12);
    int t2 = sub_826B3848(t1);
    return 0;
}

int SL_8270CFC8(int p0) // retail 8270CFC8
{
    int t1 = *(int*)((char*)p0 + 12);
    int t2 = sub_826B3458(t1);
    return 0;
}

int SL_8270CFF0(int p0) // retail 8270CFF0
{
    int t1 = *(int*)((char*)p0 + 12);
    int t2 = sub_826BD1B8(t1);
    return 0;
}

int SL_8270D298(int p0, int p1) // retail 8270D298
{
    int t1 = sub_826AE288(p1, 0);
    return 0;
}

int SL_828257A0(int p0, int p1) // retail 828257A0
{
    int t1 = sub_82AB81A0(p1);
    return 0;
}

int SL_82932980(int p0) // retail 82932980
{
    int t1 = sub_829328F0(p0);
    int t2 = sub_8293CDC0(t1);
    int t3 = sub_82939440(t2);
    return t3;
}

int SL_82942D08(int p0) // retail 82942D08
{
    int t1 = sub_82943188(p0);
    int t2 = sub_82943210(t1);
    int t3 = sub_82943520(t2);
    return 1;
}

int SL_8294D778(int p0) // retail 8294D778
{
    int t1 = sub_82AA9B68(p0);
    int t2 = sub_8293A9C8(t1);
    int t3 = sub_8293BFD8(t2);
    int t4 = sub_82931728(t3);
    int t5 = sub_82AA9A28(t4);
    int t6 = sub_8293C268(t5);
    int t7 = sub_8293FC18(t6);
    int t8 = sub_82AA99F0(t7);
    int t9 = sub_82AA99B0(t8);
    int t10 = sub_82931AA0(t9);
    return 1;
}

int SL_829DD2E0(int p0) // retail 829DD2E0
{
    int t1 = sub_829E6100(p0);
    int t2 = sub_829E5E00(t1);
    int t3 = sub_829E55E8(t2);
    int t4 = sub_829E4EF8(t3);
    int t5 = sub_829E4278(t4);
    int t6 = sub_829E3920(t5);
    int t7 = sub_829E2BD8(t6);
    int t8 = sub_829E1CC0(t7);
    int t9 = sub_829E0DF8(t8);
    int t10 = sub_829DFD30(t9);
    int t11 = sub_829DECB8(t10);
    int t12 = sub_829DE5F0(t11);
    int t13 = sub_829DE260(t12);
    return t13;
}

int SL_829F9EF0(int p0) // retail 829F9EF0
{
    int t1 = sub_829FC528(p0);
    int t2 = sub_829FC120(t1);
    int t3 = sub_829FAFC0(t2);
    return t3;
}

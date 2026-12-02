// Destructor thunks (registered with atexit) of the cString[N] part-name arrays: destroy elements last to first.
// Each element: free the heap buffer when capacity >= 8, then reset to the empty small string. PROVISIONAL names.
extern void StaticCall_82380BC0(void* pTemp, void* pBuf, int n); // retail 82380BC0 (deallocate via cAllocator)
extern void StaticCall_82380C78(void* pTemp); // retail 82380C78
struct PartNameElem { union { char* m_Ptr; short m_Chars; }; char pad[12]; unsigned m_Len; unsigned m_Cap; }; // string +4

extern char g_PartNames_82DE6D90[]; // retail 82DE6D90
extern char g_PartNames_82DE7308[]; // retail 82DE7308
extern char g_PartNames_82DE7DC0[]; // retail 82DE7DC0
extern char g_PartNames_82DE8948[]; // retail 82DE8948
extern char g_PartNames_82DE8EC0[]; // retail 82DE8EC0
extern char g_PartNames_82DE9978[]; // retail 82DE9978
extern char g_PartNames_82DEBFB8[]; // retail 82DEBFB8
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
extern char g_PartNames_83082E38[]; // retail 83082E38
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
extern char g_PartNames_830CCAE0[]; // retail 830CCAE0
extern char g_PartNames_830CE8C0[]; // retail 830CE8C0
extern char g_PartNames_831984D8[]; // retail 831984D8
extern char g_PartNames_83198A50[]; // retail 83198A50
extern char g_PartNames_83199508[]; // retail 83199508
extern char g_PartNames_8319D738[]; // retail 8319D738
extern char g_PartNames_8319DCB0[]; // retail 8319DCB0
extern char g_PartNames_8319E768[]; // retail 8319E768
extern char g_PartNames_831A2B48[]; // retail 831A2B48
extern char g_PartNames_831A30C0[]; // retail 831A30C0
extern char g_PartNames_831A3B78[]; // retail 831A3B78
extern char g_PartNames_835D8978[]; // retail 835D8978

void StaticDtorArray_82B52110() // retail 82B52110
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_835D8978 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B523C8() // retail 82B523C8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DE6D90 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B52440() // retail 82B52440
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DE7308 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B524B8() // retail 82B524B8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DE7DC0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B525C0() // retail 82B525C0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DE8948 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B52638() // retail 82B52638
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DE8EC0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B526B0() // retail 82B526B0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DE9978 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B528E8() // retail 82B528E8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DEBFB8 + 0xC8);
    int n = 6;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B53648() // retail 82B53648
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DEE7A0 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B536C0() // retail 82B536C0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DEED18 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B53738() // retail 82B53738
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DEF7D0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B53870() // retail 82B53870
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DF0530 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B538E8() // retail 82B538E8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DF0AA8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B53960() // retail 82B53960
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DF1560 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B53E28() // retail 82B53E28
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DF3DA8 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B53EA0() // retail 82B53EA0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DF4330 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B53F18() // retail 82B53F18
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DF4DE8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B54658() // retail 82B54658
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DF6318 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B546D0() // retail 82B546D0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DF6890 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B54748() // retail 82B54748
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DF7348 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B54D30() // retail 82B54D30
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DFB4D8 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B54DA8() // retail 82B54DA8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DFBA50 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B54E20() // retail 82B54E20
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DFC508 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B55C50() // retail 82B55C50
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E32940 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B55CC8() // retail 82B55CC8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E32EB8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B55D40() // retail 82B55D40
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E33970 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B57658() // retail 82B57658
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E54610 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B576D0() // retail 82B576D0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E54B88 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B57748() // retail 82B57748
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E55640 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B57808() // retail 82B57808
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E56168 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B57880() // retail 82B57880
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E566E0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B578F8() // retail 82B578F8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E57198 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B579C0() // retail 82B579C0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E57CC0 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B57A38() // retail 82B57A38
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E58238 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B57AB0() // retail 82B57AB0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E58CF0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B57B58() // retail 82B57B58
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E597F0 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B57BD0() // retail 82B57BD0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E59D68 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B57C48() // retail 82B57C48
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E5A820 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B57DC8() // retail 82B57DC8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E5B400 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B57E40() // retail 82B57E40
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E5B978 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B57EB8() // retail 82B57EB8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E5C430 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59730() // retail 82B59730
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E60210 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B597A8() // retail 82B597A8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E60788 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59820() // retail 82B59820
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82E61240 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59A48() // retail 82B59A48
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8305DF78 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59AC0() // retail 82B59AC0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8305E4F0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59B38() // retail 82B59B38
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8305EFA8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59BC8() // retail 82B59BC8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8305FA88 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59C40() // retail 82B59C40
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83060000 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59CB8() // retail 82B59CB8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83060AB8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59D60() // retail 82B59D60
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830615D0 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59DD8() // retail 82B59DD8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83061B48 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59E50() // retail 82B59E50
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83062600 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59EE0() // retail 82B59EE0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830630B8 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59F58() // retail 82B59F58
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83063640 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B59FD0() // retail 82B59FD0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830640F8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5A078() // retail 82B5A078
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83064C00 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5A0F0() // retail 82B5A0F0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83065178 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5A168() // retail 82B5A168
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83065C30 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5A5C8() // retail 82B5A5C8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830667D0 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5A640() // retail 82B5A640
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83066D48 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5A6B8() // retail 82B5A6B8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83067800 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5AD80() // retail 82B5AD80
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8306BCE0 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5ADF8() // retail 82B5ADF8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8306C258 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5AE70() // retail 82B5AE70
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8306CD10 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5B718() // retail 82B5B718
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83071138 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5B790() // retail 82B5B790
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830716B0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5B808() // retail 82B5B808
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83072168 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5BB40() // retail 82B5BB40
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83074800 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5BBB8() // retail 82B5BBB8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83074D78 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5BC30() // retail 82B5BC30
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83075830 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5C278() // retail 82B5C278
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8307DB50 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5C2F0() // retail 82B5C2F0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8307E0C8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5C368() // retail 82B5C368
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8307EB80 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5C680() // retail 82B5C680
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83081248 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5C6F8() // retail 82B5C6F8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830817C0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5C770() // retail 82B5C770
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83082278 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5C880() // retail 82B5C880
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83082E38 + 0x250);
    int n = 20;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5C9E0() // retail 82B5C9E0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83083B70 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5CA58() // retail 82B5CA58
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830840E8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5CAD0() // retail 82B5CAD0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83084BA0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5CC48() // retail 82B5CC48
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830856A8 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5CCC0() // retail 82B5CCC0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83085C20 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5CD38() // retail 82B5CD38
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830866D8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5CDC8() // retail 82B5CDC8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830871B8 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5CE40() // retail 82B5CE40
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83087730 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5CEB8() // retail 82B5CEB8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830881E8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5D120() // retail 82B5D120
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8308A830 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5D198() // retail 82B5D198
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8308ADA8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5D210() // retail 82B5D210
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8308B860 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5D2D0() // retail 82B5D2D0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8308C378 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5D348() // retail 82B5D348
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8308C8F0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5D3C0() // retail 82B5D3C0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8308D3A8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5D640() // retail 82B5D640
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8308FA40 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5D6B8() // retail 82B5D6B8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8308FFB8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5D730() // retail 82B5D730
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83090A70 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5D7D8() // retail 82B5D7D8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83091570 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5D850() // retail 82B5D850
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83091AE8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5D8C8() // retail 82B5D8C8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830925A0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5E8C0() // retail 82B5E8C0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8309E258 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5E938() // retail 82B5E938
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8309E7E0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5E9B0() // retail 82B5E9B0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8309F298 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5EA28() // retail 82B5EA28
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8309FD80 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5EAA0() // retail 82B5EAA0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830A02F8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5EB18() // retail 82B5EB18
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830A0DB0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B60F00() // retail 82B60F00
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830B3958 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B60F78() // retail 82B60F78
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830B3ED0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B60FF0() // retail 82B60FF0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830B4988 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B610D0() // retail 82B610D0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830B5470 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B61148() // retail 82B61148
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830B59E8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B611C0() // retail 82B611C0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830B64A0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B61630() // retail 82B61630
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830B8C48 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B616A8() // retail 82B616A8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830B91C0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B61720() // retail 82B61720
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830B9C78 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B61810() // retail 82B61810
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830BA900 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B61888() // retail 82B61888
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830BAE78 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B61900() // retail 82B61900
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830BB930 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B622C0() // retail 82B622C0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830C0690 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B62338() // retail 82B62338
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830C0C08 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B623B0() // retail 82B623B0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830C16C0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B62428() // retail 82B62428
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830C2178 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B624A0() // retail 82B624A0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830C2700 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B62518() // retail 82B62518
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830C31B8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B62748() // retail 82B62748
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830C5800 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B627C0() // retail 82B627C0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830C5D78 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B62838() // retail 82B62838
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830C6830 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B628F0() // retail 82B628F0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830C7630 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B62968() // retail 82B62968
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830C7BA8 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B629E0() // retail 82B629E0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830C8660 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B63188() // retail 82B63188
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830CCAE0 + 0x1DE0);
    int n = 272;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B63200() // retail 82B63200
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830CE8C0 + 0x1DC4);
    int n = 271;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B640D8() // retail 82B640D8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_831984D8 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B64150() // retail 82B64150
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83198A50 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B641C8() // retail 82B641C8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83199508 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B646A0() // retail 82B646A0
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8319D738 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B64718() // retail 82B64718
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8319DCB0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B64790() // retail 82B64790
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_8319E768 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B64D30() // retail 82B64D30
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_831A2B48 + 0x57C);
    int n = 49;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B64DA8() // retail 82B64DA8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_831A30C0 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B64E20() // retail 82B64E20
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_831A3B78 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

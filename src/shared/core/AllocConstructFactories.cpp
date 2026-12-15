#if 0 // 82A0xxxx range is compiled differently (cr0 compares, shared epilogue); not matchable with retail flags. See docs/BLOCKED.md
// Allocate (sub_82185520) + construct factory functions in the 82A0xxxx range (PROVISIONAL names; node/object classes unidentified).
extern void* sub_82185520(unsigned size);
extern void* sub_82A03C40(void* pThis);
extern void* sub_82A04E58(void* pThis);
extern void* sub_82A05390(void* pThis, void* pArg);
extern void* sub_82A08808(void* pThis, void* pArg);
extern void* sub_82A098B8(void* pThis, void* pArg);
extern void* sub_82A0A908(void* pThis, void* pArg);
extern void* sub_82A0B078(void* pThis, void* pArg);
extern void* sub_82A0BDE0(void* pThis, void* pArg);
extern void* sub_82A0E890(void* pThis);
extern void* sub_82A20960(void* pThis);
extern void* sub_82A24B30(void* pThis);
extern void* sub_82A24F80(void* pThis);
extern void* sub_82A2EB18(void* pThis, void* pArg);
extern void* sub_82A2FDD0(void* pThis);
extern void* sub_82A324E0(void* pThis, void* pArg);
extern void* sub_82A341F8(void* pThis, void* pArg);
extern void* sub_82A3F958(void* pThis, void* pArg);
extern void* sub_82A43218(void* pThis, void* pArg);
extern void* sub_82A44948(void* pThis);

// retail 82A040F0
void* AllocConstruct_82A040F0()
{
    void* pMem = sub_82185520(0x54);
    return pMem ? sub_82A03C40(pMem) : 0;
}

// retail 82A04ED8
void* AllocConstruct_82A04ED8()
{
    void* pMem = sub_82185520(0x5c);
    return pMem ? sub_82A04E58(pMem) : 0;
}

// retail 82A056D8
void* AllocConstruct_82A056D8(void* pArg)
{
    void* pMem = sub_82185520(0x98);
    return pMem ? sub_82A05390(pMem, pArg) : 0;
}

// retail 82A09408
void* AllocConstruct_82A09408(void* pArg)
{
    void* pMem = sub_82185520(0x64);
    return pMem ? sub_82A08808(pMem, pArg) : 0;
}

// retail 82A09D90
void* AllocConstruct_82A09D90(void* pArg)
{
    void* pMem = sub_82185520(0x78);
    return pMem ? sub_82A098B8(pMem, pArg) : 0;
}

// retail 82A0AC88
void* AllocConstruct_82A0AC88(void* pArg)
{
    void* pMem = sub_82185520(0x24);
    return pMem ? sub_82A0A908(pMem, pArg) : 0;
}

// retail 82A0BB48
void* AllocConstruct_82A0BB48(void* pArg)
{
    void* pMem = sub_82185520(0xb8);
    return pMem ? sub_82A0B078(pMem, pArg) : 0;
}

// retail 82A0C248
void* AllocConstruct_82A0C248(void* pArg)
{
    void* pMem = sub_82185520(0x9c);
    return pMem ? sub_82A0BDE0(pMem, pArg) : 0;
}

// retail 82A0E980
void* AllocConstruct_82A0E980()
{
    void* pMem = sub_82185520(0x10);
    return pMem ? sub_82A0E890(pMem) : 0;
}

// retail 82A20F78
void* AllocConstruct_82A20F78()
{
    void* pMem = sub_82185520(0x24);
    return pMem ? sub_82A20960(pMem) : 0;
}

// retail 82A25648
void* AllocConstruct_82A25648()
{
    void* pMem = sub_82185520(0x158);
    return pMem ? sub_82A24B30(pMem) : 0;
}

// retail 82A25A30
void* AllocConstruct_82A25A30()
{
    void* pMem = sub_82185520(0x158);
    return pMem ? sub_82A24F80(pMem) : 0;
}

// retail 82A2F3A0
void* AllocConstruct_82A2F3A0(void* pArg)
{
    void* pMem = sub_82185520(0x18);
    return pMem ? sub_82A2EB18(pMem, pArg) : 0;
}

// retail 82A302A8
void* AllocConstruct_82A302A8()
{
    void* pMem = sub_82185520(0x24);
    return pMem ? sub_82A2FDD0(pMem) : 0;
}

// retail 82A32790
void* AllocConstruct_82A32790(void* pArg)
{
    void* pMem = sub_82185520(0x18);
    return pMem ? sub_82A324E0(pMem, pArg) : 0;
}

// retail 82A343D8
void* AllocConstruct_82A343D8(void* pArg)
{
    void* pMem = sub_82185520(0x11c);
    return pMem ? sub_82A341F8(pMem, pArg) : 0;
}

// retail 82A3FCF0
void* AllocConstruct_82A3FCF0(void* pArg)
{
    void* pMem = sub_82185520(0x110);
    return pMem ? sub_82A3F958(pMem, pArg) : 0;
}

// retail 82A43788
void* AllocConstruct_82A43788(void* pArg)
{
    void* pMem = sub_82185520(0x100);
    return pMem ? sub_82A43218(pMem, pArg) : 0;
}

// retail 82A451B0
void* AllocConstruct_82A451B0()
{
    void* pMem = sub_82185520(0x58);
    return pMem ? sub_82A44948(pMem) : 0;
}
#endif

// Wrappers that build a small vtable-tagged argument block on the stack and forward it (with the caller's
// arguments, possibly reordered) to an out-of-line helper (retail 82960878 / 829608C8 families; PROVISIONAL names).
struct cArgBlock_1 { void* m_pVTable; char m_04; int m_08; };
struct cArgBlock_2 { void* m_pVTable; float m_04; int m_08; };

extern char VTable_82048F6C[]; // retail 82048F6C
extern char VTable_82048F7C[]; // retail 82048F7C
extern int ArgBlockHelper_829600A0(int, int, int, int, void*); // retail 829600A0
extern int ArgBlockHelper_82960340(int, int, int, void*); // retail 82960340
extern int ArgBlockHelper_82960588(int, int, int, int, void*); // retail 82960588
extern int ArgBlockHelper_82960680(int, int, int, void*); // retail 82960680
extern int ArgBlockHelper_82961130(int, int, int, int, void*); // retail 82961130
extern int ArgBlockHelper_829612E0(int, int, int, void*); // retail 829612E0
extern int ArgBlockHelper_82961858(int, int, int, int, void*); // retail 82961858
extern int ArgBlockHelper_82961A20(int, int, int, void*); // retail 82961A20
extern int ArgBlockHelper_829665C8(int, int, int, int, void*); // retail 829665C8
extern int ArgBlockHelper_82966788(int, int, int, void*); // retail 82966788
extern int ArgBlockHelper_82966A30(int, int, int, int, void*); // retail 82966A30
extern int ArgBlockHelper_82966C08(int, int, int, void*); // retail 82966C08
extern int ArgBlockHelper_82968D60(int, int, int, int, void*); // retail 82968D60
extern int ArgBlockHelper_82968EA0(int, int, int, void*); // retail 82968EA0
extern int ArgBlockHelper_829693C0(int, int, int, int, void*); // retail 829693C0
extern int ArgBlockHelper_82969520(int, int, int, void*); // retail 82969520
extern int ArgBlockHelper_8296A9A8(int, int, int, int, void*); // retail 8296A9A8
extern int ArgBlockHelper_8296AAF0(int, int, int, void*); // retail 8296AAF0
extern int ArgBlockHelper_8296AC78(int, int, int, int, void*); // retail 8296AC78
extern int ArgBlockHelper_8296ADC0(int, int, int, void*); // retail 8296ADC0
extern int ArgBlockHelper_8296BBB8(int, int, int, int, void*); // retail 8296BBB8
extern int ArgBlockHelper_8296BE30(int, int, int, int, void*); // retail 8296BE30
extern int ArgBlockHelper_8296CF38(int, int, int, void*); // retail 8296CF38
extern int ArgBlockHelper_8296D250(int, int, int, void*); // retail 8296D250
extern int ArgBlockHelper_8296E280(int, int, int, void*); // retail 8296E280
extern int ArgBlockHelper_8296E6A0(int, int, int, void*); // retail 8296E6A0
extern int ArgBlockHelper_82971E40(int, int, int, int, void*); // retail 82971E40
extern int ArgBlockHelper_82972128(int, int, int, void*); // retail 82972128
extern int ArgBlockHelper_82972410(int, int, int, void*); // retail 82972410
extern int ArgBlockHelper_82972ED0(int, int, int, int, void*); // retail 82972ED0
extern int ArgBlockHelper_829730A0(int, int, int, void*); // retail 829730A0
extern int ArgBlockHelper_829732C0(int, int, int, int, void*); // retail 829732C0
extern int ArgBlockHelper_82973438(int, int, int, void*); // retail 82973438
extern int ArgBlockHelper_82973E90(int, int, int, int, void*); // retail 82973E90
extern int ArgBlockHelper_82974248(int, int, int, void*); // retail 82974248
extern int ArgBlockHelper_82974600(int, int, int, void*); // retail 82974600
extern int ArgBlockHelper_829758F8(int, int, int, int, void*); // retail 829758F8
extern int ArgBlockHelper_82975B38(int, int, int, void*); // retail 82975B38
extern int ArgBlockHelper_82975D90(int, int, int, int, void*); // retail 82975D90
extern int ArgBlockHelper_82975F88(int, int, int, void*); // retail 82975F88
extern int ArgBlockHelper_829769D0(int, int, int, int, void*); // retail 829769D0
extern int ArgBlockHelper_82976C28(int, int, int, void*); // retail 82976C28
extern int ArgBlockHelper_82976E88(int, int, int, int, void*); // retail 82976E88
extern int ArgBlockHelper_82976FF8(int, int, int, void*); // retail 82976FF8
extern int ArgBlockHelper_829775A0(int, int, int, int, void*); // retail 829775A0
extern int ArgBlockHelper_829778A0(int, int, int, void*); // retail 829778A0

int ArgBlockCall_82960878(int p0, int p1, int p2, int p3) // retail 82960878
{
    cArgBlock_1 s;
    s.m_08 = p3;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82960680(p1, p0, p2, &s);
}

int ArgBlockCall_82960A00(int p0, int p1, int p2, int p3, int p4) // retail 82960A00
{
    cArgBlock_1 s;
    s.m_08 = p4;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82960588(p0, p2, p1, p3, &s);
}

int ArgBlockCall_82961C18(int p0, int p1, int p2, int p3) // retail 82961C18
{
    cArgBlock_1 s;
    s.m_08 = p3;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82961A20(p1, p0, p2, &s);
}

int ArgBlockCall_82961FC0(int p0, int p1, int p2, int p3, int p4) // retail 82961FC0
{
    cArgBlock_1 s;
    s.m_08 = p4;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82961858(p0, p2, p1, p3, &s);
}

int ArgBlockCall_82967240(int p0, int p1, int p2, int p3) // retail 82967240
{
    cArgBlock_1 s;
    s.m_08 = p3;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82966C08(p1, p0, p2, &s);
}

int ArgBlockCall_829675C8(int p0, int p1, int p2, int p3, int p4) // retail 829675C8
{
    cArgBlock_1 s;
    s.m_08 = p4;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82966A30(p0, p2, p1, p3, &s);
}

int ArgBlockCall_82969728(int p0, int p1, int p2, int p3) // retail 82969728
{
    cArgBlock_1 s;
    s.m_08 = p3;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82969520(p1, p0, p2, &s);
}

int ArgBlockCall_82969DC8(int p0, int p1, int p2, int p3, int p4) // retail 82969DC8
{
    cArgBlock_1 s;
    s.m_08 = p4;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_829693C0(p0, p2, p1, p3, &s);
}

int ArgBlockCall_8296AFE0(int p0, int p1, int p2, int p3) // retail 8296AFE0
{
    cArgBlock_1 s;
    s.m_08 = p3;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_8296ADC0(p1, p0, p2, &s);
}

int ArgBlockCall_8296B168(int p0, int p1, int p2, int p3, int p4) // retail 8296B168
{
    cArgBlock_1 s;
    s.m_08 = p4;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_8296AC78(p0, p2, p1, p3, &s);
}

int ArgBlockCall_8296C3A0(int p0, int p1, int p2, int p3, int p4) // retail 8296C3A0
{
    cArgBlock_1 s;
    s.m_08 = p4;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_8296BE30(p0, p2, p1, p3, &s);
}

int ArgBlockCall_8296D6E0(int p0, int p1, int p2, int p3) // retail 8296D6E0
{
    cArgBlock_1 s;
    s.m_08 = p3;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_8296D250(p1, p0, p2, &s);
}

int ArgBlockCall_8296F088(int p0, int p1, int p2, int p3) // retail 8296F088
{
    cArgBlock_1 s;
    s.m_08 = p3;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_8296E280(p1, p0, p2, &s);
}

int ArgBlockCall_82972620(int p0, int p1, int p2, int p3) // retail 82972620
{
    cArgBlock_1 s;
    s.m_08 = p3;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82972410(p1, p0, p2, &s);
}

int ArgBlockCall_829735F8(int p0, int p1, int p2, int p3, int p4) // retail 829735F8
{
    cArgBlock_1 s;
    s.m_08 = p4;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_829732C0(p0, p2, p1, p3, &s);
}

int ArgBlockCall_82973648(int p0, int p1, int p2, int p3) // retail 82973648
{
    cArgBlock_1 s;
    s.m_08 = p3;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82973438(p1, p0, p2, &s);
}

int ArgBlockCall_82974818(int p0, int p1, int p2, int p3) // retail 82974818
{
    cArgBlock_1 s;
    s.m_08 = p3;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82974600(p1, p0, p2, &s);
}

int ArgBlockCall_82976198(int p0, int p1, int p2, int p3, int p4) // retail 82976198
{
    cArgBlock_1 s;
    s.m_08 = p4;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82975D90(p0, p2, p1, p3, &s);
}

int ArgBlockCall_829761E8(int p0, int p1, int p2, int p3) // retail 829761E8
{
    cArgBlock_1 s;
    s.m_08 = p3;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82975F88(p1, p0, p2, &s);
}

int ArgBlockCall_82977170(int p0, int p1, int p2, int p3, int p4) // retail 82977170
{
    cArgBlock_1 s;
    s.m_08 = p4;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82976E88(p0, p2, p1, p3, &s);
}

int ArgBlockCall_829771C0(int p0, int p1, int p2, int p3) // retail 829771C0
{
    cArgBlock_1 s;
    s.m_08 = p3;
    s.m_pVTable = (void*)VTable_82048F7C;
    s.m_04 = 0;
    return ArgBlockHelper_82976FF8(p1, p0, p2, &s);
}

int ArgBlockCall_829608C8(int p0, int p1, int p2, int p3) // retail 829608C8
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_82960340(p1, p0, p2, &s);
}

int ArgBlockCall_82960A50(int p0, int p1, int p2, int p3, int p4) // retail 82960A50
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p4;
    return ArgBlockHelper_829600A0(p0, p2, p1, p3, &s);
}

int ArgBlockCall_82961C68(int p0, int p1, int p2, int p3) // retail 82961C68
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_829612E0(p1, p0, p2, &s);
}

int ArgBlockCall_82962010(int p0, int p1, int p2, int p3, int p4) // retail 82962010
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p4;
    return ArgBlockHelper_82961130(p0, p2, p1, p3, &s);
}

int ArgBlockCall_82966FB8(int p0, int p1, int p2, int p3, int p4) // retail 82966FB8
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p4;
    return ArgBlockHelper_829665C8(p0, p2, p1, p3, &s);
}

int ArgBlockCall_82967008(int p0, int p1, int p2, int p3) // retail 82967008
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_82966788(p1, p0, p2, &s);
}

int ArgBlockCall_82967290(int p0, int p1, int p2, int p3) // retail 82967290
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_82966788(p1, p0, p2, &s);
}

int ArgBlockCall_82967618(int p0, int p1, int p2, int p3, int p4) // retail 82967618
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p4;
    return ArgBlockHelper_829665C8(p0, p2, p1, p3, &s);
}

int ArgBlockCall_82969778(int p0, int p1, int p2, int p3) // retail 82969778
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_82968EA0(p1, p0, p2, &s);
}

int ArgBlockCall_82969E18(int p0, int p1, int p2, int p3, int p4) // retail 82969E18
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p4;
    return ArgBlockHelper_82968D60(p0, p2, p1, p3, &s);
}

int ArgBlockCall_8296B030(int p0, int p1, int p2, int p3) // retail 8296B030
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_8296AAF0(p1, p0, p2, &s);
}

int ArgBlockCall_8296B1B8(int p0, int p1, int p2, int p3, int p4) // retail 8296B1B8
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p4;
    return ArgBlockHelper_8296A9A8(p0, p2, p1, p3, &s);
}

int ArgBlockCall_8296C3F0(int p0, int p1, int p2, int p3, int p4) // retail 8296C3F0
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p4;
    return ArgBlockHelper_8296BBB8(p0, p2, p1, p3, &s);
}

int ArgBlockCall_8296D778(int p0, int p1, int p2, int p3) // retail 8296D778
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_8296CF38(p1, p0, p2, &s);
}

int ArgBlockCall_8296F0D8(int p0, int p1, int p2, int p3) // retail 8296F0D8
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_8296E6A0(p1, p0, p2, &s);
}

int ArgBlockCall_82972670(int p0, int p1, int p2, int p3, int p4) // retail 82972670
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p4;
    return ArgBlockHelper_82971E40(p0, p2, p1, p3, &s);
}

int ArgBlockCall_829726C0(int p0, int p1, int p2, int p3) // retail 829726C0
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_82972128(p1, p0, p2, &s);
}

int ArgBlockCall_82973698(int p0, int p1, int p2, int p3, int p4) // retail 82973698
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p4;
    return ArgBlockHelper_82972ED0(p0, p2, p1, p3, &s);
}

int ArgBlockCall_829736E8(int p0, int p1, int p2, int p3) // retail 829736E8
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_829730A0(p1, p0, p2, &s);
}

int ArgBlockCall_82974868(int p0, int p1, int p2, int p3, int p4) // retail 82974868
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p4;
    return ArgBlockHelper_82973E90(p0, p2, p1, p3, &s);
}

int ArgBlockCall_829748B8(int p0, int p1, int p2, int p3) // retail 829748B8
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_82974248(p1, p0, p2, &s);
}

int ArgBlockCall_82976238(int p0, int p1, int p2, int p3, int p4) // retail 82976238
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p4;
    return ArgBlockHelper_829758F8(p0, p2, p1, p3, &s);
}

int ArgBlockCall_82976288(int p0, int p1, int p2, int p3) // retail 82976288
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_82975B38(p1, p0, p2, &s);
}

int ArgBlockCall_82977210(int p0, int p1, int p2, int p3, int p4) // retail 82977210
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p4;
    return ArgBlockHelper_829769D0(p0, p2, p1, p3, &s);
}

int ArgBlockCall_82977260(int p0, int p1, int p2, int p3) // retail 82977260
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_82976C28(p1, p0, p2, &s);
}

int ArgBlockCall_82977BA0(int p0, int p1, int p2, int p3) // retail 82977BA0
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p3;
    return ArgBlockHelper_829778A0(p1, p0, p2, &s);
}

int ArgBlockCall_82978088(int p0, int p1, int p2, int p3, int p4) // retail 82978088
{
    cArgBlock_2 s;
    s.m_04 = 3.4028234663852886e+38f;
    s.m_pVTable = (void*)VTable_82048F6C;
    s.m_08 = p4;
    return ArgBlockHelper_829775A0(p0, p2, p1, p3, &s);
}


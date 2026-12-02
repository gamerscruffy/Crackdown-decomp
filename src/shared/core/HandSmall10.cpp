// Hand-decompiled small functions, batch 10 (PROVISIONAL names).

typedef void (*VFn1)(void*, int);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

void DeleteMemberDC(char* p) // retail 821AC508
{
    char* o = *(char**)(p + 0x84);
    unsigned* m = *(unsigned**)(o + 0xdc);
    if (m != 0) {
        ((VFn1)VSLOT(m, 0))(m, 1);
        *(unsigned*)(o + 0xdc) = 0;
    }
}

extern void Grow_8294EB50(void* v, int n);
void PushBackMember18(char* src, int* vec) // retail 8298C878
{
    if (vec[1] == (vec[2] & 0x3fffffff)) {
        Grow_8294EB50(vec, 4);
    }
    *(int*)(vec[1] * 4 + vec[0]) = *(int*)(src + 0x18);
    vec[1] = vec[1] + 1;
}

extern void Base_82519020();
extern void Extra_8252B450(void* p);
void UpdateWithFlag850(char* p) // retail 8252B500
{
    Base_82519020();
    if (*(char*)(p + 0x850) != 0) {
        Extra_8252B450(p);
    }
    *(char*)(p + 0x852) = 1;
}

extern unsigned Find_8216E598();
unsigned GetField30OrZero() // retail 8216E5F8
{
    unsigned p = Find_8216E598();
    if (p != 0) {
        return *(unsigned*)(p + 0x30);
    }
    return 0;
}

extern char* Get_821FA3D8();
int IsFlag6BCClear() // retail 82675A18
{
    return *(unsigned char*)(Get_821FA3D8() + 0x6bc) == 0;
}

extern void Transition_824DD858(void* p, int s);
void EnterStateIfActive(char* p) // retail 824D6300
{
    if (*(int*)(p + 0xbf8) == 1 || *(int*)(p + 0xbf8) == 2) {
        Transition_824DD858(p, 3);
    }
    *(char*)(p + 0x7ed) = 1;
}

extern void Free_82381960(unsigned p, unsigned tag);
void FreeTree(unsigned* p) // retail 82772958 (recursive; child at +0x20)
{
    Free_82381960(p[0], 0x24810000);
    unsigned c = p[8];
    if (c != 0) {
        FreeTree((unsigned*)c);
        Free_82381960(c, 0x24810000);
    }
}

extern void Reset_82524270();
void ResetAndSetSix(char* p, char* q) // retail 8252FC30 (0x40b00000 == 5.5f stored as raw bits)
{
    *(float*)(q + 0x2b4) = 5.5f;
    Reset_82524270();
    *(unsigned*)(p + 0xe0) = 0;
}

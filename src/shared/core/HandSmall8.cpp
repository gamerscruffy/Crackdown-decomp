// Hand-decompiled small functions, batch 8 (PROVISIONAL names).

typedef void (*VFn)(void*);
typedef void (*VFn1)(void*, int);
typedef unsigned char (*VFnB)(void*);
typedef int (*VFnI)(void*);
typedef int (*VFnI1)(void*, void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

void StepIfReady(char* p) // retail 826A2940
{
    unsigned* sub = (unsigned*)(p + 0x40);
    unsigned char c = ((VFnB)VSLOT(sub, 0x1c))(sub);
    if (c != 0) {
        ((VFn)VSLOT(sub, 0x2c))(sub);
        ((VFn)VSLOT(sub, 0x34))(sub);
    }
}

void GetSlot58Value(void* p, unsigned* out) // retail 82A4A420
{
    int* r;
    int hr = ((VFnI1)VSLOT(p, 0x58))(p, &r);
    if (hr >= 0) {
        *out = *(unsigned*)((char*)r + 0x10);
    }
}

void ApplyTwoSlots(unsigned* p) // retail 823608F8
{
    ((VFn1)VSLOT(p, 0x4a8))(p, *(int*)(p[0x26] + 0x240));
    ((VFn1)VSLOT(p, 0x4ac))(p, *(int*)(p[0x26] + 0x244));
}

extern void Base_823963D8();
extern void Extra_825D55F8(void* p);
void UpdateIfFlag208(char* p) // retail 825D5388
{
    Base_823963D8();
    if (*(char*)(p + 0x208) != 0) {
        Extra_825D55F8(p);
    }
}

extern unsigned* g_Object_82DE3FB8;
void DeleteGlobalObject() // retail 8254EB00
{
    if (g_Object_82DE3FB8 != 0) {
        ((VFn1)VSLOT(g_Object_82DE3FB8, 0))(g_Object_82DE3FB8, 1);
        g_Object_82DE3FB8 = 0;
    }
}

int FetchSlot28IsMinusOne(int* p) // retail 82950D30
{
    int v = ((VFnI)VSLOT(p, 0x28))(p);
    p[2] = v;
    return v == -1;
}

unsigned char GetEntryFlag(unsigned* p, int idx) // retail 824130F8
{
    unsigned char ok = ((VFnB)VSLOT(p, 0x24))(p);
    unsigned e;
    if (ok == 0 || (e = *(unsigned*)(idx * 0x18 + p[2] + 0xc), e == 0)) {
        return 0;
    }
    return *(unsigned char*)(e + 0x59);
}

extern void Base_82485678(void* p);
void ShutdownObject(unsigned* p) // retail 825183A8
{
    if (p[0x122] != 0 && *(unsigned*)(p[0x122] + 0x28) != 0) {
        ((VFn)VSLOT(p + 0x121, 0xc))(p + 0x121);
    }
    ((VFn)VSLOT(p, 0x448))(p);
    Base_82485678(p);
}

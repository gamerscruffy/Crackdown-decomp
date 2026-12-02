// Hand-decompiled small functions, batch 7 (PROVISIONAL names).

typedef void (*VFn)(void*);
typedef void (*VFn1)(void*, int);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

int IsNotErrorCode(int** p) // retail 8274A6A8
{
    return **p != -0x3fffffe9;
}

extern void Cleanup_829AC4C8(void* a, unsigned b, unsigned c);
void DestroyWithCleanup(unsigned* p) // retail 82967A80 (virtual dtor slot 0, flag 1 = delete)
{
    Cleanup_829AC4C8(p + 0xc, p[3], p[2]);
    ((VFn1)VSLOT(p, 0))(p, 1);
}

extern void Grow_8294EB50(void* v, int n);
void PushBackIndirect(int** pv, int value) // retail 829A8BC0 (vector held through a pointer)
{
    int* vec = *pv;
    if (vec[1] == (vec[2] & 0x3fffffff)) {
        Grow_8294EB50(vec, 4);
    }
    *(int*)(vec[1] * 4 + vec[0]) = value;
    vec[1] = vec[1] + 1;
}

unsigned char SyncDirty(unsigned* p) // retail 82A047C0
{
    VFn1 f = (VFn1)VSLOT(p, 0x28);
    f(p, *(unsigned*)(*(char**)(p[0xf] + 8) + 0x14));
    if (p[0xe] != (unsigned)-1) {
        *(unsigned char*)(p + 3) = 1;
    }
    return *(unsigned char*)(p + 3);
}

extern char* Get_821FA3D8();
extern void Notify_82419108(char* sub);
void SetMode890(unsigned* self, int mode) // retail 8265E0C8
{
    if (*(int*)(Get_821FA3D8() + 0x890) != mode) {
        char* sub = Get_821FA3D8() + 0x624;
        *(int*)(sub + 0x26c) = mode;
        Notify_82419108(sub);
        ((VFn)VSLOT(self, 0))(self);
    }
}

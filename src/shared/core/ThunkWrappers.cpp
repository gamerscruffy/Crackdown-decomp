// Small call-through wrappers (PROVISIONAL grouping and names). Callees keep retail names.
void* sub_821FA3D8(void*);
void sub_82381960(void*);
void sub_8263A858(void*, int);
void sub_8263E0D8(void*);
void sub_82664DA0(void*);
void sub_82671370(void*, int);
void sub_826726F8(void*);
void sub_826731D0(void*);
void sub_828D8800(void*);
void sub_82931D50(void*);
void sub_82A9FE30(void*);
void* sub_82AC1F70(void*);

int Thunk_8263A830(void* p)
{
    sub_8263A858(p, 0x0);
    return 0x0;
}

int Thunk_8263DEE0(void* p)
{
    sub_8263E0D8(p);
    return 0x0;
}

int Thunk_8265DF88(void* p)
{
    return *(int*)((char*)(sub_821FA3D8(p)) + 0x884);
}

int Thunk_8265DFB0(void* p)
{
    return *(int*)((char*)(sub_821FA3D8(p)) + 0x888);
}

int Thunk_8265E010(void* p)
{
    return *(int*)((char*)(sub_821FA3D8(p)) + 0x88c);
}

int Thunk_8265E0A0(void* p)
{
    return *(int*)((char*)(sub_821FA3D8(p)) + 0x890);
}

int Thunk_8265E198(void* p)
{
    return *(int*)((char*)(sub_821FA3D8(p)) + 0x894);
}

int Thunk_8265E228(void* p)
{
    return *(int*)((char*)(sub_821FA3D8(p)) + 0x898);
}

int Thunk_82664D78(void* p)
{
    sub_82664DA0(p);
    return 0x0;
}

int Thunk_826712D0(void* p)
{
    sub_82671370(p, 0x100);
    return 0x0;
}

int Thunk_826712F8(void* p)
{
    sub_82671370(p, 0x101);
    return 0x0;
}

int Thunk_82671320(void* p)
{
    sub_82671370(p, 0x102);
    return 0x0;
}

int Thunk_82671348(void* p)
{
    sub_82671370(p, 0x103);
    return 0x0;
}

int Thunk_82672430(void* p)
{
    sub_826726F8(p);
    return 0x0;
}

int Thunk_82672C70(void* p)
{
    sub_826731D0(p);
    return 0x0;
}

int Thunk_828D8B00(void* p)
{
    sub_828D8800(p);
    return 0x0;
}

int Thunk_82931EF0(void* p)
{
    sub_82931D50(p);
    return 0x1;
}

int Thunk_82A70D88(void* p)
{
    sub_82381960(p);
    return 0x0;
}

int Thunk_82AA52B8(void* p)
{
    sub_82A9FE30(p);
    return 0x1;
}

int Thunk_82AC35B0(void* p)
{
    return *(int*)((char*)(sub_82AC1F70(p)) + 0x90);
}

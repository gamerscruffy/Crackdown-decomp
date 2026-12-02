// Constructors of classes with a single base: run the base constructor, then install the derived vtable and return this
// (PROVISIONAL names; bases and vtables keep their retail addresses).

extern void BaseCtor_82188FE8(void* pThis); // retail 82188FE8
extern void BaseCtor_82741C40(void* pThis); // retail 82741C40
extern void BaseCtor_827A3960(void* pThis); // retail 827A3960
extern void BaseCtor_82916F68(void* pThis); // retail 82916F68
extern void BaseCtor_8291B2F0(void* pThis); // retail 8291B2F0
extern void BaseCtor_8298E0B0(void* pThis); // retail 8298E0B0
extern void BaseCtor_82991260(void* pThis); // retail 82991260
extern void BaseCtor_82A1B880(void* pThis); // retail 82A1B880
extern void BaseCtor_82A1BC08(void* pThis); // retail 82A1BC08
extern void BaseCtor_82A1BCD0(void* pThis); // retail 82A1BCD0
extern void BaseCtor_82A1ED40(void* pThis); // retail 82A1ED40
extern void BaseCtor_82A5CE20(void* pThis); // retail 82A5CE20
extern void* VTable_82001310[]; // retail 82001310
extern void* VTable_82009F28[]; // retail 82009F28
extern void* VTable_8200A1B0[]; // retail 8200A1B0
extern void* VTable_82037FE0[]; // retail 82037FE0
extern void* VTable_82039760[]; // retail 82039760
extern void* VTable_8204AC98[]; // retail 8204AC98
extern void* VTable_8204B088[]; // retail 8204B088
extern void* VTable_82053E64[]; // retail 82053E64
extern void* VTable_820551F8[]; // retail 820551F8
extern void* VTable_82056C38[]; // retail 82056C38
extern void* VTable_8207CCE4[]; // retail 8207CCE4

void* DerivedCtor_8213AEB8(void* pThis) // retail 8213AEB8
{
    BaseCtor_82188FE8(pThis);
    *(void**)pThis = VTable_8207CCE4;
    return pThis;
}

void* DerivedCtor_82722C30(void* pThis) // retail 82722C30
{
    BaseCtor_82741C40(pThis);
    *(void**)pThis = VTable_82001310;
    return pThis;
}

void* DerivedCtor_82775558(void* pThis) // retail 82775558
{
    BaseCtor_827A3960(pThis);
    *(void**)pThis = VTable_82009F28;
    return pThis;
}

void* DerivedCtor_827755A8(void* pThis) // retail 827755A8
{
    BaseCtor_827A3960(pThis);
    *(void**)pThis = VTable_8200A1B0;
    return pThis;
}

void* DerivedCtor_82917A68(void* pThis) // retail 82917A68
{
    BaseCtor_82916F68(pThis);
    *(void**)pThis = VTable_82037FE0;
    return pThis;
}

void* DerivedCtor_8291BE38(void* pThis) // retail 8291BE38
{
    BaseCtor_8291B2F0(pThis);
    *(void**)pThis = VTable_82039760;
    return pThis;
}

void* DerivedCtor_8298F8B8(void* pThis) // retail 8298F8B8
{
    BaseCtor_82991260(pThis);
    *(void**)pThis = VTable_8204AC98;
    return pThis;
}

void* DerivedCtor_82994BF8(void* pThis) // retail 82994BF8
{
    BaseCtor_8298E0B0(pThis);
    *(void**)pThis = VTable_8204B088;
    return pThis;
}

void* DerivedCtor_82A1BA20(void* pThis) // retail 82A1BA20
{
    BaseCtor_82A1B880(pThis);
    *(void**)pThis = VTable_82053E64;
    return pThis;
}

void* DerivedCtor_82A1BD98(void* pThis) // retail 82A1BD98
{
    BaseCtor_82A1BC08(pThis);
    *(void**)pThis = VTable_82053E64;
    return pThis;
}

void* DerivedCtor_82A1BDD8(void* pThis) // retail 82A1BDD8
{
    BaseCtor_82A1BCD0(pThis);
    *(void**)pThis = VTable_82053E64;
    return pThis;
}

void* DerivedCtor_82A1EE08(void* pThis) // retail 82A1EE08
{
    BaseCtor_82A1ED40(pThis);
    *(void**)pThis = VTable_820551F8;
    return pThis;
}

void* DerivedCtor_82A5C0B8(void* pThis) // retail 82A5C0B8
{
    BaseCtor_82A5CE20(pThis);
    *(void**)pThis = VTable_82056C38;
    return pThis;
}

void* DerivedCtor_82AB4438(void* pThis) // retail 82AB4438
{
    BaseCtor_82741C40(pThis);
    *(void**)pThis = VTable_8207CCE4;
    return pThis;
}


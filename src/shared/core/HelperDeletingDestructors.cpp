#pragma optimize("s", on)
// Deleting destructors that free through an out-of-line helper (retail 82A746C8 family; PROVISIONAL names).

extern void Dtor_82A74388(void* pThis); // retail 82A74388
extern void Dtor_82A74400(void* pThis); // retail 82A74400
extern void Dtor_82A99C80(void* pThis); // retail 82A99C80
extern void Dtor_82A9AFD0(void* pThis); // retail 82A9AFD0
extern void Dtor_82A9B490(void* pThis); // retail 82A9B490
extern void Dtor_82A9C950(void* pThis); // retail 82A9C950
extern void Dtor_82A9CE18(void* pThis); // retail 82A9CE18
extern void Dtor_82A9E8A8(void* pThis); // retail 82A9E8A8
extern void Dtor_82A9F388(void* pThis); // retail 82A9F388
extern void Dtor_82A9FCA8(void* pThis); // retail 82A9FCA8
extern void Dtor_82AA00A0(void* pThis); // retail 82AA00A0
extern void Dtor_82AA0DC0(void* pThis); // retail 82AA0DC0
extern void Dtor_82AA3358(void* pThis); // retail 82AA3358
extern void Dtor_82AA3590(void* pThis); // retail 82AA3590
extern void Dtor_82AA3970(void* pThis); // retail 82AA3970
extern void Dtor_82AA3B08(void* pThis); // retail 82AA3B08
extern void Dtor_82AA5798(void* pThis); // retail 82AA5798
extern void Dtor_82AA5DA8(void* pThis); // retail 82AA5DA8
extern void Dtor_82AA7790(void* pThis); // retail 82AA7790
extern void Dtor_82AA80D0(void* pThis); // retail 82AA80D0
extern void Dtor_82AA8360(void* pThis); // retail 82AA8360
extern void Dtor_82AA8870(void* pThis); // retail 82AA8870
extern void Dtor_82AA8BB8(void* pThis); // retail 82AA8BB8
extern void Dtor_82AA90C8(void* pThis); // retail 82AA90C8
extern void FreeHelper_82381960(void* p); // retail 82381960
extern void FreeHelper_82A9B0A0(void* p); // retail 82A9B0A0

void* HelperDeletingDtor_82A746C8(void* pThis, unsigned nFlags) // retail 82A746C8
{
    Dtor_82A74400(pThis);
    if (nFlags & 1)
        FreeHelper_82381960(pThis);
    return pThis;
}

void* HelperDeletingDtor_82A75488(void* pThis, unsigned nFlags) // retail 82A75488
{
    Dtor_82A74388(pThis);
    if (nFlags & 1)
        FreeHelper_82381960(pThis);
    return pThis;
}

void* HelperDeletingDtor_82A9A828(void* pThis, unsigned nFlags) // retail 82A9A828
{
    Dtor_82A99C80(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82A9BC28(void* pThis, unsigned nFlags) // retail 82A9BC28
{
    Dtor_82A9B490(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82A9CD38(void* pThis, unsigned nFlags) // retail 82A9CD38
{
    Dtor_82A9C950(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82A9D440(void* pThis, unsigned nFlags) // retail 82A9D440
{
    Dtor_82A9CE18(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82A9EA30(void* pThis, unsigned nFlags) // retail 82A9EA30
{
    Dtor_82A9E8A8(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82A9F3E8(void* pThis, unsigned nFlags) // retail 82A9F3E8
{
    Dtor_82A9F388(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82A9FED8(void* pThis, unsigned nFlags) // retail 82A9FED8
{
    Dtor_82A9FCA8(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA0100(void* pThis, unsigned nFlags) // retail 82AA0100
{
    Dtor_82AA00A0(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA34E8(void* pThis, unsigned nFlags) // retail 82AA34E8
{
    Dtor_82AA3358(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA3720(void* pThis, unsigned nFlags) // retail 82AA3720
{
    Dtor_82AA3590(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA3A30(void* pThis, unsigned nFlags) // retail 82AA3A30
{
    Dtor_82AA3970(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA4290(void* pThis, unsigned nFlags) // retail 82AA4290
{
    Dtor_82AA3B08(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA59C8(void* pThis, unsigned nFlags) // retail 82AA59C8
{
    Dtor_82AA5798(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA5AF8(void* pThis, unsigned nFlags) // retail 82AA5AF8
{
    Dtor_82AA8360(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA5BB8(void* pThis, unsigned nFlags) // retail 82AA5BB8
{
    Dtor_82AA8870(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA5C08(void* pThis, unsigned nFlags) // retail 82AA5C08
{
    Dtor_82AA8BB8(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA5CD0(void* pThis, unsigned nFlags) // retail 82AA5CD0
{
    Dtor_82AA90C8(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA6B58(void* pThis, unsigned nFlags) // retail 82AA6B58
{
    Dtor_82AA0DC0(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA6BA8(void* pThis, unsigned nFlags) // retail 82AA6BA8
{
    Dtor_82AA5DA8(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA7990(void* pThis, unsigned nFlags) // retail 82AA7990
{
    Dtor_82A9AFD0(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA7A60(void* pThis, unsigned nFlags) // retail 82AA7A60
{
    Dtor_82AA7790(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

void* HelperDeletingDtor_82AA8310(void* pThis, unsigned nFlags) // retail 82AA8310
{
    Dtor_82AA80D0(pThis);
    if (nFlags & 1)
        FreeHelper_82A9B0A0(pThis);
    return pThis;
}

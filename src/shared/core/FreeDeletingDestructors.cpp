// Deleting destructors whose storage is released through the global free-function pointer (retail 82142678 family;
// PROVISIONAL grouping and names). Each thunk runs the destructor body, then (flags bit 0) frees the object.
extern void (*g_pfnFree)(void*); // retail 82BA2BFC (points at 82A1BE18)

extern void Dtor_82142608(void* pThis); // retail 82142608
void* FreeDeletingDtor_82142678(void* pThis, unsigned nFlags)
{
    Dtor_82142608(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}

extern void Dtor_82142728(void* pThis); // retail 82142728
void* FreeDeletingDtor_82142788(void* pThis, unsigned nFlags)
{
    Dtor_82142728(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}

extern void Dtor_82150FC8(void* pThis); // retail 82150FC8
void* FreeDeletingDtor_82151028(void* pThis, unsigned nFlags)
{
    Dtor_82150FC8(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}

extern void Dtor_8215DB48(void* pThis); // retail 8215DB48
void* FreeDeletingDtor_8215DAE8(void* pThis, unsigned nFlags)
{
    Dtor_8215DB48(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}

extern void Dtor_82A197B8(void* pThis); // retail 82A197B8
void* FreeDeletingDtor_82160DD8(void* pThis, unsigned nFlags)
{
    Dtor_82A197B8(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}

extern void Dtor_82A26818(void* pThis); // retail 82A26818
void* FreeDeletingDtor_82161520(void* pThis, unsigned nFlags)
{
    Dtor_82A26818(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}

extern void Dtor_82A3ABF0(void* pThis); // retail 82A3ABF0
void* FreeDeletingDtor_821626E0(void* pThis, unsigned nFlags)
{
    Dtor_82A3ABF0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}

extern void Dtor_821660E0(void* pThis); // retail 821660E0
void* FreeDeletingDtor_82166080(void* pThis, unsigned nFlags)
{
    Dtor_821660E0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}

extern void Dtor_82169698(void* pThis); // retail 82169698
void* FreeDeletingDtor_82169638(void* pThis, unsigned nFlags)
{
    Dtor_82169698(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}

extern void Dtor_82185790(void* pThis); // retail 82185790
void* FreeDeletingDtor_82185730(void* pThis, unsigned nFlags)
{
    Dtor_82185790(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}

extern void Dtor_82185860(void* pThis); // retail 82185860
void* FreeDeletingDtor_82185800(void* pThis, unsigned nFlags)
{
    Dtor_82185860(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}

extern void Dtor_8219DEA0(void* pThis); // retail 8219DEA0
void* FreeDeletingDtor_8219DE40(void* pThis, unsigned nFlags)
{
    Dtor_8219DEA0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}

extern void Dtor_821E5DA0(void* pThis); // retail 821E5DA0
void* FreeDeletingDtor_821E5CC8(void* pThis, unsigned nFlags)
{
    Dtor_821E5DA0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}

extern void Dtor_82A05B30(void* pThis); // retail 82A05B30
#pragma optimize("s", on)
void* FreeDeletingDtor_82A060B0(void* pThis, unsigned nFlags)
{
    Dtor_82A05B30(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A09980(void* pThis); // retail 82A09980
#pragma optimize("s", on)
void* FreeDeletingDtor_82A09DD8(void* pThis, unsigned nFlags)
{
    Dtor_82A09980(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A0BEA8(void* pThis); // retail 82A0BEA8
#pragma optimize("s", on)
void* FreeDeletingDtor_82A0C290(void* pThis, unsigned nFlags)
{
    Dtor_82A0BEA8(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A0E518(void* pThis); // retail 82A0E518
#pragma optimize("s", on)
void* FreeDeletingDtor_82A0E6A8(void* pThis, unsigned nFlags)
{
    Dtor_82A0E518(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A0F7A0(void* pThis); // retail 82A0F7A0
#pragma optimize("s", on)
void* FreeDeletingDtor_82A0F928(void* pThis, unsigned nFlags)
{
    Dtor_82A0F7A0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A10300(void* pThis); // retail 82A10300
#pragma optimize("s", on)
void* FreeDeletingDtor_82A10458(void* pThis, unsigned nFlags)
{
    Dtor_82A10300(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A103D8(void* pThis); // retail 82A103D8
#pragma optimize("s", on)
void* FreeDeletingDtor_82A10640(void* pThis, unsigned nFlags)
{
    Dtor_82A103D8(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A10898(void* pThis); // retail 82A10898
#pragma optimize("s", on)
void* FreeDeletingDtor_82A10960(void* pThis, unsigned nFlags)
{
    Dtor_82A10898(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A11430(void* pThis); // retail 82A11430
#pragma optimize("s", on)
void* FreeDeletingDtor_82A11580(void* pThis, unsigned nFlags)
{
    Dtor_82A11430(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A119C8(void* pThis); // retail 82A119C8
#pragma optimize("s", on)
void* FreeDeletingDtor_82A11B50(void* pThis, unsigned nFlags)
{
    Dtor_82A119C8(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A12580(void* pThis); // retail 82A12580
#pragma optimize("s", on)
void* FreeDeletingDtor_82A13BD0(void* pThis, unsigned nFlags)
{
    Dtor_82A12580(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A15760(void* pThis); // retail 82A15760
#pragma optimize("s", on)
void* FreeDeletingDtor_82A15A98(void* pThis, unsigned nFlags)
{
    Dtor_82A15760(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A176F8(void* pThis); // retail 82A176F8
#pragma optimize("s", on)
void* FreeDeletingDtor_82A17D88(void* pThis, unsigned nFlags)
{
    Dtor_82A176F8(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A178E8(void* pThis); // retail 82A178E8
#pragma optimize("s", on)
void* FreeDeletingDtor_82A18028(void* pThis, unsigned nFlags)
{
    Dtor_82A178E8(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A190D0(void* pThis); // retail 82A190D0
#pragma optimize("s", on)
void* FreeDeletingDtor_82A19188(void* pThis, unsigned nFlags)
{
    Dtor_82A190D0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A197B8(void* pThis); // retail 82A197B8
#pragma optimize("s", on)
void* FreeDeletingDtor_82A19B10(void* pThis, unsigned nFlags)
{
    Dtor_82A197B8(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A1AD58(void* pThis); // retail 82A1AD58
#pragma optimize("s", on)
void* FreeDeletingDtor_82A1B1D0(void* pThis, unsigned nFlags)
{
    Dtor_82A1AD58(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A1C748(void* pThis); // retail 82A1C748
#pragma optimize("s", on)
void* FreeDeletingDtor_82A1C998(void* pThis, unsigned nFlags)
{
    Dtor_82A1C748(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A1D080(void* pThis); // retail 82A1D080
#pragma optimize("s", on)
void* FreeDeletingDtor_82A1D0E0(void* pThis, unsigned nFlags)
{
    Dtor_82A1D080(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A1D388(void* pThis); // retail 82A1D388
#pragma optimize("s", on)
void* FreeDeletingDtor_82A1D508(void* pThis, unsigned nFlags)
{
    Dtor_82A1D388(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A1D7D0(void* pThis); // retail 82A1D7D0
#pragma optimize("s", on)
void* FreeDeletingDtor_82A1D9C0(void* pThis, unsigned nFlags)
{
    Dtor_82A1D7D0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A1DDB8(void* pThis); // retail 82A1DDB8
#pragma optimize("s", on)
void* FreeDeletingDtor_82A1DF98(void* pThis, unsigned nFlags)
{
    Dtor_82A1DDB8(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A1DB98(void* pThis); // retail 82A1DB98
#pragma optimize("s", on)
void* FreeDeletingDtor_82A1E218(void* pThis, unsigned nFlags)
{
    Dtor_82A1DB98(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A1E988(void* pThis); // retail 82A1E988
#pragma optimize("s", on)
void* FreeDeletingDtor_82A1EA50(void* pThis, unsigned nFlags)
{
    Dtor_82A1E988(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A1F418(void* pThis); // retail 82A1F418
#pragma optimize("s", on)
void* FreeDeletingDtor_82A1F598(void* pThis, unsigned nFlags)
{
    Dtor_82A1F418(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A20310(void* pThis); // retail 82A20310
#pragma optimize("s", on)
void* FreeDeletingDtor_82A20890(void* pThis, unsigned nFlags)
{
    Dtor_82A20310(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A203C0(void* pThis); // retail 82A203C0
#pragma optimize("s", on)
void* FreeDeletingDtor_82A209D8(void* pThis, unsigned nFlags)
{
    Dtor_82A203C0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A20AD0(void* pThis); // retail 82A20AD0
#pragma optimize("s", on)
void* FreeDeletingDtor_82A210D0(void* pThis, unsigned nFlags)
{
    Dtor_82A20AD0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A24028(void* pThis); // retail 82A24028
#pragma optimize("s", on)
void* FreeDeletingDtor_82A245B0(void* pThis, unsigned nFlags)
{
    Dtor_82A24028(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A26818(void* pThis); // retail 82A26818
#pragma optimize("s", on)
void* FreeDeletingDtor_82A26C38(void* pThis, unsigned nFlags)
{
    Dtor_82A26818(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A27AE0(void* pThis); // retail 82A27AE0
#pragma optimize("s", on)
void* FreeDeletingDtor_82A27EE0(void* pThis, unsigned nFlags)
{
    Dtor_82A27AE0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A2B6A8(void* pThis); // retail 82A2B6A8
#pragma optimize("s", on)
void* FreeDeletingDtor_82A2B738(void* pThis, unsigned nFlags)
{
    Dtor_82A2B6A8(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A2B378(void* pThis); // retail 82A2B378
#pragma optimize("s", on)
void* FreeDeletingDtor_82A2C138(void* pThis, unsigned nFlags)
{
    Dtor_82A2B378(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A2B790(void* pThis); // retail 82A2B790
#pragma optimize("s", on)
void* FreeDeletingDtor_82A2C4C0(void* pThis, unsigned nFlags)
{
    Dtor_82A2B790(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A2EBA0(void* pThis); // retail 82A2EBA0
#pragma optimize("s", on)
void* FreeDeletingDtor_82A2F3E8(void* pThis, unsigned nFlags)
{
    Dtor_82A2EBA0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A2FE58(void* pThis); // retail 82A2FE58
#pragma optimize("s", on)
void* FreeDeletingDtor_82A302E0(void* pThis, unsigned nFlags)
{
    Dtor_82A2FE58(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A30B20(void* pThis); // retail 82A30B20
#pragma optimize("s", on)
void* FreeDeletingDtor_82A30C00(void* pThis, unsigned nFlags)
{
    Dtor_82A30B20(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A30348(void* pThis); // retail 82A30348
#pragma optimize("s", on)
void* FreeDeletingDtor_82A30D70(void* pThis, unsigned nFlags)
{
    Dtor_82A30348(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A30F10(void* pThis); // retail 82A30F10
#pragma optimize("s", on)
void* FreeDeletingDtor_82A316B8(void* pThis, unsigned nFlags)
{
    Dtor_82A30F10(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A32540(void* pThis); // retail 82A32540
#pragma optimize("s", on)
void* FreeDeletingDtor_82A327D8(void* pThis, unsigned nFlags)
{
    Dtor_82A32540(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A330A0(void* pThis); // retail 82A330A0
#pragma optimize("s", on)
void* FreeDeletingDtor_82A335D0(void* pThis, unsigned nFlags)
{
    Dtor_82A330A0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A37FE0(void* pThis); // retail 82A37FE0
#pragma optimize("s", on)
void* FreeDeletingDtor_82A381A0(void* pThis, unsigned nFlags)
{
    Dtor_82A37FE0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A3ABF0(void* pThis); // retail 82A3ABF0
#pragma optimize("s", on)
void* FreeDeletingDtor_82A3C230(void* pThis, unsigned nFlags)
{
    Dtor_82A3ABF0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A3E978(void* pThis); // retail 82A3E978
#pragma optimize("s", on)
void* FreeDeletingDtor_82A3F170(void* pThis, unsigned nFlags)
{
    Dtor_82A3E978(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A3FD38(void* pThis); // retail 82A3FD38
#pragma optimize("s", on)
void* FreeDeletingDtor_82A3FE28(void* pThis, unsigned nFlags)
{
    Dtor_82A3FD38(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A400D0(void* pThis); // retail 82A400D0
#pragma optimize("s", on)
void* FreeDeletingDtor_82A40160(void* pThis, unsigned nFlags)
{
    Dtor_82A400D0(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A44A18(void* pThis); // retail 82A44A18
#pragma optimize("s", on)
void* FreeDeletingDtor_82A451E8(void* pThis, unsigned nFlags)
{
    Dtor_82A44A18(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A45708(void* pThis); // retail 82A45708
#pragma optimize("s", on)
void* FreeDeletingDtor_82A46908(void* pThis, unsigned nFlags)
{
    Dtor_82A45708(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A46AB8(void* pThis); // retail 82A46AB8
#pragma optimize("s", on)
void* FreeDeletingDtor_82A46B18(void* pThis, unsigned nFlags)
{
    Dtor_82A46AB8(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A46B70(void* pThis); // retail 82A46B70
#pragma optimize("s", on)
void* FreeDeletingDtor_82A46BE0(void* pThis, unsigned nFlags)
{
    Dtor_82A46B70(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82185A80(void* pThis); // retail 82185A80
#pragma optimize("s", on)
void* FreeDeletingDtor_82A48C78(void* pThis, unsigned nFlags)
{
    Dtor_82185A80(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82A48D38(void* pThis); // retail 82A48D38
#pragma optimize("s", on)
void* FreeDeletingDtor_82A49198(void* pThis, unsigned nFlags)
{
    Dtor_82A48D38(pThis);
    if (nFlags & 1)
        g_pfnFree(pThis);
    return pThis;
}
#pragma optimize("", on)

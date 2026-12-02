// Screen/menu factory entry points (retail 8268E590 family): allocate the object (memory type 0x34, size per class) and run
// its constructor with (mem, owner->field4, arg, 1). Class names are PROVISIONAL; constructors keep their retail names.
#include "fundamental/Memory.h"
struct sFactoryOwner { int pad0; int ownerArg; };

struct sRaw_8268E590 { char b[0xac]; };
extern void* sub_82627920(void* pMem, int owner, int p, int one); // retail 82627920
void* MakeScreenObject_8268E590(sFactoryOwner* self, int p) // retail 8268E590
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268E590;
    if (pMem)
        pMem = sub_82627920(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268E600 { char b[0x16c]; };
extern void* sub_826778A0(void* pMem, int owner, int p, int one); // retail 826778A0
void* MakeScreenObject_8268E600(sFactoryOwner* self, int p) // retail 8268E600
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268E600;
    if (pMem)
        pMem = sub_826778A0(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268E670 { char b[0x120]; };
extern void* sub_826537C8(void* pMem, int owner, int p, int one); // retail 826537C8
void* MakeScreenObject_8268E670(sFactoryOwner* self, int p) // retail 8268E670
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268E670;
    if (pMem)
        pMem = sub_826537C8(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268E6E0 { char b[0x104]; };
extern void* sub_82679860(void* pMem, int owner, int p, int one); // retail 82679860
void* MakeScreenObject_8268E6E0(sFactoryOwner* self, int p) // retail 8268E6E0
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268E6E0;
    if (pMem)
        pMem = sub_82679860(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268E750 { char b[0x104]; };
extern void* sub_826799D0(void* pMem, int owner, int p, int one); // retail 826799D0
void* MakeScreenObject_8268E750(sFactoryOwner* self, int p) // retail 8268E750
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268E750;
    if (pMem)
        pMem = sub_826799D0(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268E890 { char b[0x108]; };
extern void* sub_82652078(void* pMem, int owner, int p, int one); // retail 82652078
void* MakeScreenObject_8268E890(sFactoryOwner* self, int p) // retail 8268E890
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268E890;
    if (pMem)
        pMem = sub_82652078(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268E900 { char b[0xf0]; };
extern void* sub_8267A318(void* pMem, int owner, int p, int one); // retail 8267A318
void* MakeScreenObject_8268E900(sFactoryOwner* self, int p) // retail 8268E900
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268E900;
    if (pMem)
        pMem = sub_8267A318(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268E970 { char b[0xe0]; };
extern void* sub_82679EE0(void* pMem, int owner, int p, int one); // retail 82679EE0
void* MakeScreenObject_8268E970(sFactoryOwner* self, int p) // retail 8268E970
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268E970;
    if (pMem)
        pMem = sub_82679EE0(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268EAB8 { char b[0x58]; };
extern void* sub_82676D60(void* pMem, int owner, int p, int one); // retail 82676D60
void* MakeScreenObject_8268EAB8(sFactoryOwner* self, int p) // retail 8268EAB8
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cOverlay.h", 0x6f) sRaw_8268EAB8;
    if (pMem)
        pMem = sub_82676D60(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268EB90 { char b[0x98]; };
extern void* sub_8263E700(void* pMem, int owner, int p, int one); // retail 8263E700
void* MakeScreenObject_8268EB90(sFactoryOwner* self, int p) // retail 8268EB90
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268EB90;
    if (pMem)
        pMem = sub_8263E700(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268EC00 { char b[0x98]; };
extern void* sub_82638050(void* pMem, int owner, int p, int one); // retail 82638050
void* MakeScreenObject_8268EC00(sFactoryOwner* self, int p) // retail 8268EC00
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268EC00;
    if (pMem)
        pMem = sub_82638050(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268EC70 { char b[0xd8]; };
extern void* sub_82657010(void* pMem, int owner, int p, int one); // retail 82657010
void* MakeScreenObject_8268EC70(sFactoryOwner* self, int p) // retail 8268EC70
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268EC70;
    if (pMem)
        pMem = sub_82657010(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268ECE0 { char b[0x120]; };
extern void* sub_82641DB8(void* pMem, int owner, int p, int one); // retail 82641DB8
void* MakeScreenObject_8268ECE0(sFactoryOwner* self, int p) // retail 8268ECE0
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268ECE0;
    if (pMem)
        pMem = sub_82641DB8(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268ED50 { char b[0x160]; };
extern void* sub_82642B98(void* pMem, int owner, int p, int one); // retail 82642B98
void* MakeScreenObject_8268ED50(sFactoryOwner* self, int p) // retail 8268ED50
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268ED50;
    if (pMem)
        pMem = sub_82642B98(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268EDC0 { char b[0xb0]; };
extern void* sub_8265CDF0(void* pMem, int owner, int p, int one); // retail 8265CDF0
void* MakeScreenObject_8268EDC0(sFactoryOwner* self, int p) // retail 8268EDC0
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268EDC0;
    if (pMem)
        pMem = sub_8265CDF0(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268EEE8 { char b[0xcc]; };
extern void* sub_82671C98(void* pMem, int owner, int p, int one); // retail 82671C98
void* MakeScreenObject_8268EEE8(sFactoryOwner* self, int p) // retail 8268EEE8
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268EEE8;
    if (pMem)
        pMem = sub_82671C98(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268EF58 { char b[0x9c]; };
extern void* sub_826727B0(void* pMem, int owner, int p, int one); // retail 826727B0
void* MakeScreenObject_8268EF58(sFactoryOwner* self, int p) // retail 8268EF58
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268EF58;
    if (pMem)
        pMem = sub_826727B0(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268EFC8 { char b[0xa8]; };
extern void* sub_82673E30(void* pMem, int owner, int p, int one); // retail 82673E30
void* MakeScreenObject_8268EFC8(sFactoryOwner* self, int p) // retail 8268EFC8
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268EFC8;
    if (pMem)
        pMem = sub_82673E30(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F038 { char b[0xa4]; };
extern void* sub_826737A8(void* pMem, int owner, int p, int one); // retail 826737A8
void* MakeScreenObject_8268F038(sFactoryOwner* self, int p) // retail 8268F038
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F038;
    if (pMem)
        pMem = sub_826737A8(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F188 { char b[0x120]; };
extern void* sub_826599A0(void* pMem, int owner, int p, int one); // retail 826599A0
void* MakeScreenObject_8268F188(sFactoryOwner* self, int p) // retail 8268F188
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F188;
    if (pMem)
        pMem = sub_826599A0(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F1F8 { char b[0x138]; };
extern void* sub_82656998(void* pMem, int owner, int p, int one); // retail 82656998
void* MakeScreenObject_8268F1F8(sFactoryOwner* self, int p) // retail 8268F1F8
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F1F8;
    if (pMem)
        pMem = sub_82656998(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F268 { char b[0xa8]; };
extern void* sub_8265A210(void* pMem, int owner, int p, int one); // retail 8265A210
void* MakeScreenObject_8268F268(sFactoryOwner* self, int p) // retail 8268F268
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F268;
    if (pMem)
        pMem = sub_8265A210(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F2D8 { char b[0x2d0]; };
extern void* sub_8265A738(void* pMem, int owner, int p, int one); // retail 8265A738
void* MakeScreenObject_8268F2D8(sFactoryOwner* self, int p) // retail 8268F2D8
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F2D8;
    if (pMem)
        pMem = sub_8265A738(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F348 { char b[0x90]; };
extern void* sub_8265C1F0(void* pMem, int owner, int p, int one); // retail 8265C1F0
void* MakeScreenObject_8268F348(sFactoryOwner* self, int p) // retail 8268F348
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F348;
    if (pMem)
        pMem = sub_8265C1F0(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F3B8 { char b[0xf0]; };
extern void* sub_82658908(void* pMem, int owner, int p, int one); // retail 82658908
void* MakeScreenObject_8268F3B8(sFactoryOwner* self, int p) // retail 8268F3B8
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F3B8;
    if (pMem)
        pMem = sub_82658908(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F428 { char b[0x1d4]; };
extern void* sub_82662F68(void* pMem, int owner, int p, int one); // retail 82662F68
void* MakeScreenObject_8268F428(sFactoryOwner* self, int p) // retail 8268F428
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F428;
    if (pMem)
        pMem = sub_82662F68(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F498 { char b[0x90]; };
extern void* sub_82664068(void* pMem, int owner, int p, int one); // retail 82664068
void* MakeScreenObject_8268F498(sFactoryOwner* self, int p) // retail 8268F498
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F498;
    if (pMem)
        pMem = sub_82664068(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F508 { char b[0xd4]; };
extern void* sub_82663D08(void* pMem, int owner, int p, int one); // retail 82663D08
void* MakeScreenObject_8268F508(sFactoryOwner* self, int p) // retail 8268F508
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F508;
    if (pMem)
        pMem = sub_82663D08(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F578 { char b[0x1c8]; };
extern void* sub_8265E740(void* pMem, int owner, int p, int one); // retail 8265E740
void* MakeScreenObject_8268F578(sFactoryOwner* self, int p) // retail 8268F578
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F578;
    if (pMem)
        pMem = sub_8265E740(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F5E8 { char b[0x1c8]; };
extern void* sub_8265F060(void* pMem, int owner, int p, int one); // retail 8265F060
void* MakeScreenObject_8268F5E8(sFactoryOwner* self, int p) // retail 8268F5E8
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F5E8;
    if (pMem)
        pMem = sub_8265F060(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F658 { char b[0x1b0]; };
extern void* sub_8265F888(void* pMem, int owner, int p, int one); // retail 8265F888
void* MakeScreenObject_8268F658(sFactoryOwner* self, int p) // retail 8268F658
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F658;
    if (pMem)
        pMem = sub_8265F888(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F6C8 { char b[0x120]; };
extern void* sub_8265E370(void* pMem, int owner, int p, int one); // retail 8265E370
void* MakeScreenObject_8268F6C8(sFactoryOwner* self, int p) // retail 8268F6C8
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F6C8;
    if (pMem)
        pMem = sub_8265E370(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F738 { char b[0x1f0]; };
extern void* sub_82664250(void* pMem, int owner, int p, int one); // retail 82664250
void* MakeScreenObject_8268F738(sFactoryOwner* self, int p) // retail 8268F738
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F738;
    if (pMem)
        pMem = sub_82664250(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F7A8 { char b[0xa0]; };
extern void* sub_82667238(void* pMem, int owner, int p, int one); // retail 82667238
void* MakeScreenObject_8268F7A8(sFactoryOwner* self, int p) // retail 8268F7A8
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F7A8;
    if (pMem)
        pMem = sub_82667238(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F818 { char b[0x144]; };
extern void* sub_82661598(void* pMem, int owner, int p, int one); // retail 82661598
void* MakeScreenObject_8268F818(sFactoryOwner* self, int p) // retail 8268F818
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F818;
    if (pMem)
        pMem = sub_82661598(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F8F0 { char b[0x98]; };
extern void* sub_82667A80(void* pMem, int owner, int p, int one); // retail 82667A80
void* MakeScreenObject_8268F8F0(sFactoryOwner* self, int p) // retail 8268F8F0
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F8F0;
    if (pMem)
        pMem = sub_82667A80(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F960 { char b[0xe8]; };
extern void* sub_82667E40(void* pMem, int owner, int p, int one); // retail 82667E40
void* MakeScreenObject_8268F960(sFactoryOwner* self, int p) // retail 8268F960
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F960;
    if (pMem)
        pMem = sub_82667E40(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268F9D0 { char b[0x224]; };
extern void* sub_8266F9F0(void* pMem, int owner, int p, int one); // retail 8266F9F0
void* MakeScreenObject_8268F9D0(sFactoryOwner* self, int p) // retail 8268F9D0
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268F9D0;
    if (pMem)
        pMem = sub_8266F9F0(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268FA40 { char b[0x90]; };
extern void* sub_8266B928(void* pMem, int owner, int p, int one); // retail 8266B928
void* MakeScreenObject_8268FA40(sFactoryOwner* self, int p) // retail 8268FA40
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268FA40;
    if (pMem)
        pMem = sub_8266B928(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268FAB0 { char b[0xe0]; };
extern void* sub_82658D78(void* pMem, int owner, int p, int one); // retail 82658D78
void* MakeScreenObject_8268FAB0(sFactoryOwner* self, int p) // retail 8268FAB0
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268FAB0;
    if (pMem)
        pMem = sub_82658D78(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268FB20 { char b[0x138]; };
extern void* sub_82674378(void* pMem, int owner, int p, int one); // retail 82674378
void* MakeScreenObject_8268FB20(sFactoryOwner* self, int p) // retail 8268FB20
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268FB20;
    if (pMem)
        pMem = sub_82674378(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268FB90 { char b[0x144]; };
extern void* sub_82674F28(void* pMem, int owner, int p, int one); // retail 82674F28
void* MakeScreenObject_8268FB90(sFactoryOwner* self, int p) // retail 8268FB90
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268FB90;
    if (pMem)
        pMem = sub_82674F28(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268FC00 { char b[0xa4]; };
extern void* sub_82676160(void* pMem, int owner, int p, int one); // retail 82676160
void* MakeScreenObject_8268FC00(sFactoryOwner* self, int p) // retail 8268FC00
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268FC00;
    if (pMem)
        pMem = sub_82676160(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268FC70 { char b[0xe4]; };
extern void* sub_8266BC18(void* pMem, int owner, int p, int one); // retail 8266BC18
void* MakeScreenObject_8268FC70(sFactoryOwner* self, int p) // retail 8268FC70
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268FC70;
    if (pMem)
        pMem = sub_8266BC18(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268FD70 { char b[0x18c]; };
extern void* sub_8262E378(void* pMem, int owner, int p, int one); // retail 8262E378
void* MakeScreenObject_8268FD70(sFactoryOwner* self, int p) // retail 8268FD70
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268FD70;
    if (pMem)
        pMem = sub_8262E378(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268FDE0 { char b[0x98]; };
extern void* sub_82637528(void* pMem, int owner, int p, int one); // retail 82637528
void* MakeScreenObject_8268FDE0(sFactoryOwner* self, int p) // retail 8268FDE0
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268FDE0;
    if (pMem)
        pMem = sub_82637528(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268FE50 { char b[0xcc]; };
extern void* sub_82633D30(void* pMem, int owner, int p, int one); // retail 82633D30
void* MakeScreenObject_8268FE50(sFactoryOwner* self, int p) // retail 8268FE50
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268FE50;
    if (pMem)
        pMem = sub_82633D30(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268FEC0 { char b[0xa0]; };
extern void* sub_826371B0(void* pMem, int owner, int p, int one); // retail 826371B0
void* MakeScreenObject_8268FEC0(sFactoryOwner* self, int p) // retail 8268FEC0
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268FEC0;
    if (pMem)
        pMem = sub_826371B0(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268FF30 { char b[0x9c]; };
extern void* sub_8262EDA0(void* pMem, int owner, int p, int one); // retail 8262EDA0
void* MakeScreenObject_8268FF30(sFactoryOwner* self, int p) // retail 8268FF30
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268FF30;
    if (pMem)
        pMem = sub_8262EDA0(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_8268FFA0 { char b[0xfc]; };
extern void* sub_826317F8(void* pMem, int owner, int p, int one); // retail 826317F8
void* MakeScreenObject_8268FFA0(sFactoryOwner* self, int p) // retail 8268FFA0
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_8268FFA0;
    if (pMem)
        pMem = sub_826317F8(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_82690010 { char b[0x2f8]; };
extern void* sub_82646590(void* pMem, int owner, int p, int one); // retail 82646590
void* MakeScreenObject_82690010(sFactoryOwner* self, int p) // retail 82690010
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_82690010;
    if (pMem)
        pMem = sub_82646590(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_82690080 { char b[0x1a4]; };
extern void* sub_8264D5C8(void* pMem, int owner, int p, int one); // retail 8264D5C8
void* MakeScreenObject_82690080(sFactoryOwner* self, int p) // retail 82690080
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_82690080;
    if (pMem)
        pMem = sub_8264D5C8(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_826900F0 { char b[0x314]; };
extern void* sub_82649EA8(void* pMem, int owner, int p, int one); // retail 82649EA8
void* MakeScreenObject_826900F0(sFactoryOwner* self, int p) // retail 826900F0
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_826900F0;
    if (pMem)
        pMem = sub_82649EA8(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_82690160 { char b[0x2b8]; };
extern void* sub_82648688(void* pMem, int owner, int p, int one); // retail 82648688
void* MakeScreenObject_82690160(sFactoryOwner* self, int p) // retail 82690160
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_82690160;
    if (pMem)
        pMem = sub_82648688(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_826901D0 { char b[0x138]; };
extern void* sub_82658278(void* pMem, int owner, int p, int one); // retail 82658278
void* MakeScreenObject_826901D0(sFactoryOwner* self, int p) // retail 826901D0
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_826901D0;
    if (pMem)
        pMem = sub_82658278(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_82690240 { char b[0xc4]; };
extern void* sub_8266A588(void* pMem, int owner, int p, int one); // retail 8266A588
void* MakeScreenObject_82690240(sFactoryOwner* self, int p) // retail 82690240
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_82690240;
    if (pMem)
        pMem = sub_8266A588(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_826902B0 { char b[0xb8]; };
extern void* sub_82668830(void* pMem, int owner, int p, int one); // retail 82668830
void* MakeScreenObject_826902B0(sFactoryOwner* self, int p) // retail 826902B0
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_826902B0;
    if (pMem)
        pMem = sub_82668830(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_82690320 { char b[0xc0]; };
extern void* sub_8265C648(void* pMem, int owner, int p, int one); // retail 8265C648
void* MakeScreenObject_82690320(sFactoryOwner* self, int p) // retail 82690320
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_82690320;
    if (pMem)
        pMem = sub_8265C648(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_82690390 { char b[0x144]; };
extern void* sub_82651840(void* pMem, int owner, int p, int one); // retail 82651840
void* MakeScreenObject_82690390(sFactoryOwner* self, int p) // retail 82690390
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_82690390;
    if (pMem)
        pMem = sub_82651840(pMem, self->ownerArg, p, 1);
    return pMem;
}

struct sRaw_82690400 { char b[0xb0]; };
extern void* sub_8267A5D0(void* pMem, int owner, int p, int one); // retail 8267A5D0
void* MakeScreenObject_82690400(sFactoryOwner* self, int p) // retail 82690400
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xf8) sRaw_82690400;
    if (pMem)
        pMem = sub_8267A5D0(pMem, self->ownerArg, p, 1);
    return pMem;
}

// Scalar deleting destructors of classes not decompiled yet (PROVISIONAL grouping and names).
// Each retail thunk calls the class destructor body, then frees the object through the global operator delete
// (cMemoryBlock inlined) when bit 0 of the flags is set. Destructor bodies stay at their retail names.
#include "fundamental/Memory.h"

extern void Dtor_82130FD0(void* pThis); // retail 82130FD0
void* DeletingDtor_82130CB0(void* pThis, unsigned nFlags)
{
    Dtor_82130FD0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82133448(void* pThis); // retail 82133448
void* DeletingDtor_821333E0(void* pThis, unsigned nFlags)
{
    Dtor_82133448(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82134510(void* pThis); // retail 82134510
void* DeletingDtor_82134168(void* pThis, unsigned nFlags)
{
    Dtor_82134510(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82134D80(void* pThis); // retail 82134D80
void* DeletingDtor_82134D18(void* pThis, unsigned nFlags)
{
    Dtor_82134D80(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82137888(void* pThis); // retail 82137888
void* DeletingDtor_82137820(void* pThis, unsigned nFlags)
{
    Dtor_82137888(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82137EF8(void* pThis); // retail 82137EF8
void* DeletingDtor_82137E90(void* pThis, unsigned nFlags)
{
    Dtor_82137EF8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821380C0(void* pThis); // retail 821380C0
void* DeletingDtor_82138058(void* pThis, unsigned nFlags)
{
    Dtor_821380C0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821393D8(void* pThis); // retail 821393D8
void* DeletingDtor_82139370(void* pThis, unsigned nFlags)
{
    Dtor_821393D8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821458F0(void* pThis); // retail 821458F0
void* DeletingDtor_82145888(void* pThis, unsigned nFlags)
{
    Dtor_821458F0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8214ACE8(void* pThis); // retail 8214ACE8
void* DeletingDtor_8214AC80(void* pThis, unsigned nFlags)
{
    Dtor_8214ACE8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82154350(void* pThis); // retail 82154350
void* DeletingDtor_821542E8(void* pThis, unsigned nFlags)
{
    Dtor_82154350(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82168B30(void* pThis); // retail 82168B30
void* DeletingDtor_82168AC8(void* pThis, unsigned nFlags)
{
    Dtor_82168B30(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8216B0A0(void* pThis); // retail 8216B0A0
void* DeletingDtor_8216B038(void* pThis, unsigned nFlags)
{
    Dtor_8216B0A0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8216BD30(void* pThis); // retail 8216BD30
void* DeletingDtor_8216BCC8(void* pThis, unsigned nFlags)
{
    Dtor_8216BD30(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821870C8(void* pThis); // retail 821870C8
void* DeletingDtor_82186FF0(void* pThis, unsigned nFlags)
{
    Dtor_821870C8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82187528(void* pThis); // retail 82187528
void* DeletingDtor_82187E68(void* pThis, unsigned nFlags)
{
    Dtor_82187528(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82190328(void* pThis); // retail 82190328
void* DeletingDtor_8218EB78(void* pThis, unsigned nFlags)
{
    Dtor_82190328(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82195B98(void* pThis); // retail 82195B98
void* DeletingDtor_821959F8(void* pThis, unsigned nFlags)
{
    Dtor_82195B98(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82196BF0(void* pThis); // retail 82196BF0
void* DeletingDtor_82196B88(void* pThis, unsigned nFlags)
{
    Dtor_82196BF0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern char Vtbl_8207CAEC[];
void* DeletingDtor_8219C9D0(void* pThis, unsigned nFlags)
{
    *(char**)((char*)pThis + 0xD4) = Vtbl_8207CAEC;
    Dtor_82190328(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821AA438(void* pThis); // retail 821AA438
void* DeletingDtor_821AA3D8(void* pThis, unsigned nFlags)
{
    Dtor_821AA438(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821B9EE8(void* pThis); // retail 821B9EE8
void* DeletingDtor_821B9E80(void* pThis, unsigned nFlags)
{
    Dtor_821B9EE8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821BEDE8(void* pThis); // retail 821BEDE8
void* DeletingDtor_821BEF28(void* pThis, unsigned nFlags)
{
    Dtor_821BEDE8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821BF3C0(void* pThis); // retail 821BF3C0
void* DeletingDtor_821BF440(void* pThis, unsigned nFlags)
{
    Dtor_821BF3C0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821C27D0(void* pThis); // retail 821C27D0
void* DeletingDtor_821C2768(void* pThis, unsigned nFlags)
{
    Dtor_821C27D0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821CA788(void* pThis); // retail 821CA788
void* DeletingDtor_821CA720(void* pThis, unsigned nFlags)
{
    Dtor_821CA788(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821CB420(void* pThis); // retail 821CB420
void* DeletingDtor_821CB3B8(void* pThis, unsigned nFlags)
{
    Dtor_821CB420(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821CD0D8(void* pThis); // retail 821CD0D8
void* DeletingDtor_821CD070(void* pThis, unsigned nFlags)
{
    Dtor_821CD0D8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821D2120(void* pThis); // retail 821D2120
void* DeletingDtor_821D35C8(void* pThis, unsigned nFlags)
{
    Dtor_821D2120(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821E5D28(void* pThis); // retail 821E5D28
void* DeletingDtor_821E6978(void* pThis, unsigned nFlags)
{
    Dtor_821E5D28(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821E9D08(void* pThis); // retail 821E9D08
void* DeletingDtor_821E9CA0(void* pThis, unsigned nFlags)
{
    Dtor_821E9D08(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821ED580(void* pThis); // retail 821ED580
void* DeletingDtor_821ED518(void* pThis, unsigned nFlags)
{
    Dtor_821ED580(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8239AE50(void* pThis); // retail 8239AE50
void* DeletingDtor_821F33E8(void* pThis, unsigned nFlags)
{
    Dtor_8239AE50(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821F3490(void* pThis); // retail 821F3490
void* DeletingDtor_821F35A8(void* pThis, unsigned nFlags)
{
    Dtor_821F3490(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821F5BE0(void* pThis); // retail 821F5BE0
void* DeletingDtor_821F5B78(void* pThis, unsigned nFlags)
{
    Dtor_821F5BE0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821F7450(void* pThis); // retail 821F7450
void* DeletingDtor_821F73E8(void* pThis, unsigned nFlags)
{
    Dtor_821F7450(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821F7680(void* pThis); // retail 821F7680
void* DeletingDtor_821F7768(void* pThis, unsigned nFlags)
{
    Dtor_821F7680(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821F7E20(void* pThis); // retail 821F7E20
void* DeletingDtor_821F7DB8(void* pThis, unsigned nFlags)
{
    Dtor_821F7E20(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821FA700(void* pThis); // retail 821FA700
void* DeletingDtor_821FA698(void* pThis, unsigned nFlags)
{
    Dtor_821FA700(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821FAF58(void* pThis); // retail 821FAF58
void* DeletingDtor_821FAFE0(void* pThis, unsigned nFlags)
{
    Dtor_821FAF58(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821FB518(void* pThis); // retail 821FB518
void* DeletingDtor_821FB4B0(void* pThis, unsigned nFlags)
{
    Dtor_821FB518(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821FCC80(void* pThis); // retail 821FCC80
void* DeletingDtor_821FCC18(void* pThis, unsigned nFlags)
{
    Dtor_821FCC80(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821FEFF0(void* pThis); // retail 821FEFF0
void* DeletingDtor_821FF168(void* pThis, unsigned nFlags)
{
    Dtor_821FEFF0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_821FFA38(void* pThis); // retail 821FFA38
void* DeletingDtor_821FF9D0(void* pThis, unsigned nFlags)
{
    Dtor_821FFA38(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82201348(void* pThis); // retail 82201348
void* DeletingDtor_822012E0(void* pThis, unsigned nFlags)
{
    Dtor_82201348(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82202730(void* pThis); // retail 82202730
void* DeletingDtor_822026C8(void* pThis, unsigned nFlags)
{
    Dtor_82202730(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82204008(void* pThis); // retail 82204008
void* DeletingDtor_82203FA0(void* pThis, unsigned nFlags)
{
    Dtor_82204008(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82205A00(void* pThis); // retail 82205A00
void* DeletingDtor_82205998(void* pThis, unsigned nFlags)
{
    Dtor_82205A00(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_822087F8(void* pThis); // retail 822087F8
void* DeletingDtor_82208790(void* pThis, unsigned nFlags)
{
    Dtor_822087F8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82213D70(void* pThis); // retail 82213D70
void* DeletingDtor_82213D08(void* pThis, unsigned nFlags)
{
    Dtor_82213D70(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82215A90(void* pThis); // retail 82215A90
void* DeletingDtor_82215A28(void* pThis, unsigned nFlags)
{
    Dtor_82215A90(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8221F2F8(void* pThis); // retail 8221F2F8
void* DeletingDtor_8221F290(void* pThis, unsigned nFlags)
{
    Dtor_8221F2F8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82224DE8(void* pThis); // retail 82224DE8
void* DeletingDtor_82224D80(void* pThis, unsigned nFlags)
{
    Dtor_82224DE8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_822488B8(void* pThis); // retail 822488B8
void* DeletingDtor_82248850(void* pThis, unsigned nFlags)
{
    Dtor_822488B8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82561A68(void* pThis); // retail 82561A68
void* DeletingDtor_82263148(void* pThis, unsigned nFlags)
{
    Dtor_82561A68(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8226F5A8(void* pThis); // retail 8226F5A8
void* DeletingDtor_8226F530(void* pThis, unsigned nFlags)
{
    Dtor_8226F5A8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82271DD8(void* pThis); // retail 82271DD8
void* DeletingDtor_82271D10(void* pThis, unsigned nFlags)
{
    Dtor_82271DD8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82272C80(void* pThis); // retail 82272C80
void* DeletingDtor_82272C18(void* pThis, unsigned nFlags)
{
    Dtor_82272C80(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82286B78(void* pThis); // retail 82286B78
void* DeletingDtor_82286458(void* pThis, unsigned nFlags)
{
    Dtor_82286B78(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8229B1E0(void* pThis); // retail 8229B1E0
void* DeletingDtor_8229B178(void* pThis, unsigned nFlags)
{
    Dtor_8229B1E0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8229EB40(void* pThis); // retail 8229EB40
void* DeletingDtor_8229CBE0(void* pThis, unsigned nFlags)
{
    Dtor_8229EB40(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8229D9D8(void* pThis); // retail 8229D9D8
void* DeletingDtor_8229D970(void* pThis, unsigned nFlags)
{
    Dtor_8229D9D8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_822B6990(void* pThis); // retail 822B6990
void* DeletingDtor_822B6928(void* pThis, unsigned nFlags)
{
    Dtor_822B6990(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_822B8B58(void* pThis); // retail 822B8B58
void* DeletingDtor_822B7D78(void* pThis, unsigned nFlags)
{
    Dtor_822B8B58(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_822C1468(void* pThis); // retail 822C1468
void* DeletingDtor_822C1390(void* pThis, unsigned nFlags)
{
    Dtor_822C1468(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_822C34C0(void* pThis); // retail 822C34C0
void* DeletingDtor_822C3458(void* pThis, unsigned nFlags)
{
    Dtor_822C34C0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_822ECA20(void* pThis); // retail 822ECA20
void* DeletingDtor_822EC9C0(void* pThis, unsigned nFlags)
{
    Dtor_822ECA20(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_822EE018(void* pThis); // retail 822EE018
void* DeletingDtor_822EDFB8(void* pThis, unsigned nFlags)
{
    Dtor_822EE018(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_822C13F8(void* pThis); // retail 822C13F8
void* DeletingDtor_822FEB98(void* pThis, unsigned nFlags)
{
    Dtor_822C13F8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_822FFD48(void* pThis); // retail 822FFD48
void* DeletingDtor_822FFCE0(void* pThis, unsigned nFlags)
{
    Dtor_822FFD48(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82311C18(void* pThis); // retail 82311C18
void* DeletingDtor_82311BB0(void* pThis, unsigned nFlags)
{
    Dtor_82311C18(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82312C90(void* pThis); // retail 82312C90
void* DeletingDtor_82312C28(void* pThis, unsigned nFlags)
{
    Dtor_82312C90(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82319DA0(void* pThis); // retail 82319DA0
void* DeletingDtor_82319D38(void* pThis, unsigned nFlags)
{
    Dtor_82319DA0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8231A2B0(void* pThis); // retail 8231A2B0
void* DeletingDtor_8231A248(void* pThis, unsigned nFlags)
{
    Dtor_8231A2B0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8231F460(void* pThis); // retail 8231F460
void* DeletingDtor_8231F3F8(void* pThis, unsigned nFlags)
{
    Dtor_8231F460(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8231FA68(void* pThis); // retail 8231FA68
void* DeletingDtor_8231FA00(void* pThis, unsigned nFlags)
{
    Dtor_8231FA68(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8234B478(void* pThis); // retail 8234B478
void* DeletingDtor_8234B410(void* pThis, unsigned nFlags)
{
    Dtor_8234B478(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8234C1B8(void* pThis); // retail 8234C1B8
void* DeletingDtor_8234C158(void* pThis, unsigned nFlags)
{
    Dtor_8234C1B8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8248A178(void* pThis); // retail 8248A178
void* DeletingDtor_82350B18(void* pThis, unsigned nFlags)
{
    Dtor_8248A178(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82350E20(void* pThis); // retail 82350E20
void* DeletingDtor_82350DB8(void* pThis, unsigned nFlags)
{
    Dtor_82350E20(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82353248(void* pThis); // retail 82353248
void* DeletingDtor_82353328(void* pThis, unsigned nFlags)
{
    Dtor_82353248(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82353AC0(void* pThis); // retail 82353AC0
void* DeletingDtor_82353A58(void* pThis, unsigned nFlags)
{
    Dtor_82353AC0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82355418(void* pThis); // retail 82355418
void* DeletingDtor_823553B0(void* pThis, unsigned nFlags)
{
    Dtor_82355418(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82356258(void* pThis); // retail 82356258
void* DeletingDtor_823561F0(void* pThis, unsigned nFlags)
{
    Dtor_82356258(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823584F8(void* pThis); // retail 823584F8
void* DeletingDtor_82358490(void* pThis, unsigned nFlags)
{
    Dtor_823584F8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8235CFC8(void* pThis); // retail 8235CFC8
void* DeletingDtor_8235D030(void* pThis, unsigned nFlags)
{
    Dtor_8235CFC8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8235E040(void* pThis); // retail 8235E040
void* DeletingDtor_8235DFD8(void* pThis, unsigned nFlags)
{
    Dtor_8235E040(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8235E7D8(void* pThis); // retail 8235E7D8
void* DeletingDtor_8235E770(void* pThis, unsigned nFlags)
{
    Dtor_8235E7D8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8235FF20(void* pThis); // retail 8235FF20
void* DeletingDtor_8235FEB8(void* pThis, unsigned nFlags)
{
    Dtor_8235FF20(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82362278(void* pThis); // retail 82362278
void* DeletingDtor_823620E0(void* pThis, unsigned nFlags)
{
    Dtor_82362278(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823635F8(void* pThis); // retail 823635F8
void* DeletingDtor_82363590(void* pThis, unsigned nFlags)
{
    Dtor_823635F8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82364200(void* pThis); // retail 82364200
void* DeletingDtor_82364198(void* pThis, unsigned nFlags)
{
    Dtor_82364200(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82364DF0(void* pThis); // retail 82364DF0
void* DeletingDtor_82364D88(void* pThis, unsigned nFlags)
{
    Dtor_82364DF0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82365730(void* pThis); // retail 82365730
void* DeletingDtor_823656C8(void* pThis, unsigned nFlags)
{
    Dtor_82365730(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823669C8(void* pThis); // retail 823669C8
void* DeletingDtor_82366960(void* pThis, unsigned nFlags)
{
    Dtor_823669C8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82368C78(void* pThis); // retail 82368C78
void* DeletingDtor_82368C10(void* pThis, unsigned nFlags)
{
    Dtor_82368C78(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8236BF88(void* pThis); // retail 8236BF88
void* DeletingDtor_8236BF20(void* pThis, unsigned nFlags)
{
    Dtor_8236BF88(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823740A0(void* pThis); // retail 823740A0
void* DeletingDtor_82374038(void* pThis, unsigned nFlags)
{
    Dtor_823740A0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82375498(void* pThis); // retail 82375498
void* DeletingDtor_82375338(void* pThis, unsigned nFlags)
{
    Dtor_82375498(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82382F38(void* pThis); // retail 82382F38
void* DeletingDtor_82382ED8(void* pThis, unsigned nFlags)
{
    Dtor_82382F38(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823885C8(void* pThis); // retail 823885C8
void* DeletingDtor_82388560(void* pThis, unsigned nFlags)
{
    Dtor_823885C8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82392448(void* pThis); // retail 82392448
void* DeletingDtor_823923E0(void* pThis, unsigned nFlags)
{
    Dtor_82392448(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82395F48(void* pThis); // retail 82395F48
void* DeletingDtor_82395100(void* pThis, unsigned nFlags)
{
    Dtor_82395F48(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82398E60(void* pThis); // retail 82398E60
void* DeletingDtor_82398888(void* pThis, unsigned nFlags)
{
    Dtor_82398E60(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}


extern void Dtor_82393738(void* pThis); // retail 82393738
void* DeletingDtor_8239DEF0(void* pThis, unsigned nFlags)
{
    Dtor_82393738(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823C9238(void* pThis); // retail 823C9238
void* DeletingDtor_823C9070(void* pThis, unsigned nFlags)
{
    Dtor_823C9238(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823CD268(void* pThis); // retail 823CD268
void* DeletingDtor_823CD200(void* pThis, unsigned nFlags)
{
    Dtor_823CD268(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823D57E0(void* pThis); // retail 823D57E0
void* DeletingDtor_823D5778(void* pThis, unsigned nFlags)
{
    Dtor_823D57E0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823D6078(void* pThis); // retail 823D6078
void* DeletingDtor_823D6010(void* pThis, unsigned nFlags)
{
    Dtor_823D6078(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void DtorBodyVT7BD8(unsigned* p); // retail 82404800
void* DeletingDtor_823D6750(void* pThis, unsigned nFlags)
{
    DtorBodyVT7BD8((unsigned*)((char*)pThis + 0x18));
    Dtor_823D6078(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823D6A58(void* pThis); // retail 823D6A58
void* DeletingDtor_823D69F0(void* pThis, unsigned nFlags)
{
    Dtor_823D6A58(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823D6D08(void* pThis); // retail 823D6D08
void* DeletingDtor_823D6CA0(void* pThis, unsigned nFlags)
{
    Dtor_823D6D08(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823D8240(void* pThis); // retail 823D8240
void* DeletingDtor_823D83B8(void* pThis, unsigned nFlags)
{
    Dtor_823D8240(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823D99B8(void* pThis); // retail 823D99B8
void* DeletingDtor_823D96B0(void* pThis, unsigned nFlags)
{
    Dtor_823D99B8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823DAC88(void* pThis); // retail 823DAC88
void* DeletingDtor_823DAC20(void* pThis, unsigned nFlags)
{
    Dtor_823DAC88(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823DC5C8(void* pThis); // retail 823DC5C8
void* DeletingDtor_823DC560(void* pThis, unsigned nFlags)
{
    Dtor_823DC5C8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823DCFD8(void* pThis); // retail 823DCFD8
void* DeletingDtor_823DCF68(void* pThis, unsigned nFlags)
{
    Dtor_823DCFD8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823DE010(void* pThis); // retail 823DE010
void* DeletingDtor_823DDFA8(void* pThis, unsigned nFlags)
{
    Dtor_823DE010(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823E0EE0(void* pThis); // retail 823E0EE0
void* DeletingDtor_823E0E78(void* pThis, unsigned nFlags)
{
    Dtor_823E0EE0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823E2880(void* pThis); // retail 823E2880
void* DeletingDtor_823E2818(void* pThis, unsigned nFlags)
{
    Dtor_823E2880(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823E3148(void* pThis); // retail 823E3148
void* DeletingDtor_823E3040(void* pThis, unsigned nFlags)
{
    Dtor_823E3148(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823E3D38(void* pThis); // retail 823E3D38
void* DeletingDtor_823E3CD0(void* pThis, unsigned nFlags)
{
    Dtor_823E3D38(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823E6658(void* pThis); // retail 823E6658
void* DeletingDtor_823E6590(void* pThis, unsigned nFlags)
{
    Dtor_823E6658(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823E8C90(void* pThis); // retail 823E8C90
void* DeletingDtor_823E9A08(void* pThis, unsigned nFlags)
{
    Dtor_823E8C90(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823EBE00(void* pThis); // retail 823EBE00
void* DeletingDtor_823EBD98(void* pThis, unsigned nFlags)
{
    Dtor_823EBE00(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823EC950(void* pThis); // retail 823EC950
void* DeletingDtor_823EC8E8(void* pThis, unsigned nFlags)
{
    Dtor_823EC950(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823ED378(void* pThis); // retail 823ED378
void* DeletingDtor_823ED310(void* pThis, unsigned nFlags)
{
    Dtor_823ED378(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823EF578(void* pThis); // retail 823EF578
void* DeletingDtor_823EF7B8(void* pThis, unsigned nFlags)
{
    Dtor_823EF578(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823F16B0(void* pThis); // retail 823F16B0
void* DeletingDtor_823F1648(void* pThis, unsigned nFlags)
{
    Dtor_823F16B0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823F2900(void* pThis); // retail 823F2900
void* DeletingDtor_823F2898(void* pThis, unsigned nFlags)
{
    Dtor_823F2900(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823F3A60(void* pThis); // retail 823F3A60
void* DeletingDtor_823F3E00(void* pThis, unsigned nFlags)
{
    Dtor_823F3A60(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823F5438(void* pThis); // retail 823F5438
void* DeletingDtor_823F53D0(void* pThis, unsigned nFlags)
{
    Dtor_823F5438(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823F6C00(void* pThis); // retail 823F6C00
void* DeletingDtor_823F6B98(void* pThis, unsigned nFlags)
{
    Dtor_823F6C00(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823F9060(void* pThis); // retail 823F9060
void* DeletingDtor_823F8FF8(void* pThis, unsigned nFlags)
{
    Dtor_823F9060(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823FB160(void* pThis); // retail 823FB160
void* DeletingDtor_823FB0F8(void* pThis, unsigned nFlags)
{
    Dtor_823FB160(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823FBAB0(void* pThis); // retail 823FBAB0
void* DeletingDtor_823FBA48(void* pThis, unsigned nFlags)
{
    Dtor_823FBAB0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823FD600(void* pThis); // retail 823FD600
void* DeletingDtor_823FD598(void* pThis, unsigned nFlags)
{
    Dtor_823FD600(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823FDBA0(void* pThis); // retail 823FDBA0
void* DeletingDtor_823FDB38(void* pThis, unsigned nFlags)
{
    Dtor_823FDBA0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823FE5C0(void* pThis); // retail 823FE5C0
void* DeletingDtor_823FE558(void* pThis, unsigned nFlags)
{
    Dtor_823FE5C0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823FF358(void* pThis); // retail 823FF358
void* DeletingDtor_823FED18(void* pThis, unsigned nFlags)
{
    Dtor_823FF358(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_823FFCB0(void* pThis); // retail 823FFCB0
void* DeletingDtor_823FFC48(void* pThis, unsigned nFlags)
{
    Dtor_823FFCB0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82403E00(void* pThis); // retail 82403E00
void* DeletingDtor_824069F0(void* pThis, unsigned nFlags)
{
    Dtor_82403E00(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82404800(void* pThis); // retail 82404800
void* DeletingDtor_82406A58(void* pThis, unsigned nFlags)
{
    Dtor_82404800(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8240C2A0(void* pThis); // retail 8240C2A0
void* DeletingDtor_8240C1D8(void* pThis, unsigned nFlags)
{
    Dtor_8240C2A0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8240DB88(void* pThis); // retail 8240DB88
void* DeletingDtor_8240DB20(void* pThis, unsigned nFlags)
{
    Dtor_8240DB88(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8241E2A8(void* pThis); // retail 8241E2A8
void* DeletingDtor_8241E138(void* pThis, unsigned nFlags)
{
    Dtor_8241E2A8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82422AE0(void* pThis); // retail 82422AE0
void* DeletingDtor_82422A78(void* pThis, unsigned nFlags)
{
    Dtor_82422AE0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82423BF0(void* pThis); // retail 82423BF0
void* DeletingDtor_82423B88(void* pThis, unsigned nFlags)
{
    Dtor_82423BF0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82418200(void* pThis); // retail 82418200
void* DeletingDtor_82423D88(void* pThis, unsigned nFlags)
{
    Dtor_82418200(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82418068(void* pThis); // retail 82418068
void* DeletingDtor_82424D78(void* pThis, unsigned nFlags)
{
    Dtor_82418068(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824276F8(void* pThis); // retail 824276F8
void* DeletingDtor_82427690(void* pThis, unsigned nFlags)
{
    Dtor_824276F8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82428528(void* pThis); // retail 82428528
void* DeletingDtor_824283E8(void* pThis, unsigned nFlags)
{
    Dtor_82428528(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82429BF8(void* pThis); // retail 82429BF8
void* DeletingDtor_82429B90(void* pThis, unsigned nFlags)
{
    Dtor_82429BF8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8242B120(void* pThis); // retail 8242B120
void* DeletingDtor_8242B068(void* pThis, unsigned nFlags)
{
    Dtor_8242B120(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8242F9A8(void* pThis); // retail 8242F9A8
void* DeletingDtor_8242F940(void* pThis, unsigned nFlags)
{
    Dtor_8242F9A8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82438B70(void* pThis); // retail 82438B70
void* DeletingDtor_82438B08(void* pThis, unsigned nFlags)
{
    Dtor_82438B70(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82439D68(void* pThis); // retail 82439D68
void* DeletingDtor_82439D00(void* pThis, unsigned nFlags)
{
    Dtor_82439D68(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8243A230(void* pThis); // retail 8243A230
void* DeletingDtor_8243A1C8(void* pThis, unsigned nFlags)
{
    Dtor_8243A230(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8243AA50(void* pThis); // retail 8243AA50
void* DeletingDtor_8243A9E8(void* pThis, unsigned nFlags)
{
    Dtor_8243AA50(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8243BB88(void* pThis); // retail 8243BB88
void* DeletingDtor_8243BB20(void* pThis, unsigned nFlags)
{
    Dtor_8243BB88(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8243F3E8(void* pThis); // retail 8243F3E8
void* DeletingDtor_8243F380(void* pThis, unsigned nFlags)
{
    Dtor_8243F3E8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8243FCB8(void* pThis); // retail 8243FCB8
void* DeletingDtor_8243FE08(void* pThis, unsigned nFlags)
{
    Dtor_8243FCB8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824400A8(void* pThis); // retail 824400A8
void* DeletingDtor_82440040(void* pThis, unsigned nFlags)
{
    Dtor_824400A8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82441390(void* pThis); // retail 82441390
void* DeletingDtor_82441250(void* pThis, unsigned nFlags)
{
    Dtor_82441390(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824450F0(void* pThis); // retail 824450F0
void* DeletingDtor_82445088(void* pThis, unsigned nFlags)
{
    Dtor_824450F0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824592B0(void* pThis); // retail 824592B0
void* DeletingDtor_82459E78(void* pThis, unsigned nFlags)
{
    Dtor_824592B0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8245E770(void* pThis); // retail 8245E770
void* DeletingDtor_8245E708(void* pThis, unsigned nFlags)
{
    Dtor_8245E770(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82463CA8(void* pThis); // retail 82463CA8
void* DeletingDtor_8245F290(void* pThis, unsigned nFlags)
{
    Dtor_82463CA8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82463018(void* pThis); // retail 82463018
void* DeletingDtor_824630F8(void* pThis, unsigned nFlags)
{
    Dtor_82463018(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82468AA8(void* pThis); // retail 82468AA8
void* DeletingDtor_82468A40(void* pThis, unsigned nFlags)
{
    Dtor_82468AA8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8247B738(void* pThis); // retail 8247B738
void* DeletingDtor_8247B6D0(void* pThis, unsigned nFlags)
{
    Dtor_8247B738(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8247CD00(void* pThis); // retail 8247CD00
void* DeletingDtor_8247CC98(void* pThis, unsigned nFlags)
{
    Dtor_8247CD00(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8247D5A8(void* pThis); // retail 8247D5A8
void* DeletingDtor_8247D540(void* pThis, unsigned nFlags)
{
    Dtor_8247D5A8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8247DB88(void* pThis); // retail 8247DB88
void* DeletingDtor_8247DB28(void* pThis, unsigned nFlags)
{
    Dtor_8247DB88(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82481A98(void* pThis); // retail 82481A98
void* DeletingDtor_824815B0(void* pThis, unsigned nFlags)
{
    Dtor_82481A98(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82485308(void* pThis); // retail 82485308
void* DeletingDtor_82484D20(void* pThis, unsigned nFlags)
{
    Dtor_82485308(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8248DDB8(void* pThis); // retail 8248DDB8
void* DeletingDtor_8248DD50(void* pThis, unsigned nFlags)
{
    Dtor_8248DDB8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824AC2D8(void* pThis); // retail 824AC2D8
void* DeletingDtor_824AC0A0(void* pThis, unsigned nFlags)
{
    Dtor_824AC2D8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824B09C0(void* pThis); // retail 824B09C0
void* DeletingDtor_824B0958(void* pThis, unsigned nFlags)
{
    Dtor_824B09C0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824B75B0(void* pThis); // retail 824B75B0
void* DeletingDtor_824B7548(void* pThis, unsigned nFlags)
{
    Dtor_824B75B0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824B9868(void* pThis); // retail 824B9868
void* DeletingDtor_824B9790(void* pThis, unsigned nFlags)
{
    Dtor_824B9868(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824BDE98(void* pThis); // retail 824BDE98
void* DeletingDtor_824BDE30(void* pThis, unsigned nFlags)
{
    Dtor_824BDE98(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824BEDC0(void* pThis); // retail 824BEDC0
void* DeletingDtor_824BED58(void* pThis, unsigned nFlags)
{
    Dtor_824BEDC0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824C28D8(void* pThis); // retail 824C28D8
void* DeletingDtor_824C21E8(void* pThis, unsigned nFlags)
{
    Dtor_824C28D8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824C65F0(void* pThis); // retail 824C65F0
void* DeletingDtor_824C5C78(void* pThis, unsigned nFlags)
{
    Dtor_824C65F0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824CD160(void* pThis); // retail 824CD160
void* DeletingDtor_824CCF68(void* pThis, unsigned nFlags)
{
    Dtor_824CD160(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824D0F90(void* pThis); // retail 824D0F90
void* DeletingDtor_824D0150(void* pThis, unsigned nFlags)
{
    Dtor_824D0F90(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824DDEF0(void* pThis); // retail 824DDEF0
void* DeletingDtor_824DDE88(void* pThis, unsigned nFlags)
{
    Dtor_824DDEF0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824E0AE8(void* pThis); // retail 824E0AE8
void* DeletingDtor_824E0608(void* pThis, unsigned nFlags)
{
    Dtor_824E0AE8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824EA0C0(void* pThis); // retail 824EA0C0
void* DeletingDtor_824EA058(void* pThis, unsigned nFlags)
{
    Dtor_824EA0C0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824EC668(void* pThis); // retail 824EC668
void* DeletingDtor_824EC600(void* pThis, unsigned nFlags)
{
    Dtor_824EC668(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824ED550(void* pThis); // retail 824ED550
void* DeletingDtor_824ED4E8(void* pThis, unsigned nFlags)
{
    Dtor_824ED550(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824ED928(void* pThis); // retail 824ED928
void* DeletingDtor_824ED8C0(void* pThis, unsigned nFlags)
{
    Dtor_824ED928(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824EF068(void* pThis); // retail 824EF068
void* DeletingDtor_824EF000(void* pThis, unsigned nFlags)
{
    Dtor_824EF068(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824CCFD0(void* pThis); // retail 824CCFD0
void* DeletingDtor_824F24D0(void* pThis, unsigned nFlags)
{
    Dtor_824CCFD0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_824F69A0(void* pThis); // retail 824F69A0
void* DeletingDtor_824F3A10(void* pThis, unsigned nFlags)
{
    Dtor_824F69A0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8250CAF8(void* pThis); // retail 8250CAF8
void* DeletingDtor_8250CA90(void* pThis, unsigned nFlags)
{
    Dtor_8250CAF8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82510988(void* pThis); // retail 82510988
void* DeletingDtor_82510920(void* pThis, unsigned nFlags)
{
    Dtor_82510988(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825116A8(void* pThis); // retail 825116A8
void* DeletingDtor_82511640(void* pThis, unsigned nFlags)
{
    Dtor_825116A8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82136558(void* pThis); // retail 82136558
void* DeletingDtor_82512CA8(void* pThis, unsigned nFlags)
{
    Dtor_82136558(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8213FEE8(void* pThis); // retail 8213FEE8
void* DeletingDtor_82516C80(void* pThis, unsigned nFlags)
{
    Dtor_8213FEE8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825171E0(void* pThis); // retail 825171E0
void* DeletingDtor_82517178(void* pThis, unsigned nFlags)
{
    Dtor_825171E0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8251CF00(void* pThis); // retail 8251CF00
void* DeletingDtor_8251CE98(void* pThis, unsigned nFlags)
{
    Dtor_8251CF00(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8251E270(void* pThis); // retail 8251E270
void* DeletingDtor_8251DFC0(void* pThis, unsigned nFlags)
{
    Dtor_8251E270(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8251F4B8(void* pThis); // retail 8251F4B8
void* DeletingDtor_8251F450(void* pThis, unsigned nFlags)
{
    Dtor_8251F4B8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82520AB0(void* pThis); // retail 82520AB0
void* DeletingDtor_82520A48(void* pThis, unsigned nFlags)
{
    Dtor_82520AB0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82522780(void* pThis); // retail 82522780
void* DeletingDtor_82522718(void* pThis, unsigned nFlags)
{
    Dtor_82522780(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82522D98(void* pThis); // retail 82522D98
void* DeletingDtor_82522D30(void* pThis, unsigned nFlags)
{
    Dtor_82522D98(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82523F58(void* pThis); // retail 82523F58
void* DeletingDtor_82523EF0(void* pThis, unsigned nFlags)
{
    Dtor_82523F58(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82525C68(void* pThis); // retail 82525C68
void* DeletingDtor_82525C00(void* pThis, unsigned nFlags)
{
    Dtor_82525C68(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82526B90(void* pThis); // retail 82526B90
void* DeletingDtor_82526B28(void* pThis, unsigned nFlags)
{
    Dtor_82526B90(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82529240(void* pThis); // retail 82529240
void* DeletingDtor_825291D8(void* pThis, unsigned nFlags)
{
    Dtor_82529240(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82529938(void* pThis); // retail 82529938
void* DeletingDtor_825298D0(void* pThis, unsigned nFlags)
{
    Dtor_82529938(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8252A818(void* pThis); // retail 8252A818
void* DeletingDtor_8252A7B0(void* pThis, unsigned nFlags)
{
    Dtor_8252A818(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8252AE50(void* pThis); // retail 8252AE50
void* DeletingDtor_8252ADE8(void* pThis, unsigned nFlags)
{
    Dtor_8252AE50(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8252BAE0(void* pThis); // retail 8252BAE0
void* DeletingDtor_8252BA78(void* pThis, unsigned nFlags)
{
    Dtor_8252BAE0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8252E378(void* pThis); // retail 8252E378
void* DeletingDtor_8252E310(void* pThis, unsigned nFlags)
{
    Dtor_8252E378(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825300F8(void* pThis); // retail 825300F8
void* DeletingDtor_82530090(void* pThis, unsigned nFlags)
{
    Dtor_825300F8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82530E30(void* pThis); // retail 82530E30
void* DeletingDtor_82530DC8(void* pThis, unsigned nFlags)
{
    Dtor_82530E30(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825325F0(void* pThis); // retail 825325F0
void* DeletingDtor_82532588(void* pThis, unsigned nFlags)
{
    Dtor_825325F0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82532C90(void* pThis); // retail 82532C90
void* DeletingDtor_82532C28(void* pThis, unsigned nFlags)
{
    Dtor_82532C90(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825339A8(void* pThis); // retail 825339A8
void* DeletingDtor_82533940(void* pThis, unsigned nFlags)
{
    Dtor_825339A8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825340C8(void* pThis); // retail 825340C8
void* DeletingDtor_82534060(void* pThis, unsigned nFlags)
{
    Dtor_825340C8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825358E0(void* pThis); // retail 825358E0
void* DeletingDtor_82535878(void* pThis, unsigned nFlags)
{
    Dtor_825358E0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82536A10(void* pThis); // retail 82536A10
void* DeletingDtor_825369A8(void* pThis, unsigned nFlags)
{
    Dtor_82536A10(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82536FD8(void* pThis); // retail 82536FD8
void* DeletingDtor_82536F70(void* pThis, unsigned nFlags)
{
    Dtor_82536FD8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8253A018(void* pThis); // retail 8253A018
void* DeletingDtor_82539FB0(void* pThis, unsigned nFlags)
{
    Dtor_8253A018(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8253C780(void* pThis); // retail 8253C780
void* DeletingDtor_8253C718(void* pThis, unsigned nFlags)
{
    Dtor_8253C780(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8253DAC8(void* pThis); // retail 8253DAC8
void* DeletingDtor_8253D8C8(void* pThis, unsigned nFlags)
{
    Dtor_8253DAC8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8253DFF8(void* pThis); // retail 8253DFF8
void* DeletingDtor_8253DF90(void* pThis, unsigned nFlags)
{
    Dtor_8253DFF8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82543638(void* pThis); // retail 82543638
void* DeletingDtor_825435D0(void* pThis, unsigned nFlags)
{
    Dtor_82543638(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82545E40(void* pThis); // retail 82545E40
void* DeletingDtor_82545DD8(void* pThis, unsigned nFlags)
{
    Dtor_82545E40(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82547768(void* pThis); // retail 82547768
void* DeletingDtor_82547700(void* pThis, unsigned nFlags)
{
    Dtor_82547768(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8254CA58(void* pThis); // retail 8254CA58
void* DeletingDtor_8254C8D8(void* pThis, unsigned nFlags)
{
    Dtor_8254CA58(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8254D330(void* pThis); // retail 8254D330
void* DeletingDtor_8254D220(void* pThis, unsigned nFlags)
{
    Dtor_8254D330(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825507F0(void* pThis); // retail 825507F0
void* DeletingDtor_82550858(void* pThis, unsigned nFlags)
{
    Dtor_825507F0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82551938(void* pThis); // retail 82551938
void* DeletingDtor_825518D0(void* pThis, unsigned nFlags)
{
    Dtor_82551938(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8255CF80(void* pThis); // retail 8255CF80
void* DeletingDtor_8255CF18(void* pThis, unsigned nFlags)
{
    Dtor_8255CF80(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8255EA08(void* pThis); // retail 8255EA08
void* DeletingDtor_8255E930(void* pThis, unsigned nFlags)
{
    Dtor_8255EA08(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825616D0(void* pThis); // retail 825616D0
void* DeletingDtor_82561668(void* pThis, unsigned nFlags)
{
    Dtor_825616D0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82566780(void* pThis); // retail 82566780
void* DeletingDtor_82565ED8(void* pThis, unsigned nFlags)
{
    Dtor_82566780(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8256B350(void* pThis); // retail 8256B350
void* DeletingDtor_8256B2E8(void* pThis, unsigned nFlags)
{
    Dtor_8256B350(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8256B420(void* pThis); // retail 8256B420
void* DeletingDtor_8256B3B8(void* pThis, unsigned nFlags)
{
    Dtor_8256B420(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8256B4E0(void* pThis); // retail 8256B4E0
void* DeletingDtor_8256B480(void* pThis, unsigned nFlags)
{
    Dtor_8256B4E0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8257B618(void* pThis); // retail 8257B618
void* DeletingDtor_8257B5B0(void* pThis, unsigned nFlags)
{
    Dtor_8257B618(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82581BF0(void* pThis); // retail 82581BF0
void* DeletingDtor_82581C40(void* pThis, unsigned nFlags)
{
    Dtor_82581BF0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82582598(void* pThis); // retail 82582598
void* DeletingDtor_825828C0(void* pThis, unsigned nFlags)
{
    Dtor_82582598(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82582BC0(void* pThis); // retail 82582BC0
void* DeletingDtor_82582AF0(void* pThis, unsigned nFlags)
{
    Dtor_82582BC0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825854E0(void* pThis); // retail 825854E0
void* DeletingDtor_82585478(void* pThis, unsigned nFlags)
{
    Dtor_825854E0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82587CD8(void* pThis); // retail 82587CD8
void* DeletingDtor_82587C70(void* pThis, unsigned nFlags)
{
    Dtor_82587CD8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8258B998(void* pThis); // retail 8258B998
void* DeletingDtor_8258B930(void* pThis, unsigned nFlags)
{
    Dtor_8258B998(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8258CD88(void* pThis); // retail 8258CD88
void* DeletingDtor_8258CD20(void* pThis, unsigned nFlags)
{
    Dtor_8258CD88(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82593DB0(void* pThis); // retail 82593DB0
void* DeletingDtor_82593D48(void* pThis, unsigned nFlags)
{
    Dtor_82593DB0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_827134A0(void* pThis); // retail 827134A0
void* DeletingDtor_82598668(void* pThis, unsigned nFlags)
{
    Dtor_827134A0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8259A100(void* pThis); // retail 8259A100
void* DeletingDtor_8259A098(void* pThis, unsigned nFlags)
{
    Dtor_8259A100(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8259F360(void* pThis); // retail 8259F360
void* DeletingDtor_8259F3B8(void* pThis, unsigned nFlags)
{
    Dtor_8259F360(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8259F500(void* pThis); // retail 8259F500
void* DeletingDtor_8259F558(void* pThis, unsigned nFlags)
{
    Dtor_8259F500(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8259F638(void* pThis); // retail 8259F638
void* DeletingDtor_8259F690(void* pThis, unsigned nFlags)
{
    Dtor_8259F638(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825A8660(void* pThis); // retail 825A8660
void* DeletingDtor_825A85F8(void* pThis, unsigned nFlags)
{
    Dtor_825A8660(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825AC010(void* pThis); // retail 825AC010
void* DeletingDtor_825ABFA8(void* pThis, unsigned nFlags)
{
    Dtor_825AC010(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825AFE48(void* pThis); // retail 825AFE48
void* DeletingDtor_825AFDE0(void* pThis, unsigned nFlags)
{
    Dtor_825AFE48(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825B0E18(void* pThis); // retail 825B0E18
void* DeletingDtor_825B0DB0(void* pThis, unsigned nFlags)
{
    Dtor_825B0E18(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825B6D98(void* pThis); // retail 825B6D98
void* DeletingDtor_825B6D30(void* pThis, unsigned nFlags)
{
    Dtor_825B6D98(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825B9948(void* pThis); // retail 825B9948
void* DeletingDtor_825B98E0(void* pThis, unsigned nFlags)
{
    Dtor_825B9948(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825BF3B0(void* pThis); // retail 825BF3B0
void* DeletingDtor_825BF348(void* pThis, unsigned nFlags)
{
    Dtor_825BF3B0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825BF720(void* pThis); // retail 825BF720
void* DeletingDtor_825BF6B8(void* pThis, unsigned nFlags)
{
    Dtor_825BF720(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825CD150(void* pThis); // retail 825CD150
void* DeletingDtor_825CD0E8(void* pThis, unsigned nFlags)
{
    Dtor_825CD150(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825D51A8(void* pThis); // retail 825D51A8
void* DeletingDtor_825D5140(void* pThis, unsigned nFlags)
{
    Dtor_825D51A8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825D5D78(void* pThis); // retail 825D5D78
void* DeletingDtor_825D5D10(void* pThis, unsigned nFlags)
{
    Dtor_825D5D78(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825D6A18(void* pThis); // retail 825D6A18
void* DeletingDtor_825D69B0(void* pThis, unsigned nFlags)
{
    Dtor_825D6A18(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825D78A8(void* pThis); // retail 825D78A8
void* DeletingDtor_825D7840(void* pThis, unsigned nFlags)
{
    Dtor_825D78A8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825DB918(void* pThis); // retail 825DB918
void* DeletingDtor_825DB8B0(void* pThis, unsigned nFlags)
{
    Dtor_825DB918(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825E0670(void* pThis); // retail 825E0670
void* DeletingDtor_825E0608(void* pThis, unsigned nFlags)
{
    Dtor_825E0670(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825E6D28(void* pThis); // retail 825E6D28
void* DeletingDtor_825E6CC0(void* pThis, unsigned nFlags)
{
    Dtor_825E6D28(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_825E97C0(void* pThis); // retail 825E97C0
void* DeletingDtor_825E9758(void* pThis, unsigned nFlags)
{
    Dtor_825E97C0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82603D80(void* pThis); // retail 82603D80
void* DeletingDtor_82603D18(void* pThis, unsigned nFlags)
{
    Dtor_82603D80(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82606800(void* pThis); // retail 82606800
void* DeletingDtor_82606798(void* pThis, unsigned nFlags)
{
    Dtor_82606800(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82607990(void* pThis); // retail 82607990
void* DeletingDtor_82607928(void* pThis, unsigned nFlags)
{
    Dtor_82607990(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82609B98(void* pThis); // retail 82609B98
void* DeletingDtor_82609C18(void* pThis, unsigned nFlags)
{
    Dtor_82609B98(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82692930(void* pThis); // retail 82692930
void* DeletingDtor_8260A718(void* pThis, unsigned nFlags)
{
    Dtor_82692930(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8260CBE8(void* pThis); // retail 8260CBE8
void* DeletingDtor_8260CB80(void* pThis, unsigned nFlags)
{
    Dtor_8260CBE8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_826107D0(void* pThis); // retail 826107D0
void* DeletingDtor_82610768(void* pThis, unsigned nFlags)
{
    Dtor_826107D0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82611BB8(void* pThis); // retail 82611BB8
void* DeletingDtor_82612090(void* pThis, unsigned nFlags)
{
    Dtor_82611BB8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82612388(void* pThis); // retail 82612388
void* DeletingDtor_82612320(void* pThis, unsigned nFlags)
{
    Dtor_82612388(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82612C08(void* pThis); // retail 82612C08
void* DeletingDtor_82612BA0(void* pThis, unsigned nFlags)
{
    Dtor_82612C08(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82612DF8(void* pThis); // retail 82612DF8
void* DeletingDtor_82612D90(void* pThis, unsigned nFlags)
{
    Dtor_82612DF8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82612F48(void* pThis); // retail 82612F48
void* DeletingDtor_82612EE0(void* pThis, unsigned nFlags)
{
    Dtor_82612F48(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82614300(void* pThis); // retail 82614300
void* DeletingDtor_82613C60(void* pThis, unsigned nFlags)
{
    Dtor_82614300(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82614988(void* pThis); // retail 82614988
void* DeletingDtor_82614850(void* pThis, unsigned nFlags)
{
    Dtor_82614988(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82614CC0(void* pThis); // retail 82614CC0
void* DeletingDtor_82614C58(void* pThis, unsigned nFlags)
{
    Dtor_82614CC0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82614E08(void* pThis); // retail 82614E08
void* DeletingDtor_82614DA0(void* pThis, unsigned nFlags)
{
    Dtor_82614E08(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8261B8B0(void* pThis); // retail 8261B8B0
void* DeletingDtor_8261B848(void* pThis, unsigned nFlags)
{
    Dtor_8261B8B0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8261D288(void* pThis); // retail 8261D288
void* DeletingDtor_8261D220(void* pThis, unsigned nFlags)
{
    Dtor_8261D288(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82621080(void* pThis); // retail 82621080
void* DeletingDtor_82621018(void* pThis, unsigned nFlags)
{
    Dtor_82621080(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82621420(void* pThis); // retail 82621420
void* DeletingDtor_826213B8(void* pThis, unsigned nFlags)
{
    Dtor_82621420(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82627238(void* pThis); // retail 82627238
void* DeletingDtor_82627148(void* pThis, unsigned nFlags)
{
    Dtor_82627238(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82627FB8(void* pThis); // retail 82627FB8
void* DeletingDtor_82627F50(void* pThis, unsigned nFlags)
{
    Dtor_82627FB8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82630B00(void* pThis); // retail 82630B00
void* DeletingDtor_82630A98(void* pThis, unsigned nFlags)
{
    Dtor_82630B00(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82631EE8(void* pThis); // retail 82631EE8
void* DeletingDtor_82631E80(void* pThis, unsigned nFlags)
{
    Dtor_82631EE8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82632658(void* pThis); // retail 82632658
void* DeletingDtor_826325F0(void* pThis, unsigned nFlags)
{
    Dtor_82632658(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_826337F0(void* pThis); // retail 826337F0
void* DeletingDtor_82633788(void* pThis, unsigned nFlags)
{
    Dtor_826337F0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82637B10(void* pThis); // retail 82637B10
void* DeletingDtor_82637AA8(void* pThis, unsigned nFlags)
{
    Dtor_82637B10(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8263B890(void* pThis); // retail 8263B890
void* DeletingDtor_8263A7C8(void* pThis, unsigned nFlags)
{
    Dtor_8263B890(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82640A50(void* pThis); // retail 82640A50
void* DeletingDtor_826409E8(void* pThis, unsigned nFlags)
{
    Dtor_82640A50(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82645FC0(void* pThis); // retail 82645FC0
void* DeletingDtor_826464B8(void* pThis, unsigned nFlags)
{
    Dtor_82645FC0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82649870(void* pThis); // retail 82649870
void* DeletingDtor_82649490(void* pThis, unsigned nFlags)
{
    Dtor_82649870(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82649C20(void* pThis); // retail 82649C20
void* DeletingDtor_82649C88(void* pThis, unsigned nFlags)
{
    Dtor_82649C20(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8264F220(void* pThis); // retail 8264F220
void* DeletingDtor_8264F0F8(void* pThis, unsigned nFlags)
{
    Dtor_8264F220(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8264F4D8(void* pThis); // retail 8264F4D8
void* DeletingDtor_8264F470(void* pThis, unsigned nFlags)
{
    Dtor_8264F4D8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8264F7F8(void* pThis); // retail 8264F7F8
void* DeletingDtor_8264F660(void* pThis, unsigned nFlags)
{
    Dtor_8264F7F8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8264F8C0(void* pThis); // retail 8264F8C0
void* DeletingDtor_8264F858(void* pThis, unsigned nFlags)
{
    Dtor_8264F8C0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82655E50(void* pThis); // retail 82655E50
void* DeletingDtor_82655DE8(void* pThis, unsigned nFlags)
{
    Dtor_82655E50(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82656890(void* pThis); // retail 82656890
void* DeletingDtor_82656828(void* pThis, unsigned nFlags)
{
    Dtor_82656890(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82659408(void* pThis); // retail 82659408
void* DeletingDtor_826593A0(void* pThis, unsigned nFlags)
{
    Dtor_82659408(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82693AB8(void* pThis); // retail 82693AB8
void* DeletingDtor_8265A680(void* pThis, unsigned nFlags)
{
    Dtor_82693AB8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_826614A8(void* pThis); // retail 826614A8
void* DeletingDtor_82661440(void* pThis, unsigned nFlags)
{
    Dtor_826614A8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82662630(void* pThis); // retail 82662630
void* DeletingDtor_826625C8(void* pThis, unsigned nFlags)
{
    Dtor_82662630(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82667820(void* pThis); // retail 82667820
void* DeletingDtor_826677B8(void* pThis, unsigned nFlags)
{
    Dtor_82667820(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82675C60(void* pThis); // retail 82675C60
void* DeletingDtor_82675BF8(void* pThis, unsigned nFlags)
{
    Dtor_82675C60(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8268C808(void* pThis); // retail 8268C808
void* DeletingDtor_82680A28(void* pThis, unsigned nFlags)
{
    Dtor_8268C808(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8268DDF0(void* pThis); // retail 8268DDF0
void* DeletingDtor_82680AF0(void* pThis, unsigned nFlags)
{
    Dtor_8268DDF0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82690EE0(void* pThis); // retail 82690EE0
void* DeletingDtor_82680B58(void* pThis, unsigned nFlags)
{
    Dtor_82690EE0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8268CFE0(void* pThis); // retail 8268CFE0
void* DeletingDtor_82693D68(void* pThis, unsigned nFlags)
{
    Dtor_8268CFE0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82609E50(void* pThis); // retail 82609E50
void* DeletingDtor_82694130(void* pThis, unsigned nFlags)
{
    Dtor_82609E50(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82692B58(void* pThis); // retail 82692B58
void* DeletingDtor_82694198(void* pThis, unsigned nFlags)
{
    Dtor_82692B58(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_82699C70(void* pThis); // retail 82699C70
void* DeletingDtor_8269A320(void* pThis, unsigned nFlags)
{
    Dtor_82699C70(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8269D938(void* pThis); // retail 8269D938
void* DeletingDtor_8269D6F0(void* pThis, unsigned nFlags)
{
    Dtor_8269D938(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_8269EB48(void* pThis); // retail 8269EB48
void* DeletingDtor_8269EBD0(void* pThis, unsigned nFlags)
{
    Dtor_8269EB48(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_826A15A8(void* pThis); // retail 826A15A8
void* DeletingDtor_826A1540(void* pThis, unsigned nFlags)
{
    Dtor_826A15A8(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_826A3000(void* pThis); // retail 826A3000
void* DeletingDtor_826A2ED0(void* pThis, unsigned nFlags)
{
    Dtor_826A3000(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_826A3FF0(void* pThis); // retail 826A3FF0
void* DeletingDtor_826A3F88(void* pThis, unsigned nFlags)
{
    Dtor_826A3FF0(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void Dtor_826CE918(void* pThis); // retail 826CE918
#pragma optimize("s", on)
void* DeletingDtor_826CE980(void* pThis, unsigned nFlags)
{
    Dtor_826CE918(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82712280(void* pThis); // retail 82712280
void* DeletingDtor_82712218(void* pThis, unsigned nFlags)
{
    Dtor_82712280(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// Scalar deleting destructors that free through the plain global operator delete (retail 82381778), no null
// check in the thunk. Retail keeps operator delete out of line here (declared extern so LTCG cannot inline it).
extern void sub_82381778(void* p); // retail 82381778 = operator_delete PROVISIONAL grouping and names.
extern void Dtor_8271A6B8(void* pThis); // retail 8271A6B8
void* DeletingDtorPlain_8271A9A0(void* pThis, unsigned nFlags)
{
    Dtor_8271A6B8(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}

extern void Dtor_8271D558(void* pThis); // retail 8271D558
void* DeletingDtorPlain_8271D618(void* pThis, unsigned nFlags)
{
    Dtor_8271D558(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}

extern void Dtor_8271DA28(void* pThis); // retail 8271DA28
void* DeletingDtorPlain_8271E2A0(void* pThis, unsigned nFlags)
{
    Dtor_8271DA28(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}

extern void Dtor_8271ED48(void* pThis); // retail 8271ED48
void* DeletingDtorPlain_8271F3D8(void* pThis, unsigned nFlags)
{
    Dtor_8271ED48(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}

extern void Dtor_821890F0(void* pThis); // retail 821890F0
void* DeletingDtorPlain_82722A60(void* pThis, unsigned nFlags)
{
    Dtor_821890F0(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}

extern void Dtor_82725BA8(void* pThis); // retail 82725BA8
void* DeletingDtorPlain_82725C40(void* pThis, unsigned nFlags)
{
    Dtor_82725BA8(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}

extern void Dtor_827272B8(void* pThis); // retail 827272B8
void* DeletingDtorPlain_82740328(void* pThis, unsigned nFlags)
{
    Dtor_827272B8(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}

extern void Dtor_82741950(void* pThis); // retail 82741950
void* DeletingDtorPlain_82741B38(void* pThis, unsigned nFlags)
{
    Dtor_82741950(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}

extern void Dtor_828E5700(void* pThis); // retail 828E5700
#pragma optimize("s", on)
void* DeletingDtorPlain_828EF5F0(void* pThis, unsigned nFlags)
{
    Dtor_828E5700(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_828E5750(void* pThis); // retail 828E5750
#pragma optimize("s", on)
void* DeletingDtorPlain_828EF640(void* pThis, unsigned nFlags)
{
    Dtor_828E5750(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_828EF690(void* pThis); // retail 828EF690
#pragma optimize("s", on)
void* DeletingDtorPlain_828F0230(void* pThis, unsigned nFlags)
{
    Dtor_828EF690(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82950408(void* pThis); // retail 82950408
#pragma optimize("s", on)
void* DeletingDtorPlain_82950B98(void* pThis, unsigned nFlags)
{
    Dtor_82950408(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829DDC48(void* pThis); // retail 829DDC48
#pragma optimize("s", on)
void* DeletingDtorPlain_829DDCD0(void* pThis, unsigned nFlags)
{
    Dtor_829DDC48(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82AB4B68(void* pThis); // retail 82AB4B68
#pragma optimize("s", on)
void* DeletingDtorPlain_82AB4C20(void* pThis, unsigned nFlags)
{
    Dtor_82AB4B68(pThis);
    if (nFlags & 1)
        sub_82381778(pThis);
    return pThis;
}
#pragma optimize("", on)

extern char Vtbl_820A7B4C[]; // retail 820A7B4C
extern int LinearHelper_821FF1D0(int); // retail 821FF1D0
// retail 823D9D98: deleting destructor of the HUD skill element (three embedded HUD sub-objects at +0, +0x2C, +0x190).
void* DeletingDtor_823D9D98(void* pThis, unsigned nFlags)
{
    char* p = (char*)pThis;
    Dtor_823D6A58(p + 0x3A0);
    Dtor_823D57E0(p + 0x2F4);
    char* pC = p + 0x190;
    *(char**)pC = Vtbl_820A7B4C;
    LinearHelper_821FF1D0((int)(pC + 0x18));
    char* pB = p + 0x2C;
    *(char**)pB = Vtbl_820A7B4C;
    LinearHelper_821FF1D0((int)(pB + 0x18));
    *(char**)p = Vtbl_820A7B4C;
    LinearHelper_821FF1D0((int)(p + 0x18));
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern char Vtbl_8208E040[];
void* DeletingDtor_821A9FE8(void* pThis, unsigned nFlags)
{
    *(char**)((char*)pThis + 0x5C) = Vtbl_8207CAEC;
    *(char**)pThis = Vtbl_8208E040;
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern char Vtbl_820E5958[];
extern char g_Unknown8207B734[];
void* DeletingDtor_821A9808(void* pThis, unsigned nFlags)
{
    int* p = (int*)pThis;
    p[0x1B] = (int)g_Unknown8207B734;
    if (p[0x1E] != 0)
    {
        *(int*)(p[0x1D] + 4) = p[0x1C];
        *(int*)(p[0x1C] + 8) = p[0x1D];
    }
    p[0x1B] = (int)Vtbl_820E5958;
    p[0x17] = (int)Vtbl_8207CAEC;
    p[0] = (int)Vtbl_8208E040;
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void sub_821D4060(void* pContainer); // ContainerClear_821D4060 (arity as raw pointer)
extern char Vtbl_8207F7A0[];
void* DeletingDtor_821BF1E8(void* pThis, unsigned nFlags)
{
    sub_821D4060((int*)pThis + 3);
    *(char**)pThis = Vtbl_8207F7A0;
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// retail 8245E5D0: dtor body inlined (resets the vtable pointers at +0 and +8), then frees when bit 0 is set.
void* DeletingDtor_8245E5D0(void* pThis, unsigned nFlags)
{
    *(unsigned*)((char*)pThis + 0x8) = 0x820A1B44;
    *(unsigned*)pThis = 0x820E5958;
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void sub_8246E978(void* pThis);                       // sub-object dtor at +0x18
extern void sub_823781C0(void* pMgr, void* pRandGen);        // cRandManager::Unregister
extern void* g_pRandManager_82DE2648;                        // PROVISIONAL name

// retail 82464C68: sets the vtables (0x820ADFF4 at +0, 0x820A1900 at +0x18), runs the +0x18 sub-object dtor, unregisters the two
// cRandGen members at +0x10 and +0x8 from the global manager, resets the base vtable and frees when bit 0 is set.
void* DeletingDtor_82464C68(void* pThis, unsigned nFlags)
{
    *(unsigned*)pThis = 0x820ADFF4;
    *(unsigned*)((char*)pThis + 0x18) = 0x820A1900;
    sub_8246E978((char*)pThis + 0x18);
    sub_823781C0(g_pRandManager_82DE2648, (char*)pThis + 0x10);
    sub_823781C0(g_pRandManager_82DE2648, (char*)pThis + 0x8);
    *(unsigned*)pThis = 0x820E5958;
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern int g_nSingleton_82DE3E9C; // PROVISIONAL name: cleared on destruction

// retail 824647F8: sets vtables (0x820ADF80 at +0, 0x820ADFF0 at +0x7C, 0x820AE2C8 at +0x84), clears the global at 82DE3E9C, runs the
// base dtor Dtor_82463018 and frees when bit 0 is set.
void* DeletingDtor_824647F8(void* pThis, unsigned nFlags)
{
    *(unsigned*)pThis = 0x820ADF80;
    *(unsigned*)((char*)pThis + 0x7C) = 0x820ADFF0;
    *(unsigned*)((char*)pThis + 0x84) = 0x820AE2C8;
    g_nSingleton_82DE3E9C = 0;
    Dtor_82463018(pThis);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

extern void sub_8246DCC8(void* pThis);       // sub-object dtor
extern char g_bFlag_82DE25EB;                // PROVISIONAL name: cleared on destruction
extern int g_nValue_82C631F0;                // PROVISIONAL name: cleared on destruction

// retail 824698F8: sets vtables, clears two globals, destroys the sub-objects at +0x68 and +0x54 (0x820A1900 vtables) and the members at +0x40/+0x2C,
// restores the base vtable (0x820A1B44) and frees when bit 0 is set.
void* DeletingDtor_824698F8(void* pThis, unsigned nFlags)
{
    *(unsigned*)pThis = 0x820ADFFC;
    g_bFlag_82DE25EB = 0;
    g_nValue_82C631F0 = 0;
    *(unsigned*)((char*)pThis + 0x68) = 0x820A1900;
    sub_8246E978((char*)pThis + 0x68);
    *(unsigned*)((char*)pThis + 0x54) = 0x820A1900;
    sub_8246E978((char*)pThis + 0x54);
    sub_8246DCC8((char*)pThis + 0x40);
    sub_8246DCC8((char*)pThis + 0x2C);
    *(unsigned*)pThis = 0x820A1B44;
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

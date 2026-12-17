// Static initialisers that each register one integer in a global std::vector<int> (retail 82AFD710 family; PROVISIONAL
// names). Each TU's initialiser pushes its own ID; the vector is a cVector<int>.
#include "ai/aieventmanager/cAIEvent.h"
#include "fundamental/Memory.h"
#include <vector>

// retail 821E8168: cVector<int>::push_back. PROVISIONAL name.
void IntVector_PushBack(sIntVector* pVec, const int* pValue)
{
    // cVector<int>::push_back's body; calling the member compiles to a tail call instead.
    typedef std::vector<int, Fun_Runtime::cAllocator<int, static_cast<eMemType>(35)> > tIntVector;
    tIntVector& v = *reinterpret_cast<tIntVector*>(pVec);
    if (v.size() == v.capacity())
    {
        v.reserve((tIntVector::size_type)(((float)v.capacity() + 1.0f) * 1.5f + 0.6f));
    }
    v.push_back(*pValue);
}

void StaticInit_RegisterInt_82AFD710() // retail 82AFD710
{
    int v = 5;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFD748() // retail 82AFD748
{
    int v = 4;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFD780() // retail 82AFD780
{
    int v = 6;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFD7B8() // retail 82AFD7B8
{
    int v = 7;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFDCA8() // retail 82AFDCA8
{
    int v = 32;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFE5A8() // retail 82AFE5A8
{
    int v = 78;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFE5E0() // retail 82AFE5E0
{
    int v = 79;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFE618() // retail 82AFE618
{
    int v = 80;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFE650() // retail 82AFE650
{
    int v = 81;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFE688() // retail 82AFE688
{
    int v = 82;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFE6C0() // retail 82AFE6C0
{
    int v = 83;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFE6F8() // retail 82AFE6F8
{
    int v = 84;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFE730() // retail 82AFE730
{
    int v = 85;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFE768() // retail 82AFE768
{
    int v = 86;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFF188() // retail 82AFF188
{
    int v = 29;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFF3F0() // retail 82AFF3F0
{
    int v = 59;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFF428() // retail 82AFF428
{
    int v = 60;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFFD30() // retail 82AFFD30
{
    int v = 122;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFFD68() // retail 82AFFD68
{
    int v = 123;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82AFFDA0() // retail 82AFFDA0
{
    int v = 124;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01CF0() // retail 82B01CF0
{
    int v = 1;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01D28() // retail 82B01D28
{
    int v = 2;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01D60() // retail 82B01D60
{
    int v = 3;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01D98() // retail 82B01D98
{
    int v = 13;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01DD0() // retail 82B01DD0
{
    int v = 14;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01E08() // retail 82B01E08
{
    int v = 30;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01E40() // retail 82B01E40
{
    int v = 31;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01E78() // retail 82B01E78
{
    int v = 98;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01EB0() // retail 82B01EB0
{
    int v = 99;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01EE8() // retail 82B01EE8
{
    int v = 100;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01F20() // retail 82B01F20
{
    int v = 104;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01F58() // retail 82B01F58
{
    int v = 105;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01F90() // retail 82B01F90
{
    int v = 106;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B01FC8() // retail 82B01FC8
{
    int v = 107;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B02000() // retail 82B02000
{
    int v = 117;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B02038() // retail 82B02038
{
    int v = 108;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B02070() // retail 82B02070
{
    int v = 41;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B020A8() // retail 82B020A8
{
    int v = 42;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B020E0() // retail 82B020E0
{
    int v = 110;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B02118() // retail 82B02118
{
    int v = 115;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B02150() // retail 82B02150
{
    int v = 116;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B02188() // retail 82B02188
{
    int v = 119;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B021C0() // retail 82B021C0
{
    int v = 118;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B021F8() // retail 82B021F8
{
    int v = 120;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B02230() // retail 82B02230
{
    int v = 121;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B02268() // retail 82B02268
{
    int v = 125;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B022A0() // retail 82B022A0
{
    int v = 126;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B022D8() // retail 82B022D8
{
    int v = 127;
    IntVector_PushBack(&g_IntVectors[126], &v);
}

void StaticInit_RegisterInt_82B02310() // retail 82B02310
{
    int v = 128;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B02348() // retail 82B02348
{
    int v = 129;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B02380() // retail 82B02380
{
    int v = 130;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B023B8() // retail 82B023B8
{
    int v = 135;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B023F0() // retail 82B023F0
{
    int v = 136;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B02428() // retail 82B02428
{
    int v = 138;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B02460() // retail 82B02460
{
    int v = 137;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B02498() // retail 82B02498
{
    int v = 139;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B024D0() // retail 82B024D0
{
    int v = 140;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B04940() // retail 82B04940
{
    int v = 33;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B04978() // retail 82B04978
{
    int v = 34;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B049B0() // retail 82B049B0
{
    int v = 35;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B049E8() // retail 82B049E8
{
    int v = 36;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B04A20() // retail 82B04A20
{
    int v = 37;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B04A58() // retail 82B04A58
{
    int v = 38;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B04A90() // retail 82B04A90
{
    int v = 39;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B04AC8() // retail 82B04AC8
{
    int v = 40;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B04B00() // retail 82B04B00
{
    int v = 43;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B04B38() // retail 82B04B38
{
    int v = 44;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B04B70() // retail 82B04B70
{
    int v = 45;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B04BA8() // retail 82B04BA8
{
    int v = 46;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B04BE0() // retail 82B04BE0
{
    int v = 87;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B056A8() // retail 82B056A8
{
    int v = 17;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B056E0() // retail 82B056E0
{
    int v = 18;
    IntVector_PushBack(&g_IntVectors[17], &v);
}

void StaticInit_RegisterInt_82B05718() // retail 82B05718
{
    int v = 19;
    IntVector_PushBack(&g_IntVectors[17], &v);
}

void StaticInit_RegisterInt_82B05750() // retail 82B05750
{
    int v = 20;
    IntVector_PushBack(&g_IntVectors[17], &v);
}

void StaticInit_RegisterInt_82B05788() // retail 82B05788
{
    int v = 21;
    IntVector_PushBack(&g_IntVectors[17], &v);
}

void StaticInit_RegisterInt_82B057C0() // retail 82B057C0
{
    int v = 22;
    IntVector_PushBack(&g_IntVectors[17], &v);
}

void StaticInit_RegisterInt_82B057F8() // retail 82B057F8
{
    int v = 23;
    IntVector_PushBack(&g_IntVectors[17], &v);
}

void StaticInit_RegisterInt_82B05830() // retail 82B05830
{
    int v = 24;
    IntVector_PushBack(&g_IntVectors[17], &v);
}

void StaticInit_RegisterInt_82B05868() // retail 82B05868
{
    int v = 25;
    IntVector_PushBack(&g_IntVectors[17], &v);
}

void StaticInit_RegisterInt_82B058A0() // retail 82B058A0
{
    int v = 26;
    IntVector_PushBack(&g_IntVectors[17], &v);
}

void StaticInit_RegisterInt_82B058D8() // retail 82B058D8
{
    int v = 27;
    IntVector_PushBack(&g_IntVectors[17], &v);
}

void StaticInit_RegisterInt_82B05910() // retail 82B05910
{
    int v = 28;
    IntVector_PushBack(&g_IntVectors[17], &v);
}

void StaticInit_RegisterInt_82B06448() // retail 82B06448
{
    int v = 9;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B06480() // retail 82B06480
{
    int v = 8;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B064B8() // retail 82B064B8
{
    int v = 15;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B064F0() // retail 82B064F0
{
    int v = 16;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B06528() // retail 82B06528
{
    int v = 10;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B06560() // retail 82B06560
{
    int v = 47;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B06598() // retail 82B06598
{
    int v = 48;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B065D0() // retail 82B065D0
{
    int v = 49;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B06E28() // retail 82B06E28
{
    int v = 101;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B06E60() // retail 82B06E60
{
    int v = 102;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B06E98() // retail 82B06E98
{
    int v = 103;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08630() // retail 82B08630
{
    int v = 50;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08668() // retail 82B08668
{
    int v = 51;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B086A0() // retail 82B086A0
{
    int v = 52;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B086D8() // retail 82B086D8
{
    int v = 53;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08710() // retail 82B08710
{
    int v = 54;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08748() // retail 82B08748
{
    int v = 55;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08780() // retail 82B08780
{
    int v = 56;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B087B8() // retail 82B087B8
{
    int v = 57;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B087F0() // retail 82B087F0
{
    int v = 58;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08828() // retail 82B08828
{
    int v = 61;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08860() // retail 82B08860
{
    int v = 62;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08898() // retail 82B08898
{
    int v = 63;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B088D0() // retail 82B088D0
{
    int v = 64;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08908() // retail 82B08908
{
    int v = 65;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08940() // retail 82B08940
{
    int v = 66;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08978() // retail 82B08978
{
    int v = 67;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B089B0() // retail 82B089B0
{
    int v = 68;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B089E8() // retail 82B089E8
{
    int v = 69;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08A20() // retail 82B08A20
{
    int v = 70;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08A58() // retail 82B08A58
{
    int v = 71;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08A90() // retail 82B08A90
{
    int v = 72;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08AC8() // retail 82B08AC8
{
    int v = 73;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08B00() // retail 82B08B00
{
    int v = 74;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08B38() // retail 82B08B38
{
    int v = 75;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08B70() // retail 82B08B70
{
    int v = 76;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B08BA8() // retail 82B08BA8
{
    int v = 77;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B312B0() // retail 82B312B0
{
    int v = 111;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B312E8() // retail 82B312E8
{
    int v = 112;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B31320() // retail 82B31320
{
    int v = 113;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B31358() // retail 82B31358
{
    int v = 114;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B386B0() // retail 82B386B0
{
    int v = 89;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B386E8() // retail 82B386E8
{
    int v = 88;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B38720() // retail 82B38720
{
    int v = 90;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B38758() // retail 82B38758
{
    int v = 109;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B45240() // retail 82B45240
{
    int v = 91;
    IntVector_PushBack(&g_IntVectors[0], &v);
}

void StaticInit_RegisterInt_82B45278() // retail 82B45278
{
    int v = 92;
    IntVector_PushBack(&g_IntVectors[91], &v);
}

void StaticInit_RegisterInt_82B452B0() // retail 82B452B0
{
    int v = 93;
    IntVector_PushBack(&g_IntVectors[91], &v);
}

void StaticInit_RegisterInt_82B452E8() // retail 82B452E8
{
    int v = 94;
    IntVector_PushBack(&g_IntVectors[91], &v);
}

void StaticInit_RegisterInt_82B45320() // retail 82B45320
{
    int v = 95;
    IntVector_PushBack(&g_IntVectors[91], &v);
}

void StaticInit_RegisterInt_82B45358() // retail 82B45358
{
    int v = 97;
    IntVector_PushBack(&g_IntVectors[91], &v);
}

void StaticInit_RegisterInt_82B45390() // retail 82B45390
{
    int v = 96;
    IntVector_PushBack(&g_IntVectors[91], &v);
}

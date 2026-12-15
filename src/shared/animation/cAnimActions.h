// PROVISIONAL names throughout: these classes have no official name in retail strings.
// Evidence: each method plays fixed animation ids through retail 82219370 (cCharacterAnimation) and returns true.
#ifndef CANIMACTIONS_H
#define CANIMACTIONS_H

#include "animation/cAnimationProfile.h"

struct sAnimActionItem
{
    char m_Unknown00[0x0C];
    unsigned int m_nMode; // 0x0C
};

// The object at cCharacterAnimation+0x14: slot 84 (+0x150) returns the pointer passed to Play as its target.
class cAnimationOwner
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown70();
    virtual void Unknown71();
    virtual void Unknown72();
    virtual void Unknown73();
    virtual void Unknown74();
    virtual void Unknown75();
    virtual void Unknown76();
    virtual void Unknown77();
    virtual void Unknown78();
    virtual void Unknown79();
    virtual void Unknown80();
    virtual void Unknown81();
    virtual void Unknown82();
    virtual void Unknown83();
    virtual void* GetAnimationTarget();

    unsigned int GetMode() const
    {
        return (m_nItems && m_nItem) ? ((sAnimActionItem*)m_nItem)->m_nMode : (unsigned int)-1;
    }

    char m_Unknown04[0x530 - 0x04];
    float m_fUnknown530;      // 0x530
    char m_Unknown534[0x15C8 - 0x534];
    int m_nItem;              // 0x15C8: an sAnimActionItem address (retail compares it signed)
    int m_nItems;             // 0x15CC
    char m_Unknown15D0[0x18C8 - 0x15D0];
    unsigned char m_nFlags18C8; // 0x18C8: bit 0 picks the single-id path
};

// blend rates held at 0xC8 inside the object at cCharacterAnimation 0x6B0 (PROVISIONAL)
struct sAnimRatePad { char m_Unknown00[0xC8]; };
struct sAnimRates
{
    char m_Unknown00[4];
    float m_fUnknown04;        // 0x04
    float m_fUnknown08;        // 0x08
    float m_fUnknown0C;        // 0x0C
    float m_fUnknown10;        // 0x10
};
struct sAnimScaleLimits
{
    char m_Unknown00[4];
    float m_fDivisor;          // 0x04
    float m_fMin;              // 0x08
    float m_fMax;              // 0x0C
};
struct sAnimRateSource : sAnimRatePad, sAnimRates, sAnimScaleLimits {};

struct sAnimRateEntry
{
    char m_Unknown00[4];
    unsigned short m_nFrames;  // 0x04
};
class sAnimEntryTable
{
public:
    sAnimRateEntry* Find(int nUnknownA, int nId); // retail 82214778 (PROVISIONAL)
};
extern float g_fAnimFrameTime; // 82BADFA4 (PROVISIONAL)

class cCharacterAnimation
{
public:
    bool Play(int nId, unsigned char nVariant, void* pTarget, int nUnknownA, int nUnknownB, float fBlend,
              bool bUnknownC, bool bUnknownD); // retail 82219370
    bool Play4Ids(int nUnknownA, int nUnknownB, void* pTarget, int nIdA, int nIdB, int nIdC, int nIdD,
                  unsigned char nVariant); // retail 8221B0B8 (PROVISIONAL)
    void Play82219C80(int nId, int nUnknownA, int nUnknownB, float fBlend, int nUnknownC); // retail 82219C80
    void Play4IdsScaled(int nUnknownA, void* pTarget, float fRate, int nIdA, int nIdB, int nIdC, int nIdD,
                        unsigned char nVariant); // retail 8221AF20 (PROVISIONAL)
    bool Query8221ADC8(int nId);                // retail 8221ADC8
    void Apply8221AD48(int nId, float fValue);  // retail 8221AD48
    void Apply8221AE18(int nId, float fValue);  // retail 8221AE18

    char m_Unknown00[0x14];
    cAnimationOwner* m_pOwner; // 0x14
    char m_Unknown18[0x28 - 0x18];
    unsigned char m_nUnknown28; // 0x28
    char m_Unknown29[0x2B - 0x29];
    unsigned char m_nUnknown2B; // 0x2B
    char m_Unknown2C[0x38 - 0x2C];
    int m_nUnknown38;          // 0x38
    char m_Unknown3C[0x53 - 0x3C];
    unsigned char m_nUnknown53; // 0x53
    unsigned char m_nUnknown54; // 0x54
    unsigned char m_nUnknown55; // 0x55
    char m_Unknown56[0x59 - 0x56];
    bool m_bUnknown59;         // 0x59
    unsigned char m_nUnknown5A; // 0x5A
    char m_Unknown5B[0x5C - 0x5B];
    unsigned char m_nUnknown5C; // 0x5C
    char m_Unknown5D[0x61 - 0x5D];
    bool m_bUnknown61;         // 0x61: picks the first of each id pair
    char m_Unknown62[0x70 - 0x62];
    char m_Unknown70[0x4D8 - 0x70]; // 0x70
    float m_fUnknown4D8;       // 0x4D8
    char m_Unknown4DC[0x6B0 - 0x4DC];
    sAnimRateSource* m_pRates; // 0x6B0

    sAnimRateEntry* FindEntry(int nUnknownA, int nId) { return ((sAnimEntryTable*)m_pRates)->Find(nUnknownA, nId); }
};

struct sAnimActionArgs
{
    int m_nVariant;            // 0x00: only the low byte is passed on
    int m_nUnknown04;          // 0x04
    int m_nUnknown08;          // 0x08
    int m_nUnknown0C;          // 0x0C
    char m_Unknown10[0x14 - 0x10];
    void* m_pTarget14;         // 0x14
    void* m_pTarget;           // 0x18
    void* m_pTarget1C;         // 0x1C
};

class cSequenceAnimActions // PROVISIONAL name
{
public:
    bool PlayAnim391(cCharacterAnimation* pAnim, const int& nVariant); // retail 82233428
    bool PlayAnim392(cCharacterAnimation* pAnim, const int& nVariant); // retail 822334B0
    bool PlayAnim394(cCharacterAnimation* pAnim, const int& nVariant); // retail 822335C8
    bool PlayAnim395(cCharacterAnimation* pAnim, const int& nVariant); // retail 82233650
    bool PlayAnim396(cCharacterAnimation* pAnim, const int& nVariant); // retail 822336D8
    bool PlayAnim399(cCharacterAnimation* pAnim, const int& nVariant); // retail 82233878
    bool PlayAnim39A(cCharacterAnimation* pAnim, const int& nVariant); // retail 822338D0
    bool PlayAnim39B(cCharacterAnimation* pAnim, const int& nVariant); // retail 82233928
    bool PlayAnim39C(cCharacterAnimation* pAnim, const int& nVariant); // retail 82233980
    bool PlayAnim39D(cCharacterAnimation* pAnim, const int& nVariant); // retail 822339D8
    bool PlayAnim39E(cCharacterAnimation* pAnim, const int& nVariant); // retail 82233A30
    bool PlayAnim39F(cCharacterAnimation* pAnim, const int& nVariant); // retail 82233A88
    bool PlayAnim3A0(cCharacterAnimation* pAnim, const int& nVariant); // retail 82233AE0
    bool PlayAnim3A1(cCharacterAnimation* pAnim, const int& nVariant); // retail 82233B38
    bool PlayAnim398(cCharacterAnimation* pAnim, const int& nVariant); // retail 822337F0
    bool PlayAnim393(cCharacterAnimation* pAnim, const int& nVariant); // retail 82233538
    bool PlayAnim397(cCharacterAnimation* pAnim, const int& nVariant); // retail 82233760
    bool PlayAnim38FQueued(cCharacterAnimation* pAnim, const int& nVariant); // retail 822331A0
    bool PlayAnim38F(cCharacterAnimation* pAnim, const int& nVariant); // retail 82233288
    bool PlayAnim390(cCharacterAnimation* pAnim, const int& nVariant); // retail 82233358
};

class cPropAnimActions // PROVISIONAL name
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual float GetAnimationTime(); // slot 10

    bool PlayAnim6A5(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82226F48
    bool PlayAnim6A6(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82226FA0
    bool PlayAnim515(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82232080
    bool PlayAnim517(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82232108
    bool PlayAnim656(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82226428
    bool PlayAnim657(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 822264C0
};

class cRunWalkAnimActions // PROVISIONAL name
{
public:
    bool PlayAnim641(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82225FD8
    bool PlayAnim643(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82226088
    bool PlayAnim6A8(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82227098
    bool PlayAnimD49(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82246B20
    bool PlayAnimD4B(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82246D88
    bool PlayAnimD4A(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82246E18
    bool PlayAnimE17(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 822476B8
    bool PlayAnimE18(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82247710
};

class cVariantAnimActions // PROVISIONAL name
{
public:
    bool PlayAnim34E(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 8222F708
    bool PlayAnim34F(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 8222F790
};

class cModeAnimActions // PROVISIONAL name
{
public:
    bool PlayAnim4D1(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82236AE8
    bool PlayAnim4D0(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82236BD0
    bool PlayAnim4D3(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82236D98
    bool PlayAnim4D6(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82237108
};

class cSelectAnimActionsA // PROVISIONAL name
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    // slot 10 (PROVISIONAL name): picks one of four ids into nId.
    virtual bool SelectAnimation(cCharacterAnimation* pAnim, const sAnimActionArgs& args, int& nId,
                                 int nIdA, int nIdB, int nIdC, int nIdD);

    void PlayAnim211(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 8222B578
    void PlayAnim20D(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 8222B620
    void PlayAnim209(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 8222B6C8
    void PlayAnim205(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 8222B770
    void PlayAnim1F5(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 8222BA80
    void PlayAnim1FE(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 8222BB50
};

class cSelectAnimActionsB // PROVISIONAL name
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    // slot 12 (PROVISIONAL name): picks one of four ids into nId.
    virtual bool SelectAnimation(cCharacterAnimation* pAnim, const sAnimActionArgs& args, int& nId,
                                 int nIdA, int nIdB, int nIdC, int nIdD);

    void PlayAnim32D(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 8222ED40
    void PlayAnim329(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 8222F100
    void PlayAnim325(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 8222F4C0
    void PlayAnim321(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 8222F568
};

// PROVISIONAL name (see above): picks one id or four by the owner's flag.
class cStanceAnimActions
{
public:
    bool PlayAnim5DE(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82225540
    bool PlayAnim5E3(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 822255E8
    bool PlayAnim5E8(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82225690
    bool PlayAnim57A(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82227780
};

// PROVISIONAL name: one of two ids per mode, chosen by a flag.
class cGaitAnimActions
{
public:
    bool PlayAnim4C9(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82236CB8
    bool PlayAnim4B8(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82236E80
    bool PlayAnim4BA(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82236F58
    bool PlayAnim4CE(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 822371F0
    bool PlayAnim4CB(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82237030
};

// PROVISIONAL name: plays, then feeds the rate its slot 7 returns back to the animation.
class cRateAnimActions
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual float Unknown07(cCharacterAnimation* pAnim, const sAnimActionArgs& args, float fRateA, float fRateB);

    bool PlayAnim6A7(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82226FF8
    bool PlayAnim6A9(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 822270F0
};

// PROVISIONAL name: args.m_nVariant carries a request id, cleared once played.
class cRequestAnimActions
{
public:
    void PlayAnimED9(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 822480D0
    void PlayAnimE75(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82247BD0
    bool PlayAnimE77(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82247CA0
    void PlayAnim1005(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82248318
    void PlayAnim0(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82228C18
};

// PROVISIONAL name: picks an id from a state byte or word of the animation itself.
class cStateAnimActions
{
public:
    bool PlayAnimBBC(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82243898
    bool PlayAnimBDC(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82243CE8
};

#endif // CANIMACTIONS_H

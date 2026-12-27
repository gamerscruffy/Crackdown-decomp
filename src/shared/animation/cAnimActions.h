// PROVISIONAL names throughout: these classes have no official name in retail strings.
// Evidence: each method plays fixed animation ids through retail 82219370 (cCharacterAnimation) and returns true.
#ifndef CANIMACTIONS_H
#define CANIMACTIONS_H

#include <map>
#include "animation/cAnimationProfile.h"

struct sAnimActionItem
{
    char m_Unknown00[0x0C];
    unsigned int m_nMode; // 0x0C
};

// The object at cCharacterAnimation+0x14: slot 84 (+0x150) returns the pointer passed to Play as its target.
// reached through cAnimationOwner 0x4D0 (PROVISIONAL)
struct sAnimSpeedRange
{
    char m_Unknown00[0x110];
    float m_fValue110;         // 0x110
    char m_Unknown114[0x118 - 0x114];
    float m_fValue118;         // 0x118
    char m_Unknown11C[0x128 - 0x11C];
    float m_fLow;              // 0x128
    float m_fHigh;             // 0x12C
};
// at 0xB0 of the object at cCharacterAnimation 0x6B0 (PROVISIONAL)
struct sAnimRateLerp
{
    char m_Unknown00[4];
    float m_fFrom;             // 0x04
    float m_fTo;               // 0x08
};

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
    virtual const float* GetUnknownVector47(); // slot 47: x,y,z (PROVISIONAL)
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
    virtual void Unknown85();
    virtual void Unknown86();
    virtual void Unknown87();
    virtual void Unknown88();
    virtual void Unknown89();
    virtual void Unknown90();
    virtual void Unknown91();
    virtual void Unknown92();
    virtual void Unknown93();
    virtual void Unknown94();
    virtual void Unknown95();
    virtual void Unknown96();
    virtual void Unknown97();
    virtual void Unknown98();
    virtual void Unknown99();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual void Unknown140();
    virtual void Unknown141();
    virtual void Unknown142();
    virtual void Unknown143();
    virtual void Unknown144();
    virtual void Unknown145();
    virtual void Unknown146();
    virtual void Unknown147();
    virtual void Unknown148();
    virtual void Unknown149();
    virtual void Unknown150();
    virtual void Unknown151();
    virtual void Unknown152();
    virtual void Unknown153();
    virtual void Unknown154();
    virtual void Unknown155();
    virtual void Unknown156();
    virtual void Unknown157();
    virtual void Unknown158();
    virtual void Unknown159();
    virtual void Unknown160();
    virtual void Unknown161();
    virtual void Unknown162();
    virtual void Unknown163();
    virtual void Unknown164();
    virtual void Unknown165();
    virtual void Unknown166();
    virtual void Unknown167();
    virtual void Unknown168();
    virtual float Query2A4(); // slot 169 (PROVISIONAL)

    unsigned int GetMode() const
    {
        return (m_nItems && m_nItem) ? ((sAnimActionItem*)m_nItem)->m_nMode : (unsigned int)-1;
    }

    char m_Unknown04[0x4D0 - 0x04];
    sAnimSpeedRange* m_pSpeedRange; // 0x4D0
    char m_Unknown4D4[0x530 - 0x4D4];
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
    int m_nClip;               // 0x00 PROVISIONAL name: key into the table's clip map
    unsigned short m_nFrames;  // 0x04
    unsigned char m_nRate;     // 0x06 playback rate in g_fAnimFrameTime units (PROVISIONAL)
};
// at 0x80 of the object at cCharacterAnimation 0x6B0 (PROVISIONAL)
struct sAnimSpeedLimits
{
    char m_Unknown00[4];
    float m_fDivisor;          // 0x04
    float m_fMin;              // 0x08
    float m_fMax;              // 0x0C
};
class sAnimEntryTable
{
public:
    bool HasLoadedClip(int nUnknownA, int nId);   // retail 822144A0 (PROVISIONAL)
    float** FindClip(int nUnknownA, int nClip);   // retail 82214568 (PROVISIONAL)
    sAnimRateEntry* Find(int nUnknownA, int nId); // retail 82214778 (PROVISIONAL)
    float Rate(int nUnknownA, int nId);           // retail 82214990 (PROVISIONAL)
    float** FindScale(int nUnknownA, int nId);    // retail 82214660 (PROVISIONAL)

    char m_Unknown00[0x28];
    std::map<int, sAnimRateEntry> m_aEntries[2]; // 0x28 PROVISIONAL names: animation id -> entry, per nUnknownA
    std::map<int, void*> m_aClips[2];            // 0x40 loaded clips
    sAnimEntryTable* m_pFallback;                // 0x58 table searched when this one has no loaded clip
};
extern float g_fAnimFrameTime; // 82BADFA4 (PROVISIONAL)
extern float g_fAnimMinRate;   // 82BADF5C (PROVISIONAL)

// blend settings block reached through 82DE23D4 (PROVISIONAL)
struct sAnimRateGlobals
{
    char m_Unknown00[0x140];
    float m_fUnknown140;       // 0x140
    float m_fUnknown144;       // 0x144
};
extern sAnimRateGlobals* g_pAnimRateGlobals; // 82DE23D4

// 0x20 of cCharacterAnimation (PROVISIONAL)
struct sAnimPlaySource
{
    char m_Unknown00[0x1C];
    int m_nUnknown1C;          // 0x1C
    float m_fUnknown20;        // 0x20: seconds
    float m_fUnknown24;        // 0x24: seconds
    char m_Unknown28[0x2C - 0x28];
    unsigned char m_nUnknown2C; // 0x2C
};

struct sAnimPlayInfo // PROVISIONAL
{
    int m_nUnknown00;
    unsigned short m_nUnknown04;
    unsigned char m_nUnknown06;
    bool m_bUnknown07;
};

class cCharacterAnimation
{
public:
    bool Play(int nId, unsigned char nVariant, void* pTarget, int nUnknownA, int nUnknownB, float fBlend,
              bool bUnknownC, bool bUnknownD); // retail 82219370
    bool Play4Ids(int nUnknownA, int nUnknownB, void* pTarget, int nIdA, int nIdB, int nIdC, int nIdD,
                  unsigned char nVariant); // retail 8221B0B8 (PROVISIONAL)
    bool Play82219838(int nId, unsigned char nVariant, sAnimPlayInfo* pInfo, void* pTarget,
                      unsigned char nUnknownA, float fBlend, bool bUnknownB,
                      bool bUnknownC); // retail 82219838
    void Play82219C80(int nId, int nUnknownA, int nUnknownB, float fBlend, int nUnknownC); // retail 82219C80
    void Play4IdsScaled(int nUnknownA, void* pTarget, float fRate, int nIdA, int nIdB, int nIdC, int nIdD,
                        unsigned char nVariant); // retail 8221AF20 (PROVISIONAL)
    bool Query8221ADC8(int nId);                // retail 8221ADC8
    // retail 8221B9C8 PROVISIONAL name: angle of pVec (flattened) and the ids that match it
    float Unknown8221B9C8(const float* pVec, float fMinLength, int nId0, int nId1, int nId2, int nId3, int* pId, int* pOutB);
    float Query8221A848(int nUnknownA);         // retail 8221A848
    float Query8221AEA8(int nId);                // retail 8221AEA8
    void Apply8221AD48(int nId, float fValue);  // retail 8221AD48
    void Apply8221AE18(int nId, float fValue);  // retail 8221AE18
    void Play6Ids(int nUnknownA, int nUnknownB, void* pTarget, float fTime, float fRate, float fUnknownC,
                  float fUnknownD, int nId0, int nId1, int nId2, int nId3, int nId4, int nId5,
                  unsigned char nVariant); // retail 8221B348 (PROVISIONAL)

    char m_Unknown00[0x14];
    cAnimationOwner* m_pOwner; // 0x14
    char m_Unknown18[0x20 - 0x18];
    sAnimPlaySource* m_pUnknown20; // 0x20
    char m_Unknown24[0x28 - 0x24];
    unsigned char m_nUnknown28; // 0x28
    char m_Unknown29;
    unsigned char m_nUnknown2A; // 0x2A
    unsigned char m_nUnknown2B; // 0x2B
    int m_nUnknown2C;          // 0x2C
    float m_fUnknown30;        // 0x30
    unsigned short m_nUnknown34; // 0x34
    char m_Unknown36[0x38 - 0x36];
    int m_nUnknown38;          // 0x38
    int m_nUnknown3C;          // 0x3C
    float m_fUnknown40;        // 0x40
    float m_fUnknown44;        // 0x44
    char m_Unknown48[0x53 - 0x48];
    unsigned char m_nUnknown53; // 0x53
    unsigned char m_nUnknown54; // 0x54
    unsigned char m_nUnknown55; // 0x55
    unsigned char m_nUnknown56; // 0x56
    unsigned char m_nUnknown57; // 0x57
    bool m_bUnknown58;         // 0x58
    bool m_bUnknown59;         // 0x59
    unsigned char m_nUnknown5A; // 0x5A
    unsigned char m_nUnknown5B; // 0x5B
    unsigned char m_nUnknown5C; // 0x5C
    unsigned char m_nUnknown5D; // 0x5D
    unsigned char m_nUnknown5E; // 0x5E
    char m_Unknown5F;
    unsigned char m_nUnknown60; // 0x60
    bool m_bUnknown61;         // 0x61: picks the first of each id pair
    char m_Unknown62[0x70 - 0x62];
    char m_Unknown70[0x158 - 0x70]; // 0x70
    unsigned short m_nTrackId158; // 0x158: four of a 0xB0-stride run (PROVISIONAL)
    char m_Unknown15A[0x208 - 0x15A];
    unsigned short m_nTrackId208; // 0x208
    char m_Unknown20A[0x2B8 - 0x20A];
    unsigned short m_nTrackId2B8; // 0x2B8
    char m_Unknown2BA[0x368 - 0x2BA];
    unsigned short m_nTrackId368; // 0x368
    char m_Unknown36A[0x418 - 0x36A];
    unsigned short m_nUnknown418; // 0x418
    char m_Unknown41A[0x4C8 - 0x41A];
    unsigned short m_nUnknown4C8; // 0x4C8
    char m_Unknown4CA[0x4D8 - 0x4CA];
    float m_fUnknown4D8;       // 0x4D8
    float m_fUnknown4DC;       // 0x4DC
    char m_Unknown4E0[0x6B0 - 0x4E0];
    sAnimRateSource* m_pRates; // 0x6B0
    char m_Unknown6B4[0x960 - 0x6B4];
    unsigned char m_nUnknown960; // 0x960
    unsigned char m_nUnknown961; // 0x961
    char m_Unknown962[0x96C - 0x962];
    float m_fUnknown96C;       // 0x96C

    bool HasTrackId(int nId) const
    {
        return m_nTrackId158 == nId || m_nTrackId208 == nId || m_nTrackId2B8 == nId || m_nTrackId368 == nId;
    }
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

class cAnimRequest7AActions // PROVISIONAL name: vtable 82084CD8
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 822251E0
    virtual bool PlayRequest7A(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82225238

    char m_Unknown04[4];
    unsigned short m_nUnknown08; // 0x08
    unsigned short m_nUnknown0A; // 0x0A
};

class cAnimRequest1DActions // PROVISIONAL name: vtable 82084C94
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 822254B8
    virtual bool PlayAnim5DE(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayAnim5E3(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayAnim5E8(cCharacterAnimation* pAnim, sAnimActionArgs& args);
};

class cAnimRequest20Actions // PROVISIONAL name: vtable 82084CA8
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82225EE8
    virtual bool PlayAnim641(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayRequest21(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayAnim643(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayRequest23(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 822260E0
    virtual bool PlayRequest24(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 822261F8
    virtual bool PlayRequest25(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82226310
    virtual bool PlayAnim656(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayAnim657(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual float GetAnimationTime(); // slot 10
};

class cAnimRequest28Actions // PROVISIONAL name: vtable 82084DA8
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82226E88
    virtual bool PlayAnim6A5(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayAnim6A6(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayAnim6A7(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayAnim6A8(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayAnim6A9(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual float Query82227190(cCharacterAnimation* pAnim, float fFrom, float fTo); // retail 82227190
};

class cAnimRequest1CActions // PROVISIONAL name: vtable 82084D9C
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82227728
    virtual bool PlayAnim57A(cCharacterAnimation* pAnim, sAnimActionArgs& args);
};

class cAnimRequest72Actions // PROVISIONAL name: vtable 8208CB88
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8222B230
    virtual void PlayAnim211(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual void PlayRequest73(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8222B310
    virtual void PlayAnim20D(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual void PlayAnim209(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual void PlayAnim205(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual void PlayAnim1F5(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual void PlayRequest78(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8222B818
    virtual void PlayAnim1FE(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    // slot 10 (PROVISIONAL name): picks one of four ids into nId.
    virtual bool SelectAnimation(cCharacterAnimation* pAnim, const sAnimActionArgs& args, int& nId,
                                 int nIdA, int nIdB, int nIdC, int nIdD);
};

class cAnimRequest68Actions // PROVISIONAL name: vtable 8208CBB4
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8222EC40
    virtual void PlayAnim32D(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual void PlayRequest69(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8222EDE8
    virtual void PlayAnim329(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual void PlayRequest6C(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8222F1A8
    virtual void PlayAnim325(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual void PlayAnim321(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual void PlayRequest6E(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8222F610
    virtual void PlayAnim34E(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual void PlayAnim34F(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual void PlayRequest6F(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8222F818
    virtual void Unknown11();
    // slot 12 (PROVISIONAL name): picks one of four ids into nId.
    virtual bool SelectAnimation(cCharacterAnimation* pAnim, const sAnimActionArgs& args, int& nId,
                                 int nIdA, int nIdB, int nIdC, int nIdD);
};

class cAnimRequest35Actions // PROVISIONAL name: vtable 82084D8C
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82232010
    virtual bool PlayAnim515(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayAnim517(cCharacterAnimation* pAnim, sAnimActionArgs& args);
};

class cAnimRequest2Actions // PROVISIONAL name: vtable 82084CE4
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82241C68
    virtual bool PlayRequest2(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82241CC0
};

class cAnimRequestEActions // PROVISIONAL name: vtable 82084D14
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82243198
    virtual bool PlayRequestE(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayRequestF(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayRequest10(cCharacterAnimation* pAnim, sAnimActionArgs& args);
};

class cAnimRequest18Actions // PROVISIONAL name: vtable 82084C64
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82246A70
    virtual bool PlayAnimD49(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayRequest1B(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82246BB0
    virtual bool PlayAnimD4B(cCharacterAnimation* pAnim, sAnimActionArgs& args);
    virtual bool PlayAnimD4A(cCharacterAnimation* pAnim, sAnimActionArgs& args);
};

class cAnimRequest14Actions // PROVISIONAL name: vtable 82084C7C
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82247488
    virtual bool PlayRequest14(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 822474F8
    virtual bool PlayAnimE17(cCharacterAnimation* pAnim, sAnimActionArgs& args);
};

class cAnimRequest11Actions // PROVISIONAL name: vtable 82084D38
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8223B890
};

class cAnimRequest19Actions // PROVISIONAL name: vtable 82084D50
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8223B540
};

class cAnimRequest16Actions // PROVISIONAL name: vtable 82084D58
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8223C210
};

class cAnimRequest3Actions // PROVISIONAL name: vtable 82084CF0
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8223F6B0

    bool PlayRequest3(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8223F768 (not decompiled)
};

// squared speed under which request 0x12 treats the owner as still (PROVISIONAL name, retail 82BAE000)
extern float g_fAnimMinSpeedSq;

// 16-byte axis at +0x20 of the animation target (PROVISIONAL)
struct sAnimAxis
{
    float x, y, z, w;
};

class cAnimRequest12Actions // PROVISIONAL name: vtable 82084D44
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 822393B8

    bool PlayRequest12Grounded(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82239508
    bool PlayRequest12(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82239BC0
};

// what sAnimEntryTable::FindScale points at (PROVISIONAL)
struct sAnimEvent
{
    float m_fTime;             // 0x00
    unsigned char m_nType;     // 0x04
    char m_Unknown05[3];
};
struct sAnimClipEntry
{
    float* m_pLength;          // 0x00
    sAnimEvent* m_pEvents;     // 0x04
    unsigned char m_nEvents;   // 0x08
};

// shared by the request classes that retime a track (PROVISIONAL name)
class cAnimRequestTrackActions
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args);

    void ApplyRate(cCharacterAnimation* pAnim, int nId, float fDuration); // retail 822154E8 (PROVISIONAL)
    void SetTrackRate(cCharacterAnimation* pAnim, int nId, float fDuration); // retail 82215568 (PROVISIONAL)

    char m_Unknown04[0x08 - 0x04];
    int m_nEvents;             // 0x08: type 4 events inside the clip length
};

class cAnimRequest5Actions : public cAnimRequestTrackActions // PROVISIONAL name: vtable 82084CF8
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8223CA88

    bool PlayRequest5(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8223CB38
    bool PlayRequest9(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8223CCE8
    bool PlayRequestA(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8223D1E0
    // plays nIdB (0x58 set) or nIdA, blending if the other one is running
    void PlayPair(cCharacterAnimation* pAnim, int nIdA, int nIdB, int nUnused); // retail 82242B18 (PROVISIONAL)
    bool PlayRequestB(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 8223CFF0
    // retail 822429F0 PROVISIONAL name: requests 6/7/8 -> PlayPair by pAnim->m_nUnknown3C (1/2); non-virtual here (vtable slot 151 of 84AB4)
    void Unknown822429F0(cCharacterAnimation* pAnim, sAnimActionArgs& args);
};

class cAnimRequestCActions : public cAnimRequestTrackActions // PROVISIONAL name: vtable 82084D04
{
public:
    virtual void Unknown00();
    virtual void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82241EE0

    bool PlayRequestC(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82241FA8
};

// PROVISIONAL name: request 0x5C-0x62 family (dispatcher retail 82228CB8); state byte 2A picks the id
class cAnimRequest5CActions : public cAnimRequestTrackActions
{
public:
    void Dispatch(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82228CB8 (PROVISIONAL name)
    void PlayRequest5C(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82228EC8
    void PlayRequest5D(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82228FC0
    void PlayRequest5E(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 822290B8
    void PlayRequest5F(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 822291B0
    void PlayRequest60(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 822292A8
    void PlayRequest61(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 822293A0
    void PlayRequest62(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 82229498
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
    void HandleRequest(cCharacterAnimation* pAnim, sAnimActionArgs& args); // retail 822435C0 PROVISIONAL name
    bool PlayAnimBBC(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82243898
    bool PlayAnimBBE(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82243978
    bool PlayAnimBC8(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82243AA8
    bool PlayAnimBD2(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82243BD0
    bool PlayAnimBDF(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82243DD0
    bool PlayAnimBDC(cCharacterAnimation* pAnim, const sAnimActionArgs& args); // retail 82243CE8
};

#endif // CANIMACTIONS_H

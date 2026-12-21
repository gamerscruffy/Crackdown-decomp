// Static registrations of exposed script functions (PROVISIONAL grouping and names): each allocates a 16-byte descriptor
// (vtable, name, library, native function) from the script pool and appends it to the expose manager's second registry.
// The byte flags at 82DEBF80.. keep their retail addresses; vtables are single-slot stand-ins (only addresses matter).
#include "fundamental/Memory.h"
#include "physics/vehiclepartnames.h"
#include "ai/AIUtil.h"
using namespace Fun_Runtime;
struct sExposedBase { sExposedBase(const char* pName, const char* pLib) : m_pName(pName), m_pLib(pLib) {} virtual void Call(); const char* m_pName; const char* m_pLib; };
extern void* ExposeRegisterSecond(void* pRet, void* pObj); // retail 82561608

extern char g_bExposed_82DEBF80; // retail 82DEBF80
extern void ExposedFn_82140EA8(); // retail 82140EA8
extern char g_bExposed_82DEBF81; // retail 82DEBF81
extern char g_bExposed_82DEBF82; // retail 82DEBF82
extern char g_bExposed_82DEBF83; // retail 82DEBF83
extern char g_bExposed_82DEBF84; // retail 82DEBF84
extern char g_bExposed_82DEBF85; // retail 82DEBF85
extern void ExposedFn_82299000(); // retail 82299000
extern char g_bExposed_82DEBF87; // retail 82DEBF87
extern void ExposedFn_821414C0(); // retail 821414C0
extern char g_bExposed_82DEBF88; // retail 82DEBF88
extern char g_bExposed_82DEBF89; // retail 82DEBF89
extern void ExposedFn_82141560(); // retail 82141560
extern char g_bExposed_82DEBF8A; // retail 82DEBF8A
extern char g_bExposed_82DEBF8B; // retail 82DEBF8B
extern char g_bExposed_82DEBF8C; // retail 82DEBF8C
extern char g_bExposed_82DEBF8D; // retail 82DEBF8D
extern void ExposedFn_82141A60(); // retail 82141A60
extern char g_bExposed_82DEBF8E; // retail 82DEBF8E
extern void ExposedFn_82141B40(); // retail 82141B40
extern char g_bExposed_82DEBF8F; // retail 82DEBF8F
extern void ExposedFn_82141B98(); // retail 82141B98
extern char g_bExposed_82DEBF90; // retail 82DEBF90
extern char g_bExposed_82DEBF91; // retail 82DEBF91
extern char g_bExposed_82DEBF92; // retail 82DEBF92
extern char g_bExposed_82DEBF93; // retail 82DEBF93
extern char g_bExposed_82DEBF94; // retail 82DEBF94
extern char g_bExposed_82DEBF95; // retail 82DEBF95
extern void ExposedFn_82141EA8(); // retail 82141EA8
extern char g_bExposed_82DEBF96; // retail 82DEBF96
extern void ExposedFn_82141F40(); // retail 82141F40
extern char g_bExposed_82DEBF97; // retail 82DEBF97
extern void ExposedFn_82141F48(); // retail 82141F48
extern char g_bExposed_82DEBFAC; // retail 82DEBFAC
extern char g_bExposed_82DEBFAD; // retail 82DEBFAD
extern void ExposedFn_827B76E8(); // retail 827B76E8
extern char g_bExposed_82DEBFAE; // retail 82DEBFAE
extern void ExposedFn_82142340(); // retail 82142340
extern char g_bExposed_82DEBFAF; // retail 82DEBFAF
extern void ExposedFn_821423A0(); // retail 821423A0
extern char g_bExposed_82DEBFB0; // retail 82DEBFB0
extern void ExposedFn_821424D0(); // retail 821424D0
extern char g_bExposed_82DEBFB1; // retail 82DEBFB1
extern void ExposedFn_821425C8(); // retail 821425C8
extern char g_bExposed_82DEC6E7; // retail 82DEC6E7
extern void ExposedFn_8215B518(); // retail 8215B518
extern char g_bExposed_82DEC70F; // retail 82DEC70F
extern void ExposedFn_8215B070(); // retail 8215B070
extern char g_bExposed_82DEC710; // retail 82DEC710
extern void ExposedFn_8215B5D8(); // retail 8215B5D8
extern char g_bExposed_82DEC712; // retail 82DEC712
extern void ExposedFn_8215B638(); // retail 8215B638
extern char g_bExposed_82DEC713; // retail 82DEC713
extern void ExposedFn_8215B6A0(); // retail 8215B6A0
extern char g_bExposed_82DEC714; // retail 82DEC714
extern void ExposedFn_8215B6A8(); // retail 8215B6A8
extern char g_bExposed_82DEC715; // retail 82DEC715
extern void ExposedFn_8215B720(); // retail 8215B720
extern char g_bExposed_82DEC716; // retail 82DEC716
extern void ExposedFn_8215B788(); // retail 8215B788
extern char g_bExposed_82DEC717; // retail 82DEC717
extern void ExposedFn_8215B7F0(); // retail 8215B7F0
extern char g_bExposed_82DEC718; // retail 82DEC718
extern void ExposedFn_8215B860(); // retail 8215B860
extern char g_bExposed_82DEC719; // retail 82DEC719
extern void ExposedFn_82299000(); // retail 82299000
extern char g_bExposed_82DEC71A; // retail 82DEC71A
extern void ExposedFn_82299000(); // retail 82299000

struct sExposed_82AFAB38 : sExposedBase { sExposed_82AFAB38(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFAB38() // retail 82AFAB38
{
    sExposed_82AFAB38* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFAB38("Mod", "AILib", ExposedFn_82140EA8);
    ExposeRegisterSecond(&g_bExposed_82DEBF80, pObj);
}

struct sExposed_82AFABC0 : sExposedBase { sExposed_82AFABC0(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFABC0() // retail 82AFABC0
{
    sExposed_82AFABC0* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFABC0("Dist", "AILib", (void (*)())AI::Dist);
    ExposeRegisterSecond(&g_bExposed_82DEBF81, pObj);
}

struct sExposed_82AFAC48 : sExposedBase { sExposed_82AFAC48(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFAC48() // retail 82AFAC48
{
    sExposed_82AFAC48* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFAC48("AngleInRad", "AILib", (void (*)())AI::AngleInRad);
    ExposeRegisterSecond(&g_bExposed_82DEBF82, pObj);
}

struct sExposed_82AFACD0 : sExposedBase { sExposed_82AFACD0(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFACD0() // retail 82AFACD0
{
    sExposed_82AFACD0* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFACD0("CharacterDist", "AILib", (void (*)())AI::CharacterDist);
    ExposeRegisterSecond(&g_bExposed_82DEBF83, pObj);
}

struct sExposed_82AFAD58 : sExposedBase { sExposed_82AFAD58(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFAD58() // retail 82AFAD58
{
    sExposed_82AFAD58* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFAD58("CharacterPosDist", "AILib", (void (*)())AI::CharacterPosDist);
    ExposeRegisterSecond(&g_bExposed_82DEBF84, pObj);
}

struct sExposed_82AFADE0 : sExposedBase { sExposed_82AFADE0(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFADE0() // retail 82AFADE0
{
    sExposed_82AFADE0* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82AFADE0("Emit", "AILib", ExposedFn_82299000);
    ExposeRegisterSecond(&g_bExposed_82DEBF85, pObj);
}

struct sExposed_82AFAEB8 : sExposedBase { sExposed_82AFAEB8(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFAEB8() // retail 82AFAEB8
{
    sExposed_82AFAEB8* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82AFAEB8("YawToVec", "AILib", ExposedFn_821414C0);
    ExposeRegisterSecond(&g_bExposed_82DEBF87, pObj);
}

struct sExposed_82AFAF40 : sExposedBase { sExposed_82AFAF40(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFAF40() // retail 82AFAF40
{
    sExposed_82AFAF40* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82AFAF40("VecToYaw", "AILib", (void (*)())AI::VecToYaw);
    ExposeRegisterSecond(&g_bExposed_82DEBF88, pObj);
}

struct sExposed_82AFAFC8 : sExposedBase { sExposed_82AFAFC8(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFAFC8() // retail 82AFAFC8
{
    sExposed_82AFAFC8* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFAFC8("IsSameObject", "AILib", ExposedFn_82141560);
    ExposeRegisterSecond(&g_bExposed_82DEBF89, pObj);
}

struct sExposed_82AFB050 : sExposedBase { sExposed_82AFB050(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB050() // retail 82AFB050
{
    sExposed_82AFB050* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFB050("FileCreate", "AILib", (void (*)())AI::FileCreate);
    ExposeRegisterSecond(&g_bExposed_82DEBF8A, pObj);
}

struct sExposed_82AFB0D8 : sExposedBase { sExposed_82AFB0D8(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB0D8() // retail 82AFB0D8
{
    sExposed_82AFB0D8* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFB0D8("FileWriteLine", "AILib", (void (*)())AI::FileWriteLine);
    ExposeRegisterSecond(&g_bExposed_82DEBF8B, pObj);
}

struct sExposed_82AFB160 : sExposedBase { sExposed_82AFB160(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB160() // retail 82AFB160
{
    sExposed_82AFB160* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82AFB160("FileClose", "AILib", (void (*)())AI::FileClose);
    ExposeRegisterSecond(&g_bExposed_82DEBF8C, pObj);
}

struct sExposed_82AFB1E8 : sExposedBase { sExposed_82AFB1E8(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB1E8() // retail 82AFB1E8
{
    sExposed_82AFB1E8* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 243) sExposed_82AFB1E8("Spawn", "AILib", ExposedFn_82141A60);
    ExposeRegisterSecond(&g_bExposed_82DEBF8D, pObj);
}

struct sExposed_82AFB270 : sExposedBase { sExposed_82AFB270(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB270() // retail 82AFB270
{
    sExposed_82AFB270* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 237) sExposed_82AFB270("SpawnWithMatrix", "AILib", ExposedFn_82141B40);
    ExposeRegisterSecond(&g_bExposed_82DEBF8E, pObj);
}

struct sExposed_82AFB2F8 : sExposedBase { sExposed_82AFB2F8(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB2F8() // retail 82AFB2F8
{
    sExposed_82AFB2F8* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 237) sExposed_82AFB2F8("SpawnAtNamedLocation", "AILib", ExposedFn_82141B98);
    ExposeRegisterSecond(&g_bExposed_82DEBF8F, pObj);
}

struct sExposed_82AFB380 : sExposedBase { sExposed_82AFB380(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB380() // retail 82AFB380
{
    sExposed_82AFB380* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 243) sExposed_82AFB380("SpawnNPC", "AILib", (void (*)())AI::SpawnNPC);
    ExposeRegisterSecond(&g_bExposed_82DEBF90, pObj);
}

struct sExposed_82AFB408 : sExposedBase { sExposed_82AFB408(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB408() // retail 82AFB408
{
    sExposed_82AFB408* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 237) sExposed_82AFB408("SpawnNPCWithMatrix", "AILib", (void (*)())AI::SpawnNPCWithMatrix);
    ExposeRegisterSecond(&g_bExposed_82DEBF91, pObj);
}

struct sExposed_82AFB490 : sExposedBase { sExposed_82AFB490(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB490() // retail 82AFB490
{
    sExposed_82AFB490* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 237) sExposed_82AFB490("SpawnNPCAtNamedLocation", "AILib", (void (*)())AI::SpawnNPCAtNamedLocation);
    ExposeRegisterSecond(&g_bExposed_82DEBF92, pObj);
}

struct sExposed_82AFB518 : sExposedBase { sExposed_82AFB518(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB518() // retail 82AFB518
{
    sExposed_82AFB518* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 249) sExposed_82AFB518("SpawnNPCWithScript", "AILib", (void (*)())AI::SpawnNPCWithScript);
    ExposeRegisterSecond(&g_bExposed_82DEBF93, pObj);
}

struct sExposed_82AFB5A0 : sExposedBase { sExposed_82AFB5A0(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB5A0() // retail 82AFB5A0
{
    sExposed_82AFB5A0* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 243) sExposed_82AFB5A0("SpawnNPCAtNamedLocationWithScript", "AILib", (void (*)())AI::SpawnNPCAtNamedLocationWithScript);
    ExposeRegisterSecond(&g_bExposed_82DEBF94, pObj);
}

struct sExposed_82AFB628 : sExposedBase { sExposed_82AFB628(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB628() // retail 82AFB628
{
    sExposed_82AFB628* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 249) sExposed_82AFB628("SpawnNPCIntoVehicle", "AILib", ExposedFn_82141EA8);
    ExposeRegisterSecond(&g_bExposed_82DEBF95, pObj);
}

struct sExposed_82AFB6B0 : sExposedBase { sExposed_82AFB6B0(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB6B0() // retail 82AFB6B0
{
    sExposed_82AFB6B0* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82AFB6B0("DeleteGameObject", "AILib", ExposedFn_82141F40);
    ExposeRegisterSecond(&g_bExposed_82DEBF96, pObj);
}

struct sExposed_82AFB748 : sExposedBase { sExposed_82AFB748(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB748() // retail 82AFB748
{
    sExposed_82AFB748* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFB748("RetObjectsInRadius", "AILib", ExposedFn_82141F48);
    ExposeRegisterSecond(&g_bExposed_82DEBF97, pObj);
}

struct sExposed_82AFB910 : sExposedBase { sExposed_82AFB910(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB910() // retail 82AFB910
{
    sExposed_82AFB910* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 212) sExposed_82AFB910("RetGameTime", "AILib", (void (*)())AI::RetGameTime);
    ExposeRegisterSecond(&g_bExposed_82DEBFAC, pObj);
}

struct sExposed_82AFB998 : sExposedBase { sExposed_82AFB998(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFB998() // retail 82AFB998
{
    sExposed_82AFB998* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 212) sExposed_82AFB998("IsDemo", "AILib", ExposedFn_827B76E8);
    ExposeRegisterSecond(&g_bExposed_82DEBFAD, pObj);
}

struct sExposed_82AFBA20 : sExposedBase { sExposed_82AFBA20(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFBA20() // retail 82AFBA20
{
    sExposed_82AFBA20* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82AFBA20("RetGlobalGraphNodePosition", "AILib", ExposedFn_82142340);
    ExposeRegisterSecond(&g_bExposed_82DEBFAE, pObj);
}

struct sExposed_82AFBAA8 : sExposedBase { sExposed_82AFBAA8(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFBAA8() // retail 82AFBAA8
{
    sExposed_82AFBAA8* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 231) sExposed_82AFBAA8("DotProductNormalisedVectors", "AILib", ExposedFn_821423A0);
    ExposeRegisterSecond(&g_bExposed_82DEBFAF, pObj);
}

struct sExposed_82AFBB30 : sExposedBase { sExposed_82AFBB30(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFBB30() // retail 82AFBB30
{
    sExposed_82AFBB30* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFBB30("ShouldScaleSpeedWithDistance", "AILib", ExposedFn_821424D0);
    ExposeRegisterSecond(&g_bExposed_82DEBFB0, pObj);
}

struct sExposed_82AFBBB8 : sExposedBase { sExposed_82AFBBB8(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFBBB8() // retail 82AFBBB8
{
    sExposed_82AFBBB8* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 212) sExposed_82AFBBB8("IsTimeTrialGame", "AILib", ExposedFn_821425C8);
    ExposeRegisterSecond(&g_bExposed_82DEBFB1, pObj);
}

struct sExposed_82AFC970 : sExposedBase { sExposed_82AFC970(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFC970() // retail 82AFC970
{
    sExposed_82AFC970* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82AFC970("FindInfoByName", "cInfo", ExposedFn_8215B518);
    ExposeRegisterSecond(&g_bExposed_82DEC6E7, pObj);
}

struct sExposed_82AFCAE8 : sExposedBase { sExposed_82AFCAE8(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFCAE8() // retail 82AFCAE8
{
    sExposed_82AFCAE8* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFCAE8("RetWalkPosition", "cInfo", ExposedFn_8215B070);
    ExposeRegisterSecond(&g_bExposed_82DEC70F, pObj);
}

struct sExposed_82AFCB70 : sExposedBase { sExposed_82AFCB70(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFCB70() // retail 82AFCB70
{
    sExposed_82AFCB70* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82AFCB70("RetTransform", "cInfo", ExposedFn_8215B5D8);
    ExposeRegisterSecond(&g_bExposed_82DEC710, pObj);
}

struct sExposed_82AFCC48 : sExposedBase { sExposed_82AFCC48(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFCC48() // retail 82AFCC48
{
    sExposed_82AFCC48* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82AFCC48("RetHeading", "cInfo", ExposedFn_8215B638);
    ExposeRegisterSecond(&g_bExposed_82DEC712, pObj);
}

struct sExposed_82AFCCD0 : sExposedBase { sExposed_82AFCCD0(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFCCD0() // retail 82AFCCD0
{
    sExposed_82AFCCD0* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82AFCCD0("RetName", "cInfo", ExposedFn_8215B6A0);
    ExposeRegisterSecond(&g_bExposed_82DEC713, pObj);
}

struct sExposed_82AFCD58 : sExposedBase { sExposed_82AFCD58(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFCD58() // retail 82AFCD58
{
    sExposed_82AFCD58* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82AFCD58("IsInsideAnyActivityVolume", "cInfo", ExposedFn_8215B6A8);
    ExposeRegisterSecond(&g_bExposed_82DEC714, pObj);
}

struct sExposed_82AFCDE0 : sExposedBase { sExposed_82AFCDE0(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFCDE0() // retail 82AFCDE0
{
    sExposed_82AFCDE0* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFCDE0("IsInOuterZone", "cInfo", ExposedFn_8215B720);
    ExposeRegisterSecond(&g_bExposed_82DEC715, pObj);
}

struct sExposed_82AFCE68 : sExposedBase { sExposed_82AFCE68(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFCE68() // retail 82AFCE68
{
    sExposed_82AFCE68* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFCE68("IsInInnerZone", "cInfo", ExposedFn_8215B788);
    ExposeRegisterSecond(&g_bExposed_82DEC716, pObj);
}

struct sExposed_82AFCEF0 : sExposedBase { sExposed_82AFCEF0(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFCEF0() // retail 82AFCEF0
{
    sExposed_82AFCEF0* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 225) sExposed_82AFCEF0("DistanceToPosition", "cInfo", ExposedFn_8215B7F0);
    ExposeRegisterSecond(&g_bExposed_82DEC717, pObj);
}

struct sExposed_82AFCF78 : sExposedBase { sExposed_82AFCF78(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFCF78() // retail 82AFCF78
{
    sExposed_82AFCF78* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82AFCF78("RooftopPointFix", "cInfo", ExposedFn_8215B860);
    ExposeRegisterSecond(&g_bExposed_82DEC718, pObj);
}

struct sExposed_82AFD000 : sExposedBase { sExposed_82AFD000(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFD000() // retail 82AFD000
{
    sExposed_82AFD000* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 212) sExposed_82AFD000("InitRooftopPointFix", "cInfo", ExposedFn_82299000);
    ExposeRegisterSecond(&g_bExposed_82DEC719, pObj);
}

struct sExposed_82AFD088 : sExposedBase { sExposed_82AFD088(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82AFD088() // retail 82AFD088
{
    sExposed_82AFD088* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 212) sExposed_82AFD088("TermRooftopPointFix", "cInfo", ExposedFn_82299000);
    ExposeRegisterSecond(&g_bExposed_82DEC71A, pObj);
}

extern char g_bExposed_830BE957; // retail 830BE957
struct sExposed_82B37DA0 : sExposedBase { sExposed_82B37DA0(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82B37DA0() // retail 82B37DA0
{
    sExposed_82B37DA0* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82B37DA0("WarnMsg", 0, ExposedFn_82299000);
    ExposeRegisterSecond(&g_bExposed_830BE957, pObj);
}

extern char g_bExposed_830BE970; // retail 830BE970
struct sExposed_82B37E20 : sExposedBase { sExposed_82B37E20(const char* pName, const char* pLib, void (*pFn)()) : sExposedBase(pName, pLib), m_pFn(pFn) {} virtual void Call(); void (*m_pFn)(); };
void ExposeRegister_82B37E20() // retail 82B37E20
{
    sExposed_82B37E20* pObj = new((eMemType)0x37, "z:\\rtw\\depts\\prog\\libraries\\shared\\script\\exposure\\cFunctorFactory.h", 219) sExposed_82B37E20("Emit", 0, ExposedFn_82299000);
    ExposeRegisterSecond(&g_bExposed_830BE970, pObj);
}

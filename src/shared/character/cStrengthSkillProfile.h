// z:\rtw\depts\prog\libraries\shared\character\cStrengthSkillProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CSTRENGTHSKILLPROFILE_H
#define CSTRENGTHSKILLPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/cString.h"
#include "rws/message.h"
#include "gameobjectmanager/cNonGameBase.h"

// retail 82710430 PROVISIONAL name: stores the named message's event in pEvent and links it to the handler.
extern void RegisterAndLinkMsg(void* pLinks, void* pEvent, const char* pName, const char* pType);
// Retail tables of ints indexed by the attribute value (PROVISIONAL names).
extern int g_83058EA4[];
extern int g_83058EA8[];

class cStrengthSkillProfile : public cNonGameBase
{
public:
    const char* RetName() const; // retail 8229AD80 (non-virtual here: the base chain is unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8229ACB8
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 822C6A40
    // retail 822C8AD0 PROVISIONAL name: secondary-base (+0x18) interface query thunk; pSubObject is the +0x18 base, not the cStrengthSkillProfile.
    static void Unknown822C8AD0(char* pSubObject, unsigned* pQuery);
    // retail 822C8AF0 PROVISIONAL name: piecewise-linear lookup over a row of 6 float break points (rows are 6 floats, base row nRow+0x18).
    static float Unknown822C8AF0(const float* pTable, float fValue, int nUnused, int nRow);

    virtual ~cStrengthSkillProfile(); // retail 822C6758 (deleting)

    // Offsets-based PROVISIONAL names; size 0x380.
    Fun_Runtime::cString m_sUnknown100;
    RWS::CEventId m_Msg11C; // 0x11C: linked by HandleAttributes
    char m_Unknown120[0x124 - 0x120];
    float m_fUnknown124;
    float m_fUnknown128;
    char m_Unknown12C[0x130 - 0x12C];
    float m_fUnknown130;
    float m_fUnknown134;
    float m_fUnknown138;
    int m_nUnknown13C;
    int m_nUnknown140;
    int m_nUnknown144;
    int m_nUnknown148;
    int m_nUnknown14C;
    float m_fUnknown150;
    float m_fUnknown154;
    float m_fUnknown158;
    float m_fUnknown15C;
    float m_fUnknown160;
    float m_fUnknown164;
    float m_fUnknown168;
    float m_fUnknown16C;
    float m_fUnknown170;
    float m_fUnknown174;
    float m_fUnknown178;
    float m_fUnknown17C;
    float m_fUnknown180;
    float m_fUnknown184;
    float m_fUnknown188;
    float m_fUnknown18C;
    float m_fUnknown190;
    float m_fUnknown194;
    float m_fUnknown198;
    float m_fUnknown19C;
    float m_fUnknown1A0;
    float m_fUnknown1A4;
    float m_fUnknown1A8;
    float m_fUnknown1AC;
    float m_fUnknown1B0;
    float m_fUnknown1B4;
    float m_fUnknown1B8;
    float m_fUnknown1BC;
    float m_fUnknown1C0;
    float m_fUnknown1C4;
    float m_fUnknown1C8;
    float m_fUnknown1CC;
    float m_fUnknown1D0;
    float m_fUnknown1D4;
    float m_fUnknown1D8;
    float m_fUnknown1DC;
    float m_fUnknown1E0;
    float m_fUnknown1E4;
    float m_fUnknown1E8;
    float m_fUnknown1EC;
    float m_fUnknown1F0;
    float m_fUnknown1F4;
    float m_fUnknown1F8;
    float m_fUnknown1FC;
    float m_fUnknown200;
    float m_fUnknown204;
    float m_fUnknown208;
    float m_fUnknown20C;
    float m_fUnknown210;
    float m_fUnknown214;
    float m_fUnknown218;
    float m_fUnknown21C;
    float m_fUnknown220;
    float m_fUnknown224;
    float m_fUnknown228;
    float m_fUnknown22C;
    float m_fUnknown230;
    float m_fUnknown234;
    float m_fUnknown238;
    float m_fUnknown23C;
    float m_fUnknown240;
    float m_fUnknown244;
    float m_fUnknown248;
    float m_fUnknown24C;
    float m_fUnknown250;
    float m_fUnknown254;
    float m_fUnknown258;
    float m_fUnknown25C;
    float m_fUnknown260;
    float m_fUnknown264;
    float m_fUnknown268;
    float m_fUnknown26C;
    float m_fUnknown270;
    float m_fUnknown274;
    float m_fUnknown278;
    float m_fUnknown27C;
    float m_fUnknown280;
    float m_fUnknown284;
    float m_fUnknown288;
    float m_fUnknown28C;
    float m_fUnknown290;
    float m_fUnknown294;
    float m_fUnknown298;
    float m_fUnknown29C;
    float m_fUnknown2A0;
    float m_fUnknown2A4;
    float m_fUnknown2A8;
    float m_fUnknown2AC;
    float m_fUnknown2B0;
    float m_fUnknown2B4;
    float m_fUnknown2B8;
    float m_fUnknown2BC;
    float m_fUnknown2C0;
    float m_fUnknown2C4;
    float m_fUnknown2C8;
    float m_fUnknown2CC;
    float m_fUnknown2D0;
    float m_fUnknown2D4;
    float m_fUnknown2D8;
    float m_fUnknown2DC;
    float m_fUnknown2E0;
    float m_fUnknown2E4;
    float m_fUnknown2E8;
    float m_fUnknown2EC;
    float m_fUnknown2F0;
    float m_fUnknown2F4;
    float m_fUnknown2F8;
    float m_fUnknown2FC;
    float m_fUnknown300;
    float m_fUnknown304;
    float m_fUnknown308;
    float m_fUnknown30C;
    float m_fUnknown310;
    float m_fUnknown314;
    float m_fUnknown318;
    float m_fUnknown31C;
    float m_fUnknown320;
    float m_fUnknown324;
    float m_fUnknown328;
    float m_fUnknown32C;
    float m_fUnknown330;
    float m_fUnknown334;
    float m_fUnknown338;
    float m_fUnknown33C;
    float m_fUnknown340;
    float m_fUnknown344;
    float m_fUnknown348;
    float m_fUnknown34C;
    float m_fUnknown350;
    float m_fUnknown354;
    float m_fUnknown358;
    float m_fUnknown35C;
    float m_fUnknown360;
    float m_fUnknown364;
    float m_fUnknown368;
    int m_nUnknown36C;
    short m_nUnknown370;
    short m_nUnknown372;
    short m_nUnknown374;
    short m_nUnknown376;
    unsigned char m_bUnknown378_80 : 1;
    unsigned char m_bUnknown378_40 : 1;
    unsigned char m_bUnknown378_20 : 1;
    unsigned char m_bUnknown378_10 : 1;
    unsigned char m_bUnknown378_08 : 1;
    unsigned char m_bUnknown378_04 : 1;
    unsigned char m_bUnknown378_02 : 1;
    unsigned char m_bUnknown378_01 : 1;
    unsigned char m_bUnknown379_80 : 1;
    unsigned char m_bUnknown379_40 : 1;
    unsigned char m_bUnknown379_20 : 1;
    unsigned char m_nPad379_10 : 1;
    unsigned char m_nPad379_08 : 1;
    unsigned char m_nPad379_04 : 1;
    unsigned char m_nPad379_02 : 1;
    unsigned char m_nPad379_01 : 1;
};

#endif // CSTRENGTHSKILLPROFILE_H

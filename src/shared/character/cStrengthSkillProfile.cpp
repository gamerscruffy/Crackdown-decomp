// z:\rtw\depts\prog\libraries\shared\character\cStrengthSkillProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cStrengthSkillProfile.h"
#include "fundamental/Memory.h"

// retail 82B14708: static initialiser registering the class with the RWS class factory (object 82E5286A).
RWS_REGISTERCLASS(cStrengthSkillProfile, 0x380);

extern char Vtbl_8208AA90[]; // retail 8208AA90
extern char Vtbl_8208AB94[]; // retail 8208AB94
extern char Vtbl_8208ABAC[]; // retail 8208ABAC
extern char Vtbl_820A15F4[]; // retail 820A15F4
extern char Vtbl_8208ABC4[]; // retail 8208ABC4
extern void sub_8213BFF8(void* pThis, int bBuilt, int nNewSize); // retail 8213BFF8 (std::string::_Tidy)
struct sRaw_8229ACB8 { char b[0x380]; };
extern void* sub_823988F0(void* pMem, const RWS::CAttributePacket& attr); // retail 823988F0 (cNonGameBase::cNonGameBase(attr))
RWS::CAttributeHandler* cStrengthSkillProfile::MakeNew(const RWS::CAttributePacket& attr) // retail 8229ACB8
{
    char* pMem = (char*)new((eMemType)0x10, "z:\\rtw\\depts\\prog\\libraries\\shared\\character\\cStrengthSkillProfile.h", 0x2e) sRaw_8229ACB8;
    if (pMem)
    {
        sub_823988F0(pMem, attr);
        *(int*)pMem = (int)Vtbl_8208AA90;
        *(int*)(pMem + 0x18) = (int)Vtbl_8208AB94;
        *(int*)(pMem + 0x20) = (int)Vtbl_8208ABAC;
        *(int*)(pMem + 0x34) = (int)Vtbl_820A15F4;
        *(int*)(pMem + 0x40) = (int)Vtbl_8208ABC4;
        sub_8213BFF8(pMem + 0x100, 0, 0);
        *(int*)(pMem + 0x11c) = 0;
        *(short*)(pMem + 0x120) = 0;
        *(short*)(pMem + 0x122) = 0;
        return (RWS::CAttributeHandler*)pMem;
    }
    return 0;
}

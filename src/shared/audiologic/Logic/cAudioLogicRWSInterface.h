// z:\rtw\depts\prog\libraries\shared\audiologic\logic\cAudioLogicRWSInterface.h (part)
#ifndef CAUDIOLOGICRWSINTERFACE_H
#define CAUDIOLOGICRWSINTERFACE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"
#include "fundamental/Vector.h"

// An RWS attribute handler with no members of its own: retail's MakeNew (82264138) allocates 0x18 bytes, the size of
// CAttributeHandler, and stores the vtable 8208824C after the base's zeroing. Vtable slots: dtor 825D4E18 (the base's),
// HandleAttributes 82274FA8, the base's slots 0x08..0x28, RetClassName 822641B0.
class cAudioLogicRWSScriptObjectInterface : public RWS::CAttributeHandler
{
public:
    // retail 82264138 (defined in the header: the allocation names cAudioLogicRWSInterface.h, line 65)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 65) cAudioLogicRWSScriptObjectInterface();
    }

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 82274FA8
    // +0x28: the base's 827B76E8 (returns 0); our CAttributeHandler models ten slots only (see cMovableLight.h).
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const { return "cAudioLogicRWSScriptObjectInterface"; } // +0x2C, retail 822641B0 (no .pdata); CD2's name

    // Script functions (exposure 82264620).
    static void PlaySound(int nA, int nB, float fA, int nC);                // retail 82264328 (script; clears 82D57966, tail-calls 82257E20)
    static void PlayVocal(Fun_Runtime::Vec3 vecPosition, int nVocal);         // retail 82264340 (script "PlayVocal"; PROVISIONAL signature)
    static void TestSound(int nBank, int nCue);                           // retail 822643B0
    static void TestSoundByName(const char* pBankName, const char* pCueName); // retail 82264478
    static void PlaySoundFromPosition(const char* pBankName, const char* pCueName, Fun_Runtime::Vec3 vecPosition); // retail 82264568
};

#endif // CAUDIOLOGICRWSINTERFACE_H

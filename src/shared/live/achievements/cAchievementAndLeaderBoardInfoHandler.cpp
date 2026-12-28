// z:\rtw\depts\prog\libraries\shared\live\achievements\cAchievementAndLeaderBoardInfoHandler.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "physics/vehiclepartnames.h" // header statics: this TU's initialiser run includes them
#include "character/characterconsts.h" // header statics: this TU's initialiser run includes them
#include "core/datadrive.h" // header statics: this TU's initialiser run includes them
#include "cAchievementAndLeaderBoardInfoHandler.h"

// retail 82B26840: static initialiser registering the class with the RWS class factory (object 8308A7E8).
RWS_REGISTERCLASS(cAchievementAndLeaderBoardInfoHandler, 0x18);

#include "rws/attributes.h"
// Retail vtable 820AC998; the class's own virtuals are not decompiled, so one stands in to give it a vtable.
struct sHandler_82442800 : public RWS::CAttributeHandler
{
    virtual void Virtual_08() {}
};
extern void sub_82211A68(void* pMem); // retail 82211A68
RWS::CAttributeHandler* cAchievementAndLeaderBoardInfoHandler::MakeNew(const RWS::CAttributePacket& attr) // retail 82442800
{
    sHandler_82442800* pMem = new((eMemType)0x10, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\achievements\\cAchievementAndLeaderBoardInfoHandler.h", 0x18) sHandler_82442800;
    if (pMem)
    {
        sub_82211A68(pMem);
        return (RWS::CAttributeHandler*)pMem;
    }
    return 0;
}

#include <xtl.h>

// S151 small functions without a modelled class yet: free functions named by retail address.
// retail 82424028
int sub_82424028(void* pUnused, _XOVERLAPPED* pOverlapped)
{
    int nResult = 0;
    if (XGetOverlappedResult(pOverlapped, 0, 0) != ERROR_IO_INCOMPLETE)
        nResult = 1;
    return nResult;
}

const char* cAchievementAndLeaderBoardInfoHandler::RetName() const
{
    return "cAchievementAndLeaderBoardInfoHandler";
}

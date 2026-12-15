// PROVISIONAL file: retail 822C5E30 sits among the character profile code and builds a message named
// "return cAIAnimEventProfile*" (string 8207FD10).
#include "rws/message.h"

// retail 822C5E30 (PROVISIONAL name): broadcasts a "return cAIAnimEventProfile*" message and returns whatever a handler
// stored in its data word. pThis is unused; szName names the message.
int RequestAIAnimEventProfile(void* pThis, const char* szName)
{
    struct sRawId { int a; int b; } raw;
    RWS::CEventId& id = *(RWS::CEventId*)&raw;
    id.pEventId = 0;
    id.m_linked_count = 0;
    id.m_registered_count = 0;
    id.Register(szName, "return cAIAnimEventProfile*");
    RWS::CMsg msg(id, 0);
    msg.nNetCommID = 0; // near miss: retail stores +0x74 before +0x70
    RWS::SendMsg(msg);
    id.~CEventId();
    return (int)msg.pData;
}

// z:\rtw\depts\prog\libraries\shared\rwstudio\game_framework\source\framework\core\resourcemanager\cresourcehandler.h
// (PARTIAL: only the class declaration the resource handlers derive from; cresourcehandler.cpp is not written yet.)
// Burn: RWS::CResourceHandler, 4 bytes (vfptr only). Slot order confirmed by retail's crowd handler vtables
// (82096BC8, 82096BEC, 82096C10): Open, Close, IsHandled, Load, UnLoad, dtor, FixupStreamed_LoadThread,
// FixupStreamed_MainThread, ReleaseStreamed. Base defaults: Open/Close/LoadThread/ReleaseStreamed = retail 82299000
// (shared empty function), FixupStreamed_MainThread = retail 827B6608.
// The constructor (inlined into every handler's static initialiser) appends the handler to a static list
// (retail 827133F8 returns the list, 82552BC0 inserts).
#ifndef RWS_RESOURCEHANDLER_H
#define RWS_RESOURCEHANDLER_H

struct RwStream;

namespace RWS
{

class CResourceHandler
{
public:
    virtual void Open();
    virtual void Close();
    virtual bool IsHandled(const char* pType) = 0;
    virtual void* Load(const char* pName, const char* pType, const char* pFile, RwStream* pStream,
                       unsigned int nSize, unsigned int& nSizeOut) = 0;
    virtual bool UnLoad(const char* pType, void* pResource, unsigned int nSize) = 0;
    virtual ~CResourceHandler();
    virtual void FixupStreamed_LoadThread(void* pResource, unsigned int nSize, const char* pType);
    // CD1 shape: retail 82346AD0 takes the data in r4 and the type in r6 (Burn adds a cStreamingResource* first).
    virtual void* FixupStreamed_MainThread(void* pResource, unsigned int nSize, const char* pType);
    virtual void ReleaseStreamed(void* pResource, const char* pType, unsigned int nSize);
};

} // namespace RWS

#endif // RWS_RESOURCEHANDLER_H

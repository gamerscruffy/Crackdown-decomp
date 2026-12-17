// PROVISIONAL: RWS::CResource (Burn: derives Fun_Runtime::cSafeDeletable, size 0x40). Only the virtual slot the object
// prototype code calls is declared; its meaning is not known (Burn's list around it: RequestLoad, RetPriority, Create,
// IsStreamable, Free).
#ifndef RWS_RESOURCE_H
#define RWS_RESOURCE_H

namespace ResourceManager
{
class cStreamingResourceClient;
}

namespace RWS
{

// PROVISIONAL: the record a resource points to at +0x60; only the name at +0x11C is read (retail 82393C90).
struct sResourceInfoPlaceholder
{
    unsigned char m_Unknown00[0x11C];
    wchar_t m_szName[1]; // +0x11C
    unsigned char m_Unknown120[0x16C - 0x120];
    int m_nUnknown16C;   // +0x16C PROVISIONAL name

    void Release(); // retail 8253D5A0 PROVISIONAL name: called with the render thread stopped
};

class CResource
{
public:
    virtual ~CResource();
    virtual void AssociatePrototype(ResourceManager::cStreamingResourceClient* pClient); // +0x04 Burn's name (its first introduced virtual)
    virtual void Virtual_08();
    virtual int Virtual_0C(); // +0x0C PROVISIONAL name: non-zero once the resource has loaded (retail 82394530)
    virtual void Virtual_10(bool bForce); // +0x10 PROVISIONAL name: asks the resource to load
    virtual void Virtual_14();
    virtual void Virtual_18();
    virtual bool Virtual_1C(); // +0x1C PROVISIONAL name: tested by the prototype code before it keeps the resource

    unsigned char m_Unknown04[0x08];     // +0x04
    const char* m_pName;                 // +0x0C PROVISIONAL name: the resource's name (retail 82394600 derives prototype names from it)
    unsigned char m_Unknown10[0x50];     // +0x10 (the layout up to +0x60 is not known)
    sResourceInfoPlaceholder* m_pInfo;   // +0x60 PROVISIONAL name
};

} // namespace RWS

#endif // RWS_RESOURCE_H

// z:\rtw\depts\prog\libraries\shared\network\cNetRoleObject.h (Burn: Network::cNetRoleObject, size 8 in Burn).
// CD1's is 0x58 bytes (constructor retail 8231BB08, vtable 8208E040; it carries the replication/checksum state
// the netcode updates: a double at +0x38, counters at +0x48/+0x4A, ...). Only the layout is known so far; the
// constructor is declared, not decompiled. Virtual order from Burn's PDB (vtable offsets 0..20) and the
// cNonGameBase vtable 820A15FC.
#ifndef CNETROLEOBJECT_H
#define CNETROLEOBJECT_H

namespace Network
{

enum etNetRole
{
    eNetRole_None = 0 // PROVISIONAL: only the type name is known from Burn
};

class cNetRoleObject
{
public:
    cNetRoleObject(); // retail 8231BB08 (31 callers)
    virtual ~cNetRoleObject();
    virtual void SetNetRole(etNetRole eNetRole);
    virtual void OnEnterNetRoleAuthority(etNetRole ePrevNetRole);
    virtual void OnEnterNetRoleSimulated(etNetRole ePrevNetRole);
    virtual void OnEnterNetRoleDumb(etNetRole ePrevNetRole);
    virtual void OnEnterNetRoleNone(etNetRole ePrevNetRole);

    unsigned char m_Unknown04[0x38 - 0x04]; // +0x04
    double m_Unknown38;                     // +0x38, the double cNonGameBase::ConstructCommon resets (retail 82398D50)
    unsigned char m_Unknown40[0x58 - 0x40]; // +0x40
};

} // namespace Network

#endif // CNETROLEOBJECT_H

// z:\rtw\depts\prog\libraries\shared\network\cNetRoleObject.h (Burn: Network::cNetRoleObject, size 8 in Burn).
// CD1's is 0x58 bytes (constructor retail 8231BB08, vtable 8208E040; it carries the replication/checksum state
// the netcode updates: a double at +0x38, counters at +0x48/+0x4A, ...). Only the layout is known so far; the
// constructor is declared, not decompiled. Virtual order from Burn's PDB (vtable offsets 0..20) and the
// cNonGameBase vtable 820A15FC.
#ifndef CNETROLEOBJECT_H
#define CNETROLEOBJECT_H

#include "network/cChecksumManager.h"
#include "fundamental/cNumbers.h"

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
    virtual void ResetNetTickTime(); // +0x10 PROVISIONAL name: retail 8213AE38 stores a global float as a double at +0x38; cManagerBase::PreTickUpdate calls it before every tick (Burn had OnEnterNetRoleDumb here)
    virtual void OnEnterNetRoleNone(etNetRole ePrevNetRole);

    // PROVISIONAL name. Retail 8231BBD8: clears the replication counters (+0x38/+0x48/+0x4A), runs virtual +0x0C once
    // (optionally with the +0x50 flag forced on), then restores +0x50/+0x51 and clears +0x52/+0x53.
    void Unknown8231BBD8(int nUnused, unsigned char bForceFlag, int nUnused2);

    unsigned char m_Unknown08[0x28 - 0x08]; // +0x08 (the compiler lays the first member at +8 behind the vptr)
    int m_Unknown28;                        // +0x28 constructor stores a running count here (global 82CFF13C)
    unsigned char m_Unknown2C[4];           // +0x2C
    double m_Unknown30;                     // +0x30 PROVISIONAL name, set to 0.0 by InitNetState
    double m_Unknown38;                     // +0x38, the double cNonGameBase::ConstructCommon resets (retail 82398D50)
    int m_Unknown40;                        // +0x40 PROVISIONAL: set to 0 by InitNetState
    int m_Unknown44;                        // +0x44 set to -1
    short m_Unknown48;                      // +0x48
    short m_Unknown4A;                      // +0x4A counter
    unsigned char m_Unknown4C;              // +0x4C cleared by cNonGameBase::Init (absolute +0x8C)
    unsigned char m_Unknown4D;              // +0x4D
    unsigned char m_bNetStateInitialised;   // +0x4E set by InitNetState; cNonGameBase::Init runs it only while clear
    unsigned char m_Unknown4F;              // +0x4F
    unsigned char m_Unknown50;              // +0x50
    unsigned char m_Unknown51;              // +0x51
    unsigned char m_Unknown52;              // +0x52
    unsigned char m_Unknown53;              // +0x53
    unsigned char m_Unknown54;              // +0x54
    unsigned char m_Unknown55[0x58 - 0x55]; // +0x55

    // PROVISIONAL name: the state reset the constructor (retail 8231BB08) and cNonGameBase::Init (82398F38) share;
    // inlined in both. Registers the object with the checksum manager when checksumming is enabled.
    // __forceinline: retail inlines this block into every user (our /Ob2 LTCG build keeps it out of line).
    __forceinline void InitNetState()
    {
        m_Unknown4C = 0;
        m_Unknown4D = 0;
        m_Unknown50 = 0;
        m_Unknown44 = -1;
        m_Unknown38 = Fun_Runtime::g_Numbers.m_f0;
        m_Unknown40 = 0;
        m_Unknown30 = Fun_Runtime::g_Numbers.m_f0;
        if (g_bChecksumsEnabled)
        {
            g_ChecksumManager.RegisterObject(this);
        }
        m_Unknown4F = 0;
        m_Unknown51 = 0;
        m_Unknown52 = 0;
        m_Unknown53 = 0;
        m_Unknown54 = 0;
        m_bNetStateInitialised = 1;
        m_Unknown48 = 0;
        m_Unknown4A = 0;
    }
};

} // namespace Network

#endif // CNETROLEOBJECT_H

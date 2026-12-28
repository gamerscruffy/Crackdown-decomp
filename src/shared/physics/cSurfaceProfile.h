// Surface property records owned by cSurfaceProfile.cpp.
#pragma once

// One 0x1C-byte record per surface id, table at retail 8309C8B0 (PROVISIONAL names).
struct sSurfaceProperties
{
    unsigned char m_bSet;       // +0x00 set by attribute 1
    float m_fUnknown04;         // +0x04
    float m_fUnknown08;         // +0x08
    float m_fUnknown0C;         // +0x0C
    float m_fUnknown10;         // +0x10
    float m_fUnknown14;         // +0x14
    float m_fUnknown18;         // +0x18
};
extern sSurfaceProperties g_aSurfaceProfiles[0x80]; // retail 8309C8B0

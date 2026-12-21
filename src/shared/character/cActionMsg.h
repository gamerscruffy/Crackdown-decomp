#ifndef CACTIONMSG_H
#define CACTIONMSG_H

struct sActionMsg
{
    const void* m_pType;        // +0x00
    unsigned m_n04;             // +0x04
    unsigned char m_b08;        // +0x08
    unsigned char m_b09;        // +0x09
    unsigned char m_bStatus;    // +0x0A (0 on success)
    unsigned char m_b0B;        // +0x0B (low 5 bits kept)
    unsigned m_n0C;             // +0x0C
    unsigned char m_b10;        // +0x10
    unsigned char m_pad[3];
    float m_f14;                // +0x14
};

#endif

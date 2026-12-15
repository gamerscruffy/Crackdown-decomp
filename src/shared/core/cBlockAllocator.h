// Global block allocator at 82D1AEE8 (PROVISIONAL name). Only slot 5 (+0x14) is used so far.
#ifndef CBLOCKALLOCATOR_H
#define CBLOCKALLOCATOR_H

class cBlockAllocator
{
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Free(void* pBlock, unsigned short nId, int nMemType); // slot 5
};

extern cBlockAllocator* g_pBlockAllocator_82D1AEE8; // 82D1AEE8

#endif // CBLOCKALLOCATOR_H

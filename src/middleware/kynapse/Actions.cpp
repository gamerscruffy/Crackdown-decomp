// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Actions.
#include <stddef.h>

extern "C" void* sub_82185520(size_t nSize); // Kynapse's allocator (retail 82185520)

class CActionRotate
{
public:
    CActionRotate()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionRotate* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0xC - 0x5];
};

// retail 82A0D550
CActionRotate* CActionRotate::Create()
{
    return new CActionRotate();
}

class CActionTorsoRotate
{
public:
    CActionTorsoRotate()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionTorsoRotate* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0x10 - 0x5];
};

// retail 82A0D5A8
CActionTorsoRotate* CActionTorsoRotate::Create()
{
    return new CActionTorsoRotate();
}

class CActionSteering
{
public:
    CActionSteering()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionSteering* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0xC - 0x5];
};

// retail 82A0DCA0
CActionSteering* CActionSteering::Create()
{
    return new CActionSteering();
}

class CActionCrouch
{
public:
    CActionCrouch()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionCrouch* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0xC - 0x5];
};

// retail 82A0DE70
CActionCrouch* CActionCrouch::Create()
{
    return new CActionCrouch();
}

class CActionVerticalSpeed
{
public:
    CActionVerticalSpeed()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionVerticalSpeed* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0xC - 0x5];
};

// retail 82A0E300
CActionVerticalSpeed* CActionVerticalSpeed::Create()
{
    return new CActionVerticalSpeed();
}

class CActionHeadRotate
{
public:
    CActionHeadRotate()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionHeadRotate* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0x10 - 0x5];
};

// retail 82A0E3C0
CActionHeadRotate* CActionHeadRotate::Create()
{
    return new CActionHeadRotate();
}

class CActionActivate
{
public:
    CActionActivate()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionActivate* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0xC - 0x5];
};

// retail 82A0E488
CActionActivate* CActionActivate::Create()
{
    return new CActionActivate();
}

class CActionShoot
{
public:
    CActionShoot()
    {
        m_bUnknown04 = false;
        for (int i = 0; i < 6; i++)
            m_fUnknown08[i] = 0.0f;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionShoot* Create();

    bool m_bUnknown04;
    float m_fUnknown08[6];
    unsigned char m_Unknown20[0x24 - 0x20];
};

// retail 82A0DB90
CActionShoot* CActionShoot::Create()
{
    return new CActionShoot();
}

// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Actions.
#include <stddef.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)

class CActionRotate
{
public:
    CActionRotate()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual CActionRotate* Assign(CActionRotate* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionRotate* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0x8 - 0x5];
    float m_fUnknown08;
};

// retail 82A0D550
CActionRotate* CActionRotate::Create()
{
    return new CActionRotate();
}

// retail 82A0D540 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1D800) the Kynapse property lookups use
const void* CActionRotate::GetClassKey()
{
    return (const void*)0x82D1D800;
}

// retail 82A0E348 (shared with CActionVerticalSpeed) (PROVISIONAL name): vtable slot 1, copies the attributes from another object of the same class
CActionRotate* CActionRotate::Assign(CActionRotate* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        m_fUnknown08 = pOther->m_fUnknown08;
        m_bUnknown04 = true;
    }
    return this;
}

class CActionTorsoRotate
{
public:
    CActionTorsoRotate()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual CActionTorsoRotate* Assign(CActionTorsoRotate* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionTorsoRotate* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0x8 - 0x5];
    float m_fUnknown08;
    float m_fUnknown0C;
};

// retail 82A0D5A8
CActionTorsoRotate* CActionTorsoRotate::Create()
{
    return new CActionTorsoRotate();
}

// retail 82A0D598 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1D914) the Kynapse property lookups use
const void* CActionTorsoRotate::GetClassKey()
{
    return (const void*)0x82D1D914;
}

// retail 82A0E408 (shared with CActionHeadRotate) (PROVISIONAL name): vtable slot 1, copies the attributes from another object of the same class
CActionTorsoRotate* CActionTorsoRotate::Assign(CActionTorsoRotate* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        m_fUnknown08 = pOther->m_fUnknown08;
        m_bUnknown04 = true;
        m_fUnknown0C = pOther->m_fUnknown0C;
        m_bUnknown04 = true;
    }
    return this;
}

class CActionSteering
{
public:
    CActionSteering()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual CActionSteering* Assign(CActionSteering* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionSteering* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0x8 - 0x5];
    float m_fUnknown08;
};

// retail 82A0DCA0
CActionSteering* CActionSteering::Create()
{
    return new CActionSteering();
}

// retail 82A0DC90 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1E0A0) the Kynapse property lookups use
const void* CActionSteering::GetClassKey()
{
    return (const void*)0x82D1E0A0;
}

// retail 82A0E348 (shared with CActionVerticalSpeed) (PROVISIONAL name): vtable slot 1, copies the attributes from another object of the same class
CActionSteering* CActionSteering::Assign(CActionSteering* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        m_fUnknown08 = pOther->m_fUnknown08;
        m_bUnknown04 = true;
    }
    return this;
}

class CActionCrouch
{
public:
    CActionCrouch()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual CActionCrouch* Assign(CActionCrouch* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionCrouch* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0x8 - 0x5];
    bool m_bUnknown08;
    unsigned char m_Unknown09[0xC - 0x9];
};

// retail 82A0DE70
CActionCrouch* CActionCrouch::Create()
{
    return new CActionCrouch();
}

// retail 82A0DE60 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1E4F0) the Kynapse property lookups use
const void* CActionCrouch::GetClassKey()
{
    return (const void*)0x82D1E4F0;
}

// retail 82A0DEB8 (PROVISIONAL name): vtable slot 1, copies the attributes from another object of the same class
CActionCrouch* CActionCrouch::Assign(CActionCrouch* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        m_bUnknown08 = pOther->m_bUnknown08;
        m_bUnknown04 = true;
    }
    return this;
}

class CActionVerticalSpeed
{
public:
    CActionVerticalSpeed()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual CActionVerticalSpeed* Assign(CActionVerticalSpeed* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionVerticalSpeed* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0x8 - 0x5];
    float m_fUnknown08;
};

// retail 82A0E300
CActionVerticalSpeed* CActionVerticalSpeed::Create()
{
    return new CActionVerticalSpeed();
}

// retail 82A0E2F0 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1EC7C) the Kynapse property lookups use
const void* CActionVerticalSpeed::GetClassKey()
{
    return (const void*)0x82D1EC7C;
}

// retail 82A0E348 (PROVISIONAL name): vtable slot 1, copies the attributes from another object of the same class
CActionVerticalSpeed* CActionVerticalSpeed::Assign(CActionVerticalSpeed* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        m_fUnknown08 = pOther->m_fUnknown08;
        m_bUnknown04 = true;
    }
    return this;
}

class CActionHeadRotate
{
public:
    CActionHeadRotate()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual CActionHeadRotate* Assign(CActionHeadRotate* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionHeadRotate* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0x8 - 0x5];
    float m_fUnknown08;
    float m_fUnknown0C;
};

// retail 82A0E3C0
CActionHeadRotate* CActionHeadRotate::Create()
{
    return new CActionHeadRotate();
}

// retail 82A0E3B0 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1ED90) the Kynapse property lookups use
const void* CActionHeadRotate::GetClassKey()
{
    return (const void*)0x82D1ED90;
}

// retail 82A0E408 (PROVISIONAL name): vtable slot 1, copies the attributes from another object of the same class
CActionHeadRotate* CActionHeadRotate::Assign(CActionHeadRotate* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        m_fUnknown08 = pOther->m_fUnknown08;
        m_bUnknown04 = true;
        m_fUnknown0C = pOther->m_fUnknown0C;
        m_bUnknown04 = true;
    }
    return this;
}

class CActionActivate
{
public:
    CActionActivate()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual CActionActivate* Assign(CActionActivate* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionActivate* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0x8 - 0x5];
    bool m_bUnknown08;
    unsigned char m_Unknown09[0xC - 0x9];
};

// retail 82A0E488
CActionActivate* CActionActivate::Create()
{
    return new CActionActivate();
}

// retail 82A0E478 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1EEA4) the Kynapse property lookups use
const void* CActionActivate::GetClassKey()
{
    return (const void*)0x82D1EEA4;
}

// retail 82A0DEB8 (shared with CActionCrouch) (PROVISIONAL name): vtable slot 1, copies the attributes from another object of the same class
CActionActivate* CActionActivate::Assign(CActionActivate* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        m_bUnknown08 = pOther->m_bUnknown08;
        m_bUnknown04 = true;
    }
    return this;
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
    virtual CActionShoot* Assign(CActionShoot* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CActionShoot* Create();

    bool m_bUnknown04;
    float m_fUnknown08[6];
    bool m_bUnknown20;
    unsigned char m_Unknown21[0x24 - 0x21];
};

// retail 82A0DB90
CActionShoot* CActionShoot::Create()
{
    return new CActionShoot();
}

// retail 82A0DB80 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1DF8C) the Kynapse property lookups use
const void* CActionShoot::GetClassKey()
{
    return (const void*)0x82D1DF8C;
}

// retail 82A0DBF8 (PROVISIONAL name): vtable slot 1, copies the attributes from another object of the same class
CActionShoot* CActionShoot::Assign(CActionShoot* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        for (int i = 0; i < 3; i++)
            m_fUnknown08[i] = pOther->m_fUnknown08[i];
        m_bUnknown04 = true;
        m_bUnknown20 = pOther->m_bUnknown20;
        for (int i = 3; i < 6; i++)
            m_fUnknown08[i] = pOther->m_fUnknown08[i];
    }
    return this;
}

// retail 82A0D5F0 (PROVISIONAL name): returns the class key (retail 82D1DA28) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CActionSpeed_GetClassKey_82A0D5F0()
{
    return (const void*)0x82D1DA28;
}

// retail 82A0DE08 (PROVISIONAL name): returns the class key (retail 82D1E3DC) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CActionJump_GetClassKey_82A0DE08()
{
    return (const void*)0x82D1E3DC;
}

// retail 82A0DF20 (PROVISIONAL name): returns the class key (retail 82D1E604) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CActionAcceleration_GetClassKey_82A0DF20()
{
    return (const void*)0x82D1E604;
}

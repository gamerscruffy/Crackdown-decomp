// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Entity attributes.
#include <stddef.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)

class CEntityCanFly
{
public:
    CEntityCanFly()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityCanFly* Create();

    bool m_bUnknown04;
    unsigned char m_Unknown05[0x8 - 0x5];
};

// retail 82A0DF88
CEntityCanFly* CEntityCanFly::Create()
{
    return new CEntityCanFly();
}

// retail 82A0DF78 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1E718) the Kynapse property lookups use
const void* CEntityCanFly::GetClassKey()
{
    return (const void*)0x82D1E718;
}

class CEntityTorsoOrientation
{
public:
    CEntityTorsoOrientation()
    {
        m_fX = 0.0f;
        m_fY = 0.0f;
        m_fZ = 0.0f;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual CEntityTorsoOrientation* Assign(CEntityTorsoOrientation* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityTorsoOrientation* Create();

    float m_fX;
    float m_fY;
    float m_fZ;
};

// retail 82A0D758
CEntityTorsoOrientation* CEntityTorsoOrientation::Create()
{
    return new CEntityTorsoOrientation();
}

// retail 82A0D748 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1DD64) the Kynapse property lookups use
const void* CEntityTorsoOrientation::GetClassKey()
{
    return (const void*)0x82D1DD64;
}

// retail 82A0D7B0 (PROVISIONAL name): vtable slot 1, copies the attributes from another object of the same class
CEntityTorsoOrientation* CEntityTorsoOrientation::Assign(CEntityTorsoOrientation* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        m_fX = pOther->m_fX;
        m_fY = pOther->m_fY;
        m_fZ = pOther->m_fZ;
    }
    return this;
}

class CEntityEyePosition
{
public:
    CEntityEyePosition()
    {
        m_fX = 0.0f;
        m_fY = 0.0f;
        m_fZ = 0.0f;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual CEntityEyePosition* Assign(CEntityEyePosition* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityEyePosition* Create();

    float m_fX;
    float m_fY;
    float m_fZ;
};

// retail 82A0DB28
CEntityEyePosition* CEntityEyePosition::Create()
{
    return new CEntityEyePosition();
}

// retail 82A0DB18 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1DE78) the Kynapse property lookups use
const void* CEntityEyePosition::GetClassKey()
{
    return (const void*)0x82D1DE78;
}

// retail 82A0D7B0 (shared with CEntityTorsoOrientation) (PROVISIONAL name): vtable slot 1, copies the attributes from another object of the same class
CEntityEyePosition* CEntityEyePosition::Assign(CEntityEyePosition* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        m_fX = pOther->m_fX;
        m_fY = pOther->m_fY;
        m_fZ = pOther->m_fZ;
    }
    return this;
}

class CEntityGunPosition
{
public:
    CEntityGunPosition()
    {
        m_fX = 0.0f;
        m_fY = 0.0f;
        m_fZ = 0.0f;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual CEntityGunPosition* Assign(CEntityGunPosition* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityGunPosition* Create();

    float m_fX;
    float m_fY;
    float m_fZ;
};

// retail 82A0DCF8
CEntityGunPosition* CEntityGunPosition::Create()
{
    return new CEntityGunPosition();
}

// retail 82A0DCE8 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1E1B4) the Kynapse property lookups use
const void* CEntityGunPosition::GetClassKey()
{
    return (const void*)0x82D1E1B4;
}

// retail 82A0D7B0 (shared with CEntityTorsoOrientation) (PROVISIONAL name): vtable slot 1, copies the attributes from another object of the same class
CEntityGunPosition* CEntityGunPosition::Assign(CEntityGunPosition* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        m_fX = pOther->m_fX;
        m_fY = pOther->m_fY;
        m_fZ = pOther->m_fZ;
    }
    return this;
}

class CEntityKneePosition
{
public:
    CEntityKneePosition()
    {
        m_fX = 0.0f;
        m_fY = 0.0f;
        m_fZ = 0.0f;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual CEntityKneePosition* Assign(CEntityKneePosition* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityKneePosition* Create();

    float m_fX;
    float m_fY;
    float m_fZ;
};

// retail 82A0E170
CEntityKneePosition* CEntityKneePosition::Create()
{
    return new CEntityKneePosition();
}

// retail 82A0E160 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1E940) the Kynapse property lookups use
const void* CEntityKneePosition::GetClassKey()
{
    return (const void*)0x82D1E940;
}

// retail 82A0D7B0 (shared with CEntityTorsoOrientation) (PROVISIONAL name): vtable slot 1, copies the attributes from another object of the same class
CEntityKneePosition* CEntityKneePosition::Assign(CEntityKneePosition* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        m_fX = pOther->m_fX;
        m_fY = pOther->m_fY;
        m_fZ = pOther->m_fZ;
    }
    return this;
}

class CEntityHeadDirection
{
public:
    CEntityHeadDirection()
    {
        m_fX = 0.0f;
        m_fY = 0.0f;
        m_fZ = 0.0f;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual CEntityHeadDirection* Assign(CEntityHeadDirection* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityHeadDirection* Create();

    float m_fX;
    float m_fY;
    float m_fZ;
};

// retail 82A0E298
CEntityHeadDirection* CEntityHeadDirection::Create()
{
    return new CEntityHeadDirection();
}

// retail 82A0E288 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1EB68) the Kynapse property lookups use
const void* CEntityHeadDirection::GetClassKey()
{
    return (const void*)0x82D1EB68;
}

// retail 82A0D7B0 (shared with CEntityTorsoOrientation) (PROVISIONAL name): vtable slot 1, copies the attributes from another object of the same class
CEntityHeadDirection* CEntityHeadDirection::Assign(CEntityHeadDirection* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        m_fX = pOther->m_fX;
        m_fY = pOther->m_fY;
        m_fZ = pOther->m_fZ;
    }
    return this;
}

// retail 82D1FF2C: points at the current entity settings; +0x0C scales the size attributes.
extern char* g_pUnknown82D1FF2C;

class CEntityMaxSpeed
{
public:
    CEntityMaxSpeed()
    {
        m_fValue = (g_pUnknown82D1FF2C ? *reinterpret_cast<float*>(g_pUnknown82D1FF2C + 0xC) : 0.0f) * 0.5f;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityMaxSpeed* Create();

    float m_fValue;
};

// retail 82A0D3F0
CEntityMaxSpeed* CEntityMaxSpeed::Create()
{
    return new CEntityMaxSpeed();
}

// retail 82A0D3E0 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1D5D8) the Kynapse property lookups use
const void* CEntityMaxSpeed::GetClassKey()
{
    return (const void*)0x82D1D5D8;
}

class CEntityWidth
{
public:
    CEntityWidth()
    {
        m_fValue = (g_pUnknown82D1FF2C ? *reinterpret_cast<float*>(g_pUnknown82D1FF2C + 0xC) : 0.0f) * 0.7f;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityWidth* Create();

    float m_fValue;
};

// retail 82A0D4D0
CEntityWidth* CEntityWidth::Create()
{
    return new CEntityWidth();
}

// retail 82A0D4C0 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1D6EC) the Kynapse property lookups use
const void* CEntityWidth::GetClassKey()
{
    return (const void*)0x82D1D6EC;
}

class CEntityHeight
{
public:
    CEntityHeight()
    {
        m_fValue = (g_pUnknown82D1FF2C ? *reinterpret_cast<float*>(g_pUnknown82D1FF2C + 0xC) : 0.0f) * 1.8f;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityHeight* Create();

    float m_fValue;
};

// retail 82A0D658
CEntityHeight* CEntityHeight::Create()
{
    return new CEntityHeight();
}

// retail 82A0D648 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1DB3C) the Kynapse property lookups use
const void* CEntityHeight::GetClassKey()
{
    return (const void*)0x82D1DB3C;
}

class CEntityLength
{
public:
    CEntityLength()
    {
        m_fValue = (g_pUnknown82D1FF2C ? *reinterpret_cast<float*>(g_pUnknown82D1FF2C + 0xC) : 0.0f) * 0.7f;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityLength* Create();

    float m_fValue;
};

// retail 82A0D6D8
CEntityLength* CEntityLength::Create()
{
    return new CEntityLength();
}

// retail 82A0D6C8 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D1DC50) the Kynapse property lookups use
const void* CEntityLength::GetClassKey()
{
    return (const void*)0x82D1DC50;
}

// retail 82A0DD50 (PROVISIONAL name): returns the class key (retail 82D1E2C8) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CEntityTeamSide_GetClassKey_82A0DD50()
{
    return (const void*)0x82D1E2C8;
}

// retail 82A0E080 (PROVISIONAL name): returns the class key (retail 82D1E82C) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CEntityVisualAcuteness_GetClassKey_82A0E080()
{
    return (const void*)0x82D1E82C;
}

// retail 82A0E1C8 (PROVISIONAL name): returns the class key (retail 82D1EA54) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CEntityHearingAcuteness_GetClassKey_82A0E1C8()
{
    return (const void*)0x82D1EA54;
}

// PROVISIONAL member names
class CEntityTeamSide
{
public:
    virtual void Unknown00(); // slot 0, not identified
    virtual CEntityTeamSide* Assign(CEntityTeamSide* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2

    int   m_nSide;
};

// PROVISIONAL member names
class CEntityVisualAcuteness
{
public:
    virtual void Unknown00(); // slot 0, not identified
    virtual CEntityVisualAcuteness* Assign(CEntityVisualAcuteness* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2

    float m_fRange;
    float m_fAngle;
};

// PROVISIONAL member names
class CEntityHearingAcuteness
{
public:
    virtual void Unknown00(); // slot 0, not identified
    virtual CEntityHearingAcuteness* Assign(CEntityHearingAcuteness* pOther); // slot 1
    virtual const void* GetClassKey(); // slot 2

    float m_fRange;
};

// retail 82A0DDA8 (PROVISIONAL name)
CEntityTeamSide* CEntityTeamSide::Assign(CEntityTeamSide* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
        m_nSide = pOther->m_nSide;
    return this;
}

// retail 82A0E0C8 (PROVISIONAL name): copies, clamping the range to 0 and the angle to [0, 360.0]
CEntityVisualAcuteness* CEntityVisualAcuteness::Assign(CEntityVisualAcuteness* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        float fRange = pOther->m_fRange;
        if (fRange < 0.0f)
            fRange = 0.0f;
        m_fRange = fRange;
        float fAngle = pOther->m_fAngle;
        if (fAngle < 0.0f || fAngle > 360.0f)
            m_fAngle = 360.0f;
        else
            m_fAngle = fAngle;
    }
    return this;
}

// retail 82A0E218 (PROVISIONAL name)
CEntityHearingAcuteness* CEntityHearingAcuteness::Assign(CEntityHearingAcuteness* pOther)
{
    if (pOther->GetClassKey() == GetClassKey())
    {
        float fRange = pOther->m_fRange;
        if (fRange < 0.0f)
            fRange = 0.0f;
        m_fRange = fRange;
    }
    return this;
}

extern "C" void (*g_pKynapseFree)(void* p); // retail 82BA2BFC

// retail 82A3F120 (vtable 82053728 slot 0; identical-body fold shared by many Kynapse classes): CEntityMaxSpeed deleting destructor.
void* CEntityMaxSpeed_DeletingDtor(void* pThis, unsigned nFlags)
{
    *(unsigned*)pThis = 0x8207CAEC;
    if (nFlags & 1)
        g_pKynapseFree(pThis);
    return pThis;
}

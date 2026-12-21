// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Entity attributes.
#include <stddef.h>

extern "C" void* sub_82185520(size_t nSize); // Kynapse's allocator (retail 82185520)

class CEntityCanFly
{
public:
    CEntityCanFly()
    {
        m_bUnknown04 = false;
    }
    virtual void Unknown00(); // slot 0, not identified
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
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityMaxSpeed* Create();

    float m_fValue;
};

// retail 82A0D3F0
CEntityMaxSpeed* CEntityMaxSpeed::Create()
{
    return new CEntityMaxSpeed();
}

class CEntityWidth
{
public:
    CEntityWidth()
    {
        m_fValue = (g_pUnknown82D1FF2C ? *reinterpret_cast<float*>(g_pUnknown82D1FF2C + 0xC) : 0.0f) * 0.7f;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityWidth* Create();

    float m_fValue;
};

// retail 82A0D4D0
CEntityWidth* CEntityWidth::Create()
{
    return new CEntityWidth();
}

class CEntityHeight
{
public:
    CEntityHeight()
    {
        m_fValue = (g_pUnknown82D1FF2C ? *reinterpret_cast<float*>(g_pUnknown82D1FF2C + 0xC) : 0.0f) * 1.8f;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityHeight* Create();

    float m_fValue;
};

// retail 82A0D658
CEntityHeight* CEntityHeight::Create()
{
    return new CEntityHeight();
}

class CEntityLength
{
public:
    CEntityLength()
    {
        m_fValue = (g_pUnknown82D1FF2C ? *reinterpret_cast<float*>(g_pUnknown82D1FF2C + 0xC) : 0.0f) * 0.7f;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CEntityLength* Create();

    float m_fValue;
};

// retail 82A0D6D8
CEntityLength* CEntityLength::Create()
{
    return new CEntityLength();
}

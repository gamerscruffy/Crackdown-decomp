// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\cparticleeffectdatastream.h (Burn's file name)
// VFX::cParticleEffectDataStream: a read cursor over a loaded .pfx. Layout and inline methods from Burn's PDB; Skip
// and Align are const there, so the cursor is mutable.
#ifndef VFX_CPARTICLEEFFECTDATASTREAM_H
#define VFX_CPARTICLEEFFECTDATASTREAM_H

namespace VFX
{

class cParticleEffectDataStream
{
public:
    cParticleEffectDataStream(void* data) : m_pData(static_cast<unsigned char*>(data)) {}

    const unsigned char* GetPtr() const { return m_pData; }
    unsigned char* GetPtr() { return m_pData; }
    void Skip(const unsigned int bytes) const { m_pData += bytes; }
    void Align(const unsigned int alignment) const
    {
        m_pData = reinterpret_cast<unsigned char*>((reinterpret_cast<unsigned int>(m_pData) + alignment - 1) &
                                                   ~(alignment - 1));
    }

    // Points *ptr at the next num T in the stream, aligned for T, and moves past them.
    template <typename T> void GetPtr(const T** ptr, const unsigned int num) const
    {
        Align(__alignof(T));
        *ptr = reinterpret_cast<const T*>(m_pData);
        Skip(sizeof(T) * num);
    }
    template <typename T> void GetPtr(T** ptr, const unsigned int num)
    {
        Align(__alignof(T));
        *ptr = reinterpret_cast<T*>(m_pData);
        Skip(sizeof(T) * num);
    }

private:
    mutable unsigned char* m_pData; // +0x0
};

} // namespace VFX

#endif // VFX_CPARTICLEEFFECTDATASTREAM_H

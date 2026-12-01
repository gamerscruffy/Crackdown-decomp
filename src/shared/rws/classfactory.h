// PROVISIONAL: RenderWare Studio's class factory registration as Crackdown uses it. Names from Burn's PDB
// (RWS::CClassFactory::CRegistrar, size 1); CD1's constructor takes the class name instead of Burn's ID.
#ifndef RWS_CLASSFACTORY_H
#define RWS_CLASSFACTORY_H

namespace RWS
{

class CAttributePacket;
class CAttributeHandler;

class CClassFactory
{
public:
    typedef CAttributeHandler* (*MakeNewFn)(const CAttributePacket& attr);

    // Each registered class has one static instance; its constructor adds the class to the factory's map.
    class CRegistrar
    {
    public:
        CRegistrar(const char* pName, MakeNewFn pMakeNew, unsigned int size, bool bUnknown); // retail 82711348
        ~CRegistrar();                                                                       // retail 827113B0
    };
};

} // namespace RWS

// PROVISIONAL macro (RWS registers classes through a macro; exact name/arguments unknown in CD1).
#define RWS_REGISTERCLASS(cls, size) \
    static RWS::CClassFactory::CRegistrar cls##__Registrar(#cls, cls::MakeNew, size, false)

// Same, for classes registered with another factory (the game types register GOM prototype factories,
// which return GOM::cObjectPrototype*; the cast stands in for however the original declared them).
#define RWS_REGISTERCLASS_FN(cls, fn, size) \
    static RWS::CClassFactory::CRegistrar cls##__Registrar(#cls, (RWS::CClassFactory::MakeNewFn)fn, size, false)

#endif // RWS_CLASSFACTORY_H

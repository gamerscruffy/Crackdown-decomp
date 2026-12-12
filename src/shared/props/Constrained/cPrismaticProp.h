#pragma once
#include "rws/attributes.h"

// PROVISIONAL name: the cPrismaticProp prototype (members at 0x2B0.. only partly known; base cProp prototype unmodelled).
class cPrismaticPropPrototype
{
public:
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 82525248
};

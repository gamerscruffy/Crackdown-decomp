// z:\rtw\depts\prog\libraries\shared\vehiclecontroller\cRouteData.h (PROVISIONAL stand-in: layout not modelled yet)
#ifndef CROUTEDATA_H
#define CROUTEDATA_H

#include "fundamental/Vector.h"

namespace VehicleController
{

class cRouteData
{
public:
    Fun_Runtime::Vec3 RetPoint(int nIndex) const;                    // retail 82598EE8 (PROVISIONAL name)
    float RetSlope(int nIndex) const;                                // retail 82599218 (PROVISIONAL name)
    float RetLateralSlope(int nIndex) const;                         // retail 825992A8 (PROVISIONAL name)
    void RetTurnTerms(int nIndex, float* pfOutA, float* pfOutB) const; // retail 82599370 (PROVISIONAL name)
    void DebugFormatPointIndices() const;                            // retail 825994D8 (PROVISIONAL name)
    Fun_Runtime::Vec3 RetInterpolatedPoint(float fT, int nIndex) const; // retail 82598F58 (PROVISIONAL name)
    Fun_Runtime::Vec3 RetDirection(int nIndex, int nOffset) const;   // retail 82599120 (PROVISIONAL name)

    int RetNearestPoint(const Fun_Runtime::Vec3& vPos, int nHint) const; // retail 82599010 (PROVISIONAL name)

    Fun_Runtime::Vec3 m_aPoints[0x60]; // +0x000 PROVISIONAL name
    unsigned short m_nNumPoints;       // +0x600 PROVISIONAL name
};

} // namespace VehicleController

#endif

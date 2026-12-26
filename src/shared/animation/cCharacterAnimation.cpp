// z:\rtw\depts\prog\libraries\shared\animation\cCharacterAnimation.cpp (path from the retail assert string referenced by 82219370; part)
#include "animation/cAnimActions.h"

extern float g_f82070428;           // retail 82070428
extern float g_Table_82BADF4C[];    // retail 82BADF4C: {0,1,2,100} ints then floats 0,1,2,100
// retail 8221B9C8 PROVISIONAL: picks which of the four ids best matches the angle (returned, degrees) to the target; writes ids to the two out ints.
extern float sub_8221B9C8(float fArg, cCharacterAnimation* pAnim, int nUnknownA, int* pOutA, int nId0, int nId1, int nId2, int nId3, int* pOutB);

// retail 8221AF20 PROVISIONAL name: plays whichever of the four stance ids 0x57A..0x57D is already active, else picks one by
// the angle to the target (use the second out id when the angle is within 45 or beyond 135 degrees), then scales its rate by fRate.
void cCharacterAnimation::Play4IdsScaled(int nUnknownA, void* pTarget, float fRate, int nIdA, int nIdB, int nIdC, int nIdD,
                                         unsigned char nVariant)
{
    int nId;
    if (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x158) == 0x57A ||
        *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x208) == 0x57A ||
        *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x2B8) == 0x57A ||
        *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x368) == 0x57A)
    {
        nId = 0x57A;
    }
    else if (Query8221ADC8(0x57B))
    {
        nId = 0x57B;
    }
    else if (Query8221ADC8(0x57C))
    {
        nId = 0x57C;
    }
    else if (Query8221ADC8(0x57D))
    {
        nId = 0x57D;
    }
    else
    {
        int nOutB = 0;
        nId = 0;
        float fAngle = sub_8221B9C8(g_f82070428, this, nUnknownA, &nId, 0x57A, 0x57B, 0x57C, 0x57D, &nOutB);
        if (fAngle > 180.0f)
        {
            fAngle = 360.0f - fAngle;
        }
        if (fAngle <= 45.0f || fAngle >= 135.0f)
        {
            nId = nOutB;
        }
    }
    Play(nId, nVariant, pTarget, 0, 0, g_Table_82BADF4C[4], false, true);
    Apply8221AE18(nId, fRate);
}

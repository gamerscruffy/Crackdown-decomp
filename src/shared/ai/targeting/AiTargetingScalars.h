// z:\rtw\depts\prog\libraries\shared\ai\targeting\AiTargetingScalars.h (part)
// cAITargetingScalarsManager (class ID 1016, size 0x2C): script-set targeting scalars, one set per target type.
// cScriptHost at +0x00 (vtables 82082100 / 82082118), std::vector of 0x19C-byte sets at +0x1C. Script method
// names from the exposure 821F3610 ("RetInstance", "SetTargetScalarsSize", "SetTargetScalars", "SetConstraints").
// Struct and member names are PROVISIONAL.
#ifndef AITARGETINGSCALARS_H
#define AITARGETINGSCALARS_H

#include "script/cScriptHost.h"
#include "fundamental/Memory.h"
#include <vector>

// retail 82BA9090: float global defined in cDebugConsoleCommands3.cpp (-1.0f there); default of the last four scalars.
extern float g_fMinusOne;

// One target type's scalars (0x2C bytes; passed by value to SetTargetScalars). Struct name PROVISIONAL; member
// names are the Lua table keys read by ExposeGetAITargetingScalars 82561268 (element 0 of the status array has no
// key there).
struct sAITargetingScalars
{
    // Inlined (821F3890, 821F4B58, 82561268): seven -1.0f, then four copies of g_fMinusOne.
    sAITargetingScalars()
    {
        nEnemyDistanceScalar = g_fMinusOne;
        nTeamDamageScalar = g_fMinusOne;
        nEnemyVisibleScalar = g_fMinusOne;
        nEnemyPoints = g_fMinusOne;
        for (int i = 0; i < 7; ++i)
            afStatusScalar[i] = -1.0f;
    }

    // +0x00: [1] nFriendlyFireStatusScalar, [2] nSuspiciousStatusScalar, [3] nAlertStatusScalar,
    // [4] nActiveStatusScalar, [5] nLostStatusScalar, [6] nDeadStatusScalar.
    float afStatusScalar[7];
    float nEnemyDistanceScalar; // +0x1C
    float nTeamDamageScalar;    // +0x20
    float nEnemyVisibleScalar;  // +0x24
    float nEnemyPoints;         // +0x28
};

struct lua_State;

// retail 82561268 (ExposeHelper.cpp). PROVISIONAL name: reads the scalars table at idx; Tag is the unused type tag.
sAITargetingScalars* ExposeGetAITargetingScalars(sAITargetingScalars* pOut, sAITargetingScalars Tag, lua_State* L,
                                                 int idx);

// One set of scalars (0x19C bytes): nine scalars and four constraint floats. PROVISIONAL name.
struct sAITargetingScalarSet
{
    sAITargetingScalars m_aScalars[9]; // +0x000
    float m_afConstraints[4];          // +0x18C (SetConstraints; not initialised by the constructor)
};

// retail 821F39E8 (no .pdata; follows SetConstraints, not decompiled). PROVISIONAL name: scores one enemy against
// rSet.m_aScalars[nScalars]. 0 when bDead; distance factor 1 - |vEnemy - vTeam| / m_afConstraints[1] (0 past it),
// damage factor min(fDamage / m_afConstraints[2], 1); the weighted sum plus nEnemyPoints is scaled by
// afStatusScalar[nStatus], fading over fLostTime / m_afConstraints[3] when nStatus is 5 (lost).
float RetTargetPriority(unsigned int nScalars, bool bDead, unsigned int nStatus, const Fun_Runtime::Vec3& vEnemy,
                        float fDamage, bool bVisible, float fLostTime, const Fun_Runtime::Vec3& vTeam,
                        const sAITargetingScalarSet* pSet);

class cScriptTypeRegistration;
class cAITargetingScalarsManager : public cScriptHost
{
public:
    virtual ~cAITargetingScalarsManager(); // retail 821F3490 (deleting 821F35A8)

    // retail 821F37E8. Builds the class descriptor on first use: class ID 1016, size 0x2C.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821F3518 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821F3528 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 821F3598 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BADA04 PROVISIONAL name. Declared only.

    static cAITargetingScalarsManager* RetInstance(); // retail 821F37D8 (no .pdata)

    void SetTargetScalarsSize(unsigned int nSize);                                          // retail 821F3890
    void SetTargetScalars(unsigned int nSet, unsigned int nScalar, sAITargetingScalars Scalars); // retail 821F3960
    void SetConstraints(unsigned int nSet, float f0, float f1, float f2, float f3);         // retail 821F39B0 (no .pdata)

    // Elements come from eMem_AI (retail allocator 821F3F28: n * 0x19C bytes).
    typedef std::vector<sAITargetingScalarSet, Fun_Runtime::cAllocator<sAITargetingScalarSet, eMem_AI> >
        cSetVector;

    cSetVector m_Sets; // +0x1C (begin pointer at +0x20)

    static cAITargetingScalarsManager* ms_pInstance; // retail 82DE23B4, PROVISIONAL name
};

#endif // AITARGETINGSCALARS_H

// Instantiations of the Kynapse class registrar (see ClassRegistrar.h). Mapped to retail in tools/objdiff_map.txt.
#include "ClassRegistrar.h"

unsigned int g_nDefaultNamedMask;
static unsigned int s_nNextNamedMask = 1;

__declspec(noinline) unsigned int AllocNamedMask() // retail 82A1A1D0
{
    if (s_nNextNamedMask & 0x80000000)
        return 0;
    return s_nNextNamedMask <<= 1;
}

// Kinds in retail address order of their list getters (0x82A0F9D8, 0x82A11C18, ...).
struct sGraphWrapperKind;
struct sCharacterControlKind;
struct sCharacterActionKind;
struct sServiceKind;
struct sFilterKind;
struct sVisibilityKind;
struct sEntityAttributeKind;
struct sEntityKind;
struct sBrainKind;
struct sTeamKind;
struct sPathFinderKind;
struct sAgentKind;
struct sConstraintKind;
struct sAttachedObjectKind;
struct sTraversalKind;
struct sTaskDataKind;
struct sHeuristicKind;
struct sDynamicAvoidanceKind;

template class CClassRegistrar<sGraphWrapperKind>;
template class CClassRegistrar<sCharacterControlKind>;
template class CClassRegistrar<sCharacterActionKind>;
template class CClassRegistrar<sServiceKind>;
template class CClassRegistrar<sFilterKind>;
template class CClassRegistrar<sVisibilityKind>;
template class CClassRegistrar<sEntityAttributeKind>;
template class CClassRegistrar<sEntityKind>;
template class CClassRegistrar<sBrainKind>;
template class CClassRegistrar<sTeamKind>;
template class CClassRegistrar<sPathFinderKind>;
template class CClassRegistrar<sAgentKind>;
template class CClassRegistrar<sConstraintKind>;
template class CClassRegistrar<sAttachedObjectKind>;
template class CClassRegistrar<sTraversalKind>;
template class CClassRegistrar<sTaskDataKind>;
template class CClassRegistrar<sHeuristicKind>;
template class CClassRegistrar<sDynamicAvoidanceKind>;

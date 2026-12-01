// Havok reflection data for hkMotion (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkReferencedObjectClass;
// The tables are defined here (retail addresses the members relative to the enums: same TU).
static const hkInternalClassEnumItem hkMotionMotionTypeEnumItems[] = // retail 8204D5F8
{
    {0, "MOTION_INVALID"},
    {1, "MOTION_DYNAMIC"},
    {2, "MOTION_SPHERE_INERTIA"},
    {3, "MOTION_STABILIZED_SPHERE_INERTIA"},
    {4, "MOTION_BOX_INERTIA"},
    {5, "MOTION_STABILIZED_BOX_INERTIA"},
    {6, "MOTION_KEYFRAMED"},
    {7, "MOTION_FIXED"},
    {8, "MOTION_MAX_ID"},
};
static const hkInternalClassEnum hkMotionEnums[] = // retail 8204D640
{
    {"MotionType", hkMotionMotionTypeEnumItems, 9},
};
static const hkInternalClassMember hkMotionClass_Members[] = // retail 8204D64C
{
    {"solverData", HK_NULL, HK_NULL, 7, 0, 0, 0, 8},
};
extern const hkClass hkMotionClass;
// retail object 82D1BDEC, dynamic initialiser 82B4C070
const hkClass hkMotionClass(
    "hkMotion",
    &hkReferencedObjectClass, // parent
    0xc, // sizeof(hkMotion)
    HK_NULL,
    0, // interfaces
    reinterpret_cast<const hkClassEnum*>(hkMotionEnums),
    HK_COUNT_OF(hkMotionEnums), // enums
    reinterpret_cast<const hkClassMember*>(hkMotionClass_Members),
    HK_COUNT_OF(hkMotionClass_Members), // members
    HK_NULL // defaults
    );

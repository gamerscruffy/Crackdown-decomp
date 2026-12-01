// Havok reflection data for hkxMaterial (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

// The tables are defined here (retail addresses the members relative to the enums: same TU).
extern const hkClass hkxMaterialTextureStageClass;
extern const hkClass hkxMaterialClass;
static const hkInternalClassEnumItem hkxMaterialTextureTypeEnumItems[] = // retail 82051978
{
    {0, "TEX_UNKNOWN"},
    {1, "TEX_DIFFUSE"},
    {2, "TEX_REFLECTION"},
    {3, "TEX_BUMP"},
    {4, "TEX_NORMAL"},
    {5, "TEX_DISPLACEMENT"},
};
static const hkInternalClassEnum hkxMaterialEnums[] = // retail 820519A8
{
    {"TextureType", hkxMaterialTextureTypeEnumItems, 6},
};
static const hkInternalClassMember hkxMaterialTextureStageClass_Members[] = // retail 820519B4
{
    {"texture", HK_NULL, HK_NULL, 28, 0, 0, 0, 0},
    {"usageHint", HK_NULL, HK_NULL, 7, 0, 0, 0, 8},
};
// retail object 82D1C8F8, dynamic initialiser 82B4E8D8
const hkClass hkxMaterialTextureStageClass(
    "TextureStage",
    HK_NULL, // parent
    0xc, // sizeof(TextureStage)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkxMaterialTextureStageClass_Members),
    HK_COUNT_OF(hkxMaterialTextureStageClass_Members), // members
    HK_NULL // defaults
    );

static const hkInternalClassMember hkxMaterialClass_Members[] = // retail 820519E0
{
    {"name", HK_NULL, HK_NULL, 20, 2, 0, 0, 0},
    {"stages", &hkxMaterialTextureStageClass, HK_NULL, 26, 25, 0, 0, 4},
    {"diffuseColor", HK_NULL, HK_NULL, 12, 0, 0, 0, 0x10},
    {"ambientColor", HK_NULL, HK_NULL, 12, 0, 0, 0, 0x20},
    {"specularColor", HK_NULL, HK_NULL, 12, 0, 0, 0, 0x30},
    {"emissiveColor", HK_NULL, HK_NULL, 12, 0, 0, 0, 0x40},
    {"subMaterials", &hkxMaterialClass, HK_NULL, 26, 20, 0, 0, 0x50},
};
// retail object 82D1C91C, dynamic initialiser 82B4E938
const hkClass hkxMaterialClass(
    "hkxMaterial",
    HK_NULL, // parent
    0x60, // sizeof(hkxMaterial)
    HK_NULL,
    0, // interfaces
    reinterpret_cast<const hkClassEnum*>(hkxMaterialEnums),
    HK_COUNT_OF(hkxMaterialEnums), // enums
    reinterpret_cast<const hkClassMember*>(hkxMaterialClass_Members),
    HK_COUNT_OF(hkxMaterialClass_Members), // members
    HK_NULL // defaults
    );

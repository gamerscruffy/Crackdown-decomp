// Havok 4.x reflection (statically linked Havok SDK). Layout from retail: the constructor at 82953CE8
// (a leaf, so no .pdata row) stores its arguments into a 0x24-byte object in this order; the
// implementedInterfaces pointer is accepted but not stored.
#ifndef HKBASE_CLASS_HKCLASS_H
#define HKBASE_CLASS_HKCLASS_H

#define HK_NULL 0
#define HK_COUNT_OF(x) (sizeof(x) / sizeof(x[0]))

class hkClass;
class hkClassEnum;
class hkClassMember;

// Generated tables use these plain-data mirrors of hkClassMember / hkClassEnum (0x14 / 0xc bytes).
// hkClassMember::Type values seen in retail tables: 7 INT32, 12 VECTOR4, 20 POINTER, 25 STRUCT,
// 26 SIMPLEARRAY, 28 VARIANT (Havok 4.x numbering).
struct hkInternalClassEnumItem
{
    int m_value;
    const char* m_name;
};

struct hkInternalClassMember
{
    const char* m_name;
    const hkClass* m_class;
    const hkClassEnum* m_enum;
    unsigned char m_type;
    unsigned char m_subtype;
    short m_cArraySize;
    unsigned short m_flags;
    unsigned short m_offset;
};

struct hkInternalClassEnum
{
    const char* m_name;
    const hkInternalClassEnumItem* m_items;
    int m_numItems;
};

class hkClass
{
public:
    hkClass(const char* className, const hkClass* parentClass, int objectSizeInBytes,
            const hkClass** implementedInterfaces, int numImplementedInterfaces,
            const hkClassEnum* declaredEnums, int numDeclaredEnums,
            const hkClassMember* declaredMembers, int numDeclaredMembers,
            const void* defaults); // retail 82953CE8

    const char* m_name;                  // 0x00
    const hkClass* m_parent;             // 0x04
    int m_objectSize;                    // 0x08
    int m_numImplementedInterfaces;      // 0x0c
    const hkClassEnum* m_declaredEnums;  // 0x10
    int m_numDeclaredEnums;              // 0x14
    const hkClassMember* m_declaredMembers; // 0x18
    int m_numDeclaredMembers;            // 0x1c
    const void* m_defaults;              // 0x20
};

#endif // HKBASE_CLASS_HKCLASS_H

// z:\rtw\depts\prog\libraries\shared\fundamental\cClass.h (path from the 2007 Release/Test builds)
// Hand-rolled runtime type information. Every game class has a static cClass (ID, name, size); inheritance is
// registered at static-init time by cInheritanceRegistrar, which keeps a parent bit set per class so IsA is
// a bit test. Names are Burn's (Fun_Runtime::cClass, cInheritanceRegistrar); the lookups and the class list
// dump have provisional names. CD1 has 256 class bits (32 bytes); Burn has 320.
#ifndef CCLASS_H
#define CCLASS_H

#include "cVector.h"
#include "Memory.h"

namespace Fun_Runtime
{

// Retail size 0x54. The null class (retail 82C3E470, atexit 82B5B2E8) is what the lookups return on failure.
class cClass
{
public:
    enum
    {
        eMaxBitID = 256
    };

    // Constant-initialised in retail (.data holds ID -1 and an empty name; nothing else is set).
    cClass() : m_nID((unsigned int)-1), m_sName("") {}
    // retail 8237D588 (228 callers, the per-class static initialisers). ID -1 builds an unregistered class
    // with only the vectors set up.
    cClass(unsigned int nID, const char* pName, unsigned int nSize);

    unsigned int RetID() const { return m_nID; }
    const char* RetName() const { return m_sName; }
    unsigned int RetSize() const { return m_nSize; }
    bool operator==(const cClass& other) const { return m_nID == other.m_nID; }
    // Inlined into every class's virtual IsA (e.g. VFX::cSkidMarks 825B0A28): the same class, or a parent's bit is set.
    // Retail reads the bit-test operands from a constant pair at 82BAAC1C; not modelled.
    bool IsA(const cClass& TestClass) const
    {
        if (m_nID == TestClass.m_nID)
            return true;
        return (m_bitIDsForParents[TestClass.m_nBitID >> 3] & (1 << (TestClass.m_nBitID & 7))) != 0;
    }

    // Name lookup; the null class if the name is unknown or maps to ID -1. retail 8237D730 (provisional name)
    static const cClass& RetClass(const char* pName);
    // ID lookup; the null class if the ID is unknown. retail 8237D868 (provisional name)
    static const cClass& RetClass(unsigned int nID);
    // Writes every registered name/ID, then every inheritance link, to a log file. retail 8237D8E8 (1 caller,
    // L"LogFiles\\classes.txt"; provisional name)
    static void OutputClassList(const wchar_t* pFileName);

    static const cClass ms_NullClass;   // retail 82C3E470 (provisional name)

    typedef cVector<cClass*, cAllocator<cClass*, eMem_Game> > cClassVec; // Burn: cAllocator<cClass*, 3, ..>

    const cClassVec& RetParents() const { return m_Parents; }   // PROVISIONAL name; retail code reads the vectors in place
    const cClassVec& RetChildren() const { return m_Children; } // PROVISIONAL name

private:
    friend class cInheritanceRegistrar;

    // Sets parent's bit and every bit parent has, then repeats for each class derived from this one.
    // retail 8237D648
    void RecursivelyAddParent(const cClass& parent);

    // Inlined into the constructor.
    static int GetNextBitForClass() { return ++ms_nBitForClass; }

    static int ms_nBitForClass;                         // retail 82DE2654

    unsigned int m_nID;                                 // +0x00
    const char* m_sName;                                // +0x04
    unsigned int m_nSize;                               // +0x08
    cClassVec m_Parents;                                // +0x0c (names provisional)
    cClassVec m_Children;                               // +0x1c
    bool m_bBitParentsCalced;                           // +0x2c
    unsigned char m_bitIDsForParents[eMaxBitID / 8];    // +0x2d
    int m_nBitID;                                       // +0x50
};

// Burn's class (ctor ?0cInheritanceRegistrar@Fun_Runtime@@QAA@AAVcClass@1@0@Z). Inlined into one static
// initialiser per link (e.g. 82AF9540). Arguments are evaluated right to left, so retail fetches the parent
// class first.
class cInheritanceRegistrar
{
public:
    cInheritanceRegistrar(cClass& child, cClass& parent)
    {
        child.m_Parents.push_back(&parent);
        parent.m_Children.push_back(&child);
        child.RecursivelyAddParent(parent);
    }
};

} // namespace Fun_Runtime

#endif // CCLASS_H

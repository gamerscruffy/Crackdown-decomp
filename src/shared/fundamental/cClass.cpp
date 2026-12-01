// z:\rtw\depts\prog\libraries\shared\fundamental\cClass.cpp (path from the 2006/2007 Release/Test builds)
// Retail 8237D428..8237DAB4. Two registries, both function-local statics: name -> ID (cHashTable) and
// ID -> cClass* (std::map; Burn's allocator tag IdToClassMap_FL).
#include "cClass.h"
#include "cHashTable.h"
#include "cLog.h"
#include <map>

namespace Fun_Runtime
{

// First word of a block of shared constants (0, 1, 2, 100, 0.0f, 1.0f, ...) defined elsewhere; retail
// reloads it as RecursivelyAddParent's loop start, so it is not a compile-time constant here. It must be an
// array (an addressable object): the byte store before the loop may then alias it, which keeps retail's load
// after the store. As a plain extern int, our LTCG hoists the load above it. Name provisional.
extern int g_nZero[]; // retail 82C3E3F0

int cClass::ms_nBitForClass = 0;            // retail 82DE2654 (.bss)
const cClass cClass::ms_NullClass;          // retail 82C3E470

typedef cHashTable<const char*, unsigned int, 10, 1024, cstrhash, cstrequal> cNameToIDHash;
typedef std::map<unsigned int, cClass*, std::less<unsigned int>,
                 cAllocator<std::pair<const unsigned int, cClass*>, eMem_System> > cIDToClassMap;

} // namespace Fun_Runtime

// Retail inlines the empty map's construction into the static's guard block (8237D4A0): map(), _Tree(),
// _Init() and _Buynode() have no out-of-line copy, only the node allocate (82711D00) is called. Our partial
// program leaves them out of line, so these explicit specialisations repeat the stock VS2005 <map>/<xtree>
// bodies verbatim (no /EHsc: the _TRY_BEGIN block is empty) and only add __forceinline.
typedef std::_Tmap_traits<unsigned int, Fun_Runtime::cClass*, std::less<unsigned int>,
                          Fun_Runtime::cAllocator<std::pair<const unsigned int, Fun_Runtime::cClass*>,
                                                  eMem_System>, false> tIDToClassTraits;

// _Init with _Buynode()'s body written in place (its _Nodeptr return type is protected).
template<> __forceinline void std::_Tree<tIDToClassTraits>::_Init()
{
    _Nodeptr _Wherenode = this->_Alnod.allocate(1);
    this->_Alptr.construct(&_Left(_Wherenode), 0);
    this->_Alptr.construct(&_Parent(_Wherenode), 0);
    this->_Alptr.construct(&_Right(_Wherenode), 0);
    _Color(_Wherenode) = _Black;
    _Isnil(_Wherenode) = false;
    _Myhead = _Wherenode;
    _Isnil(_Myhead) = true;
    _Root() = _Myhead;
    _Lmost() = _Myhead, _Rmost() = _Myhead;
    _Mysize = 0;
}

template<> __forceinline std::_Tree<tIDToClassTraits>::_Tree(const key_compare& _Parg, const allocator_type& _Al)
    : _Tree_val<tIDToClassTraits>(_Parg, _Al)
{
    _Init();
}

template<> __forceinline std::map<unsigned int, Fun_Runtime::cClass*, std::less<unsigned int>,
    Fun_Runtime::cAllocator<std::pair<const unsigned int, Fun_Runtime::cClass*>, eMem_System> >::map()
    : _Mybase(key_compare(), allocator_type())
{
}

namespace Fun_Runtime
{

// retail 8237D428 (object 835BFA40, guard bit 835D3C34, atexit 82B5B328). Name provisional.
static __declspec(noinline) cNameToIDHash& RetNameToIDHash()
{
    static cNameToIDHash s_NameToID;
    return s_NameToID;
}

// retail 8237D4A0 (object 835AC71C, guard bit 835D3EA8, atexit 82B5B388). Name provisional.
static __declspec(noinline) cIDToClassMap& RetIDToClassMap()
{
    static cIDToClassMap s_IDToClass;
    return s_IDToClass;
}

// retail 8237D588. Map insert is 82383818, hash insert 82383698. The hash keeps the caller's name pointer.
cClass::cClass(unsigned int nID, const char* pName, unsigned int nSize)
{
    if (nID != (unsigned int)-1)
    {
        m_bBitParentsCalced = false;
        m_nID = nID;
        m_nSize = nSize;
        m_sName = pName;
        for (int i = 0; i < eMaxBitID / 8; ++i)
        {
            m_bitIDsForParents[i] = 0;
        }
        m_nBitID = GetNextBitForClass();
        RetIDToClassMap().insert(cIDToClassMap::value_type(nID, this));
        RetNameToIDHash().Insert(m_sName, nID);
    }
}

// retail 8237D648
void cClass::RecursivelyAddParent(const cClass& parent)
{
    m_bitIDsForParents[parent.m_nBitID >> 3] |= (unsigned char)(1 << (parent.m_nBitID & 7));
    for (int i = g_nZero[0]; i < eMaxBitID / 8; ++i)
    {
        m_bitIDsForParents[i] |= parent.m_bitIDsForParents[i];
    }
    for (cClassVec::iterator it = m_Children.begin(); it != m_Children.end(); ++it)
    {
        (*it)->RecursivelyAddParent(*this);
    }
}

// retail 8237D730. The ID is defaulted to -1 for a missing name, so the missing-name path gets its own copy
// of the null-class return in retail; `pID == 0 || *pID == -1` merges the two.
const cClass& cClass::RetClass(const char* pName)
{
    unsigned int* pID = RetNameToIDHash().find(pName);
    unsigned int nID = pID ? *pID : (unsigned int)-1;
    if (nID == (unsigned int)-1)
    {
        return ms_NullClass;
    }
    return RetClass(nID);
}

// retail 8237D868. map::find is 823839D0.
const cClass& cClass::RetClass(unsigned int nID)
{
    cIDToClassMap::const_iterator it = RetIDToClassMap().find(nID);
    if (it == RetIDToClassMap().end())
    {
        return ms_NullClass;
    }
    return *it->second;
}

// retail 8237D8E8. Map iterator ++ is 824578F8 (const_iterator::_Inc, out of line in retail because the map's
// erase(first, last) at 823853C8 also calls it; our LTCG inlines it here, the only diff left: 572 vs 464 bytes). The log is flagged for deletion straight after (inlined
// Burn RemoveLog), so the log thread writes it out and drops it.
void cClass::OutputClassList(const wchar_t* pFileName)
{
    cLog& log = cLog::AddNewLog(pFileName, 0);
    for (cNameToIDHash::iterator it = RetNameToIDHash().begin(); it != RetNameToIDHash().end(); ++it)
    {
        log.Printf(L"class \"%S\" %d\n", it->IndexValue, it->DataValue);
    }
    for (cIDToClassMap::iterator it = RetIDToClassMap().begin(); it != RetIDToClassMap().end(); ++it)
    {
        cClass* pClass = it->second;
        for (cClassVec::iterator parent = pClass->m_Parents.begin(); parent != pClass->m_Parents.end(); ++parent)
        {
            log.Printf(L"inherit \"%S\" \"%S\"\n", pClass->m_sName, (*parent)->m_sName);
        }
    }
    cLog::RemoveLog(log);
}

} // namespace Fun_Runtime

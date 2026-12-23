// z:\rtw\depts\prog\libraries\shared\props\Custom/cPrismaticProp.cpp (part: raw-offset members; class model not built yet)
// Owner evidence: 82523610 is cPrismaticProp::StaticCreateClass; this function is its CanAcceptEntity override (same shape as cHingedProp's).

extern bool cDynamicBody_CheckLimit_82488208(void* pThis, void* pOther); // retail 82488208

// retail 82524358 - PROVISIONAL name: cPrismaticProp's CanAcceptEntity override. After the body limit check, a true virtual 0x4DC
// accepts; otherwise the motion mode of the prop's attribute block (+0x98 -> +0x200): 1 defers to virtual 0x434, 2 accepts, others reject.
bool cPrismaticProp_CanAcceptEntity_82524358(char* pThis, void* pOther)
{
    if (!cDynamicBody_CheckLimit_82488208(pThis, pOther))
        return false;
    typedef bool (*tVirt)(void*);
    if (!(*(tVirt**)pThis)[0x4DC / 4](pThis))
    {
        unsigned int nMode = *(unsigned int*)(*(char**)(pThis + 0x98) + 0x200);
        if (nMode < 1)
            return false;
        if (nMode == 1)
        {
            typedef bool (*tVirt2)(void*, void*);
            return (*(tVirt2**)pThis)[0x434 / 4](pThis, pOther);
        }
        if (nMode >= 3)
            return false;
    }
    return true;
}

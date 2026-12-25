// z:\rtw\depts\prog\libraries\shared\equipment\Weapon/cWeaponProjectile.cpp (part: only RetName so far)
#include "fundamental/cClass.h"
// Owner evidence: retail 82353188 returns the "cWeaponProjectile" string (820978D0); the class has no other member decompiled yet.

class cWeaponProjectile
{
public:
    const char* RetName() const; // retail 82353188 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 82353098 (non-virtual here)
};

// retail 82353188 (no .pdata)
const char* cWeaponProjectile::RetName() const
{
    return "cWeaponProjectile";
}

extern Fun_Runtime::cClass* g_pClass_cWeaponProjectile; // retail 8306BC80 (defined in cWeapon.cpp)

// retail 82353098
bool cWeaponProjectile::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cWeaponProjectile->IsA(testClass);
}

extern char Vtbl_82099E10[]; // retail 82099E10
extern char Vtbl_8209A298[]; // retail 8209A298
extern char Vtbl_8209A2B0[]; // retail 8209A2B0
extern char Vtbl_8209A2C8[]; // retail 8209A2C8
extern char Vtbl_8209A2D0[]; // retail 8209A2D0
extern char Vtbl_8209A2E8[]; // retail 8209A2E8
extern char Vtbl_8209A2F4[]; // retail 8209A2F4
extern char Vtbl_8209A328[]; // retail 8209A328
extern int Linear_82353AC0(int p0); // retail 82353AC0 (base-class destructor body, tail-called)

// retail 82353248: cWeaponProjectile destructor body (owner: vtable 82099E10 slot 0 is DeletingDtor_82353328). Resets the
// primary and secondary vtables, then tail-calls the base destructor.
void Dtor_82353248(void* pThis)
{
    char* p = (char*)pThis;
    *(char**)p = Vtbl_82099E10;
    *(char**)(p + 0x18) = Vtbl_8209A298;
    *(char**)(p + 0x20) = Vtbl_8209A2B0;
    *(char**)(p + 0x34) = Vtbl_8209A2C8;
    *(char**)(p + 0x40) = Vtbl_8209A2D0;
    *(char**)(p + 0x1A0) = Vtbl_8209A2E8;
    *(char**)(p + 0x2D0) = Vtbl_8209A2F4;
    *(char**)(p + 0x314) = Vtbl_8209A328;
    Linear_82353AC0((int)pThis);
}

// retail 8236BA78 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0x16C) tail-calling cWeaponProjectile::IsA
bool cWeaponProjectile_IsA_8236BA78(char* pThis, const Fun_Runtime::cClass& testClass)
{
    return reinterpret_cast<const cWeaponProjectile*>(pThis - 0x16C)->cWeaponProjectile::IsA(testClass);
}

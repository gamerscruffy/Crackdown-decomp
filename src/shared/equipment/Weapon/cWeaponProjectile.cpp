// z:\rtw\depts\prog\libraries\shared\equipment\Weapon/cWeaponProjectile.cpp (part: only RetName so far)
// Owner evidence: retail 82353188 returns the "cWeaponProjectile" string (820978D0); the class has no other member decompiled yet.

class cWeaponProjectile
{
public:
    const char* RetName() const; // retail 82353188 (non-virtual here: the base chain is unmodelled)
};

// retail 82353188 (no .pdata)
const char* cWeaponProjectile::RetName() const
{
    return "cWeaponProjectile";
}

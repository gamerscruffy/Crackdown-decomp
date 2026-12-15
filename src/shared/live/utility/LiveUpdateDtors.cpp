// Deleting destructors of Live objects that embed a cUpdate (vtable 820AC9CC) at a fixed offset (PROVISIONAL names; owners unidentified).
#include "live/utility/XL_U_cUpdate.h"

extern char Vtbl_820AC9CC[];
extern void sub_8241EFD8(char* pThis);
extern void sub_8241F970(char* pThis);
extern void sub_82420AC0(char* pThis);
extern void sub_82421450(char* pThis);
extern void sub_82434900(char* pThis);
extern void sub_82437FE0(char* pThis);

// retail 8241F760
char* LiveUpdateDeletingDtor_8241F760(char* pThis, unsigned flags)
{
    sub_8241EFD8(pThis);
    char* pUpdate = pThis + 0xc4;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8241F900
char* LiveUpdateDeletingDtor_8241F900(char* pThis, unsigned flags)
{
    sub_8241F970(pThis);
    char* pUpdate = pThis + 0x6c;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82420A50
char* LiveUpdateDeletingDtor_82420A50(char* pThis, unsigned flags)
{
    sub_82420AC0(pThis);
    char* pUpdate = pThis + 0x6c;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82421340
char* LiveUpdateDeletingDtor_82421340(char* pThis, unsigned flags)
{
    sub_82421450(pThis);
    char* pUpdate = pThis + 0x6c;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82434890
char* LiveUpdateDeletingDtor_82434890(char* pThis, unsigned flags)
{
    sub_82434900(pThis);
    char* pUpdate = pThis + 0x14;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82437F70
char* LiveUpdateDeletingDtor_82437F70(char* pThis, unsigned flags)
{
    sub_82437FE0(pThis);
    char* pUpdate = pThis + 0x94;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

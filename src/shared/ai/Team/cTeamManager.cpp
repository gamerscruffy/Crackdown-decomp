// z:\rtw\depts\prog\libraries\shared\ai\Team\cTeamManager.cpp (part)
#include "cTeamManager.h"
#include "physics/vehiclepartnames.h"
#include "cTeam.h"
#include <algorithm>
#include <string.h>

cTeamManager* cTeamManager::ms_pInstance;

cTeamManager::cTeamManager()
{
    ms_pInstance = this;
}

cTeamManager::~cTeamManager()
{
    DeleteTeams();
    ms_pInstance = 0;
}

void cTeamManager::DeleteTeams()
{
    for (cTeamList::iterator it = ms_pInstance->m_Teams.begin(); it != ms_pInstance->m_Teams.end(); ++it)
    {
        if (*it != 0)
        {
            delete *it;
            *it = 0;
        }
    }
    ms_pInstance->m_Teams.clear();
}

cTeam* cTeamManager::CreateTeam(const char* pName, int nTeamSide, bool bDestroyWhenEmpty, int nSideIndex)
{
    cTeam* pTeam = new(eMem_AI, __FILE__, 82) cTeam(pName, nTeamSide, bDestroyWhenEmpty, nSideIndex);
    ms_pInstance->m_Teams.push_front(pTeam);
    return pTeam;
}

void cTeamManager::DestroyTeam(cTeam* pTeam)
{
    cTeamList::iterator it = std::find(ms_pInstance->m_Teams.begin(), ms_pInstance->m_Teams.end(), pTeam);
    if (it == ms_pInstance->m_Teams.end())
    {
        return;
    }
    delete *it;
    *it = 0;
    ms_pInstance->m_Teams.erase(it);
}

cTeam* cTeamManager::RetTeamWithName(const char* pName)
{
    cTeamList::iterator itEnd = ms_pInstance->m_Teams.end();
    for (cTeamList::iterator it = ms_pInstance->m_Teams.begin(); it != itEnd; ++it)
    {
        if (strcmp((*it)->RetName(), pName) == 0)
        {
            return *it;
        }
    }
    return 0;
}

// retail 821714D0 (PROVISIONAL name)
void cTeamManager::Unknown821714D0()
{
    typedef void (*tSlot)(void*);
    (*reinterpret_cast<tSlot**>(this))[0x1C8 / 4](this);
}

void cTeamManager::RemoveEnemyFromAllTeams(cGameBase* pEntity)
{
    if (ms_pInstance == 0)
    {
        return;
    }
    cTeamList::iterator itEnd = ms_pInstance->m_Teams.end();
    for (cTeamList::iterator it = ms_pInstance->m_Teams.begin(); it != itEnd; ++it)
    {
        cTeam* pTeam = *it;
        if (pTeam->IsInEnemyList(pEntity))
        {
            pTeam->RemoveEnemy(pEntity);
        }
    }
}

void cTeamManager::Update()
{
    cTeamList::iterator it = ms_pInstance->m_Teams.begin();
    while (it != ms_pInstance->m_Teams.end())
    {
        cTeam* pTeam = *it;
        if (pTeam->IsSetToBeDestroyed())
        {
            if (*it != 0)
            {
                delete *it;
                *it = 0;
            }
            it = ms_pInstance->m_Teams.erase(it);
        }
        else
        {
            cEnemyInfo** ppEnd = pTeam->m_Enemies.end();
            for (cEnemyInfo** ppEnemy = pTeam->m_Enemies.begin(); ppEnemy != ppEnd; ++ppEnemy)
            {
                (*ppEnemy)->Update();
            }
            pTeam->m_bUnknownBE = false;
            ++it;
        }
    }
}

void cTeamManager::OnEnterNetRoleSimulated(Network::etNetRole ePrevNetRole)
{
    ++m_Unknown4A;
    m_Unknown38 += m_Teams.size();
}

extern void sub_82171130(void* pThis, unsigned nFlags); // retail 82171130 (cTeamManager scalar deleting destructor)

// retail 821848F8 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void cTeamManager_Slot0_821848F8(char* pThis, unsigned nFlags)
{
    sub_82171130(pThis - 0x20, nFlags);
}

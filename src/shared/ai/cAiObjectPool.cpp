// PROVISIONAL file: the AI object pool declared in cAiManager.h.
#include "ai/cAiManager.h"

#include <stdio.h>

extern void* sub_82A1A458(void* pParent, const char* pName);                       // retail 82A1A458 (child node of a config node)
extern cAiPoolObject* sub_82A1AA38(const char* pName, void* pNode, void* pClass, int nUnknown); // retail 82A1AA38 (creates a named object)
extern void sub_82A4A308(void* pNode);                                             // retail 82A4A308 (releases a node)
extern void* g_pUnknown82BA2B50;                                                   // retail 82BA2B50 (class passed for players and bots)
extern const wchar_t* g_apwszBotNames_82CFEF10[];                                  // retail 82CFEF10 (null-terminated list of bot names, starts "Abelard")

// retail 8215A080 (PROVISIONAL name): for each pool type, creates the configured number of objects ("Player %i", the
// listed bot names, "PathObject %i", "Obstacle %i", "ThreatObject %i") and files them as free slots.
void cAiObjectPool::InitFromConfig(void* pConfigNode)
{
    char szName[0x32];
    sAiPoolSlot slot;

    void* pNode = sub_82A1A458(pConfigNode, "Player");
    for (unsigned int i = 0; i < m_nPlayers; i++)
    {
        sprintf(szName, "Player %i", i);
        slot.m_pObject = sub_82A1AA38(szName, pNode, g_pUnknown82BA2B50, 0);
        slot.m_bUsed = false;
        m_aSlots[1].push_back(slot);
    }
    sub_82A4A308(pNode);

    pNode = sub_82A1A458(pConfigNode, "Bot");
    unsigned int nName = 0;
    for (unsigned int i = 0; i < m_nBots; i++)
    {
        void* pClass = g_pUnknown82BA2B50;
        if (g_apwszBotNames_82CFEF10[nName] == 0)
            nName = 0;
        const wchar_t* pWide = g_apwszBotNames_82CFEF10[nName];
        unsigned int n = 0;
        while (*pWide != 0 && n < 0x31)
        {
            szName[n] = (char)*pWide;
            pWide++;
            n++;
        }
        szName[n] = 0;
        slot.m_pObject = sub_82A1AA38(szName, pNode, pClass, 0);
        slot.m_bUsed = false;
        m_aSlots[0].push_back(slot);
        nName++;
    }
    sub_82A4A308(pNode);

    pNode = sub_82A1A458(pConfigNode, "PathObject");
    for (unsigned int i = 0; i < m_nPathObjects; i++)
    {
        sprintf(szName, "PathObject %i", i);
        slot.m_pObject = sub_82A1AA38(szName, pNode, 0, 0);
        slot.m_bUsed = false;
        m_aSlots[3].push_back(slot);
    }
    sub_82A4A308(pNode);

    pNode = sub_82A1A458(pConfigNode, "DynamicObstacle");
    for (unsigned int i = 0; i < m_nObstacles; i++)
    {
        sprintf(szName, "Obstacle %i", i);
        slot.m_pObject = sub_82A1AA38(szName, pNode, 0, 0);
        slot.m_bUsed = false;
        m_aSlots[2].push_back(slot);
    }
    sub_82A4A308(pNode);

    pNode = sub_82A1A458(pConfigNode, "ThreatObject");
    for (unsigned int i = 0; i < m_nThreats; i++)
    {
        sprintf(szName, "ThreatObject %i", i);
        slot.m_pObject = sub_82A1AA38(szName, pNode, 0, 0);
        slot.m_bUsed = false;
        m_aSlots[4].push_back(slot);
    }
    sub_82A4A308(pNode);
}

// retail 8215A378: hands out the first free object of a type, or 0.
void* cAiObjectPool::Create(int nType, void* pOwner)
{
    std::vector<sAiPoolSlot>& aSlots = m_aSlots[nType];
    for (std::vector<sAiPoolSlot>::iterator it = aSlots.begin(); it != aSlots.end(); ++it)
    {
        if (!it->m_bUsed)
        {
            cAiPoolObject* pObject = it->m_pObject;
            pObject->m_pOwner = pOwner;
            pObject->Reset();
            it->m_bUsed = true;
            return pObject;
        }
    }
    return 0;
}

// retail 8215A430
void cAiObjectPool::Release(int nType, void* pObject)
{
    std::vector<sAiPoolSlot>& aSlots = m_aSlots[nType];
    for (std::vector<sAiPoolSlot>::iterator it = aSlots.begin(); it != aSlots.end(); ++it)
    {
        if (it->m_pObject == pObject)
        {
            static_cast<cAiPoolObject*>(pObject)->m_pOwner = 0;
            it->m_bUsed = false;
            return;
        }
    }
}

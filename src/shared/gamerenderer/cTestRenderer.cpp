// z:\rtw\depts\prog\libraries\shared\gamerenderer\cTestRenderer.cpp (part: the attribute parser only)
#include "cTestRenderer.h"
#include "cLODClump.h"

void GameRenderer::cTestRenderer::HandleAttributes(const RWS::CAttributePacket& attr) // retail 823B5B50
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cTestRenderer";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0: m_fUnknown24 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 1: m_fUnknown28 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 2: m_fUnknown2C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 3: m_fUnknown30 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 4: m_fUnknown34 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 5: m_fUnknown38 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 6: m_fUnknown3C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 7: m_fUnknown40 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 8: m_fUnknown44 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 9: m_fUnknown48 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 10: m_fUnknown4C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 11: m_fUnknown50 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 12: m_fUnknown54 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 13: m_fUnknown58 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 14: m_fUnknown5C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 15: m_fUnknown60 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 16: m_fUnknown64 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 17: m_fUnknown68 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 18: m_fUnknown6C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 19: m_fUnknown70 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 20: m_fUnknown74 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 21: m_fUnknown78 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 22: m_fUnknown7C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 23: m_fUnknown80 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 24: m_fUnknown84 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

// ORIGINAL BUG: the search of the second list is discarded, so the clump is appended even if already there.
void GameRenderer::cTestRenderer::RemoveRenderable(cLODClump* pLODClump) // retail 823B50E0
{
    cTestRenderer* pRenderer = g_pTestRenderer;
    if (!pLODClump)
        return;

    if (g_Unknown82BA9C65)
    {
        cLODClump** pIt = std::find(pRenderer->m_ClumpList110.begin(), pRenderer->m_ClumpList110.end(), pLODClump);
        if (pIt != pRenderer->m_ClumpList110.end())
        {
            pRenderer->m_ClumpList110.erase(pIt);
            pLODClump->StopUsing();
            cLODClump** pFound = pRenderer->m_ClumpList2060.begin();
            while (pFound != pRenderer->m_ClumpList2060.end() && *pFound != pLODClump)
                ++pFound;
            pRenderer->m_ClumpList2060.push_back(pLODClump);
            return;
        }
    }

    cLODClumpListChange change = { pLODClump, 1 };
    pRenderer->m_LODClumpListChanges.push_back(change);
}

// retail 823B5848: removes every pending list change that refers to pLODClump. Reads g_pTestRenderer instead of this.
void GameRenderer::cTestRenderer::RemoveLODClump(cLODClump* pLODClump)
{
    cTestRenderer* pRenderer = g_pTestRenderer;
    cLODClumpListChange* pIt = pRenderer->m_LODClumpListChanges.begin();
    while (pIt != pRenderer->m_LODClumpListChanges.end())
    {
        if (pIt->m_pClump == pLODClump)
            pRenderer->m_LODClumpListChanges.erase(pIt); // in place: pIt now addresses the following element
        else
            ++pIt;
    }
}

// retail 8239F4D0 (no .pdata)
const char* GameRenderer::cTestRenderer::RetName() const
{
    return "cTestRenderer";
}

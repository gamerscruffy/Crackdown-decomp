// z:\rtw\depts\prog\libraries\shared\speedtree\cSpeedTree.cpp (part)
#include "cSpeedTree.h"

// retail 8254C568 (no .pdata, other module) PROVISIONAL name: the time step of the running tick (also declared in
// cGameObjectManager.cpp and cSkidMarks.cpp until its owner is known).
float RetFrameTime8254C568();

// PROVISIONAL name for retail 825684C8: reads d:\SpeedTree\SpeedTree.bnd, creates each .stfb tree and adds it to
// g_SpeedTrees. Not decompiled (needs cBundleReader and the tree class).
int LoadSpeedTrees();

Fun_Runtime::cVectorip<cSpeedTree*, 16> g_SpeedTrees;
cSpeedTreeForest* cSpeedTreeForest::ms_pInstance;

// retail 82B39938: static initialiser registering the class with the RWS class factory (object 830C3CA4).
RWS_REGISTERCLASS(cSpeedTreeForest, 0x20);

const char* cSpeedTreeForest::RetName()
{
    return "cSpeedTreeForest";
}

void cSpeedTreeForest::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cSpeedTreeForest";
    cursor.Step(0);
    while (cursor.m_pEntry->m_nNextOffset != 0)
    {
        // Type 0: the forest's bundle; load it once.
        if (cursor.m_pEntry->m_nType == 0 && g_SpeedTrees.empty())
        {
            LoadSpeedTrees();
        }
        cursor.m_pEntry = (const RWS::CAttributePacket*)((const char*)cursor.m_pEntry + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

void cSpeedTreeForest::HandleEvents(RWS::CMsg& msg)
{
    if (msg.Id == RWS::iMsgRunningTick.pEventId)
    {
        TickUpdate(RetFrameTime8254C568());
    }
}

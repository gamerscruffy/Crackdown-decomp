// z:\rtw\depts\prog\libraries\shared\ai\aieventmanager\cAIEvent.cpp (part)
#include "cAIEvent.h"

cAIEvent::cAIEvent(int nType, cScriptHost* pSource)
    : m_nType(nType),
      m_pSource(pSource),
      m_pUnknown3C(0)
{
}

cAIEvent::~cAIEvent()
{
}

// PROVISIONAL file: debug console commands registered by many retail registrars (see each comment). Which
// retail .cpp held them is unknown; command names come from the output strings, so they are PROVISIONAL too.
// Callees that are not decompiled yet keep their retail address as name.
#include "graphicaldebug/console.h"
#include "fundamental/cParser.h"
#include "fundamental/cClass.h"
#include "ai/cCharacterEntityIF.h"
#include "gameobjectmanager/GOMManager.h"
#include "physics/cVehicleController.h"

using namespace Fun_Runtime;


// retail 82143DA8: PROVISIONAL console command that enables or disables every cVehicle.
void ConsoleCmd_EnableAllVehicles(void* /*pObject*/, wchar_t* pArgs)
{
    int nEnable = 1;
    cParser parser;
    if (parser.InitString(pArgs))
        parser.HaveInt32(&nEnable);
    cManagerBase::tObjectList* pVehicles = GOM::g_pGameObjectManager->RetObjectList(*g_pClass_cVehicle);
    for (cManagerBase::tObjectList::iterator it = pVehicles->begin(); it != pVehicles->end(); ++it)
    {
        char* pBody = *reinterpret_cast<char**>(reinterpret_cast<char*>(*it) + 0x850);
        if (pBody && pBody - 0x20)
            SetVehicleControllerMode(pBody - 0x20, -(nEnable != 0) & 3);
    }
    GDb::ConsoleOutputA(nEnable ? "All vehicles enabled" : "All vehicles disabled");
}

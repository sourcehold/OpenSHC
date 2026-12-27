#include "../AICState.func.hpp"

#include "OpenSHC/AI/AIVState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CBB90
    // FUNCTION: STRONGHOLDCRUSADER 0x004CB940
    BOOLEnum AICState::destroyBuildingIfNoWorker(int buildingID)
    {
        short const countdown = DAT_BuildingsState.buildings[buildingID].lostWorkerPenalty;
        int const owner = DAT_BuildingsState.buildings[buildingID].owner;
        if (countdown <= 0)
            return FALSE;
        if (DAT_GameSynchronyState.currentPlayerFullIDArray[owner] != -1)
            return FALSE;
        if (DAT_GameSynchronyState.currentAIArray[owner] == 0)
            return FALSE;
        if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY)
            return FALSE;

        if (DAT_BuildingsState.buildings[buildingID].workers[0] != 0) {
            if (DAT_GameState.mapAndTime.monthTicks == owner)
                DAT_BuildingsState.buildings[buildingID].lostWorkerPenalty = countdown - 1;
            return FALSE;
        }
        if (countdown < AIDM_UNMANNED_PENALTY)
            return FALSE;

        DAT_AIVState.resetCountdownInHeatMap(
            DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y);
        DAT_BuildingsState.giveBackResourceForDestroyedBuilding(buildingID, owner, AIDM_REFUND_PERCENTAGE);
        DAT_BuildingsState.destroyBuilding(buildingID);
        return TRUE;
    }
}
}

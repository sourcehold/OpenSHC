#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045B610
    // FUNCTION: STRONGHOLDCRUSADER 0x0045B3E0
    void GameStateStructures::initializeGameStateAfterMapLoad()
    {
        if (DAT_GameSynchronyState.currentGameMode == GM_SOLITARY) {
            DAT_GameState.resetTeams();
        }
        DAT_BuildingsState.freeBuildingSlots = 2000;
        this->gameTicksLoadBalancer = 0;
        DAT_BuildingsState.setSignpostDataForBuildings();
        this->clearDataAndSignpostDataIfNecessary();
        this->computeSignPostEntryData();
        this->mapAndTime.multiplayerUnitSameTileLinkageTimeWindow = 0;
        if (DAT_GameCore.gameMode_2 != GM_SKIRMISH_AND_MULTIPLAYER) {
            DAT_MapPropertiesState.importTradingCosts();
        }
        DAT_MapPropertiesState.commitBuildingAvailability();
        this->updateCrowding();
    }

}
}

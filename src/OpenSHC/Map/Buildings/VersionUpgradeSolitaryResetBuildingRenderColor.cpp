#include "../Buildings.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::GameMode;
    using OpenSHC::Map::Buildings::Building;
    using OpenSHC::Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A400
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A3F0
    void Buildings::VersionUpgradeSolitaryResetBuildingRenderColor()
    {
        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
            return;
        }
        for (int buildingID = 1; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState != (BuildingLogicalState)0) {
                DAT_BuildingsState.buildings[buildingID].renderColorPlayerID = 0;
            }
        }
    }

}
}

#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Game {

    using Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004591A0
    // FUNCTION: STRONGHOLDCRUSADER 0x00458F70
    void GameStateStructures::recomputeReligionBonuses()
    {
        for (int playerID = 1; playerID < 9; ++playerID) {
            DAT_GameState.playerDataArray[playerID].chapelCount = 0;
            DAT_GameState.playerDataArray[playerID].churchCount = 0;
            DAT_GameState.playerDataArray[playerID].cathedralCount = 0;
        }
        for (int buildingID = 1; buildingID < DAT_BuildingsState.maxBuildingsCount; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState == (BuildingLogicalState)0
                || DAT_BuildingsState.buildings[buildingID].logicalState == Map::Buildings::BLS_REMOVE) {
                continue;
            }
            int const owner = DAT_BuildingsState.buildings[buildingID].owner;
            if (DAT_BuildingsState.buildings[buildingID].buildingType == Map::Buildings::BT_CHAPEL) {
                DAT_GameState.playerDataArray[owner].chapelCount += 1;
            } else if (DAT_BuildingsState.buildings[buildingID].buildingType == Map::Buildings::BT_CHURCH) {
                DAT_GameState.playerDataArray[owner].churchCount += 1;
            } else if (DAT_BuildingsState.buildings[buildingID].buildingType == Map::Buildings::BT_CATHEDRAL) {
                DAT_GameState.playerDataArray[owner].cathedralCount += 1;
            }
        }
    }

}
}

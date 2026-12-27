#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004596C0
    // FUNCTION: STRONGHOLDCRUSADER 0x00459490
    void GameStateStructures::spawnDrunkard(int buildingID)
    {
        uint const entryX = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
        uint const entryY = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
        if (!DAT_ViewportRenderState.xyAreValid(entryX, entryY)) {
            return;
        }
        int const playerID = DAT_BuildingsState.buildings[buildingID].owner;
        int const tile = DAT_ViewportRenderState.translationMatrix[entryY].addXgetTile + entryX;
        this->playerDataArray[playerID].lastDrunkardSpawnBuildingID = buildingID;
        int drunkardLimit;
        if (this->playerDataArray[playerID].workingPopulation < DRKL_SMALL_WORKFORCE_LIMIT) {
            drunkardLimit = DRKL_SMALL_WORKFORCE;
        } else if (this->playerDataArray[playerID].workingPopulation < DRKL_MEDIUM_WORKFORCE_LIMIT) {
            drunkardLimit = DRKL_MEDIUM_WORKFORCE;
        } else if (this->playerDataArray[playerID].workingPopulation < DRKL_LARGE_WORKFORCE_LIMIT) {
            drunkardLimit = DRKL_LARGE_WORKFORCE;
        } else {
            drunkardLimit = DRKL_HUGE_WORKFORCE;
        }
        int drunkardsToSpawn = (SEC_RNG.currentNumber2 & 3) + 1;
        if (drunkardsToSpawn > drunkardLimit) {
            drunkardsToSpawn = drunkardLimit;
        }
        for (int i = 0; i < drunkardsToSpawn; ++i) {
            int const unitID = DAT_UnitsState.spawnUnit(playerID, playerID,
                DAT_BuildingsState.buildings[buildingID].buildingEntryX * 8,
                DAT_BuildingsState.buildings[buildingID].buildingEntryY * 8, DAT_TileMapState.HeightLayer[tile],
                Map::Units::UT_DRUNK);
            if (unitID != 0) {
                DAT_UnitsState.units[unitID].resourceToDeposit = 0;
                DAT_UnitsState.units[unitID].substate = SEC_RNG.currentNumber2 & 1;
                DAT_UnitsState.units[unitID].state.drunkard = Map::Units::States::USDR_STAGGERING_AROUND;
                DAT_UnitsState.units[unitID].destinationNeeded = Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            }
        }
    }

}
}

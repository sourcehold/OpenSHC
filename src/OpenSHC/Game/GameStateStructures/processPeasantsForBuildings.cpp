#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00458C10
    // FUNCTION: STRONGHOLDCRUSADER 0x004589E0
    void GameStateStructures::processPeasantsForBuildings()
    {
        if (DAT_GameCore.gameMode_2 == GM_SIEGE_THAT) {
            return;
        }
        for (int playerID = 1; playerID < 9; ++playerID) {
            if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id > 0
                && this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id > 0) {
                DAT_BuildingsState.updateLordLadyJesterAndGhostUnits(playerID);
                if (DAT_GameCore.gameMode_2 != GM_EDITOR
                    && this->playerDataArray[playerID].countEconomyBuilding_fixme > 0
                    && this->playerDataArray[playerID].availablePeasantsAtFire > 0) {
                    DAT_BuildingsState.checkBuildingsNeedPeasants(playerID);
                    if ((int)DAT_BuildingsState.DAT_CountOfBuildingsNeedPeasants > 0) {
                        DAT_BuildingsState.sortBuildingIDsNeedPeasantsQueue(playerID);
                        DAT_BuildingsState.processBuildingIDsNeedPeasantsQueue(playerID);
                    }
                }
            }
        }
    }

}
}

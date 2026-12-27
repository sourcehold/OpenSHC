#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00456AE0
    // FUNCTION: STRONGHOLDCRUSADER 0x004568B0
    void GameStateStructures::calculateAttackVectorsToCampFireOfPlayer(int playerID)
    {
        DAT_PathFindingState.calculatePathKeepAndWallsGatesNotAllowed(
            DAT_GameState.playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].xEntry,
            DAT_GameState.playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].yEntry, -1, -1,
            8000);
        DAT_PathFindingState.computeAttackVectorsBasedOnXAndY(playerID);
    }

}
}

#include "../AICState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CE290
    // FUNCTION: STRONGHOLDCRUSADER 0x004CE040
    void AICState::recomputeAIPathCostToAttackedKeep(int playerID, int useBorderDistance)
    {
        int const attackedPlayerID = DAT_GameState.playerDataArray[playerID].attackedPlayerID;
        int const keepArea = DAT_TileMapState.PathConnectionLayer[DAT_GameState.playerDataArray[playerID]
                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                .tileEntry];

        int borderDistance;
        if (DAT_GameState.playerDataArray[attackedPlayerID].aiZonePathDistance > AABD_FAR_PATH_ABOVE) {
            borderDistance = AABD_FAR;
        } else if (DAT_GameState.playerDataArray[attackedPlayerID].aiZonePathDistance > AABD_MEDIUM_PATH_ABOVE) {
            borderDistance = AABD_MEDIUM;
        } else {
            borderDistance = AABD_NEAR;
        }
        if (useBorderDistance == 0) {
            borderDistance = 0;
        }

        DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].currentPlayerID_OR_attackedPlayerID_OR_one
            = attackedPlayerID;

        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TileMapState.AIZoneLayer), 0, DAT_TileMapState.AIZoneLayer);

        if (DAT_GameState.canNavigateFromKeepToKeep(
                playerID, DAT_GameState.playerDataArray[playerID].attackedPlayerID)) {
            DAT_PathFindingState.computeAIZoneLayer(DAT_GameState.playerDataArray[playerID].attackedPlayerID, 1, 1);
        } else {
            DAT_PathFindingState.computeAIZoneLayer(DAT_GameState.playerDataArray[playerID].attackedPlayerID, 0, 1);
        }

        DAT_PathFindingState.updateWalkLayerAndAIPathCostLayer(110, borderDistance, keepArea, playerID);
    }

}
}

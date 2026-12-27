#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Game {

    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004576F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004574C0
    BOOLEnum GameStateStructures::checkKeepEnclosed(int playerID)
    {
        if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id == 0) {
            return FALSE;
        }
        int keepArea
            = DAT_TileMapState.PathConnectionLayer
                  [this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].tileEntry];
        int const zoneSize = DAT_PathFindingState.zoneSizesArray[keepArea];
        if (zoneSize < KEZS_MINIMUM) {
            return FALSE;
        }
        if (zoneSize > (DAT_PathFindingState.sum * KEZS_MAX_SHARE_NUMERATOR) / KEZS_MAX_SHARE_DENOMINATOR) {
            return FALSE;
        }
        switch (DAT_TileMapState.mapSize) {
        case Map::MC_MAP_SIZE_160:
            if (zoneSize > KEZS_MAX_MAP_160) {
                return FALSE;
            }
            break;
        case Map::MC_MAP_SIZE_200:
            if (zoneSize > KEZS_MAX_MAP_200) {
                return FALSE;
            }
            break;
        case Map::MC_MAP_SIZE_300:
            if (zoneSize > KEZS_MAX_MAP_300) {
                return FALSE;
            }
            break;
        case Map::MC_MAP_SIZE_400:
            if (zoneSize > KEZS_MAX_MAP_400) {
                return FALSE;
            }
        }
        for (int otherPlayerID = 1; otherPlayerID < 9; ++otherPlayerID) {
            if (DAT_GameState.mapAndTime.playerTeams[playerID] == DAT_GameState.mapAndTime.playerTeams[otherPlayerID]) {
                continue;
            }
            int const otherTile
                = this->playerDataArray[otherPlayerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].tileEntry;
            if (this->playerDataArray[otherPlayerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id != 0
                && DAT_GameState.playerDataArray[otherPlayerID].lordKilledByPlayerID == 0
                && (DAT_GameSynchronyState.currentPlayerFullIDArray[otherPlayerID] != -1
                    || DAT_GameSynchronyState.currentAIArray[otherPlayerID] != 0)
                && keepArea == DAT_TileMapState.PathConnectionLayer[otherTile]) {
                return FALSE;
            }
        }
        return TRUE;
    }

}
}

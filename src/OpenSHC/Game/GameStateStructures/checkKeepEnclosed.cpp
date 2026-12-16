#include "../GameStateStructures.func.hpp"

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
        if (zoneSize < 300) {
            return FALSE;
        }
        if (zoneSize > (DAT_PathFindingState.sum * 3) / 4) {
            return FALSE;
        }
        switch (DAT_TileMapState.mapSize) {
        case Map::MC_MAP_SIZE_160:
            if (zoneSize > 8000) {
                return FALSE;
            }
            break;
        case Map::MC_MAP_SIZE_200:
            if (zoneSize > 10000) {
                return FALSE;
            }
            break;
        case Map::MC_MAP_SIZE_300:
            if (zoneSize > 20000) {
                return FALSE;
            }
            break;
        case Map::MC_MAP_SIZE_400:
            if (zoneSize > 25000) {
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

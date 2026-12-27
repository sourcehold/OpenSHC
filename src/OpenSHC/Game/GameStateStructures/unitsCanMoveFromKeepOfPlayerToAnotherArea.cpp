#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Game {

    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00457A30
    // FUNCTION: STRONGHOLDCRUSADER 0x00457800
    BOOLEnum GameStateStructures::unitsCanMoveFromKeepOfPlayerToAnotherArea(int playerID)
    {
        int const keepTile
            = this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].tileEntry;
        int const signpostTile = this->mapAndTime.signpostEntryData[0].tile;
        if (DAT_TileMapState.PathConnectionLayer[keepTile] == 0) {
            return FALSE;
        }
        if (DAT_TileMapState.PathConnectionLayer[signpostTile] == 0) {
            return FALSE;
        }
        if (DAT_TileMapState.PathConnectionLayer[signpostTile] == DAT_TileMapState.PathConnectionLayer[keepTile]) {
            return TRUE;
        }
        return DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(playerID,
                   DAT_TileMapState.PathConnectionLayer[keepTile], DAT_TileMapState.PathConnectionLayer[signpostTile],
                   0)
            != 0;
    }

}
}

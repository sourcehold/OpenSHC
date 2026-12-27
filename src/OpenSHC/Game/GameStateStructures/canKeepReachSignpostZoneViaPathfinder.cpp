#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Game {

    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00457B20
    // FUNCTION: STRONGHOLDCRUSADER 0x004578F0
    BOOLEnum GameStateStructures::canKeepReachSignpostZoneViaPathfinder(int playerID, int param_2, int signpostSlot)
    {
        int const keepTile
            = this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].tileEntry;
        int const signpostTile
            = this->mapAndTime.signpostEntryData[DAT_TroopValueState.attackInfo.attackWaveSignposts[signpostSlot]].tile;
        if (DAT_TileMapState.PathConnectionLayer[keepTile] == 0) {
            return FALSE;
        }
        if (DAT_TileMapState.PathConnectionLayer[signpostTile] == 0) {
            return FALSE;
        }
        return DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(param_2,
                   DAT_TileMapState.PathConnectionLayer[keepTile], DAT_TileMapState.PathConnectionLayer[signpostTile],
                   2)
            != 0;
    }

}
}

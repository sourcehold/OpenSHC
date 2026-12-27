#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051AC20
        // FUNCTION: STRONGHOLDCRUSADER 0x0051A8A0
        int TroopValueState::findNearestDiggableMoatPoint(int unitID)
        {
            int const moatTile
                = DAT_TileMapState.findNearestFriendlyMoatTileForDigging(DAT_UnitsState.units[unitID].owner, unitID, 2);
            if (moatTile <= -1) {
                return 0;
            }
            int const result = DAT_TileMapState.setXYBasedOnMoatID(
                moatTile, 2, DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y);
            if (result <= 0) {
                return 0;
            }
            this->x = DAT_TileMapState.ALG_MoatXResult;
            this->y = DAT_TileMapState.ALG_MoatYResult;
            this->tile = DAT_TileMapState.moatResultTile;
            return result;
        }

    }
}
}

#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
        using Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051CF50
        // FUNCTION: STRONGHOLDCRUSADER 0x0051CBD0
        void TroopValueState::redeployArchersToDefensivePositions()
        {
            if (DAT_TroopValueState.attackInfo.unitsSentToKeepFlag
                || DAT_TroopValueState.attackInfo.reserveArcherCount <= 0) {
                return;
            }
            for (int index = 0; index < DAT_TroopValueState.attackInfo.archerPostCount; ++index) {
                int const postedUnitID = DAT_TroopValueState.attackInfo.archerPostUnitIDs[index];
                if (postedUnitID
                    && DAT_UnitsState.units[postedUnitID].uid == DAT_TroopValueState.attackInfo.archerPostUIDs[index]) {
                    continue;
                }
                int const tile = DAT_TroopValueState.attackInfo.archerPostTiles[index];
                if (!(DAT_TileMapState.LogicLayer[tile] & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE))) {
                    continue;
                }
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                --DAT_TroopValueState.attackInfo.reserveArcherCount;
                int const unitID = DAT_TroopValueState.attackInfo
                                       .reserveArcherUnitIDs[DAT_TroopValueState.attackInfo.reserveArcherCount];
                int const rowStartTile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                DAT_TroopValueState.attackInfo.archerPostUIDs[index] = DAT_UnitsState.units[unitID].uid;
                DAT_TroopValueState.attackInfo.archerPostUnitIDs[index] = unitID;
                DAT_UnitsState.units[unitID].state.generic = Map::Units::States::US_MOVE_TO_DESTINATION;
                DAT_UnitsState.setDestinationForUnit(unitID, tile - rowStartTile, y, 0);
            }
        }

    }
}
}

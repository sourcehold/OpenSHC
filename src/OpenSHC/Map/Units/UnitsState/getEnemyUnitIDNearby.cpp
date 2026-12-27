#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053CF00
        // FUNCTION: STRONGHOLDCRUSADER 0x0053CAE0
        int UnitsState::getEnemyUnitIDNearby(int unitID, int tileUnk, int unitHeight)
        {
            int _ownerPlayerID = this->units[unitID].owner;
            int _otherUnitID = DAT_TileMapState.UnitLayer[tileUnk];
            if (_otherUnitID == 0) {
                return 0;
            }
            for (int _visited = 0; _visited < 2000; ++_visited) {
                if (!this->units[_otherUnitID].dying && !this->units[_otherUnitID].isHidden
                    && this->units[_otherUnitID].moveRelatedFlag != 1) {
                    if (this->units[_otherUnitID].buildingHeight + this->units[_otherUnitID].terrainOrClimbHeight
                            <= unitHeight + MLRH_MAX_HEIGHT_DIFFERENCE
                        && this->units[_otherUnitID].buildingHeight + this->units[_otherUnitID].terrainOrClimbHeight
                            >= unitHeight - MLRH_MAX_HEIGHT_DIFFERENCE
                        && !this->shouldUnitsEngageInMelee(unitID, _otherUnitID)
                        && (DAT_GameState.mapAndTime.playerTeams[this->units[_otherUnitID].owner]
                                != DAT_GameState.mapAndTime.playerTeams[_ownerPlayerID]
                            || _ownerPlayerID == 0)) {
                        return _otherUnitID;
                    }
                }
                _otherUnitID = this->units[_otherUnitID].nextUnitOnTheSameTile;
                if (_otherUnitID <= 0) {
                    return 0;
                }
            }
            return 0;
        }

    }
}
}

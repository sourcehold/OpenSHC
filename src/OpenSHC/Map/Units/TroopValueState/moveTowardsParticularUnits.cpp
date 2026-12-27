#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051D890
        // FUNCTION: STRONGHOLDCRUSADER 0x0051D510
        void TroopValueState::moveTowardsParticularUnits(int tribeID)
        {
            int const selectedUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
            int targetUnitID
                = DAT_PathFindingState.findMostThreateningEnemyUnitNearby(DAT_TribesState.tribes[tribeID].owner,
                    DAT_UnitsState.units[selectedUnitID].x, DAT_UnitsState.units[selectedUnitID].y, AISD_THREAT_NEAR);
            if (!targetUnitID) {
                targetUnitID = DAT_PathFindingState.findMostThreateningEnemyUnitNearby(
                    DAT_TribesState.tribes[tribeID].owner, DAT_UnitsState.units[selectedUnitID].x,
                    DAT_UnitsState.units[selectedUnitID].y, AISD_THREAT_FAR);
                if (!targetUnitID) {
                    return;
                }
            }
            DAT_TribesState.giveTribeAnInstruction(tribeID, Map::Units::UIT_NO_TARGET, 0, 0, 0);
            DAT_TribesState.giveTribeMoveInstruction(tribeID, DAT_UnitsState.units[targetUnitID].x,
                DAT_UnitsState.units[targetUnitID].y, 0, 0, Map::Units::Instructions::UMSE_0);
        }

    }
}
}

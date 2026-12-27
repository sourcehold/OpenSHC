#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051D7D0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051D450
        BOOLEnum TroopValueState::moveTribeToNearbyGatehouse(int tribeID)
        {
            int const unitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
            int gatehouseID = DAT_PathFindingState.findNearestEnemyGatehouse(DAT_TribesState.tribes[tribeID].owner,
                DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, AISD_GATEHOUSE_NEAR);
            if (!gatehouseID) {
                gatehouseID = DAT_PathFindingState.findNearestEnemyGatehouse(DAT_TribesState.tribes[tribeID].owner,
                    DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, AISD_GATEHOUSE_FAR);
                if (!gatehouseID) {
                    return FALSE;
                }
            }
            DAT_TribesState.giveTribeAnInstruction(tribeID, Map::Units::UIT_NO_TARGET, 0, 0, 0);
            DAT_TribesState.giveTribeMoveInstruction(tribeID, DAT_BuildingsState.buildings[gatehouseID].defensePointX,
                DAT_BuildingsState.buildings[gatehouseID].defensePointY, 0, 0, Map::Units::Instructions::UMSE_0);
            return TRUE;
        }

    }
}
}

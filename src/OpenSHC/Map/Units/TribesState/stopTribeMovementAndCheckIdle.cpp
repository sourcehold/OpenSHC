#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // The tribe size is re-read every iteration (0x524906).
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00524CA0
        // FUNCTION: STRONGHOLDCRUSADER 0x00524890
        BOOLEnum TribesState::stopTribeMovementAndCheckIdle(int tribeID)
        {
            short* const tribeSize = &this->tribes[tribeID].size;
            int unitSelectionIndex = 0;
            int busyUnitCount = 0;
            while (unitSelectionIndex < *tribeSize) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, unitSelectionIndex);
                ++unitSelectionIndex;
                if (DAT_UnitsState.units[unitID].logicalState == ULS_NORMAL
                    && DAT_UnitsState.units[unitID].dying == 0) {
                    if (DAT_UnitsState.units[unitID].usingTeleport != 0
                        || DAT_UnitsState.units[unitID].isRopeClimbing != 0) {
                        ++busyUnitCount;
                    } else if (DAT_UnitsState.units[unitID].state.generic == States::US_MOVE_TO_DESTINATION) {
                        DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitID);
                        ++busyUnitCount;
                    }
                }
            }
            if (busyUnitCount != 0) {
                return FALSE;
            }
            return TRUE;
        }

    } // namespace Units
} // namespace Map
} // namespace OpenSHC

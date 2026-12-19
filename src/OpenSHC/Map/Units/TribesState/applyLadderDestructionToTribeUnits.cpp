#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00524E20
        void TribesState::applyLadderDestructionToTribeUnits(int tribeID)
        {
            for (int i = 0; i < this->tribes[tribeID].size;) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, i);
                ++i;
                if (DAT_UnitsState.units[unitID].logicalState == ULS_NORMAL
                    && DAT_UnitsState.units[unitID].dying == 0) {
                    if (DAT_UnitsState.units[unitID].usingTeleport != 0
                        || DAT_UnitsState.units[unitID].isRopeClimbing != 0
                        || DAT_UnitsState.units[unitID].tunnelerFinishedDigging == 2
                        || DAT_UnitsState.units[unitID].state.generic == States::US_MELEE_ATTACK) {
                        return;
                    }
                    BOOLEnum climbing;
                    if (this->tribes[tribeID].unknownBool02 != 0) {
                        climbing = DAT_UnitsState.computeLadderClimbPath(unitID, 0, 0, 0);
                    } else {
                        climbing = DAT_UnitsState.computeLadderClimbPath(unitID, 1, 0, 1);
                    }
                    if (climbing != FALSE) {
                        DAT_UnitsState.units[unitID].state.generic = States::US_DEATH_02 | States::US_STAND_UPUnk;
                    }
                }
            }
        }

    } // namespace Units
} // namespace Map
} // namespace OpenSHC

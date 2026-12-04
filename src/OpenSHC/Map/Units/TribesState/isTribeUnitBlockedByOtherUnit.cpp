#include "../../../Map.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::UnitLogicState;
        using Map::Units::States::UnitState;

        // FUNCTION: STRONGHOLDCRUSADER 0x00524B30
        BOOLEnum TribesState::isTribeUnitBlockedByOtherUnit(int param_1)
        {
            int unitSelectionIndex = 0;
            int const size = this->tribes[param_1].size;
            /*
              The skip is a goto to the top of the loop body, not a `continue`. A
              `continue` (or a `while (index < size)`) lets MSVC rotate the loop: the size
              test is copied in front of it as a guard and moved to the bottom. The
              original keeps the one test at the top, as this form does (89.5% -> 98.3% in
              quick_diff). One difference is left: ours computes `unitID * 0x490` again
              after the dying test, and the original computes it once. Writing the two
              tests as separate gotos, as a nested do-while, or as an else-if chain does
              not remove the second multiply.
             */
            for (;;) {
            nextUnit:
                if (unitSelectionIndex >= size) {
                    return FALSE;
                }
                int const unitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                    param_1, unitSelectionIndex);
                unitSelectionIndex = unitSelectionIndex + 1;
                if (DAT_UnitsState::instance.units[unitID].logicalState != Map::Units::ULS_NORMAL
                    || DAT_UnitsState::instance.units[unitID].dying != 0) {
                    goto nextUnit;
                }
                if (DAT_UnitsState::instance.units[unitID].usingTeleport != 0) {
                    return FALSE;
                }
                if (DAT_UnitsState::instance.units[unitID].field_0x413 != 0) {
                    return FALSE;
                }
                if (DAT_UnitsState::instance.units[unitID].tunnelerFinishedDigging == 2) {
                    return FALSE;
                }
                if (DAT_UnitsState::instance.units[unitID].state.generic == Map::Units::States::US_MELEE_ATTACK) {
                    return FALSE;
                }
                if (DAT_UnitsState::instance.units[unitID].laddermanIsInPosition != '\0') {
                    return FALSE;
                }
                int const otherUnitID
                    = (int)(short)DAT_TileMapState::instance.UnitLayer[DAT_UnitsState::instance.units[unitID].tile];
                if (otherUnitID != 0 && unitID != otherUnitID
                    && DAT_UnitsState::instance.units[otherUnitID].tunnelerFinishedDigging != 2) {
                    return TRUE;
                }
            }
        }

    }
}
}

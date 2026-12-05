#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00524B30
        BOOLEnum TribesState::isTribeUnitBlockedByOtherUnit(int tribeID)
        {
            int index = 0;
            int const size = this->tribes[tribeID].size;
        // a `continue` lets MSVC rotate the loop and copy the size test; the label before the loop keeps one test
        nextUnit:
            for (;;) {
                if (index >= size) {
                    return FALSE;
                }
                int const unitID = MACRO_CALL_MEMBER(TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, index);
                index++;
                if (DAT_UnitsState::instance.units[unitID].logicalState != ULS_NORMAL
                    || DAT_UnitsState::instance.units[unitID].dying) {
                    goto nextUnit;
                }
                if (DAT_UnitsState::instance.units[unitID].usingTeleport) {
                    return FALSE;
                }
                if (DAT_UnitsState::instance.units[unitID].field_0x413) {
                    return FALSE;
                }
                if (DAT_UnitsState::instance.units[unitID].tunnelerFinishedDigging == 2) {
                    return FALSE;
                }
                if (DAT_UnitsState::instance.units[unitID].state.generic == States::US_MELEE_ATTACK) {
                    return FALSE;
                }
                if (DAT_UnitsState::instance.units[unitID].laddermanIsInPosition) {
                    return FALSE;
                }
                int const otherUnitID
                    = DAT_TileMapState::instance.UnitLayer[DAT_UnitsState::instance.units[unitID].tile];
                if (otherUnitID != 0 && unitID != otherUnitID
                    && DAT_UnitsState::instance.units[otherUnitID].tunnelerFinishedDigging != 2) {
                    return TRUE;
                }
            }
        }

    } // namespace Units
} // namespace Map
} // namespace OpenSHC

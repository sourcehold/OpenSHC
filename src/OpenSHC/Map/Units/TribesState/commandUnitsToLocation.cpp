#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_CurrentTribeID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00526F00
        BOOLEnum TribesState::commandUnitsToLocation(
            int tribeID, uint destinationX, uint destinationY, undefined4 matchUnitSpeeds)
        {
            int index = 0;
            /*
              noneCommanded is set after the size test, and the empty tribe jumps to the
              shared `return FALSE`. The original keeps 1 in ebx (the flag, the index
              step, the rally flag and the return value all use it) and spills the tribe
              offset. With the flag set to TRUE in its declaration, the offset took ebx
              and every 1 was an immediate (80.2% in quick_diff, 90.3% now). Only
              register allocation is left: `this` and index swap edi and ebp (reg_scores
              gives both -61, so the symbol-id tiebreak decides), and the original stores
              the flag and spills the offset before the size test, ours around it. The
              empty-tribe exit reads neither.
             */
            BOOLEnum noneCommanded;
            if (this->tribes[tribeID].size <= 0) {
                goto noneCommandedExit;
            }
            noneCommanded = TRUE;
            // A do-while, not a for loop: `for (; index < size;)` reads the size with a separate
            // movzx and test where the original compares the field in memory (84.0% normalized).
            do {
                int const unitID
                    = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, index);
                ++index;
                if (DAT_UnitsState::instance.units[unitID].logicalState != Map::Units::ULS_NORMAL
                    || DAT_UnitsState::instance.units[unitID].dying != 0) {
                    continue;
                }
                short const goToRallyPoint = DAT_UnitsState::instance.units[unitID].goToRallyPoint;
                DAT_UnitsState::instance.units[unitID].rallyRelatedFlag = 0;
                if (goToRallyPoint != 0 || DAT_UnitsState::instance.units[unitID].isSelectable_OR_matchTime == 0) {
                    DAT_UnitsState::instance.units[unitID].rallyRelatedFlag = 1;
                    continue;
                }
                MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::setAxisBasedDistanceResult,
                    DAT_DirectionAlgorithmState::ptr)(destinationX, destinationY,
                    DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y);
                if (DAT_DirectionAlgorithmState::instance.distanceHigh <= 4) {
                    DAT_UnitsState::instance.units[unitID].rallyRelatedFlag = 1;
                    continue;
                }
                if (DAT_UnitsState::instance.units[unitID].movementType_OR_targetUnitID != 0
                    && DAT_UnitsState::instance
                            .units[DAT_UnitsState::instance.units[unitID]
                                    .targetedUnitID__OR__engineerMannedSiegeEngineRef]
                            .logicalState
                        == Map::Units::ULS_NORMAL) {
                    DAT_UnitsState::instance.units[unitID].rallyRelatedFlag = 1;
                    continue;
                }
                short const shootTarget = DAT_UnitsState::instance.units[unitID].shootTargetedUnit;
                if (shootTarget != 0 && this->tribes[DAT_CurrentTribeID::instance].countdown2 > 0
                    && DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_A_HARCHER
                    && DAT_UnitsState::instance.units[unitID].targetUID
                        == DAT_UnitsState::instance.units[shootTarget].uid) {
                    DAT_UnitsState::instance.units[unitID].rallyRelatedFlag = 1;
                    continue;
                }
                if (DAT_UnitsState::instance.units[unitID].state.generic == Map::Units::States::US_MELEE_ATTACK) {
                    DAT_UnitsState::instance.units[unitID].rallyRelatedFlag = 1;
                    continue;
                }
                if ((char)matchUnitSpeeds == 0) {
                    UnitTypeShort const unitType = DAT_UnitsState::instance.units[unitID].unitType;
                    if (unitType == Map::Units::UT_S_FBALLISTA || unitType == Map::Units::UT_S_CATAPULT
                        || unitType == Map::Units::UT_S_SHIELD || unitType == Map::Units::UT_S_TOWER
                        || unitType == Map::Units::UT_S_BATTERINGRAM) {
                        DAT_UnitsState::instance.units[unitID].rallyRelatedFlag = 1;
                        continue;
                    }
                }
                if (DAT_UnitsState::instance.units[unitID].engineerRelatedUnk != 0
                    && (DAT_UnitsState::instance.units[unitID].resourceToDeposit == 0
                        || DAT_UnitsState::instance.units[unitID].field_0x3c4 != 0)) {
                    DAT_UnitsState::instance.units[unitID].rallyRelatedFlag = 1;
                    continue;
                }
                DAT_UnitsState::instance.units[unitID].rallyRelatedFlag = 0;
                noneCommanded = FALSE;
            } while (index < this->tribes[tribeID].size);
            if (noneCommanded) {
            noneCommandedExit:
                return FALSE;
            }
            if ((char)matchUnitSpeeds != 0) {
                DAT_TribesState::instance.tribes[tribeID].freeUnitSpeeds = 0;
            }
            MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeMoveInstruction, this)(
                tribeID, destinationX, destinationY, 0, 0, Map::Units::Instructions::UMSE_0);
            return TRUE;
        }

    }
}
}

#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/TribesStateConstants.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00527320
        // FUNCTION: STRONGHOLDCRUSADER 0x00526F00
        BOOLEnum TribesState::commandUnitsToLocation(
            int tribeID, uint destinationX, uint destinationY, bool matchUnitSpeeds)
        {
            int index = 0;
            BOOLEnum noneCommanded;
            // match-driven: the dead address-taking gives noneCommanded a memory home, so the single TRUE store
            // stays in the entry block (ahead of the size test) and holds the constant 1 in ebx from there
            if (false) {
                void keepInMemory(BOOLEnum*);
                keepInMemory(&noneCommanded);
            }
            noneCommanded = TRUE;
            if (this->tribes[tribeID].size > 0) {
                do {
                    int const unitID = this->getUnitIDForIndexInTribe(tribeID, index);
                    ++index;
                    if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_NORMAL
                        || DAT_UnitsState.units[unitID].dying) {
                        continue;
                    }
                    short const goToRallyPoint = DAT_UnitsState.units[unitID].goToRallyPoint;
                    DAT_UnitsState.units[unitID].rallyRelatedFlag = FALSE;
                    if (goToRallyPoint != 0 || DAT_UnitsState.units[unitID].isSelectable_OR_matchTime == 0) {
                        DAT_UnitsState.units[unitID].rallyRelatedFlag = TRUE;
                        continue;
                    }
                    DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                        destinationX, destinationY, DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y);
                    if (DAT_DirectionAlgorithmState.distanceHigh <= TCMD_ALREADY_THERE) {
                        DAT_UnitsState.units[unitID].rallyRelatedFlag = TRUE;
                        continue;
                    }
                    if (DAT_UnitsState.units[unitID].chasedEnemyUnitID != 0
                        && DAT_UnitsState
                                .units[DAT_UnitsState.units[unitID].targetedUnitID__OR__engineerMannedSiegeEngineRef]
                                .logicalState
                            == Map::Units::ULS_NORMAL) {
                        DAT_UnitsState.units[unitID].rallyRelatedFlag = TRUE;
                        continue;
                    }
                    short const shootTarget = DAT_UnitsState.units[unitID].shootTargetedUnit;
                    if (shootTarget != 0 && this->tribes[OpenSHC::DAT_CurrentTribeID].shotFiredCountdown > 0
                        && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_A_HARCHER
                        && DAT_UnitsState.units[unitID].targetUID == DAT_UnitsState.units[shootTarget].uid) {
                        DAT_UnitsState.units[unitID].rallyRelatedFlag = TRUE;
                        continue;
                    }
                    if (DAT_UnitsState.units[unitID].state.generic == Map::Units::States::US_MELEE_ATTACK) {
                        DAT_UnitsState.units[unitID].rallyRelatedFlag = TRUE;
                        continue;
                    }
                    if (!matchUnitSpeeds) {
                        UnitTypeShort const unitType = DAT_UnitsState.units[unitID].unitType;
                        if (unitType == Map::Units::UT_S_FBALLISTA || unitType == Map::Units::UT_S_CATAPULT
                            || unitType == Map::Units::UT_S_SHIELD || unitType == Map::Units::UT_S_TOWER
                            || unitType == Map::Units::UT_S_BATTERINGRAM) {
                            DAT_UnitsState.units[unitID].rallyRelatedFlag = TRUE;
                            continue;
                        }
                    }
                    if (DAT_UnitsState.units[unitID].isOilDutyEngineer != 0
                        && (DAT_UnitsState.units[unitID].resourceToDeposit == 0
                            || DAT_UnitsState.units[unitID].isHeatingOil != 0)) {
                        DAT_UnitsState.units[unitID].rallyRelatedFlag = TRUE;
                        continue;
                    }
                    DAT_UnitsState.units[unitID].rallyRelatedFlag = FALSE;
                    noneCommanded = FALSE;
                } while (index < this->tribes[tribeID].size);
            }
            if (noneCommanded) {
                return FALSE;
            }
            if (matchUnitSpeeds) {
                DAT_TribesState.tribes[tribeID].freeUnitSpeeds = 0;
            }
            this->giveTribeMoveInstruction(tribeID, destinationX, destinationY, 0, 0, Map::Units::Instructions::UMSE_0);
            return TRUE;
        }

    }
}
}

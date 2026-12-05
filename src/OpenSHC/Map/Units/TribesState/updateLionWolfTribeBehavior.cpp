#include "../../../Map.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::SomeTribeBehaviorType;
        using Map::Units::UnitType;
        using Map::Units::Instructions::UnitMatchSpeedEnum;
        using UI::Enums::MenuViewType;
        using WindowsHelper::Enums::BOOLEnum;

        /*
          The same shape as updateCamelTribeBehavior: every branch above the behaviour
          dispatch ends in its own `ret 4` in the original, and the countdown, move order
          and update counter are ushorts compared sixteen bits wide.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x0052B110
        void TribesState::updateLionWolfTribeBehavior(int tribeID)
        {
            BOOLEnum const noTunnelers = MACRO_CALL_MEMBER(
                Map::Units::TribesState_Func::isTribeFreeOfTunnelingUnits, this)(tribeID, this->tribes[tribeID].uid);
            this->tribes[tribeID].unknownCounter01 = this->tribes[tribeID].unknownCounter01 + 1;
            this->tribes[tribeID].unkIsAnimalTribe = 1;
            if (this->tribes[tribeID].unknownCounter01 >= 8000) {
                this->tribes[tribeID].unknownCounter01 = 4000;
            }
            ushort const countdown = this->tribes[tribeID].countdown;
            if (countdown != 0) {
                if (countdown == 100) {
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::setStateForAllTribeUnits, this)(tribeID, 0xd0);
                    this->tribes[tribeID].unknownBool01 = 1;
                }
                return;
            }
            if (noTunnelers != FALSE
                && MACRO_CALL_MEMBER(Map::Units::TribesState_Func::spawnDeerLionOrRabbit, this)(
                       tribeID, 500, Map::Units::UT_LIONSHWOLF)
                    != FALSE) {
                this->tribes[tribeID].initialMoveOrderGiven = 1;
                this->tribes[tribeID].unknownAttackRelatedUpdateCounter = 0;
                return;
            }
            ushort const moveOrder = this->tribes[tribeID].initialMoveOrderGiven;
            if (moveOrder == 0) {
                int const targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
                this->tribes[tribeID].unknownAttackRelatedUpdateCounter = 0;
                this->tribes[tribeID].initialMoveOrderGiven = 2;
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeMoveInstruction, this)(tribeID,
                    DAT_UnitsState::instance.units[targetUnitID].x, DAT_UnitsState::instance.units[targetUnitID].y, 0,
                    0, Map::Units::Instructions::UMSE_0);
                this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                return;
            }
            if (moveOrder == 1) {
                this->tribes[tribeID].unknownAttackRelatedUpdateCounter = 0;
                this->tribes[tribeID].initialMoveOrderGiven = 2;
                MACRO_CALL_MEMBER(Map::WildlifeState_Func::findAndSetNewRallyPointForDeerAndLions,
                    DAT_WildlifeState::ptr)(tribeID, 2, 0);
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::standUpAllTribeUnits, this)(tribeID);
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeMoveInstruction, this)(tribeID,
                    this->tribes[tribeID].rallyPointArray[this->tribes[tribeID].currentRallyPointIndex][0],
                    this->tribes[tribeID].rallyPointArray[this->tribes[tribeID].currentRallyPointIndex][1], 0, 0,
                    Map::Units::Instructions::UMSE_0);
                this->tribes[tribeID].currentRallyPointIndex = this->tribes[tribeID].currentRallyPointIndex + 1;
                if (this->tribes[tribeID].currentRallyPointIndex >= this->tribes[tribeID].rallyPointCount) {
                    this->tribes[tribeID].rallyPointCount = 0;
                    this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                }
                this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                return;
            }
            if (DAT_GameCore::instance.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                this->tribes[tribeID].unknownCounter01 = 0;
                return;
            }
            if (this->tribes[tribeID].tribeBehaviorType == (SomeTribeBehaviorType)0) {
                if (this->tribes[tribeID].unknownAttackRelatedUpdateCounter++ == 0) {
                    MACRO_CALL_MEMBER(Map::WildlifeState_Func::findAndSetNewRallyPointForDeerAndLions,
                        DAT_WildlifeState::ptr)(tribeID, 2, 0);
                    if (this->tribes[tribeID].rallyPointCount > 0) {
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::standUpAllTribeUnits, this)(tribeID);
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::applyLadderDestructionToTribeUnits, this)(
                            tribeID);
                    }
                } else if (this->tribes[tribeID].unknownAttackRelatedUpdateCounter == 150) {
                    if (this->tribes[tribeID].unknownBool02 == 0) {
                        short const lastRallyPoint = this->tribes[tribeID].rallyPointCount;
                        if (lastRallyPoint > 0) {
                            MACRO_CALL_MEMBER(
                                Map::Units::TribesState_Func::giveUnitSelectionMoveInstructionNoMatchedSpeed, this)(
                                tribeID, this->tribes[tribeID].rallyPointArray[lastRallyPoint - 1][0],
                                this->tribes[tribeID].rallyPointArray[lastRallyPoint - 1][1], 0, 0);
                        }
                    }
                } else if (noTunnelers != FALSE) {
                    this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                    this->tribes[tribeID].unknownAttackRelatedUpdateCounter = 0;
                }
            } else if (this->tribes[tribeID].tribeBehaviorType == Map::Units::STBT_1) {
                this->tribes[tribeID].unknownAttackRelatedUpdateCounter
                    = this->tribes[tribeID].unknownAttackRelatedUpdateCounter + 1;
                if (this->tribes[tribeID].unknownAttackRelatedUpdateCounter == 300) {
                    this->tribes[tribeID].tribeBehaviorType = (SomeTribeBehaviorType)0;
                    this->tribes[tribeID].unknownAttackRelatedUpdateCounter = 0;
                }
            }
        }

    }
}
}

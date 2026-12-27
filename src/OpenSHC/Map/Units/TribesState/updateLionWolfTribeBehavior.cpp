#include "../TribesState.func.hpp"

#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Map/Units/Enums/TribeInitialMoveState.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/TribesStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052B530
        // FUNCTION: STRONGHOLDCRUSADER 0x0052B110
        void TribesState::updateLionWolfTribeBehavior(int tribeID)
        {
            BOOLEnum const allStopped = this->hasEveryTribeUnitStoppedWalking(tribeID, this->tribes[tribeID].uid);
            ++this->tribes[tribeID].hungerCounter;
            this->tribes[tribeID].isAnimalTribe = TRUE;
            if (this->tribes[tribeID].hungerCounter >= ANH_COUNTER_LIMIT) {
                this->tribes[tribeID].hungerCounter = ANH_COUNTER_RESET;
            }
            ushort const countdown = this->tribes[tribeID].recentlyAttackedCountdown;
            if (countdown != 0) {
                if (countdown == UF_TRIBE_RECENTLY_ATTACKED_TICKS) {
                    this->setStateForAllTribeUnits(tribeID, Map::Units::States::US_STOP_WALKING);
                    this->tribes[tribeID].isEnraged = TRUE;
                }
                return;
            }
            if (allStopped && this->spawnDeerLionOrRabbit(tribeID, HGI_LION, Map::Units::UT_LIONSHWOLF)) {
                this->tribes[tribeID].initialMoveOrderGiven = Map::Units::Enums::TIMS_GIVEN;
                this->tribes[tribeID].behaviorTickCounter = 0;
                return;
            }
            ushort const moveOrder = this->tribes[tribeID].initialMoveOrderGiven;
            if (moveOrder == Map::Units::Enums::TIMS_NOT_GIVEN) {
                int const targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
                this->tribes[tribeID].behaviorTickCounter = 0;
                this->tribes[tribeID].initialMoveOrderGiven = Map::Units::Enums::TIMS_ROAMING;
                this->giveTribeMoveInstruction(tribeID, DAT_UnitsState.units[targetUnitID].x,
                    DAT_UnitsState.units[targetUnitID].y, 0, 0, Map::Units::Instructions::UMSE_0);
                this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                return;
            }
            if (moveOrder == Map::Units::Enums::TIMS_GIVEN) {
                this->tribes[tribeID].behaviorTickCounter = 0;
                this->tribes[tribeID].initialMoveOrderGiven = Map::Units::Enums::TIMS_ROAMING;
                DAT_WildlifeState.findAndSetNewRallyPointForDeerAndLions(tribeID, 2, 0);
                this->standUpAllTribeUnits(tribeID);
                this->giveTribeMoveInstruction(tribeID,
                    this->tribes[tribeID].rallyPointArray[this->tribes[tribeID].currentRallyPointIndex][0],
                    this->tribes[tribeID].rallyPointArray[this->tribes[tribeID].currentRallyPointIndex][1], 0, 0,
                    Map::Units::Instructions::UMSE_0);
                ++this->tribes[tribeID].currentRallyPointIndex;
                if (this->tribes[tribeID].currentRallyPointIndex >= this->tribes[tribeID].rallyPointCount) {
                    this->tribes[tribeID].rallyPointCount = 0;
                    this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                }
                this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                return;
            }
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                this->tribes[tribeID].hungerCounter = 0;
                return;
            }
            if (this->tribes[tribeID].tribeBehaviorType == 0) {
                if (this->tribes[tribeID].behaviorTickCounter++ == 0) {
                    DAT_WildlifeState.findAndSetNewRallyPointForDeerAndLions(tribeID, 2, 0);
                    if (this->tribes[tribeID].rallyPointCount > 0) {
                        this->standUpAllTribeUnits(tribeID);
                        this->applyLadderDestructionToTribeUnits(tribeID);
                    }
                } else if (this->tribes[tribeID].behaviorTickCounter == ANDD_LION) {
                    if (this->tribes[tribeID].unknownBool02 == 0) {
                        short const lastRallyPoint = this->tribes[tribeID].rallyPointCount;
                        if (lastRallyPoint > 0) {
                            this->giveUnitSelectionMoveInstructionNoMatchedSpeed(tribeID,
                                this->tribes[tribeID].rallyPointArray[lastRallyPoint - 1][0],
                                this->tribes[tribeID].rallyPointArray[lastRallyPoint - 1][1], 0, 0);
                        }
                    }
                } else if (allStopped) {
                    this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                    this->tribes[tribeID].behaviorTickCounter = 0;
                }
            } else if (this->tribes[tribeID].tribeBehaviorType == Map::Units::STBT_1) {
                ++this->tribes[tribeID].behaviorTickCounter;
                if (this->tribes[tribeID].behaviorTickCounter == ANRT_LION) {
                    this->tribes[tribeID].tribeBehaviorType = 0;
                    this->tribes[tribeID].behaviorTickCounter = 0;
                }
            }
        }

    }
}
}

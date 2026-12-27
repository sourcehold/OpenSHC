#include "../TribesState.func.hpp"

#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Map/Units/Enums/TribeInitialMoveState.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/TribesStateConstants.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052BA50
        // FUNCTION: STRONGHOLDCRUSADER 0x0052B630
        void TribesState::updateCamelTribeBehavior(int tribeID)
        {
            BOOLEnum const allStopped = this->hasEveryTribeUnitStoppedWalking(tribeID, this->tribes[tribeID].uid);
            ++this->tribes[tribeID].hungerCounter;
            this->tribes[tribeID].isAnimalTribe = TRUE;
            if (this->tribes[tribeID].hungerCounter >= ANH_COUNTER_LIMIT) {
                this->tribes[tribeID].hungerCounter = ANH_COUNTER_RESET;
            }
            if (allStopped
                && this->trySpawnAdditionalWildlifeForTribe(
                    tribeID, HGI_CAMEL, WLDL_CAMELS, Map::Units::UT_CAMELSHBEAR)) {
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
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                this->tribes[tribeID].hungerCounter = 0;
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
            if (this->tribes[tribeID].tribeBehaviorType == 0) {
                if (this->tribes[tribeID].behaviorTickCounter++ == 0) {
                    DAT_WildlifeState.findAndSetNewRallyPointForDeerAndLions(tribeID, 2, 1);
                    if (this->tribes[tribeID].rallyPointCount > 0) {
                        this->standUpAllTribeUnits(tribeID);
                        int const lastRallyPoint = this->tribes[tribeID].rallyPointCount;
                        this->giveUnitSelectionMoveInstructionNoMatchedSpeed(tribeID,
                            this->tribes[tribeID].rallyPointArray[lastRallyPoint - 1][0],
                            this->tribes[tribeID].rallyPointArray[lastRallyPoint - 1][1], 0, 0);
                    }
                } else if (allStopped) {
                    this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                    this->tribes[tribeID].behaviorTickCounter = 0;
                }
            } else if (this->tribes[tribeID].tribeBehaviorType == Map::Units::STBT_1) {
                int timeout = ANRT_CAMEL;
                if (this->tribes[tribeID].hungerCounter <= ANH_CAMEL_EARLY_HUNGER) {
                    timeout = ANRT_CAMEL_EARLY;
                }
                ++this->tribes[tribeID].behaviorTickCounter;
                if (this->tribes[tribeID].behaviorTickCounter >= timeout) {
                    this->tribes[tribeID].tribeBehaviorType = 0;
                    this->tribes[tribeID].behaviorTickCounter = 0;
                }
            }
        }

    }
}
}

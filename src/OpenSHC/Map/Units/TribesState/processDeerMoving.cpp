#include "../../../Map.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using DE::SHCDE::eSFX;
        using Map::Units::SomeTribeBehaviorType;
        using Map::Units::UnitType;
        using Map::Units::Instructions::UnitMatchSpeedEnum;
        using UI::Enums::MenuViewType;
        using WindowsHelper::Enums::BOOLEnum;

        /*
          The same family as updateCamelTribeBehavior and updateRabbitTribeBehavior: the
          grid cell indexed in full at each read, each branch above the dispatch returning
          on its own, and the rally-point reads indexed inline rather than through a local.
          The three grid reads are in the order that gives the original's load order and
          registers (rocky tiles, lion count, marsh tiles, then the add).
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x0052AD50
        void TribesState::processDeerMoving(int tribeID)
        {
            int const targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            int const marshTiles = DAT_WildlifeState::instance
                                       .grid[DAT_UnitsState::instance.units[targetUnitID].x / 10]
                                            [DAT_UnitsState::instance.units[targetUnitID].y / 10]
                                       .marshTiles;
            int const rockyTiles = DAT_WildlifeState::instance
                                       .grid[DAT_UnitsState::instance.units[targetUnitID].x / 10]
                                            [DAT_UnitsState::instance.units[targetUnitID].y / 10]
                                       .rockyTiles;
            int const predatorCount = DAT_WildlifeState::instance
                                          .grid[DAT_UnitsState::instance.units[targetUnitID].x / 10]
                                               [DAT_UnitsState::instance.units[targetUnitID].y / 10]
                                          .field_0x48
                + DAT_WildlifeState::instance
                      .grid[DAT_UnitsState::instance.units[targetUnitID].x / 10]
                           [DAT_UnitsState::instance.units[targetUnitID].y / 10]
                      .lionCount;
            short const size = this->tribes[tribeID].size;
            this->tribes[tribeID].unkIsAnimalTribe = 1;
            if (size > 30) {
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::trimTribeToSize, this)(tribeID, 30);
                this->tribes[tribeID].herdMinSize = 15;
                this->tribes[tribeID].herdMaxSize = 60;
            } else {
                this->tribes[tribeID].herdMinSize = size / 2;
                this->tribes[tribeID].herdMaxSize = size * 2;
            }
            if (predatorCount != 0 && this->tribes[tribeID].predatorNearby == 0) {
                this->tribes[tribeID].predatorNearby = 1;
            }
            if (MACRO_CALL_MEMBER(Map::Units::TribesState_Func::spawnDeerLionOrRabbit, this)(
                    tribeID, 100, Map::Units::UT_ANTELOPESHDEER)
                != FALSE) {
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
                return;
            }
            if (this->tribes[tribeID].initialMoveOrderGiven == 0) {
                int const unitID = this->tribes[tribeID].selectionTargetUnitID;
                this->tribes[tribeID].initialMoveOrderGiven = 1;
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeMoveInstruction, this)(tribeID,
                    DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y, 0, 0,
                    Map::Units::Instructions::UMSE_0);
                this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                return;
            }
            if (DAT_GameCore::instance.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                this->tribes[tribeID].unknownCounter01 = 0;
                return;
            }
            ushort const predatorNearby = this->tribes[tribeID].predatorNearby;
            if (predatorNearby != 0) {
                if (predatorNearby == 1) {
                    MACRO_CALL_MEMBER(Map::WildlifeState_Func::findAndSetNewRallyPointForDeerAndLions,
                        DAT_WildlifeState::ptr)(tribeID, 5, 0);
                    if (this->tribes[tribeID].rallyPointCount <= 0) {
                        MACRO_CALL_MEMBER(Map::WildlifeState_Func::findAndSetNewRallyPointForDeerAndLions,
                            DAT_WildlifeState::ptr)(tribeID, 5, 1);
                    }
                    if (this->tribes[tribeID].rallyPointCount > 0) {
                        int const unitID = this->tribes[tribeID].selectionTargetUnitID;
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y,
                            DE::SHCDE::FX_DEER_RUN);
                        MACRO_CALL_MEMBER(
                            Map::Units::TribesState_Func::giveUnitSelectionMoveInstructionNoMatchedSpeed, this)(tribeID,
                            this->tribes[tribeID].rallyPointArray[this->tribes[tribeID].rallyPointCount - 1][0],
                            this->tribes[tribeID].rallyPointArray[this->tribes[tribeID].rallyPointCount - 1][1], 0, 0);
                    } else {
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::scatterTribeUnitsRandomly, this)(tribeID);
                    }
                }
                this->tribes[tribeID].predatorNearby = this->tribes[tribeID].predatorNearby + 1;
                if ((short)this->tribes[tribeID].predatorNearby >= 800) {
                    this->tribes[tribeID].predatorNearby = 0;
                }
                return;
            }
            if (this->tribes[tribeID].tribeBehaviorType == (SomeTribeBehaviorType)0) {
                if (marshTiles != 0) {
                    this->tribes[tribeID].wanderIntervalTicks = 200;
                }
                if (rockyTiles > 20) {
                    this->tribes[tribeID].wanderIntervalTicks = 200;
                }
                this->tribes[tribeID].unknownAttackRelatedUpdateCounter
                    = this->tribes[tribeID].unknownAttackRelatedUpdateCounter + 1;
                if ((short)this->tribes[tribeID].unknownAttackRelatedUpdateCounter
                    >= this->tribes[tribeID].wanderIntervalTicks) {
                    this->tribes[tribeID].unknownAttackRelatedUpdateCounter = 0;
                    this->tribes[tribeID].wanderIntervalTicks = (4 - (SEC_RNG::instance.currentNumber2 & 3)) * 200;
                    if (this->tribes[tribeID].rallyPointCount <= 0) {
                        MACRO_CALL_MEMBER(Map::WildlifeState_Func::findAndSetNewRallyPointForDeerAndLions,
                            DAT_WildlifeState::ptr)(tribeID, 5, 0);
                        return;
                    }
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::standUpAllTribeUnits, this)(tribeID);
                    MACRO_CALL_MEMBER(
                        Map::Units::TribesState_Func::giveUnitSelectionMoveInstructionNoMatchedSpeed, this)(tribeID,
                        this->tribes[tribeID].rallyPointArray[this->tribes[tribeID].currentRallyPointIndex][0],
                        this->tribes[tribeID].rallyPointArray[this->tribes[tribeID].currentRallyPointIndex][1], 0, 0);
                    this->tribes[tribeID].currentRallyPointIndex = this->tribes[tribeID].currentRallyPointIndex + 1;
                    if (this->tribes[tribeID].currentRallyPointIndex >= this->tribes[tribeID].rallyPointCount) {
                        this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                        this->tribes[tribeID].rallyPointCount = 0;
                    }
                }
            } else if (this->tribes[tribeID].tribeBehaviorType == Map::Units::STBT_1) {
                this->tribes[tribeID].unknownAttackRelatedUpdateCounter
                    = this->tribes[tribeID].unknownAttackRelatedUpdateCounter + 1;
                if (this->tribes[tribeID].unknownAttackRelatedUpdateCounter == 800) {
                    this->tribes[tribeID].unknownAttackRelatedUpdateCounter = 0;
                    this->tribes[tribeID].tribeBehaviorType = (SomeTribeBehaviorType)0;
                }
            }
        }

    }
}
}

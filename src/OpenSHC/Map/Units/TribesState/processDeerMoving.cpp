#include "../TribesState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Units/Enums/TribeInitialMoveState.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/TribesStateConstants.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052B170
        // FUNCTION: STRONGHOLDCRUSADER 0x0052AD50
        void TribesState::processDeerMoving(int tribeID)
        {
            int const targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            int const marshTiles = DAT_WildlifeState
                                       .grid[DAT_UnitsState.units[targetUnitID].x / Map::MC_MAP_SECTOR_SIZE]
                                            [DAT_UnitsState.units[targetUnitID].y / Map::MC_MAP_SECTOR_SIZE]
                                       .marshTiles;
            int const rockyTiles = DAT_WildlifeState
                                       .grid[DAT_UnitsState.units[targetUnitID].x / Map::MC_MAP_SECTOR_SIZE]
                                            [DAT_UnitsState.units[targetUnitID].y / Map::MC_MAP_SECTOR_SIZE]
                                       .rockyTiles;
            int const predatorCount = DAT_WildlifeState
                                          .grid[DAT_UnitsState.units[targetUnitID].x / Map::MC_MAP_SECTOR_SIZE]
                                               [DAT_UnitsState.units[targetUnitID].y / Map::MC_MAP_SECTOR_SIZE]
                                          .field_0x48
                + DAT_WildlifeState
                      .grid[DAT_UnitsState.units[targetUnitID].x / Map::MC_MAP_SECTOR_SIZE]
                           [DAT_UnitsState.units[targetUnitID].y / Map::MC_MAP_SECTOR_SIZE]
                      .lionCount;
            short const size = this->tribes[tribeID].size;
            this->tribes[tribeID].isAnimalTribe = TRUE;
            if (size > AHSL_MAX_HERD) {
                this->trimTribeToSize(tribeID, AHSL_MAX_HERD);
                this->tribes[tribeID].herdMinSize = AHSL_TRIMMED_MIN_SIZE;
                this->tribes[tribeID].herdMaxSize = AHSL_TRIMMED_MAX_SIZE;
            } else {
                this->tribes[tribeID].herdMinSize = size / AHSL_MIN_SIZE_DIVISOR;
                this->tribes[tribeID].herdMaxSize = size * AHSL_MAX_SIZE_MULTIPLIER;
            }
            if (predatorCount != 0 && this->tribes[tribeID].predatorNearby == 0) {
                this->tribes[tribeID].predatorNearby = 1;
            }
            if (this->spawnDeerLionOrRabbit(tribeID, HGI_DEER, Map::Units::UT_ANTELOPESHDEER)) {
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
                return;
            }
            if (this->tribes[tribeID].initialMoveOrderGiven == Map::Units::Enums::TIMS_NOT_GIVEN) {
                int const unitID = this->tribes[tribeID].selectionTargetUnitID;
                this->tribes[tribeID].initialMoveOrderGiven = Map::Units::Enums::TIMS_GIVEN;
                this->giveTribeMoveInstruction(tribeID, DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y,
                    0, 0, Map::Units::Instructions::UMSE_0);
                this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                return;
            }
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                this->tribes[tribeID].hungerCounter = 0;
                return;
            }
            short const predatorNearby = this->tribes[tribeID].predatorNearby;
            if (predatorNearby != 0) {
                if (predatorNearby == 1) {
                    DAT_WildlifeState.findAndSetNewRallyPointForDeerAndLions(tribeID, 5, 0);
                    if (this->tribes[tribeID].rallyPointCount <= 0) {
                        DAT_WildlifeState.findAndSetNewRallyPointForDeerAndLions(tribeID, 5, 1);
                    }
                    if (this->tribes[tribeID].rallyPointCount > 0) {
                        int const unitID = this->tribes[tribeID].selectionTargetUnitID;
                        DAT_SFXState.playSFXAtLocation(
                            DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, DE::SHCDE::FX_DEER_RUN);
                        this->giveUnitSelectionMoveInstructionNoMatchedSpeed(tribeID,
                            this->tribes[tribeID].rallyPointArray[this->tribes[tribeID].rallyPointCount - 1][0],
                            this->tribes[tribeID].rallyPointArray[this->tribes[tribeID].rallyPointCount - 1][1], 0, 0);
                    } else {
                        this->scatterTribeUnitsRandomly(tribeID);
                    }
                }
                ++this->tribes[tribeID].predatorNearby;
                if (this->tribes[tribeID].predatorNearby >= ANFT_DEER) {
                    this->tribes[tribeID].predatorNearby = 0;
                }
                return;
            }
            if (this->tribes[tribeID].tribeBehaviorType == 0) {
                if (marshTiles != 0) {
                    this->tribes[tribeID].wanderIntervalTicks = ANWT_DEER_ROUGH_TERRAIN;
                }
                if (rockyTiles > ANWT_ROCKY_TILES_FOR_ROUGH_TERRAIN) {
                    this->tribes[tribeID].wanderIntervalTicks = ANWT_DEER_ROUGH_TERRAIN;
                }
                ++this->tribes[tribeID].behaviorTickCounter;
                if (this->tribes[tribeID].behaviorTickCounter >= this->tribes[tribeID].wanderIntervalTicks) {
                    this->tribes[tribeID].behaviorTickCounter = 0;
                    this->tribes[tribeID].wanderIntervalTicks
                        = (ANWT_DEER_STEPS - (SEC_RNG.currentNumber2 & 3)) * ANWT_DEER_STEP;
                    if (this->tribes[tribeID].rallyPointCount <= 0) {
                        DAT_WildlifeState.findAndSetNewRallyPointForDeerAndLions(tribeID, 5, 0);
                        return;
                    }
                    this->standUpAllTribeUnits(tribeID);
                    this->giveUnitSelectionMoveInstructionNoMatchedSpeed(tribeID,
                        this->tribes[tribeID].rallyPointArray[this->tribes[tribeID].currentRallyPointIndex][0],
                        this->tribes[tribeID].rallyPointArray[this->tribes[tribeID].currentRallyPointIndex][1], 0, 0);
                    ++this->tribes[tribeID].currentRallyPointIndex;
                    if (this->tribes[tribeID].currentRallyPointIndex >= this->tribes[tribeID].rallyPointCount) {
                        this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                        this->tribes[tribeID].rallyPointCount = 0;
                    }
                }
            } else if (this->tribes[tribeID].tribeBehaviorType == Map::Units::STBT_1) {
                ++this->tribes[tribeID].behaviorTickCounter;
                if (this->tribes[tribeID].behaviorTickCounter == ANRT_DEER) {
                    this->tribes[tribeID].behaviorTickCounter = 0;
                    this->tribes[tribeID].tribeBehaviorType = 0;
                }
            }
        }

    }
}
}

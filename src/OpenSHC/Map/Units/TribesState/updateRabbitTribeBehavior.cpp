#include "../TribesState.func.hpp"

#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Units/Enums/TribeInitialMoveState.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/TribesStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052B7B0
        // FUNCTION: STRONGHOLDCRUSADER 0x0052B390
        void TribesState::updateRabbitTribeBehavior(int tribeID)
        {
            int const targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            int const rockyTiles = DAT_WildlifeState
                                       .grid[DAT_UnitsState.units[targetUnitID].x / Map::MC_MAP_SECTOR_SIZE]
                                            [DAT_UnitsState.units[targetUnitID].y / Map::MC_MAP_SECTOR_SIZE]
                                       .rockyTiles;
            int const marshTiles = DAT_WildlifeState
                                       .grid[DAT_UnitsState.units[targetUnitID].x / Map::MC_MAP_SECTOR_SIZE]
                                            [DAT_UnitsState.units[targetUnitID].y / Map::MC_MAP_SECTOR_SIZE]
                                       .marshTiles;
            BOOLEnum const allStopped = this->hasEveryTribeUnitStoppedWalking(tribeID, this->tribes[tribeID].uid);
            this->tribes[tribeID].isAnimalTribe = TRUE;
            int spawnInterval = HGI_RABBIT;
            if (DAT_GameState.mapAndTime.eventCountdownRabbitInfestation) {
                spawnInterval = HGI_RABBIT_INFESTATION;
            }
            this->spawnDeerLionOrRabbit(tribeID, spawnInterval, Map::Units::UT_RABBIT);
            if (this->tribes[tribeID].initialMoveOrderGiven == Map::Units::Enums::TIMS_NOT_GIVEN) {
                int const unitID = this->tribes[tribeID].selectionTargetUnitID;
                this->tribes[tribeID].initialMoveOrderGiven = Map::Units::Enums::TIMS_GIVEN;
                this->standUpAllTribeUnits(tribeID);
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
                    DAT_WildlifeState.findAndSetNewRallyPointForDeerAndLions(tribeID, 3, 0);
                    if (this->tribes[tribeID].rallyPointCount <= 0) {
                        DAT_WildlifeState.findAndSetNewRallyPointForDeerAndLions(tribeID, 3, 1);
                    }
                    this->standUpAllTribeUnits(tribeID);
                    this->scatterTribeUnitsRandomly(tribeID);
                }
                ++this->tribes[tribeID].predatorNearby;
                if (this->tribes[tribeID].predatorNearby >= ANFT_RABBIT) {
                    this->tribes[tribeID].predatorNearby = 0;
                }
                return;
            }
            if (this->tribes[tribeID].tribeBehaviorType == 0) {
                if (this->tribes[tribeID].behaviorTickCounter++ == 0) {
                    if (!DAT_WildlifeState.buildRallyPointPathForTribe(tribeID, 4)) {
                        DAT_WildlifeState.findAndSetNewRallyPointForDeerAndLions(tribeID, 2, 1);
                    }
                    if (this->tribes[tribeID].rallyPointCount > 0) {
                        this->standUpAllTribeUnits(tribeID);
                        this->applyLadderDestructionToTribeUnits(tribeID);
                    }
                } else if (this->tribes[tribeID].behaviorTickCounter == ANDD_RABBIT) {
                    short const lastRallyPoint = this->tribes[tribeID].rallyPointCount;
                    if (lastRallyPoint > 0) {
                        this->giveUnitSelectionMoveInstructionNoMatchedSpeed(tribeID,
                            this->tribes[tribeID].rallyPointArray[lastRallyPoint - 1][0],
                            this->tribes[tribeID].rallyPointArray[lastRallyPoint - 1][1], 0, 0);
                    }
                } else if (allStopped) {
                    this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                    this->tribes[tribeID].behaviorTickCounter = 0;
                }
            } else if (this->tribes[tribeID].tribeBehaviorType == Map::Units::STBT_1) {
                if (marshTiles != 0) {
                    this->tribes[tribeID].wanderIntervalTicks = ANWT_RABBIT_ROUGH_TERRAIN;
                } else if (rockyTiles > ANWT_ROCKY_TILES_FOR_ROUGH_TERRAIN) {
                    this->tribes[tribeID].wanderIntervalTicks = ANWT_RABBIT_ROUGH_TERRAIN;
                } else {
                    this->tribes[tribeID].wanderIntervalTicks = ANWT_RABBIT;
                }
                ++this->tribes[tribeID].behaviorTickCounter;
                if (this->tribes[tribeID].behaviorTickCounter >= this->tribes[tribeID].wanderIntervalTicks) {
                    this->tribes[tribeID].tribeBehaviorType = 0;
                    this->tribes[tribeID].behaviorTickCounter = 0;
                }
            }
        }

    }
}
}

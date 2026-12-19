#include "../TribesState.func.hpp"

#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Units/Enums/TribeInitialMoveState.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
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
            BOOLEnum const noTunnelers = this->isTribeFreeOfTunnelingUnits(tribeID, this->tribes[tribeID].uid);
            this->tribes[tribeID].unkIsAnimalTribe = TRUE;
            int spawnInterval = 80;
            if (DAT_GameState.mapAndTime.eventCountdownRabbitInfestation) {
                spawnInterval = 3;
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
                this->tribes[tribeID].unknownCounter01 = 0;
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
                if (this->tribes[tribeID].predatorNearby >= 3000) {
                    this->tribes[tribeID].predatorNearby = 0;
                }
                return;
            }
            if (this->tribes[tribeID].tribeBehaviorType == 0) {
                if (this->tribes[tribeID].unknownAttackRelatedUpdateCounter++ == 0) {
                    if (!DAT_WildlifeState.buildRallyPointPathForTribe(tribeID, 4)) {
                        DAT_WildlifeState.findAndSetNewRallyPointForDeerAndLions(tribeID, 2, 1);
                    }
                    if (this->tribes[tribeID].rallyPointCount > 0) {
                        this->standUpAllTribeUnits(tribeID);
                        this->applyLadderDestructionToTribeUnits(tribeID);
                    }
                } else if (this->tribes[tribeID].unknownAttackRelatedUpdateCounter == 150) {
                    short const lastRallyPoint = this->tribes[tribeID].rallyPointCount;
                    if (lastRallyPoint > 0) {
                        this->giveUnitSelectionMoveInstructionNoMatchedSpeed(tribeID,
                            this->tribes[tribeID].rallyPointArray[lastRallyPoint - 1][0],
                            this->tribes[tribeID].rallyPointArray[lastRallyPoint - 1][1], 0, 0);
                    }
                } else if (noTunnelers) {
                    this->tribes[tribeID].tribeBehaviorType = Map::Units::STBT_1;
                    this->tribes[tribeID].unknownAttackRelatedUpdateCounter = 0;
                }
            } else if (this->tribes[tribeID].tribeBehaviorType == Map::Units::STBT_1) {
                if (marshTiles != 0) {
                    this->tribes[tribeID].wanderIntervalTicks = 20;
                } else if (rockyTiles > 20) {
                    this->tribes[tribeID].wanderIntervalTicks = 20;
                } else {
                    this->tribes[tribeID].wanderIntervalTicks = 400;
                }
                ++this->tribes[tribeID].unknownAttackRelatedUpdateCounter;
                if (this->tribes[tribeID].unknownAttackRelatedUpdateCounter
                    >= this->tribes[tribeID].wanderIntervalTicks) {
                    this->tribes[tribeID].tribeBehaviorType = 0;
                    this->tribes[tribeID].unknownAttackRelatedUpdateCounter = 0;
                }
            }
        }

    }
}
}

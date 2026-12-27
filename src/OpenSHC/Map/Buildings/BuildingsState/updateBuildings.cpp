#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::Map::Buildings::BuildingLogicalState;
        using OpenSHC::Map::Buildings::BuildingType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00422E30
        // FUNCTION: STRONGHOLDCRUSADER 0x00422E20
        void BuildingsState::updateBuildings()
        {
            this->isFirstTickInLoop = DAT_GameCore.performedGameTicksThisLoop == 0;

            // Every 10 ticks the number of used building slots is recomputed
            if (DAT_GameState.gameTicksLoadBalancer % 10 == 5) {
                this->maxBuildingsCount = 0;
                for (DAT_CurrentBuildingID = 1; DAT_CurrentBuildingID < countof(this->buildings);
                    ++DAT_CurrentBuildingID) {
                    if (this->buildings[DAT_CurrentBuildingID].logicalState != 0) {
                        this->maxBuildingsCount = DAT_CurrentBuildingID + 1;
                    }
                }
            }

            this->structCount = 0;
            for (int playerID = 0; playerID < countof(DAT_AIVState.mapExtraInfo.playerTotalKillingPits); ++playerID) {
                DAT_AIVState.mapExtraInfo.playerTotalKillingPits[playerID] = 0;
                DAT_GameState.playerDataArray[playerID].dogCageCount = 0;
            }
            this->field_0x4 = 0;

            // The update functions of the building types use DAT_CurrentBuildingID
            for (DAT_CurrentBuildingID = 1; DAT_CurrentBuildingID < this->maxBuildingsCount; ++DAT_CurrentBuildingID) {
                if (this->buildings[DAT_CurrentBuildingID].logicalState == 0) {
                    continue;
                }
                ++this->structCount;
                if (this->buildings[DAT_CurrentBuildingID].logicalState == BLS_INITIAL) {
                    this->buildings[DAT_CurrentBuildingID].logicalState = BLS_NORMAL;
                    continue;
                }
                if (this->buildings[DAT_CurrentBuildingID].logicalState == BLS_REMOVE) {
                    this->deleteBuilding(DAT_CurrentBuildingID);
                    continue;
                }

                if (this->buildings[DAT_CurrentBuildingID].buildingType == BT_KILLINGPIT) {
                    ++DAT_AIVState.mapExtraInfo.playerTotalKillingPits[this->buildings[DAT_CurrentBuildingID].owner];
                }

                // Advance the animation
                if (this->buildings[DAT_CurrentBuildingID].renderAnimation != 0
                    && ++this->buildings[DAT_CurrentBuildingID].animStateCounter
                            - this->buildings[DAT_CurrentBuildingID].animStateCounterTracker
                        >= this->buildings[DAT_CurrentBuildingID].animAdvanceThrottle) {
                    this->buildings[DAT_CurrentBuildingID].animStateCounterTracker
                        = this->buildings[DAT_CurrentBuildingID].animStateCounter;
                    this->buildings[DAT_CurrentBuildingID].animationIndex
                        += this->buildings[DAT_CurrentBuildingID].animationIncrement;
                    this->buildings[DAT_CurrentBuildingID].animationActive = 1;
                } else {
                    this->buildings[DAT_CurrentBuildingID].animationActive = 0;
                }

                ++this->buildings[DAT_CurrentBuildingID].recruitTimer;
                if (this->buildings[DAT_CurrentBuildingID].recruitTimer >= 100) {
                    this->buildings[DAT_CurrentBuildingID].recruitTimer = 0;
                }
                ++this->buildings[DAT_CurrentBuildingID].timeAlive;
                int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
                if (this->buildings[DAT_CurrentBuildingID].workerLossCountdown != 0) {
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[owner] == -1
                        && DAT_GameSynchronyState.currentAIArray[owner] != 0) {
                        --this->buildings[DAT_CurrentBuildingID].workerLossCountdown;
                    } else {
                        this->buildings[DAT_CurrentBuildingID].workerLossCountdown = 0;
                    }
                }
                this->updateNeededEmployeeCount(DAT_CurrentBuildingID);
                if (this->buildings[DAT_CurrentBuildingID].field_0x194 > 0) {
                    --this->buildings[DAT_CurrentBuildingID].field_0x194;
                }
                DAT_GameState.playerDataArray[owner].populationCap
                    += this->buildings[DAT_CurrentBuildingID].numberOfPopulationProvided;

                // Building type specific update
                DAT_BuildingDefinedData.BuildingUpdateFunctions[this->buildings[DAT_CurrentBuildingID].buildingType]();
                if (this->buildings[DAT_CurrentBuildingID].logicalState == 0) {
                    continue;
                }

                if (DAT_TileMapState.viewHeightChangeState != 0
                    && this->buildings[DAT_CurrentBuildingID].gfxOffset != 0) {
                    DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
                }

                // Burning buildings take damage, grounds only burn for a while
                if (this->buildings[DAT_CurrentBuildingID].fireDuration != 0) {
                    if (DAT_GameState.gameTicksLoadBalancer % BFDM_TICKS_BETWEEN_DAMAGE == 5) {
                        int damage = BFDM_DEFAULT;
                        switch (this->buildings[DAT_CurrentBuildingID].buildingType) {
                        case BT_HOVEL:
                        case BT_WOODCUTTERSHUT:
                        case BT_HUNTERSHUT:
                        case BT_WHEATFARM:
                        case BT_HOPFARM:
                        case BT_APPLEFARM:
                        case BT_DAIRYFARM:
                            damage = BFDM_WOODEN_BUILDING;
                            break;
                        }
                        DAT_TileMapState.processDamageToBuilding(
                            this->buildings[DAT_CurrentBuildingID].currentTilePositionAdjusted,
                            this->buildings[DAT_CurrentBuildingID].x, this->buildings[DAT_CurrentBuildingID].y, damage,
                            0, this->buildings[DAT_CurrentBuildingID].ifFireThenResponsiblePlayer, FALSE, 0);
                        int const buildingType = this->buildings[DAT_CurrentBuildingID].buildingType;
                        if (buildingType == BT_PARADEGROUND
                            || (buildingType >= BT_CAMPGROUND && buildingType <= BT_PARADEGROUND5)) {
                            --this->buildings[DAT_CurrentBuildingID].currentHealth;
                            if (this->buildings[DAT_CurrentBuildingID].currentHealth < BGRD_GOES_OUT_BELOW) {
                                this->buildings[DAT_CurrentBuildingID].currentHealth = BGRD_HEALTH;
                                this->extinguishBuildingFire(DAT_CurrentBuildingID);
                                this->buildings[DAT_CurrentBuildingID].fireDuration = -1;
                            }
                        }
                    }
                    ++this->buildings[DAT_CurrentBuildingID].fireDuration;
                    this->spawnRandomFireEffectOnBuilding(
                        DAT_CurrentBuildingID, this->buildings[DAT_CurrentBuildingID].ifFireThenResponsiblePlayer);
                }

                // Siege engines of the AI are removed after a while
                if (this->buildings[DAT_CurrentBuildingID].unknownSiegeTentRelated01 == 2
                    && this->buildings[DAT_CurrentBuildingID].attackWave == 0
                    && (this->buildings[DAT_CurrentBuildingID].buildingType == BT_FIREBALLISTA
                        || this->buildings[DAT_CurrentBuildingID].buildingType == BT_CATAPULT)
                    && DAT_GameSynchronyState.currentPlayerFullIDArray[owner] == -1
                    && DAT_GameSynchronyState.currentAIArray[owner] != 0
                    && this->buildings[DAT_CurrentBuildingID].timeAlive > AISR_AFTER_TICKS) {
                    this->buildings[DAT_CurrentBuildingID].logicalState = BLS_REMOVE;
                }
                if (this->buildings[DAT_CurrentBuildingID].cooldownTimer != 0) {
                    --this->buildings[DAT_CurrentBuildingID].cooldownTimer;
                }
                for (int i = 0; i < countof(this->buildings[DAT_CurrentBuildingID].workers); ++i) {
                    this->buildings[DAT_CurrentBuildingID].workers[i] = 0;
                }
            }

            this->refreshAllFieldTiles = 0;
            this->miscDisplayLayersRebuilt = 0;
            this->freeBuildingSlots = countof(this->buildings) - this->structCount;
            if (this->tileGraphicsRefreshCountdown > 0) {
                --this->tileGraphicsRefreshCountdown;
            }
        }

    }
}
}

#include "../AIVState.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/AI/AIVStateConstants.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ED7A0
    // FUNCTION: STRONGHOLDCRUSADER 0x004ED410
    BOOLEnum AIVState::aiPlaceAIVBuilding(int playerID, int step, int isPausing)
    {
        int const aivID = DAT_GameState.playerDataArray[playerID].aivID;
        int x;
        int y;
        MappersEnum const mapper = (MappersEnum)this->aivs[aivID].aivBuildingSteps[step].buildingType;

        // when pausing, only hovels are built
        if (isPausing && mapper != Map::M_MAPPER_HOVEL) {
            return FALSE;
        }
        // disabled steps and steps without room are never built
        if (this->aivs[aivID].aivBuildingSteps[step].buildStatus == AIVBSS_disabled) {
            return FALSE;
        }
        if (this->aivs[aivID].aivBuildingSteps[step].buildStatus == AIVBSS_insufficient_roomUnk) {
            return FALSE;
        }
        if (this->aivs[aivID].aivBuildingSteps[step].buildStatus == AIVBSS_insufficient_resources
            && this->aivs[aivID].aivBuildingSteps[step].wait > 0) {
            // wait for more resources
            --this->aivs[aivID].aivBuildingSteps[step].wait;
            return FALSE;
        }
        if (this->aivs[aivID].aivBuildingSteps[step].buildStatus == AIVBSS_built) {
            if (DAT_GameState.playerDataArray[playerID].closestEnemyDistanceToTheLord
                < AIVBC_ENEMY_TOO_CLOSE_DISTANCE) {
                return FALSE;
            }
        } else if (!DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(mapper, playerID, FALSE)) {
            return FALSE;
        }
        if (DAT_BuildingsState.freeBuildingSlots < AIVBC_MIN_FREE_BUILDING_SLOTS) {
            return FALSE;
        }
        if (DAT_AICState.mapperIsWoodCuttersHutWhileNoWoodAvailable(playerID, mapper)) {
            return FALSE;
        }

        if (mapper == Map::M_MAPPER_MOAT) {
            if (this->aivs[aivID].aivBuildingSteps[step].buildStatus == AIVBSS_built
                && this->aivs[aivID].aivBuildingSteps[step].wait > 0) {
                --this->aivs[aivID].aivBuildingSteps[step].wait;
                return FALSE;
            }
            for (int i = 0; i < this->aivs[aivID].aivBuildingSteps[step].quantity; ++i) {
                int const tile
                    = this->aivs[aivID].locationsArray[this->aivs[aivID].aivBuildingSteps[step].location.tile.tile + i];
                DAT_TileMapState.planMoat(
                    playerID, tile, DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile]);
            }
            this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_built;
            this->aivs[aivID].aivBuildingSteps[step].wait = AIVSW_MOAT;
            return FALSE;
        }

        if (mapper == Map::M_MAPPER_PITCH_DITCH) {
            if (this->aivs[aivID].aivBuildingSteps[step].buildStatus == AIVBSS_built) {
                if (this->aivs[aivID].aivBuildingSteps[step].wait > 0) {
                    --this->aivs[aivID].aivBuildingSteps[step].wait;
                    return FALSE;
                }
                if (!DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(
                        Map::M_MAPPER_PITCH_DITCH, playerID, FALSE)) {
                    return FALSE;
                }
            }
            for (int i = 0; i < this->aivs[aivID].aivBuildingSteps[step].quantity; ++i) {
                int const tile
                    = this->aivs[aivID].locationsArray[this->aivs[aivID].aivBuildingSteps[step].location.tile.tile + i];
                y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                DAT_TileMapState.placeBuilding(playerID, x, y, Map::M_MAPPER_PITCH_DITCH,
                    DAT_TileMapState.getBuildingSizeForCommandBuildingType(Map::M_MAPPER_PITCH_DITCH),
                    // rotation 15 is a magic value: the building ends up with rotation 0
                    // unless DAT_TileMapState::skipPlacementCheck is set
                    15);
            }
            this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_built;
            this->aivs[aivID].aivBuildingSteps[step].wait = AIVSW_PITCH_DITCH;
            return FALSE;
        }

        // walls
        if (mapper == Map::M_MAPPER_WALL || mapper == Map::M_MAPPER_WOODWALL || mapper == Map::M_MAPPER_CRENAL
            || mapper == Map::M_MAPPER_CRENAL2) {
            if (this->aivs[aivID].aivBuildingSteps[step].buildStatus == AIVBSS_built) {
                if (this->aivs[aivID].aivBuildingSteps[step].wait > 0) {
                    --this->aivs[aivID].aivBuildingSteps[step].wait;
                    return FALSE;
                }
                if (DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_STONE] <= 0) {
                    // no stone, request some
                    if (DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[Game::Resources::RT_STONE]
                        > 0) {
                        return FALSE;
                    }
                    DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[Game::Resources::RT_STONE]
                        = AIVBC_STONE_TO_REQUEST;
                    return FALSE;
                }
            }
            for (int i = 0; i < this->aivs[aivID].aivBuildingSteps[step].quantity; ++i) {
                int const tile
                    = this->aivs[aivID].locationsArray[this->aivs[aivID].aivBuildingSteps[step].location.tile.tile + i];
                y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                DAT_TileMapState.prepareAreaForBuildingPlacement(playerID, x, y, mapper, 1);
                DAT_TileMapState.placeDefensiveStructureTile(playerID, x, y, mapper);
            }
            this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_built;
            this->aivs[aivID].aivBuildingSteps[step].wait = AIVSW_WALL;
            if (!DAT_TileMapState.illegalBuild) {
                return TRUE;
            }
        } else if (mapper == Map::M_MAPPER_STAIR1 || mapper == Map::M_MAPPER_STAIR2 || mapper == Map::M_MAPPER_STAIR3
            || mapper == Map::M_MAPPER_STAIR4 || mapper == Map::M_MAPPER_STAIR5 || mapper == Map::M_MAPPER_STAIR6) {
            if (this->aivs[aivID].aivBuildingSteps[step].buildStatus == AIVBSS_built
                && this->aivs[aivID].aivBuildingSteps[step].wait > 0) {
                --this->aivs[aivID].aivBuildingSteps[step].wait;
                return FALSE;
            }
            y = DAT_ViewportRenderState
                    .tileTranslationMatrix_YComponent[this->aivs[aivID].aivBuildingSteps[step].location.tile.tile];
            x = this->aivs[aivID].aivBuildingSteps[step].location.tile.tile
                - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
            DAT_TileMapState.prepareAreaForBuildingPlacement(playerID, x, y, mapper, 1);
            DAT_TileMapState.placeDefensiveStructureTile(playerID, x, y, mapper);
            this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_built;
            this->aivs[aivID].aivBuildingSteps[step].wait = AIVSW_STAIRS;
            if (!DAT_TileMapState.illegalBuild) {
                return TRUE;
            }
            this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_insufficient_resources;
            this->aivs[aivID].aivBuildingSteps[step].wait = AIVSW_STAIRS_FAILED;
        } else {
            if (DAT_AICState.shouldNotBeBuildingGranary(playerID, mapper)) {
                return FALSE;
            }
            if (DAT_AICState.shouldNotBeBuildingArmoury(playerID, mapper)) {
                return FALSE;
            }
            if (DAT_AICState.shouldNotBeBuildingHovel(playerID, mapper)) {
                return FALSE;
            }
            if (DAT_AICState.shouldNotBuildMarketArmoryGranaryBarracksMercenarypost(playerID, mapper)) {
                return FALSE;
            }
            if (DAT_AICState.shouldNotBuildKillingPits(playerID, mapper)) {
                return FALSE;
            }

            int const tile = this->aivs[aivID].aivBuildingSteps[step].location.tile.tile;
            y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
            int orientation = 15;
            if (mapper == Map::M_MAPPER_BARRACKS_ARAB || mapper == Map::M_MAPPER_BARRACKS_EURO
                || mapper == Map::M_MAPPER_ENGINEERS_GUILD || mapper == Map::M_MAPPER_TUNNELERS_GUILD
                || mapper == Map::M_MAPPER_OIL_SMELTER) {
                orientation = this->aivs[aivID].keepOrientation;
            } else if (mapper == Map::M_MAPPER_GATE_STONE1A || mapper == Map::M_MAPPER_GATE_STONE2A) {
                if (this->aivs[aivID].keepOrientation == 0 || this->aivs[aivID].keepOrientation == 4) {
                    orientation = 81;
                } else {
                    orientation = 80;
                }
            } else if (mapper == Map::M_MAPPER_GATE_STONE1B || mapper == Map::M_MAPPER_GATE_STONE2B) {
                if (this->aivs[aivID].keepOrientation == 2 || this->aivs[aivID].keepOrientation == 6) {
                    orientation = 81;
                } else {
                    orientation = 80;
                }
            } else if (mapper == Map::M_MAPPER_POLETURNER || mapper == Map::M_MAPPER_BLACKSMITH
                || mapper == Map::M_MAPPER_ARMOURER || mapper == Map::M_MAPPER_TANNER
                || mapper == Map::M_MAPPER_FLETCHER || mapper == Map::M_MAPPER_BAKER
                || mapper == Map::M_MAPPER_BREWER) {
                orientation = 8;
            } else if (mapper == Map::M_MAPPER_DRAWBRIDGE) {
                DAT_TileMapState.buildingPlacementFail = FALSE;
                DAT_TileMapState.checkDrawbridgePlacement(x, y);
                if (DAT_TileMapState.buildingPlacementFail) {
                    return FALSE;
                }
                orientation = DAT_TileMapState.uiBuildingRotation;
            }

            if (this->aivs[aivID].aivBuildingSteps[step].buildStatus == AIVBSS_built) {
                // rebuild a destroyed building
                int const buildingID = (short)DAT_TileMapState.BuildingLayer[tile];
                if ((short)DAT_BuildingsState.buildings[buildingID].buildingType
                    == DAT_BuildingsState.convertCommandBuildingTypeToBuildingType(mapper)) {
                    return FALSE;
                }
                if (DAT_GameState.playerDataArray[playerID].aiBuildingDestroyChoiceTracker == 0
                    && DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker == 0
                    && this->aivs[aivID].aivBuildingSteps[step].wait > 0) {
                    --this->aivs[aivID].aivBuildingSteps[step].wait;
                    return FALSE;
                }
                if (!DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(mapper, playerID, FALSE)) {
                    return FALSE;
                }
            }
            if (DAT_AICState.shouldWaitWithBuildingAPositiveFearFactor(playerID, mapper)) {
                return FALSE;
            }
            if (DAT_AICState.shouldWaitWithBuildingNegativeFearFactor(playerID, mapper)) {
                return FALSE;
            }

            if (orientation == 15) {
                DAT_TileMapState.DAT_TempBuildingRotation = 0;
            } else {
                DAT_TileMapState.DAT_TempBuildingRotation = orientation / 2;
            }
            int const buildingSize = DAT_TileMapState.getBuildingSizeForCommandBuildingType(mapper);
            DAT_TileMapState.prepareAreaForBuildingPlacement(playerID, x, y, mapper, buildingSize);
            // keep orientation is 0, 2, 4 or 6, halving it gives the index of the part offsets
            if (mapper == Map::M_MAPPER_BARRACKS_EURO || mapper == Map::M_MAPPER_BARRACKS_ARAB) {
                // the three fields in front of the barracks
                DAT_TileMapState.prepareAreaForBuildingPlacement(playerID,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][0].x + x,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][0].y + y, mapper,
                    buildingSize);
                DAT_TileMapState.prepareAreaForBuildingPlacement(playerID,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][1].x + x,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][1].y + y, mapper,
                    buildingSize);
                DAT_TileMapState.prepareAreaForBuildingPlacement(playerID,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][2].x + x,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][2].y + y, mapper,
                    buildingSize);
            } else if (mapper == Map::M_MAPPER_ENGINEERS_GUILD || mapper == Map::M_MAPPER_TUNNELERS_GUILD) {
                // the guild field
                DAT_TileMapState.prepareAreaForBuildingPlacement(playerID,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][1].x + x,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][1].y + y, mapper,
                    buildingSize);
            } else if (mapper == Map::M_MAPPER_OIL_SMELTER) {
                DAT_TileMapState.prepareAreaForBuildingPlacement(playerID,
                    DAT_TerrainDefinedData.OilSmelter_BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2].x + x,
                    DAT_TerrainDefinedData.OilSmelter_BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2].y + y,
                    mapper, buildingSize);
            }

            DAT_TileMapState.placeBuilding(
                playerID, x, y, mapper, DAT_TileMapState.getBuildingSizeForCommandBuildingType(mapper), orientation);
            int const placedID = DAT_TileMapState.placedBuildingID;
            if (!DAT_TileMapState.buildingPlacementFail) {
                DAT_BuildingsState.buildings[placedID].isAIVPlaced = 1;
                DAT_AICState.setupWorkshopProductionType(playerID, placedID);
            }
            if (!DAT_TileMapState.buildingPlacementFail) {
                this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_built;
            } else if (mapper == Map::M_MAPPER_WHEATFARM || mapper == Map::M_MAPPER_HOPSFARM
                || mapper == Map::M_MAPPER_APPLEFARM || mapper == Map::M_MAPPER_CATTLEFARM) {
                this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_insufficient_roomUnk;
            } else {
                this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_insufficient_resources;
            }
            this->aivs[aivID].aivBuildingSteps[step].wait
                = this->aivs[aivID].aivBuildingSteps[step].buildStatus == AIVBSS_built ? AIVSW_BUILDING_BUILT
                                                                                       : AIVSW_BUILDING_FAILED;
            if (!DAT_TileMapState.buildingPlacementFail) {
                return TRUE;
            }
        }
        return FALSE;
    }

}
}

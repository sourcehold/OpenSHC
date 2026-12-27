#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingFailReasonEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingPlacementFailState.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingPlacementWarning.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::BuildingFailReasonEnum;
    using OpenSHC::Map::Buildings::Enums::BPFS_BLOCKED;
    using OpenSHC::Map::Buildings::Enums::BPFS_NONE;
    using OpenSHC::Map::Buildings::Enums::BPFS_OFF_MAP;
    using OpenSHC::Map::Buildings::Enums::BPW_NONE;
    using OpenSHC::Map::Enums::CD_UNSPECIFIED;
    using OpenSHC::Map::LogicHelpers::L2_OASIS_GRASS;
    using OpenSHC::Map::LogicHelpers::L2_SCRUB;
    using OpenSHC::Map::LogicHelpers::L2_THICK_SCRUB;
    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
    using OpenSHC::Map::LogicHelpers::L_BOULDERS;
    using OpenSHC::Map::LogicHelpers::L_IRON;
    using OpenSHC::Map::LogicHelpers::L_OIL;
    using OpenSHC::Map::LogicHelpers::L_RIVER;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00503B30
    // FUNCTION: STRONGHOLDCRUSADER 0x005037B0
    void TileMapState::checkBuildingCanBePlacedHere(
        int playerID, uint x, uint y, MappersEnumShort commandBuildingType, int buildingSize)
    {
        int tileIndex;
        int part;
        uint const startX = x;
        uint const startY = y;
        int keepRangeBonus = 0;
        BOOLEnum sizeDefaulted = FALSE;
        if (buildingSize < 0) {
            buildingSize = 2;
            sizeDefaulted = TRUE;
        }
        this->buildingPlacementFail = BPFS_NONE;
        this->placementWarning = BPW_NONE;
        this->field_0x554944 = 0;
        this->uiBuildingRotation = CD_UNSPECIFIED;
        MappersEnum const command = (MappersEnum)commandBuildingType;
        this->buildingSpriteSheetID_1
            = DAT_BuildingDefinedData
                  .Building_SpriteSheet_ID_Array_1[DAT_BuildingsState.convertCommandBuildingTypeToBuildingType(command)]
                  .intValue;
        this->buildingSpriteID1 = DAT_BuildingsState.getSpriteID(command);
        this->buildingSpriteID2 = DAT_BuildingsState.getSpriteID2(command);
        this->buildingHeightLimit
            = DAT_BuildingDefinedData
                  .BuildingPlacement_HeightLimit[DAT_BuildingsState.convertCommandBuildingTypeToBuildingType(command)];
        this->buildingMaxHeightDifference
            = DAT_BuildingDefinedData.BuildingPlacement_MaxHeightDifference[DAT_BuildingsState
                    .convertCommandBuildingTypeToBuildingType(command)];
        this->buildingPlacementProperty_3
            = DAT_BuildingDefinedData
                  .BuildingPlacement_Property_3[DAT_BuildingsState.convertCommandBuildingTypeToBuildingType(command)];
        this->allowedOnRock = DAT_BuildingDefinedData.BuildingPlacement_AIAllowedOnRock[DAT_BuildingsState
                .convertCommandBuildingTypeToBuildingType(command)];
        if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
            || DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1
            || DAT_GameSynchronyState.currentAIArray[playerID] == 0) {
            this->allowedOnRock = 0;
        }
        this->buildingPlacementProperty_5
            = DAT_BuildingDefinedData
                  .BuildingPlacement_Property_5[DAT_BuildingsState.convertCommandBuildingTypeToBuildingType(command)];
        this->allowedOnMarsh = DAT_BuildingDefinedData.BuildingPlacement_AllowedOnMarsh[DAT_BuildingsState
                .convertCommandBuildingTypeToBuildingType(command)];
        this->allowedOnMoat = DAT_BuildingDefinedData.BuildingPlacement_AllowedOnMoat[DAT_BuildingsState
                .convertCommandBuildingTypeToBuildingType(command)];
        if (commandBuildingType == OpenSHC::Map::M_MAPPER_SIEGE_TOWER_BASE) {
            return;
        }
        int boulderCount = 0;
        int ironCount = 0;
        int oilCount = 0;
        int fertileCount = 0;
        int grassCount = 0;
        this->storeMinAndMaxHeightOfArea(x, y, buildingSize);
        if (!sizeDefaulted) {
            BOOLEnum checkSuitability = TRUE;
            switch (commandBuildingType) {
            case OpenSHC::Map::M_MAPPER_WOODSMAN:
            case OpenSHC::Map::M_MAPPER_OXENBASE:
            case OpenSHC::Map::M_MAPPER_QUARRY:
            case OpenSHC::Map::M_MAPPER_TUNNEL:
            case OpenSHC::Map::M_MAPPER_TUNNEL_CONSTRUCTION:
            case OpenSHC::Map::M_MAPPER_WHEATFARM:
            case OpenSHC::Map::M_MAPPER_HOPSFARM:
            case OpenSHC::Map::M_MAPPER_APPLEFARM:
            case OpenSHC::Map::M_MAPPER_CATTLEFARM:
            case OpenSHC::Map::M_MAPPER_IRON_MINE:
            case OpenSHC::Map::M_MAPPER_PITCH_WORKINGS:
            case OpenSHC::Map::M_MAPPER_QUARRYPILE:
            case OpenSHC::Map::M_MAPPER_POND1:
            case OpenSHC::Map::M_MAPPER_POND2_SMALL:
            case OpenSHC::Map::M_MAPPER_POND3_LARGE1:
            case OpenSHC::Map::M_MAPPER_POND4_LARGE2:
                checkSuitability = FALSE;
                break;
            case OpenSHC::Map::M_MAPPER_STORES:
            case OpenSHC::Map::M_MAPPER_GRANARY:
            case OpenSHC::Map::M_MAPPER_ARMOURY:
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                    tileIndex = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(tileIndex, buildingSize);
                        if (DAT_PathFindingState.isEnemyUnitWithinDistance(
                                playerID, this->buildingX + x, this->buildingY + y, PLED_UNIT_STORAGE)) {
                            this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_CLOSE_TO_ENEMY;
                            this->buildingPlacementFail = BPFS_BLOCKED;
                            break;
                        }
                        tileIndex++;
                    } while (tileIndex < this->constructionTileCount);
                }
                break;
            case OpenSHC::Map::M_MAPPER_DOG_CAGE:
                if (DAT_GameState.playerDataArray[playerID].dogCageCount >= BCLM_DOG_CAGES) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                    this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_MANY_DOG_CAGES;
                    return;
                }
            case OpenSHC::Map::M_MAPPER_KILLING_PIT:
            case OpenSHC::Map::M_MAPPER_PITCH_DITCH:
            case OpenSHC::Map::M_MAPPER_DRAWBRIDGE:
                keepRangeBonus = CBRG_TRAP_BONUS;
            case OpenSHC::Map::M_MAPPER_GATEHOUSE:
            case OpenSHC::Map::M_MAPPER_GATE_MAIN:
            case OpenSHC::Map::M_MAPPER_GATE_INNER:
            case OpenSHC::Map::M_MAPPER_GATE_WOOD:
            case OpenSHC::Map::M_MAPPER_GATE_POSTERN:
            case OpenSHC::Map::M_MAPPER_MOAT:
            case OpenSHC::Map::M_MAPPER_ANTIMOAT:
            case OpenSHC::Map::M_MAPPER_TOWER1:
            case OpenSHC::Map::M_MAPPER_TOWER2:
            case OpenSHC::Map::M_MAPPER_TOWER3:
            case OpenSHC::Map::M_MAPPER_TOWER4:
            case OpenSHC::Map::M_MAPPER_TOWER5:
            case OpenSHC::Map::M_MAPPER_GATE_WOOD1A:
            case OpenSHC::Map::M_MAPPER_GATE_WOOD1B:
            case OpenSHC::Map::M_MAPPER_GATE_WOOD1C:
            case OpenSHC::Map::M_MAPPER_GATE_WOOD1D:
            case OpenSHC::Map::M_MAPPER_GATE_STONE1A:
            case OpenSHC::Map::M_MAPPER_GATE_STONE1B:
            case OpenSHC::Map::M_MAPPER_GATE_STONE2A:
            case OpenSHC::Map::M_MAPPER_GATE_STONE2B:
                if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR) {
                    if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                        break;
                    }
                    int distance;
                    int range;
                    if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                        if (DAT_GameSynchronyState.isAIPlayer(playerID)) {
                            distance = PLED_UNIT_MULTIPLAYER;
                            range = PLED_BUILDING_MULTIPLAYER;
                        } else {
                            distance = PLED_UNIT_MULTIPLAYER;
                            range = PLED_BUILDING_MULTIPLAYER;
                        }
                    } else {
                        distance = PLED_UNIT_SOLITARY;
                        range = PLED_BUILDING_SOLITARY;
                    }
                    BOOLEnum siteClear;
                    tileIndex = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(tileIndex, buildingSize);
                        if (DAT_PathFindingState.isEnemyUnitWithinDistance(
                                playerID, this->buildingX + x, this->buildingY + y, distance)) {
                            this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_CLOSE_TO_ENEMY;
                            siteClear = FALSE;
                            break;
                        }
                        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                            if (DAT_PathFindingState.isOpponentBuildingInRange(
                                    playerID, this->buildingX + x, this->buildingY + y, range, -1, -1, -1)) {
                                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_CLOSE_TO_ENEMY;
                                siteClear = FALSE;
                                break;
                            }
                            if (DAT_PathFindingState.isTileInRangeOfKeepRange(playerID, this->buildingX + x,
                                    this->buildingY + y, this->getCastleBuildRangeForMapSize() + keepRangeBonus)) {
                                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_FAR_FROM_CASTLE;
                                siteClear = FALSE;
                                break;
                            }
                            siteClear = TRUE;
                        } else {
                            siteClear = TRUE;
                        }
                        tileIndex++;
                    } while (tileIndex < this->constructionTileCount);
                    if (DAT_PathFindingState.isSignPostWithinDistance(
                            x, y, DAT_GameState.mapAndTime.signpostNoBuildDistance + SNBD_PLACEMENT_MARGIN)) {
                        this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_CLOSE_TO_SIGNPOST;
                    } else if (siteClear) {
                        break;
                    }
                    this->buildingPlacementFail = BPFS_BLOCKED;
                    if (this->buildingPlacementFailReason
                        == OpenSHC::Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE) {
                        this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_FAR_FROM_CASTLE;
                    }
                } else {
                    tileIndex = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(tileIndex, buildingSize);
                        if (DAT_PathFindingState.isOpponentBuildingInRange(
                                playerID, this->buildingX + x, this->buildingY + y, PLED_BUILDING_EDITOR, -1, -1, -1)) {
                            this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_CLOSE_TO_ENEMY;
                            this->buildingPlacementFail = BPFS_BLOCKED;
                            break;
                        }
                        tileIndex++;
                    } while (tileIndex < this->constructionTileCount);
                }
                break;
            case OpenSHC::Map::M_MAPPER_CATAPULT:
            case OpenSHC::Map::M_MAPPER_TREBUCHET:
            case OpenSHC::Map::M_MAPPER_SIEGE_TOWER:
            case OpenSHC::Map::M_MAPPER_BATTERING_RAM:
            case OpenSHC::Map::M_MAPPER_PORTABLE_SHIELD:
            case OpenSHC::Map::M_MAPPER_ARAB_BALLISTA:
                if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR
                    && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT) {
                    tileIndex = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(tileIndex, buildingSize);
                        if (DAT_PathFindingState.isEnemyUnitWithinDistance(
                                playerID, this->buildingX + x, this->buildingY + y, PLED_UNIT_SIEGE_ENGINE)) {
                            this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_CLOSE_TO_ENEMY;
                            this->buildingPlacementFail = BPFS_BLOCKED;
                            break;
                        }
                        tileIndex++;
                    } while (tileIndex < this->constructionTileCount);
                }
                break;
            default:
                if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR
                    && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT) {
                    int const distance = DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                        ? PLED_UNIT_MULTIPLAYER
                        : PLED_UNIT_SOLITARY;
                    BOOLEnum noEnemyNearby = TRUE;
                    tileIndex = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(tileIndex, buildingSize);
                        if (DAT_PathFindingState.isEnemyUnitWithinDistance(
                                playerID, this->buildingX + x, this->buildingY + y, distance)) {
                            this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_CLOSE_TO_ENEMY;
                            noEnemyNearby = FALSE;
                            break;
                        }
                        tileIndex++;
                    } while (tileIndex < this->constructionTileCount);
                    if (DAT_PathFindingState.isSignPostWithinDistance(
                            x, y, DAT_GameState.mapAndTime.signpostNoBuildDistance + SNBD_PLACEMENT_MARGIN)) {
                        this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_CLOSE_TO_SIGNPOST;
                        this->buildingPlacementFail = BPFS_BLOCKED;
                    } else if (!noEnemyNearby) {
                        this->buildingPlacementFail = BPFS_BLOCKED;
                    }
                }
                break;
            }
            if (checkSuitability && this->buildingPlacementFail == BPFS_NONE) {
                tileIndex = 0;
                do {
                    this->getBuildingSizeIndexMappingData(tileIndex, buildingSize);
                    if (DAT_PathFindingState.isEnemyStructureWithinDistance(
                            playerID, this->buildingX + x, this->buildingY + y, PLED_ENEMY_STRUCTURE)) {
                        this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_CLOSE_TO_ENEMY;
                        this->buildingPlacementFail = BPFS_BLOCKED;
                        break;
                    }
                    tileIndex++;
                } while (tileIndex < this->constructionTileCount);
            }
        }
        if (commandBuildingType == OpenSHC::Map::M_MAPPER_DRAWBRIDGE && this->buildingMaxHeight > 12) {
            this->buildingPlacementFail = BPFS_BLOCKED;
        }
        tileIndex = 0;
        do {
            this->getBuildingSizeIndexMappingData(tileIndex, buildingSize);
            uint const tileX = this->buildingX + x;
            uint const tileY = this->buildingY + y;
            if (!DAT_ViewportRenderState.xyAreValid(tileX, tileY)) {
                this->buildingPlacementFail = BPFS_OFF_MAP;
                return;
            }
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            uint const logic = this->LogicLayer[tile];
            if ((logic & (L_BORDER | L_BORDER_EDGE)) != 0) {
                this->buildingPlacementFail = BPFS_OFF_MAP;
                return;
            }
            if ((logic & L_BOULDERS) != 0) {
                boulderCount++;
            }
            if ((logic & L_IRON) != 0) {
                ironCount++;
            }
            if ((logic & L_OIL) != 0) {
                oilCount++;
            }
            if ((logic & L_RIVER) == 0) {
                char const logic2 = this->Logic2Layer[tile];
                if ((logic2 & L2_OASIS_GRASS) != 0) {
                    fertileCount++;
                    grassCount++;
                }
                if ((logic2 & L2_THICK_SCRUB) != 0) {
                    fertileCount++;
                    grassCount++;
                }
                if ((logic2 & L2_SCRUB) != 0) {
                    fertileCount++;
                }
            }
            if (this->isBuildingPlacementAllowedAtTile(tile, playerID, command, FALSE)) {
                this->buildingPlacementFail = BPFS_BLOCKED;
            }
            tileIndex++;
        } while (tileIndex < this->constructionTileCount);
        short const commandShort = commandBuildingType;
        if (commandShort == OpenSHC::Map::M_MAPPER_CATTLEFARM || commandShort == OpenSHC::Map::M_MAPPER_WHEATFARM
            || commandShort == OpenSHC::Map::M_MAPPER_HOPSFARM || commandShort == OpenSHC::Map::M_MAPPER_APPLEFARM) {
            if (fertileCount < this->constructionTileCount) {
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_FARM_NOT_ON_OASIS;
                this->buildingPlacementFail = BPFS_BLOCKED;
                return;
            }
            if (grassCount < RSRQ_FARM_GRASS) {
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_NOT_FERTILE_ENOUGH;
                this->buildingPlacementFail = BPFS_BLOCKED;
            }
            return;
        }
        if (commandShort == OpenSHC::Map::M_MAPPER_QUARRY) {
            if (boulderCount < RSRQ_QUARRY_BOULDER_TILES) {
                this->buildingPlacementFail = BPFS_BLOCKED;
            }
            return;
        }
        if (commandShort == OpenSHC::Map::M_MAPPER_KEEP1 || commandShort == OpenSHC::Map::M_MAPPER_KEEP2
            || commandShort == OpenSHC::Map::M_MAPPER_KEEP3) {
            int const keepIndex = command - OpenSHC::Map::M_MAPPER_KEEP1;
            for (part = 0; part < countof(DAT_TerrainDefinedData.keepDoorOffsets[0][0]); ++part) {
                if (!DAT_ViewportRenderState.xyAreValid(
                        DAT_TerrainDefinedData.keepDoorOffsets[keepIndex][0][part].x + x,
                        DAT_TerrainDefinedData.keepDoorOffsets[keepIndex][0][part].y + y)) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                int const tile
                    = DAT_ViewportRenderState
                          .translationMatrix[DAT_TerrainDefinedData.keepDoorOffsets[keepIndex][0][part].y + y]
                          .addXgetTile
                    + DAT_TerrainDefinedData.keepDoorOffsets[keepIndex][0][part].x + x;
                if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                if (this->isBuildingPlacementAllowedAtTile(tile, playerID, command, FALSE)) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
            }
            x += DAT_TerrainDefinedData.keepOutbuildingOffsets_0x384[keepIndex][0].xOffset;
            y += DAT_TerrainDefinedData.keepOutbuildingOffsets_0x384[keepIndex][0].yOffset;
            tileIndex = 0;
            do {
                this->getBuildingSizeIndexMappingData(tileIndex, 7);
                uint const tileY = this->buildingY + y;
                uint const tileX = this->buildingX + x;
                if (tileX > MC_MAP_XY_LIMIT_INCLUSIVE || tileY > MC_MAP_XY_LIMIT_INCLUSIVE
                    || DAT_ViewportRenderState.validTiles[tileY * MC_MAP_XY_LIMIT + tileX] == 0) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
                if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                if (this->isBuildingPlacementAllowedAtTile(tile, playerID, command, FALSE)) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
                tileIndex++;
            } while (tileIndex < this->constructionTileCount);
            x = DAT_TerrainDefinedData.keepOutbuildingOffsets_0x3e4[keepIndex][0].xOffset + startX;
            y = DAT_TerrainDefinedData.keepOutbuildingOffsets_0x3e4[keepIndex][0].yOffset + startY;
            tileIndex = 0;
            do {
                this->getBuildingSizeIndexMappingData(tileIndex, 5);
                if (!DAT_ViewportRenderState.xyAreValid(x + this->buildingX, this->buildingY + y)) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
                if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                if (this->isBuildingPlacementAllowedAtTile(tile, playerID, command, FALSE)) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
                tileIndex++;
            } while (tileIndex < this->constructionTileCount);
            return;
        }
        if (commandShort == OpenSHC::Map::M_MAPPER_GATE_WOOD1A || commandShort == OpenSHC::Map::M_MAPPER_GATE_WOOD1B
            || commandShort == OpenSHC::Map::M_MAPPER_GATE_WOOD1C
            || commandShort == OpenSHC::Map::M_MAPPER_GATE_WOOD1D) {
            int const gateIndex = command - OpenSHC::Map::M_MAPPER_GATE_WOOD1A;
            x += DAT_TerrainDefinedData.gateTowerChecks[gateIndex].x1;
            y += DAT_TerrainDefinedData.gateTowerChecks[gateIndex].y1;
            tileIndex = 0;
            do {
                this->getBuildingSizeIndexMappingData(tileIndex, 3);
                if (!DAT_ViewportRenderState.xyAreValid(this->buildingX + x, this->buildingY + y)) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
                if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                if (this->isBuildingPlacementAllowedAtTile(tile, playerID, command, FALSE)) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
                tileIndex++;
            } while (tileIndex < this->constructionTileCount);
            x = DAT_TerrainDefinedData.gateTowerChecks[gateIndex].x2 + startX;
            y = DAT_TerrainDefinedData.gateTowerChecks[gateIndex].y2 + startY;
            tileIndex = 0;
            do {
                this->getBuildingSizeIndexMappingData(tileIndex, 3);
                if (!DAT_ViewportRenderState.xyAreValid(x + this->buildingX, this->buildingY + y)) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
                if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                if (this->isBuildingPlacementAllowedAtTile(tile, playerID, command, FALSE)) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
                tileIndex++;
            } while (tileIndex < this->constructionTileCount);
            for (part = 0; part < countof(DAT_TerrainDefinedData.gateHouseTiles[0]); ++part) {
                if (!DAT_ViewportRenderState.xyAreValid(startX
                            + DAT_TerrainDefinedData.gateHouseTiles[command - OpenSHC::Map::M_MAPPER_GATE_WOOD1A][part]
                                .x,
                        DAT_TerrainDefinedData.gateHouseTiles[command - OpenSHC::Map::M_MAPPER_GATE_WOOD1A][part].y
                            + startY)) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                int const tile
                    = DAT_ViewportRenderState
                          .translationMatrix[DAT_TerrainDefinedData
                                                 .gateHouseTiles[command - OpenSHC::Map::M_MAPPER_GATE_WOOD1A][part]
                                                 .y
                              + startY]
                          .addXgetTile
                    + DAT_TerrainDefinedData.gateHouseTiles[command - OpenSHC::Map::M_MAPPER_GATE_WOOD1A][part].x
                    + startX;
                if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                if (this->isBuildingPlacementAllowedAtTile(tile, playerID, command, FALSE)) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
            }
            return;
        }
        if (commandShort == OpenSHC::Map::M_MAPPER_IRON_MINE) {
            if (ironCount < RSRQ_IRON_MINE_IRON_TILES) {
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_NOT_IRON_ORE;
                this->buildingPlacementFail = BPFS_BLOCKED;
            }
            return;
        }
        if (commandShort == OpenSHC::Map::M_MAPPER_PITCH_WORKINGS) {
            if (oilCount < 1) {
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_NOT_OIL_MARSH;
                this->buildingPlacementFail = BPFS_BLOCKED;
            }
            return;
        }
        if (commandShort == OpenSHC::Map::M_MAPPER_STORES) {
            if (DAT_GameState.playerDataArray[playerID]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                    .id
                == 0) {
                return;
            }
            if (DAT_BuildingsState.getEmptyBuildingCount(playerID, OpenSHC::Map::Buildings::BT_STOCKPILE)
                >= BCLM_EMPTY_STOCKPILES) {
                this->buildingPlacementFail = BPFS_BLOCKED;
                return;
            }
            if (DAT_BuildingsState.hasBuildingAsNeighbour(
                    playerID, x, y, buildingSize, OpenSHC::Map::Buildings::BT_STOCKPILE)) {
                return;
            }
            this->buildingPlacementFail = BPFS_BLOCKED;
            this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_NOT_ADJ_STOCKPILE;
            return;
        }
        if (commandShort == OpenSHC::Map::M_MAPPER_GRANARY) {
            if (DAT_GameState.playerDataArray[playerID]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_GRANARY]
                    .id
                == 0) {
                return;
            }
            if (DAT_BuildingsState.getEmptyBuildingCount(playerID, OpenSHC::Map::Buildings::BT_GRANARY)
                >= BCLM_EMPTY_GRANARIES) {
                this->buildingPlacementFail = BPFS_BLOCKED;
                return;
            }
            if (DAT_BuildingsState.hasBuildingAsNeighbour(
                    playerID, x, y, buildingSize, OpenSHC::Map::Buildings::BT_GRANARY)) {
                return;
            }
            this->buildingPlacementFail = BPFS_BLOCKED;
            this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_NOT_ADJ_GRANARY;
            return;
        }
        if (commandShort == OpenSHC::Map::M_MAPPER_ARMOURY) {
            if (DAT_GameState.playerDataArray[playerID].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY].id
                == 0) {
                return;
            }
            if (DAT_BuildingsState.getEmptyBuildingCount(playerID, OpenSHC::Map::Buildings::BT_ARMORY)
                >= BCLM_EMPTY_ARMOURIES) {
                this->buildingPlacementFail = BPFS_BLOCKED;
                return;
            }
            if (DAT_BuildingsState.hasBuildingAsNeighbour(
                    playerID, x, y, buildingSize, OpenSHC::Map::Buildings::BT_ARMORY)) {
                return;
            }
            this->buildingPlacementFail = BPFS_BLOCKED;
            this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_NOT_ADJ_ARMORY;
            return;
        }
        if (commandShort == OpenSHC::Map::M_MAPPER_BARRACKS_EURO
            || commandShort == OpenSHC::Map::M_MAPPER_BARRACKS_ARAB) {
            x += DAT_TerrainDefinedData.BuildingPartsOffsets[this->DAT_TempBuildingRotation][0].x;
            y += DAT_TerrainDefinedData.BuildingPartsOffsets[this->DAT_TempBuildingRotation][0].y;
            tileIndex = 0;
            do {
                this->getBuildingSizeIndexMappingData(tileIndex, 5);
                if (!DAT_ViewportRenderState.xyAreValid(this->buildingX + x, this->buildingY + y)) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
                if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                if (this->isBuildingPlacementAllowedAtTile(tile, playerID, command, FALSE)) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
                tileIndex++;
            } while (tileIndex < this->constructionTileCount);
            x = startX + DAT_TerrainDefinedData.BuildingPartsOffsets[this->DAT_TempBuildingRotation][1].x;
            y = startY + DAT_TerrainDefinedData.BuildingPartsOffsets[this->DAT_TempBuildingRotation][1].y;
            tileIndex = 0;
            do {
                this->getBuildingSizeIndexMappingData(tileIndex, 5);
                if (!DAT_ViewportRenderState.xyAreValid(this->buildingX + x, this->buildingY + y)) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
                if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                if (this->isBuildingPlacementAllowedAtTile(tile, playerID, command, FALSE)) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
                tileIndex++;
            } while (tileIndex < this->constructionTileCount);
            x = startX + DAT_TerrainDefinedData.BuildingPartsOffsets[this->DAT_TempBuildingRotation][2].x;
            y = startY + DAT_TerrainDefinedData.BuildingPartsOffsets[this->DAT_TempBuildingRotation][2].y;
            tileIndex = 0;
            do {
                this->getBuildingSizeIndexMappingData(tileIndex, 5);
                if (!DAT_ViewportRenderState.xyAreValid(this->buildingX + x, this->buildingY + y)) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
                if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                if (this->isBuildingPlacementAllowedAtTile(tile, playerID, command, FALSE)) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
                tileIndex++;
            } while (tileIndex < this->constructionTileCount);
            return;
        }
        if (commandShort == OpenSHC::Map::M_MAPPER_ENGINEERS_GUILD
            || commandShort == OpenSHC::Map::M_MAPPER_TUNNELERS_GUILD) {
            x += DAT_TerrainDefinedData.BuildingPartsOffsets[this->DAT_TempBuildingRotation][1].x;
            y += DAT_TerrainDefinedData.BuildingPartsOffsets[this->DAT_TempBuildingRotation][1].y;
            tileIndex = 0;
            do {
                this->getBuildingSizeIndexMappingData(tileIndex, 5);
                if (!DAT_ViewportRenderState.xyAreValid(this->buildingX + x, this->buildingY + y)) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
                if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                if (this->isBuildingPlacementAllowedAtTile(tile, playerID, command, FALSE)) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
                tileIndex++;
            } while (tileIndex < this->constructionTileCount);
            return;
        }
        if (commandShort == OpenSHC::Map::M_MAPPER_OIL_SMELTER) {
            x += DAT_TerrainDefinedData.OilSmelter_BuildingPartsOffsets[this->DAT_TempBuildingRotation].x;
            y += DAT_TerrainDefinedData.OilSmelter_BuildingPartsOffsets[this->DAT_TempBuildingRotation].y;
            tileIndex = 0;
            do {
                this->getBuildingSizeIndexMappingData(tileIndex, 4);
                if (!DAT_ViewportRenderState.xyAreValid(this->buildingX + x, this->buildingY + y)) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
                if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                    this->buildingPlacementFail = BPFS_OFF_MAP;
                    return;
                }
                if (this->isBuildingPlacementAllowedAtTile(tile, playerID, OpenSHC::Map::M_MAPPER_OIL_SMELTER, FALSE)) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
                tileIndex++;
            } while (tileIndex < this->constructionTileCount);
            return;
        }
        if (commandShort == OpenSHC::Map::M_MAPPER_TUNNEL_CONSTRUCTION) {
            DAT_PathFindingState.algTunnelerFindTarget(playerID, 0, TNPL_MAX_TARGET_DISTANCE, x, y);
            if (DAT_PathFindingState.ALG_TargetTile == 0) {
                this->buildingPlacementFail = BPFS_BLOCKED;
            }
        }
    }

}
}

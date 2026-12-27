#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingPlacementFailState.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::Enums::BPFS_NONE;
    using OpenSHC::Map::Buildings::Enums::BPFS_OFF_MAP;

    using OpenSHC::Map::Enums::CD_EAST;
    using OpenSHC::Map::Enums::CD_NORTH;
    using OpenSHC::Map::Enums::CD_SOUTH;
    using OpenSHC::Map::Enums::CD_UNSPECIFIED;
    using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
    using OpenSHC::Map::Enums::CD_WEST;
    using OpenSHC::Map::Enums::MO_EAST;
    using OpenSHC::Map::Enums::MO_UPPER_LIMIT;
    using OpenSHC::Map::Enums::MO_WEST;

    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    using OpenSHC::Map::LogicHelpers::MD_PREVIEW_IGNORES_PLACEMENT_FAIL;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00505290
    // FUNCTION: STRONGHOLDCRUSADER 0x00504F10
    void TileMapState::setConstructionGFXLayerBasedOnPlacementChecks(int x, int y, MappersEnumShort command, int size)
    {
        // shared by some of the sections below; other blocks declare their own tile
        int tile;
        int j;
        int keepIndex;
        int gateIndex;
        int keepSpriteVariant = 0;
        int i = 0;
        int const originX = x;
        int const originY = y;
        int const skipPlacementFailChecks = this->skipPlacementFailChecks;
        this->skipPlacementFailChecks = 0;
        if (skipPlacementFailChecks != 0) {
            BuildingType const buildingType
                = DAT_BuildingsState.convertCommandBuildingTypeToBuildingType((MappersEnum)command);
            this->buildingSpriteSheetID_1
                = DAT_BuildingDefinedData.Building_SpriteSheet_ID_Array_1[buildingType].intValue;
            this->buildingSpriteID1 = DAT_BuildingsState.getSpriteID((MappersEnum)command);
            this->buildingSpriteID2 = DAT_BuildingsState.getSpriteID2((MappersEnum)command);
        } else {
            if (this->buildingPlacementFail == BPFS_OFF_MAP) {
                return;
            }
            if (this->buildingPlacementFail != BPFS_NONE) {
                do {
                    this->getBuildingSizeIndexMappingData(i, size);
                    int const tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + originY].addXgetTile
                        + this->buildingX + originX;
                    // three tests here and below: one combined mask changes the registers of the whole function
                    if ((this->LogicLayer[tile] & L_KEEP_NON_MANOR_HOUSE) == 0
                        && (this->LogicLayer[tile] & L_BUILDING) == 0
                        && (this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) == 0) {
                        this->ConstructionGFXLayer[tile]
                            = this->isBuildingPlacementAllowedAtTile(
                                  tile, DAT_GameSynchronyState.currentPlayerSlotID, (MappersEnum)command, FALSE)
                            ? 55
                            : 62;
                    }
                    ++i;
                } while (i < this->constructionTileCount);
                if (command == OpenSHC::Map::M_MAPPER_KEEP1 || command == OpenSHC::Map::M_MAPPER_KEEP2
                    || command == OpenSHC::Map::M_MAPPER_KEEP3) {
                    keepIndex = command - OpenSHC::Map::M_MAPPER_KEEP1;
                    for (int part = 0; part != countof(DAT_TerrainDefinedData.keepDoorOffsets[0][0]); ++part) {
                        XYPair const& offset = DAT_TerrainDefinedData.keepDoorOffsets[keepIndex][0][part];
                        int const tile = DAT_ViewportRenderState.translationMatrix[offset.y + originY].addXgetTile
                            + offset.x + originX;
                        if ((this->LogicLayer[tile] & L_KEEP_NON_MANOR_HOUSE) == 0
                            && (this->LogicLayer[tile] & L_BUILDING) == 0
                            && (this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) == 0) {
                            this->ConstructionGFXLayer[tile]
                                = this->isBuildingPlacementAllowedAtTile(
                                      tile, DAT_GameSynchronyState.currentPlayerSlotID, (MappersEnum)command, FALSE)
                                ? 55
                                : 62;
                        }
                    }
                    x = originX + DAT_TerrainDefinedData.keepOutbuildingOffsets_0x384[keepIndex][0].xOffset;
                    y = originY + DAT_TerrainDefinedData.keepOutbuildingOffsets_0x384[keepIndex][0].yOffset;
                    i = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(i, 7);
                        int const tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile
                            + this->buildingX + x;
                        if ((this->LogicLayer[tile] & L_KEEP_NON_MANOR_HOUSE) == 0
                            && (this->LogicLayer[tile] & L_BUILDING) == 0
                            && (this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) == 0) {
                            this->ConstructionGFXLayer[tile]
                                = this->isBuildingPlacementAllowedAtTile(
                                      tile, DAT_GameSynchronyState.currentPlayerSlotID, (MappersEnum)command, FALSE)
                                ? 55
                                : 62;
                        }
                        ++i;
                    } while (i < this->constructionTileCount);
                    x = DAT_TerrainDefinedData.keepOutbuildingOffsets_0x3e4[keepIndex][0].xOffset + originX;
                    y = DAT_TerrainDefinedData.keepOutbuildingOffsets_0x3e4[keepIndex][0].yOffset + originY;
                    j = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(j, 5);
                        int const tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile
                            + this->buildingX + x;
                        if ((this->LogicLayer[tile] & L_KEEP_NON_MANOR_HOUSE) == 0
                            && (this->LogicLayer[tile] & L_BUILDING) == 0
                            && (this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) == 0) {
                            this->ConstructionGFXLayer[tile]
                                = this->isBuildingPlacementAllowedAtTile(
                                      tile, DAT_GameSynchronyState.currentPlayerSlotID, (MappersEnum)command, FALSE)
                                ? 55
                                : 62;
                        }
                        ++j;
                    } while (j < this->constructionTileCount);
                }
                if (command == OpenSHC::Map::M_MAPPER_GATE_WOOD1A || command == OpenSHC::Map::M_MAPPER_GATE_WOOD1B
                    || command == OpenSHC::Map::M_MAPPER_GATE_WOOD1C || command == OpenSHC::Map::M_MAPPER_GATE_WOOD1D) {
                    MappersEnum const gateCommand = (MappersEnum)command;
                    gateIndex = gateCommand - OpenSHC::Map::M_MAPPER_GATE_WOOD1A;
                    x = DAT_TerrainDefinedData.gateTowerChecks[gateIndex].x1 + originX;
                    y = DAT_TerrainDefinedData.gateTowerChecks[gateIndex].y1 + originY;
                    j = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(j, 3);
                        int const tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile
                            + this->buildingX + x;
                        this->ConstructionGFXLayer[tile]
                            = this->isBuildingPlacementAllowedAtTile(
                                  tile, DAT_GameSynchronyState.currentPlayerSlotID, gateCommand, 0)
                            ? 55
                            : 62;
                        ++j;
                    } while (j < this->constructionTileCount);
                    x = DAT_TerrainDefinedData.gateTowerChecks[gateIndex].x2 + originX;
                    y = DAT_TerrainDefinedData.gateTowerChecks[gateIndex].y2 + originY;
                    j = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(j, 3);
                        int const tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile
                            + this->buildingX + x;
                        this->ConstructionGFXLayer[tile]
                            = this->isBuildingPlacementAllowedAtTile(
                                  tile, DAT_GameSynchronyState.currentPlayerSlotID, gateCommand, 0)
                            ? 55
                            : 62;
                        ++j;
                    } while (j < this->constructionTileCount);
                    for (i = 0; i != countof(DAT_TerrainDefinedData.gateHouseTiles[0]); ++i) {
                        int const tile
                            = DAT_ViewportRenderState
                                  .translationMatrix[DAT_TerrainDefinedData.gateHouseTiles[gateIndex][i].y + originY]
                                  .addXgetTile
                            + DAT_TerrainDefinedData.gateHouseTiles[gateIndex][i].x + originX;
                        this->ConstructionGFXLayer[tile]
                            = this->isBuildingPlacementAllowedAtTile(
                                  tile, DAT_GameSynchronyState.currentPlayerSlotID, gateCommand, 0)
                            ? 55
                            : 62;
                    }
                } else if (command == OpenSHC::Map::M_MAPPER_BARRACKS_EURO
                    || command == OpenSHC::Map::M_MAPPER_BARRACKS_ARAB) {
                    int const rightX = originX + 5;
                    j = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(j, 5);
                        int const tile
                            = DAT_ViewportRenderState.translationMatrix[this->buildingY + originY].addXgetTile
                            + this->buildingX + rightX;
                        if ((this->LogicLayer[tile] & L_KEEP_NON_MANOR_HOUSE) == 0
                            && (this->LogicLayer[tile] & L_BUILDING) == 0
                            && (this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) == 0) {
                            this->ConstructionGFXLayer[tile]
                                = this->isBuildingPlacementAllowedAtTile(
                                      tile, DAT_GameSynchronyState.currentPlayerSlotID, (MappersEnum)command, FALSE)
                                ? 55
                                : 62;
                        }
                        ++j;
                    } while (j < this->constructionTileCount);
                    y = originY + 5;
                    j = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(j, 5);
                        int const tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile
                            + this->buildingX + originX;
                        if ((this->LogicLayer[tile] & L_KEEP_NON_MANOR_HOUSE) == 0
                            && (this->LogicLayer[tile] & L_BUILDING) == 0
                            && (this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) == 0) {
                            this->ConstructionGFXLayer[tile]
                                = this->isBuildingPlacementAllowedAtTile(
                                      tile, DAT_GameSynchronyState.currentPlayerSlotID, (MappersEnum)command, FALSE)
                                ? 55
                                : 62;
                        }
                        ++j;
                    } while (j < this->constructionTileCount);
                    j = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(j, 5);
                        int const tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile
                            + this->buildingX + rightX;
                        if ((this->LogicLayer[tile] & L_KEEP_NON_MANOR_HOUSE) == 0
                            && (this->LogicLayer[tile] & L_BUILDING) == 0
                            && (this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) == 0) {
                            this->ConstructionGFXLayer[tile]
                                = this->isBuildingPlacementAllowedAtTile(
                                      tile, DAT_GameSynchronyState.currentPlayerSlotID, (MappersEnum)command, FALSE)
                                ? 55
                                : 62;
                        }
                        ++j;
                    } while (j < this->constructionTileCount);
                } else if (command == OpenSHC::Map::M_MAPPER_ENGINEERS_GUILD
                    || command == OpenSHC::Map::M_MAPPER_TUNNELERS_GUILD) {
                    y = originY + 5;
                    j = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(j, 5);
                        int const tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile
                            + this->buildingX + originX;
                        if ((this->LogicLayer[tile] & L_KEEP_NON_MANOR_HOUSE) == 0
                            && (this->LogicLayer[tile] & L_BUILDING) == 0
                            && (this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) == 0) {
                            this->ConstructionGFXLayer[tile]
                                = this->isBuildingPlacementAllowedAtTile(
                                      tile, DAT_GameSynchronyState.currentPlayerSlotID, (MappersEnum)command, FALSE)
                                ? 55
                                : 62;
                        }
                        ++j;
                    } while (j < this->constructionTileCount);
                } else if (command == OpenSHC::Map::M_MAPPER_OIL_SMELTER) {
                    y = originY + 4;
                    j = 0;
                    do {
                        this->getBuildingSizeIndexMappingData(j, 4);
                        int const tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile
                            + this->buildingX + originX;
                        if ((this->LogicLayer[tile] & L_KEEP_NON_MANOR_HOUSE) == 0
                            && (this->LogicLayer[tile] & L_BUILDING) == 0
                            && (this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) == 0) {
                            this->ConstructionGFXLayer[tile]
                                = this->isBuildingPlacementAllowedAtTile(
                                      tile, DAT_GameSynchronyState.currentPlayerSlotID, (MappersEnum)command, FALSE)
                                ? 55
                                : 62;
                        }
                        ++j;
                    } while (j < this->constructionTileCount);
                }
                return;
            }
        }
        if (command == OpenSHC::Map::M_MAPPER_WHEATFARM) {
            size = 3;
        } else if (command == OpenSHC::Map::M_MAPPER_HOPSFARM) {
            size = 3;
        } else if (command == OpenSHC::Map::M_MAPPER_APPLEFARM) {
            size = 3;
        } else if (command == OpenSHC::Map::M_MAPPER_CATTLEFARM) {
            size = 3;
        } else if (command == OpenSHC::Map::M_MAPPER_GATE_WOOD1A || command == OpenSHC::Map::M_MAPPER_GATE_WOOD1C
            || command == OpenSHC::Map::M_MAPPER_GATE_STONE1A || command == OpenSHC::Map::M_MAPPER_GATE_STONE2A) {
            this->gateOrientationVariant = 81;
        } else if (command == OpenSHC::Map::M_MAPPER_GATE_WOOD1B || command == OpenSHC::Map::M_MAPPER_GATE_WOOD1D
            || command == OpenSHC::Map::M_MAPPER_GATE_STONE1B || command == OpenSHC::Map::M_MAPPER_GATE_STONE2B) {
            this->gateOrientationVariant = 80;
        }
        MappersEnum const buildingCommand = (MappersEnum)command;
        do {
            this->getBuildingSizeIndexMappingData(i, size);
            tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + originY].addXgetTile + this->buildingX
                + originX;
            int viewRotation = this->uiBuildingRotation;
            if (viewRotation != CD_UNSPECIFIED && viewRotation != CD_UPPER_LIMIT) {
                viewRotation -= this->mapOrientation;
                if (viewRotation < 0) {
                    viewRotation += CD_UPPER_LIMIT;
                }
            }
            // a second variable: with one for both steps the registers of the sections below change
            int rotation = viewRotation;
            int sprite;
            if (this->mapOrientation == MO_EAST || this->mapOrientation == MO_WEST) {
                if (this->gateOrientationVariant == 81) {
                    sprite = this->buildingSpriteID1;
                } else {
                    sprite = this->buildingSpriteID2;
                }
            } else if (this->gateOrientationVariant == 81) {
                sprite = this->buildingSpriteID2;
            } else {
                sprite = this->buildingSpriteID1;
            }
            if (command == OpenSHC::Map::M_MAPPER_DRAWBRIDGE && rotation != CD_NORTH) {
                if (rotation == CD_EAST) {
                    rotation = 3;
                } else if (rotation == CD_SOUTH) {
                    rotation = 2;
                } else if (rotation == CD_WEST) {
                    rotation = 1;
                }
            }
            if (DAT_BuildingsState.convertCommandBuildingTypeToBuildingType(buildingCommand)
                == OpenSHC::Map::Buildings::BT_RUINS) {
                sprite += DAT_BuildingDefinedData.UnknownVariations[buildingCommand - OpenSHC::Map::M_MAPPER_RUINS1];
            } else if (DAT_BuildingsState.convertCommandBuildingTypeToBuildingType(buildingCommand)
                == OpenSHC::Map::Buildings::BT_HOVEL) {
                sprite = DAT_BuildingDefinedData
                             .HovelSpriteIDs[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                     .hovelCountUpToEight];
            }
            if (this->uiBuildingRotation != CD_UNSPECIFIED) {
                this->ConstructionGFXLayer[tile] = GMFirstPictureIndex[this->buildingSpriteSheetID_1] + sprite
                    + this->buildingOrientedPartIndex + (rotation * size * size) - 1;
                // tested in both arms: one test behind them changes the registers of the sections below
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
            } else {
                this->ConstructionGFXLayer[tile]
                    = GMFirstPictureIndex[this->buildingSpriteSheetID_1] + sprite + this->buildingOrientedPartIndex - 1;
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
            }
            ++i;
        } while (i < this->constructionTileCount);
        if (command == OpenSHC::Map::M_MAPPER_GATE_WOOD1A || command == OpenSHC::Map::M_MAPPER_GATE_WOOD1B
            || command == OpenSHC::Map::M_MAPPER_GATE_WOOD1C || command == OpenSHC::Map::M_MAPPER_GATE_WOOD1D) {
            gateIndex = buildingCommand - OpenSHC::Map::M_MAPPER_GATE_WOOD1A;
            int towerX = DAT_TerrainDefinedData.gateTowerPlacements[gateIndex].x1;
            int towerY = DAT_TerrainDefinedData.gateTowerPlacements[gateIndex].y1;
            int towerRotationIndex = DAT_TerrainDefinedData.gateTowerPlacements[gateIndex].rotationIndex1;
            i = 0;
            do {
                this->getBuildingSizeIndexMappingData(i, 2);
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[towerY + originY + this->buildingY].addXgetTile
                    + this->buildingX + towerX + originX;
                this->ConstructionGFXLayer[tile] = this->buildingOrientedPartIndex + GMFirstPictureIndex[52];
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++i;
            } while (i < this->constructionTileCount);
            for (j = 0; j < countof(DAT_TerrainDefinedData.gateTowerTileOffsets[0]); ++j) {
                int const tile
                    = DAT_ViewportRenderState
                          .translationMatrix[DAT_TerrainDefinedData.gateTowerTileOffsets[towerRotationIndex][j].y
                              + towerY + originY]
                          .addXgetTile
                    + DAT_TerrainDefinedData.gateTowerTileOffsets[towerRotationIndex][j].x + towerX + originX;
                if (j <= 0) {
                    this->ConstructionGFXLayer[tile] = GMFirstPictureIndex[52] + j + 1550;
                } else {
                    int towerRotation
                        = DAT_TerrainDefinedData.ConstructionSpriteRotationTable[towerRotationIndex][j - 1]
                        - this->mapOrientation;
                    if (towerRotation < 0) {
                        towerRotation += MO_UPPER_LIMIT;
                    }
                    this->ConstructionGFXLayer[tile] = GMFirstPictureIndex[52] + (towerRotation / 2) * 4 + j + 1550;
                }
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
            }
            towerX = DAT_TerrainDefinedData.gateTowerPlacements[gateIndex].x2;
            towerY = DAT_TerrainDefinedData.gateTowerPlacements[gateIndex].y2;
            towerRotationIndex = DAT_TerrainDefinedData.gateTowerPlacements[gateIndex].rotationIndex2;
            j = 0;
            do {
                this->getBuildingSizeIndexMappingData(j, 2);
                tile = DAT_ViewportRenderState.translationMatrix[towerY + originY + this->buildingY].addXgetTile
                    + this->buildingX + towerX + originX;
                this->ConstructionGFXLayer[tile] = this->buildingOrientedPartIndex + GMFirstPictureIndex[52];
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++j;
            } while (j < this->constructionTileCount);
            for (j = 0; j < countof(DAT_TerrainDefinedData.gateTowerTileOffsets[0]); ++j) {
                int const tile
                    = DAT_ViewportRenderState
                          .translationMatrix[DAT_TerrainDefinedData.gateTowerTileOffsets[towerRotationIndex][j].y
                              + towerY + originY]
                          .addXgetTile
                    + DAT_TerrainDefinedData.gateTowerTileOffsets[towerRotationIndex][j].x + towerX + originX;
                if (j <= 0) {
                    this->ConstructionGFXLayer[tile] = GMFirstPictureIndex[52] + j + 1550;
                } else {
                    int towerRotation
                        = DAT_TerrainDefinedData.ConstructionSpriteRotationTable[towerRotationIndex][j - 1]
                        - this->mapOrientation;
                    if (towerRotation < 0) {
                        towerRotation += MO_UPPER_LIMIT;
                    }
                    this->ConstructionGFXLayer[tile] = GMFirstPictureIndex[52] + (towerRotation / 2) * 4 + j + 1550;
                }
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
            }
            // the shape of this and the four loops above decides in which order the tile sums are added up
            for (j = 0; j != countof(DAT_TerrainDefinedData.gateHouseTiles[0]); ++j) {
                XYPair const& offset = DAT_TerrainDefinedData.gateHouseTiles[gateIndex][j];
                tile = DAT_ViewportRenderState.translationMatrix[offset.y + originY].addXgetTile + offset.x + originX;
                this->ConstructionGFXLayer[tile] = (this->RandomLayer[tile] & 3) + GMFirstPictureIndex[6] + 312;
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
            }
        } else if (command == OpenSHC::Map::M_MAPPER_WHEATFARM) {
            // a do loop: as a for, MSVC unrolls the constant trip count (90.6% -> 59.0%)
            j = 0;
            do {
                int const tile
                    = DAT_ViewportRenderState
                          .translationMatrix[DAT_TerrainDefinedData
                                                 .WheatFarmTiles[DAT_GameState
                                                         .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                         .wheatFarmVariation][j]
                                                 .y
                              + originY]
                          .addXgetTile
                    + DAT_TerrainDefinedData
                          .WheatFarmTiles[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                  .wheatFarmVariation][j]
                          .x
                    + originX;
                this->ConstructionGFXLayer[tile] = (this->RandomLayer[tile] & 3) + GMFirstPictureIndex[14];
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++j;
            } while (j < countof(DAT_TerrainDefinedData.WheatFarmTiles[0]));
        } else if (command == OpenSHC::Map::M_MAPPER_HOPSFARM) {
            // a do loop: as a for, MSVC unrolls the constant trip count (90.6% -> 59.0%)
            j = 0;
            do {
                int const tile
                    = DAT_ViewportRenderState
                          .translationMatrix[DAT_TerrainDefinedData
                                                 .HopFarmProperty1[DAT_GameState
                                                         .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                         .hopFarmVariation][j]
                                                 .y
                              + originY]
                          .addXgetTile
                    + DAT_TerrainDefinedData
                          .HopFarmProperty1[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                  .hopFarmVariation][j]
                          .x
                    + originX;
                this->ConstructionGFXLayer[tile] = (this->RandomLayer[tile] & 1) * 9 + 37 + GMFirstPictureIndex[14];
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++j;
            } while (j < countof(DAT_TerrainDefinedData.HopFarmProperty1[0]));
        } else if (command == OpenSHC::Map::M_MAPPER_CATTLEFARM) {
            for (j = 0; j < 23; ++j) {
                int const tile
                    = DAT_ViewportRenderState
                          .translationMatrix[DAT_TerrainDefinedData
                                                 .DairyFarmLayouts[DAT_GameState
                                                         .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                         .dairyFarmVariationMod4][j + 4]
                                                 .offset.y
                              + originY]
                          .addXgetTile
                    + DAT_TerrainDefinedData
                          .DairyFarmLayouts[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                  .dairyFarmVariationMod4][j + 4]
                          .offset.x
                    + originX;
                this->ConstructionGFXLayer[tile]
                    = this->getRubbleGraphicStageForDamageLevel(DAT_TerrainDefinedData
                              .DairyFarmLayouts[DAT_GameState
                                      .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                      .dairyFarmVariationMod4][j + 4]
                              .property)
                    + 55 + GMFirstPictureIndex[14];
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
            }
        } else if (command == OpenSHC::Map::M_MAPPER_APPLEFARM) {
            // a do loop: as a for, MSVC unrolls the constant trip count (90.6% -> 59.0%)
            j = 0;
            do {
                XYPair const& offset = DAT_TerrainDefinedData.AppleFarmOffsets[j];
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[offset.y + originY].addXgetTile + offset.x + originX;
                this->ConstructionGFXLayer[tile] = GMFirstPictureIndex[14] + 61;
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++j;
            } while (j < countof(DAT_TerrainDefinedData.AppleFarmOffsets));
        } else if (command == OpenSHC::Map::M_MAPPER_BARRACKS_EURO || command == OpenSHC::Map::M_MAPPER_BARRACKS_ARAB) {
            int const rightX = x + 5;
            x = 0;
            do {
                this->getBuildingSizeIndexMappingData(x, 5);
                tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + originY].addXgetTile
                    + this->buildingX + rightX;
                this->ConstructionGFXLayer[tile] = this->buildingOrientedPartIndex + GMFirstPictureIndex[6] + 72;
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                x++;
            } while (x < this->constructionTileCount);
            int const bottomY = originY + 5;
            j = 0;
            do {
                this->getBuildingSizeIndexMappingData(j, 5);
                tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + bottomY].addXgetTile
                    + this->buildingX + originX;
                this->ConstructionGFXLayer[tile] = this->buildingOrientedPartIndex + GMFirstPictureIndex[6] + 122;
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++j;
            } while (j < this->constructionTileCount);
            j = 0;
            do {
                this->getBuildingSizeIndexMappingData(j, 5);
                tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + bottomY].addXgetTile
                    + this->buildingX + rightX;
                this->ConstructionGFXLayer[tile] = this->buildingOrientedPartIndex + GMFirstPictureIndex[6] + 97;
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++j;
            } while (j < this->constructionTileCount);
        } else if (command == OpenSHC::Map::M_MAPPER_ENGINEERS_GUILD) {
            y = originY + 5;
            j = 0;
            do {
                this->getBuildingSizeIndexMappingData(j, 5);
                tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX
                    + originX;
                this->ConstructionGFXLayer[tile] = this->buildingOrientedPartIndex + GMFirstPictureIndex[6] + 147;
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++j;
            } while (j < this->constructionTileCount);
        } else if (command == OpenSHC::Map::M_MAPPER_TUNNELERS_GUILD) {
            y = originY + 5;
            j = 0;
            do {
                this->getBuildingSizeIndexMappingData(j, 5);
                tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX
                    + originX;
                this->ConstructionGFXLayer[tile] = this->buildingOrientedPartIndex + GMFirstPictureIndex[6] + 172;
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++j;
            } while (j < this->constructionTileCount);
        } else if (command == OpenSHC::Map::M_MAPPER_OIL_SMELTER) {
            y = originY + 4;
            j = 0;
            do {
                this->getBuildingSizeIndexMappingData(j, 4);
                tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX
                    + originX;
                this->ConstructionGFXLayer[tile] = this->buildingOrientedPartIndex + GMFirstPictureIndex[6] + 296;
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++j;
            } while (j < this->constructionTileCount);
        } else if (command == OpenSHC::Map::M_MAPPER_KEEP1) {
            if (this->mapOrientation == MO_EAST) {
                keepSpriteVariant = 1;
            }
            int const tile1
                = DAT_ViewportRenderState.translationMatrix[DAT_TerrainDefinedData.keepDoorOffsets[0][0][0].y + originY]
                      .addXgetTile
                + DAT_TerrainDefinedData.keepDoorOffsets[0][0][0].x + originX;
            this->ConstructionGFXLayer[tile1] = GMFirstPictureIndex[52] + keepSpriteVariant + 1315;
            if (skipPlacementFailChecks != 0) {
                this->MiscDisplayLayer[tile1] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
            }
            int const tile2
                = DAT_ViewportRenderState.translationMatrix[DAT_TerrainDefinedData.keepDoorOffsets[0][0][1].y + originY]
                      .addXgetTile
                + DAT_TerrainDefinedData.keepDoorOffsets[0][0][1].x + originX;
            this->ConstructionGFXLayer[tile2] = GMFirstPictureIndex[52] + keepSpriteVariant + 1326;
            if (skipPlacementFailChecks != 0) {
                this->MiscDisplayLayer[tile2] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
            }
            int const tile3
                = DAT_ViewportRenderState.translationMatrix[DAT_TerrainDefinedData.keepDoorOffsets[0][0][2].y + originY]
                      .addXgetTile
                + DAT_TerrainDefinedData.keepDoorOffsets[0][0][2].x + originX;
            this->ConstructionGFXLayer[tile3] = GMFirstPictureIndex[52] + keepSpriteVariant + 1319;
            if (skipPlacementFailChecks != 0) {
                this->MiscDisplayLayer[tile3] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
            }
            x += DAT_TerrainDefinedData.keepOutbuildingOffsets_0x384[0][0].xOffset;
            y = originY + DAT_TerrainDefinedData.keepOutbuildingOffsets_0x384[0][0].yOffset;
            j = 0;
            do {
                this->getBuildingSizeIndexMappingData(j, 7);
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
                this->ConstructionGFXLayer[tile] = this->buildingOrientedPartIndex + GMFirstPictureIndex[6] + 23;
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++j;
            } while (j < this->constructionTileCount);
            x = DAT_TerrainDefinedData.keepOutbuildingOffsets_0x3e4[0][0].xOffset + originX;
            y = DAT_TerrainDefinedData.keepOutbuildingOffsets_0x3e4[0][0].yOffset + originY;
            j = 0;
            do {
                this->getBuildingSizeIndexMappingData(j, 5);
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
                this->ConstructionGFXLayer[tile] = this->buildingOrientedPartIndex + GMFirstPictureIndex[7] + 25;
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++j;
            } while (j < this->constructionTileCount);
        } else if (command == OpenSHC::Map::M_MAPPER_KEEP2 || command == OpenSHC::Map::M_MAPPER_KEEP3) {
            if (this->mapOrientation == MO_EAST) {
                keepSpriteVariant = 1;
            }
            keepIndex = buildingCommand - OpenSHC::Map::M_MAPPER_KEEP1;
            int const tile1
                = DAT_ViewportRenderState
                      .translationMatrix[DAT_TerrainDefinedData.keepDoorOffsets[keepIndex][0][0].y + originY]
                      .addXgetTile
                + DAT_TerrainDefinedData.keepDoorOffsets[keepIndex][0][0].x + originX;
            this->ConstructionGFXLayer[tile1] = GMFirstPictureIndex[52] + keepSpriteVariant + 1313;
            if (skipPlacementFailChecks != 0) {
                this->MiscDisplayLayer[tile1] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
            }
            int const tile2
                = DAT_ViewportRenderState
                      .translationMatrix[DAT_TerrainDefinedData.keepDoorOffsets[keepIndex][0][1].y + originY]
                      .addXgetTile
                + DAT_TerrainDefinedData.keepDoorOffsets[keepIndex][0][1].x + originX;
            this->ConstructionGFXLayer[tile2] = GMFirstPictureIndex[52] + keepSpriteVariant + 1321;
            if (skipPlacementFailChecks != 0) {
                this->MiscDisplayLayer[tile2] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
            }
            int const tile3
                = DAT_ViewportRenderState
                      .translationMatrix[DAT_TerrainDefinedData.keepDoorOffsets[keepIndex][0][2].y + originY]
                      .addXgetTile
                + DAT_TerrainDefinedData.keepDoorOffsets[keepIndex][0][2].x + originX;
            this->ConstructionGFXLayer[tile3] = GMFirstPictureIndex[52] + keepSpriteVariant + 1317;
            if (skipPlacementFailChecks != 0) {
                this->MiscDisplayLayer[tile3] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
            }
            x += DAT_TerrainDefinedData.keepOutbuildingOffsets_0x384[keepIndex][0].xOffset;
            y = originY + DAT_TerrainDefinedData.keepOutbuildingOffsets_0x384[keepIndex][0].yOffset;
            j = 0;
            do {
                this->getBuildingSizeIndexMappingData(j, 7);
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
                this->ConstructionGFXLayer[tile] = this->buildingOrientedPartIndex + GMFirstPictureIndex[6] + 23;
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++j;
            } while (j < this->constructionTileCount);
            x = DAT_TerrainDefinedData.keepOutbuildingOffsets_0x3e4[keepIndex][0].xOffset + originX;
            y = DAT_TerrainDefinedData.keepOutbuildingOffsets_0x3e4[keepIndex][0].yOffset + originY;
            j = 0;
            do {
                this->getBuildingSizeIndexMappingData(j, 5);
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
                this->ConstructionGFXLayer[tile] = this->buildingOrientedPartIndex + GMFirstPictureIndex[7] + 25;
                if (skipPlacementFailChecks != 0) {
                    this->MiscDisplayLayer[tile] |= MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                ++j;
            } while (j < this->constructionTileCount);
        }
    }

}
}

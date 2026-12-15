#include "../TileMapState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/Enums/NeighbourMask.hpp"
#include "OpenSHC/Map/Enums/WallCornerType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic2.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/TileMapState/NeighbourFlagsGlobalAsm.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

#define GM_FIRST_PICTURE_INDEX(I) (*(int volatile*)&GMFirstPictureIndex::instance[I])

namespace OpenSHC {
namespace Map {
    using OpenSHC::Map::Enums::CD_EAST;
    using OpenSHC::Map::Enums::CD_NORTH;
    using OpenSHC::Map::Enums::CD_NORTHEAST;
    using OpenSHC::Map::Enums::CD_NORTHWEST;
    using OpenSHC::Map::Enums::CD_SOUTH;
    using OpenSHC::Map::Enums::CD_SOUTHEAST;
    using OpenSHC::Map::Enums::CD_SOUTHWEST;
    using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
    using OpenSHC::Map::Enums::CD_WEST;
    using OpenSHC::Map::Enums::NM_ALL;
    using OpenSHC::Map::Enums::WCT_NONE;
    using OpenSHC::Map::Enums::WCT_NORTHEAST;
    using OpenSHC::Map::Enums::WCT_NORTHWEST;
    using OpenSHC::Map::Enums::WCT_SOUTHEAST;
    using OpenSHC::Map::Enums::WCT_SOUTHWEST;
    using OpenSHC::Map::LogicHelpers::MD_PILLAR_SIDESUnk;

    using OpenSHC::Map::Enums::NM_CARDINALS;
    using OpenSHC::Map::Enums::NM_DIAGONALS;
    using OpenSHC::Map::Enums::NM_EAST;
    using OpenSHC::Map::Enums::NM_NORTH;
    using OpenSHC::Map::Enums::NM_NORTHEAST;
    using OpenSHC::Map::Enums::NM_NORTHWEST;
    using OpenSHC::Map::Enums::NM_SOUTH;
    using OpenSHC::Map::Enums::NM_SOUTHEAST;
    using OpenSHC::Map::Enums::NM_SOUTHWEST;
    using OpenSHC::Map::Enums::NM_WEST;
    using OpenSHC::Map::LogicHelpers::L2_BEACH;
    using OpenSHC::Map::LogicHelpers::L2_EARTH_AND_STONES;
    using OpenSHC::Map::LogicHelpers::L2_OASIS_GRASS;
    using OpenSHC::Map::LogicHelpers::L2_PLATEAU_HIGH;
    using OpenSHC::Map::LogicHelpers::L2_PLATEAU_MEDIUM;
    using OpenSHC::Map::LogicHelpers::L2_SCRUB;
    using OpenSHC::Map::LogicHelpers::L2_STONES_OR_DRIVEN_SANDUnk;
    using OpenSHC::Map::LogicHelpers::L2_THICK_SCRUB;
    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
    using OpenSHC::Map::LogicHelpers::L_BOULDERS;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_CRENEL;
    using OpenSHC::Map::LogicHelpers::L_CRENEL_VARIATIONUnk;
    using OpenSHC::Map::LogicHelpers::L_DEFAULT_EARTH_OR_TEXTURE;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_APPLE;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_DAIRY;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_WHEAT;
    using OpenSHC::Map::LogicHelpers::L_FORD;
    using OpenSHC::Map::LogicHelpers::L_IRON;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_MARSH;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_OIL;
    using OpenSHC::Map::LogicHelpers::L_PEBBLES;
    using OpenSHC::Map::LogicHelpers::L_PLAIN2_AND_PITCH;
    using OpenSHC::Map::LogicHelpers::L_RIVER;
    using OpenSHC::Map::LogicHelpers::L_ROCKY;
    using OpenSHC::Map::LogicHelpers::L_SEA;
    using OpenSHC::Map::LogicHelpers::L_STAIRS;
    using OpenSHC::Map::LogicHelpers::L_STOCKPILEUnk;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    using OpenSHC::Game::GameMode2;
    using OpenSHC::Map::LogicHelpers::MD_BATCHED_SPRITES;
    using OpenSHC::Map::LogicHelpers::MD_PILLAR_Y_OFFSETUnk;
    using OpenSHC::Map::LogicHelpers::MD_RUBBLE_EDGEUnk;
    using OpenSHC::Map::LogicHelpers::MD_SEA_CLIFF;
    using OpenSHC::Map::LogicHelpers::MD_SEA_EDGES;
    using OpenSHC::Map::LogicHelpers::MD_SEA_SHORE;
    using OpenSHC::Map::LogicHelpers::MD_SEA_SHORE_EDGE;
    using OpenSHC::Map::LogicHelpers::MD_SEA_UNNAMED_0x80;
    using OpenSHC::Map::LogicHelpers::WO_DAMAGED_WALL_GFXUnk;

    // FUNCTION: STRONGHOLDCRUSADER 0x00509180
    void TileMapState::updateGfxLayer()
    {
        int heightStepA;
        int rightAlphaTile;
        int leftAlphaTileRef;
        int moatTile6;
        int moatDirectionValue;
        int ditchIDCur;
        int tileHeightAt;
        int lowerTileIndex;
        int riverMaskA;
        int bankDirection;
        int bankBase_;
        int edgeBitId;
        int edgeBitsValue;
        int edgeOffsetId;
        int edgeModulusWork;
        int edgeMaskD;
        int pathBitValue;
        int pathBitsWork;
        int pathOffsetVal;
        int pathSymmetricNow;
        int pathModulusWork;
        int pathHighMaskCur;
        int pathLowPos;
        int seaMask_;
        int wallMaskId;
        int leftTile8;
        int rightTileCalc;
        int neighbourTilePos;
        int shallowMaskMain;
        int directionTmp;
        int diagonalHeightG;
        int firstTile3;
        int wallHeightIndex;
        int secondTileTmp;
        int secondHeightHere;
        int firstHeightVal;
        int diagonalTileTmp;
        int wallNeighboursIndex;
        int cornerBitsVal;
        int cornerMain;
        int buildingWasOffsetOld;
        int tileXTmp;
        int alphaBaseCur;
        int shadeLevelRef;
        int buildingIDTmp;
        int subColumnId;
        int rockIndexId;
        int cliffDropValue;
        int subRow2;
        int rampRotation;
        int facingTile;
        int blockRowVal;
        int local_14_f;
        int blockColumnRef;
        int rotationNew;
        int heightPicture_;
        alphaBaseCur = 0;
        if (this->forceUpdateTextureTilemap <= 0) {
            return;
        }
        this->forceUpdateTextureTilemap -= 1;
        rotationNew = DAT_PathFindingState::instance.mappingYRelated % MC_MAP_SECTOR_SIZE;
        for (blockRowVal = this->someIndex; blockRowVal <= this->someLimit; blockRowVal++) {
            for (blockColumnRef = this->someYLike; blockColumnRef <= this->someYLikeLimit; blockColumnRef++) {
                if (DAT_TileMapState::instance.mapping40x40[blockRowVal][blockColumnRef] != 0) {
                    for (subRow2 = rotationNew, rotationNew = 0; subRow2 < MC_MAP_SECTOR_SIZE; subRow2++) {
                        for (subColumnId = 0, this->DAT_SomeY = blockRowVal * MC_MAP_SECTOR_SIZE + subRow2,
                            this->DAT_SomeX = blockColumnRef * MC_MAP_SECTOR_SIZE;
                            subColumnId < MC_MAP_SECTOR_SIZE; subColumnId++, this->DAT_SomeX++) {
                            if (MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY)
                                == FALSE) {
                                continue;
                            }
                            this->DAT_SomeTile
                                = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY);
                            if (this->ChangedLayer[this->DAT_SomeTile] == 0) {
                                continue;
                            }
                            if (this->BuildingLayer[this->DAT_SomeTile] != 0) {
                                buildingIDTmp = this->BuildingLayer[this->DAT_SomeTile];
                                if (DAT_BuildingsState::instance.buildings[buildingIDTmp].buildingType
                                    == OpenSHC::Map::Buildings::BT_DRAWBRIDGE) {
                                    MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::computeTileLuminescence, this)(
                                        this->DAT_SomeTile, this->DAT_SomeY);
                                }
                                continue;
                            }
                            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::computeTileLuminescence, this)(
                                this->DAT_SomeTile, this->DAT_SomeY);
                            tileXTmp = this->DAT_SomeX;
                            this->FloatingLayer[this->DAT_SomeTile] = 0;
                            this->MiscDisplayLayer[this->DAT_SomeTile]
                                = this->MiscDisplayLayer[this->DAT_SomeTile] & ~MD_SEA_EDGES;
                            this->MiscDisplayLayer[this->DAT_SomeTile]
                                = this->MiscDisplayLayer[this->DAT_SomeTile] & ~MD_PILLAR_Y_OFFSETUnk;
                            if ((this->LogicLayer[this->DAT_SomeTile] & L_RIVER) != 0) {
                                if (MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::isTileSuitableForBrushPlacement,
                                        this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY)
                                    != FALSE) {
                                    this->PillarGFXLayer[this->DAT_SomeTile]
                                        = (this->RandomLayer[this->DAT_SomeTile] & 0xf) + 35;
                                } else {
                                    this->PillarGFXLayer[this->DAT_SomeTile] = 32;
                                }
                                this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 532;
                                continue;
                            }
                            if ((this->LogicLayer[this->DAT_SomeTile] & L_FORD) != 0) {
                                if (MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::isTileSuitableForBrushPlacement,
                                        this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY)
                                    != FALSE) {
                                    this->PillarGFXLayer[this->DAT_SomeTile]
                                        = (this->RandomLayer[this->DAT_SomeTile] & 0xf) + 35;
                                } else {
                                    this->PillarGFXLayer[this->DAT_SomeTile] = 32;
                                }
                                this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 668;
                                continue;
                            }
                            if ((this->LogicLayer[this->DAT_SomeTile] & L_FARM_FIELD_WHEAT) != 0) {
                                rampRotation
                                    = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::computeClimbRampRotation,
                                        this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY);
                                this->PillarGFXLayer[this->DAT_SomeTile]
                                    = GMFirstPictureIndex::instance[9] + this->wallCornerRotation - 1;
                                this->MiscDisplayLayer[this->DAT_SomeTile]
                                    = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_PILLAR_Y_OFFSETUnk;
                                this->GfxLayer[this->DAT_SomeTile]
                                    = (this->RandomLayer[this->DAT_SomeTile] & 3) + GMFirstPictureIndex::instance[14];
                                DAT_BuildingsState::instance.field_0x18e024 = 1;
                                continue;
                            }
                            if ((this->LogicLayer[this->DAT_SomeTile] & L_FARM_FIELD_HOP) != 0) {
                                rampRotation
                                    = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::computeClimbRampRotation,
                                        this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY);
                                this->PillarGFXLayer[this->DAT_SomeTile]
                                    = GMFirstPictureIndex::instance[9] + this->wallCornerRotation - 1;
                                this->MiscDisplayLayer[this->DAT_SomeTile]
                                    = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_PILLAR_Y_OFFSETUnk;
                                this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[14] + 37
                                    + (this->RandomLayer[this->DAT_SomeTile] & 1) * 9;
                                DAT_BuildingsState::instance.field_0x18e024 = 1;
                                continue;
                            }
                            if ((this->LogicLayer[this->DAT_SomeTile] & (L_FARM_FIELD_APPLE | L_FARM_FIELD_DAIRY))
                                != 0) {
                                continue;
                            }
                            if ((this->LogicLayer[this->DAT_SomeTile]
                                    & (L_WALL_OR_GATEHOUSE | L_BUILDING | L_KEEP_NON_MANOR_HOUSE))
                                    == 0
                                && this->BuildingWasLayer[this->DAT_SomeTile] != 0
                                && (this->MiscDisplayLayer[this->DAT_SomeTile] & MD_BATCHED_SPRITES) != 0) {
                                buildingWasOffsetOld = 0;
                                switch (this->BuildingWasLayer[this->DAT_SomeTile]) {
                                case OpenSHC::Map::Buildings::BT_BARRACKS:
                                case OpenSHC::Map::Buildings::BT_STOCKPILE:
                                case OpenSHC::Map::Buildings::BT_ARMORY:
                                case OpenSHC::Map::Buildings::BT_ENGINEERSGUILD:
                                case OpenSHC::Map::Buildings::BT_TUNNELERSGUILD:
                                case OpenSHC::Map::Buildings::BT_CHAPEL:
                                case OpenSHC::Map::Buildings::BT_CHURCH:
                                case OpenSHC::Map::Buildings::BT_CATHEDRAL:
                                case OpenSHC::Map::Buildings::BT_MANORHOUSE:
                                case OpenSHC::Map::Buildings::BT_STONEKEEP:
                                case OpenSHC::Map::Buildings::BT_STRONGHOLD:
                                case OpenSHC::Map::Buildings::BT_KEEPFOUR:
                                case OpenSHC::Map::Buildings::BT_KEEPFIVE:
                                case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
                                case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
                                case OpenSHC::Map::Buildings::BT_WOODGATE2:
                                case OpenSHC::Map::Buildings::BT_SIGNPOST:
                                case OpenSHC::Map::Buildings::BT_TOWER1:
                                case OpenSHC::Map::Buildings::BT_TOWER2:
                                case OpenSHC::Map::Buildings::BT_TOWER3:
                                case OpenSHC::Map::Buildings::BT_TOWER4:
                                case OpenSHC::Map::Buildings::BT_TOWER5:
                                case OpenSHC::Map::Buildings::BT_UNKNOWN7:
                                case OpenSHC::Map::Buildings::BT_OUTPOST_EUROPEAN:
                                    buildingWasOffsetOld = 12;
                                }
                                if ((this->MiscDisplayLayer[this->DAT_SomeTile] & MD_RUBBLE_EDGEUnk) != 0) {
                                    this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[149]
                                        + (buildingWasOffsetOld + 1) + (this->RandomLayer[this->DAT_SomeTile] & 7) - 1;
                                } else {
                                    this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[149]
                                        + (buildingWasOffsetOld + 5) + (this->RandomLayer[this->DAT_SomeTile] & 7) - 1;
                                }
                            } else if ((this->LogicLayer[this->DAT_SomeTile] & L_WALL_OR_GATEHOUSE) != 0) {
                                this->wallCornerRotation = MACRO_CALL_MEMBER(
                                    OpenSHC::Map::TileMapState_Func::computeWallCornerRenderRotation, this)(tileXTmp);
                                this->WallGFXLayer[this->DAT_SomeTile]
                                    = GMFirstPictureIndex::instance[10] + this->wallCornerRotation - 1;
                                if (this->DamageLayer[this->DAT_SomeTile] != 0) {
                                    this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 138
                                        + (this->RandomLayer[this->DAT_SomeTile] & 7);
                                } else if ((this->LogicLayer[this->DAT_SomeTile] & L_CRENEL) != 0) {
                                    if (MACRO_CALL_MEMBER(
                                            OpenSHC::Map::TileMapState_Func::isWallCornerForCardinalDirection, this)(
                                            this->DAT_SomeTile, this->DAT_SomeY, 0)
                                        != FALSE) {
                                        if (this->mapOrientation == OpenSHC::Map::Enums::MO_NORTH
                                            || this->mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) {
                                            if ((this->LogicLayer[this->DAT_SomeTile] & L_CRENEL_VARIATIONUnk) != 0) {
                                                this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12]
                                                    + 124 + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                            } else {
                                                this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12]
                                                    + 116 + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                            }
                                        } else if ((this->LogicLayer[this->DAT_SomeTile] & L_CRENEL_VARIATIONUnk)
                                            != 0) {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 120
                                                + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                        } else {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 112
                                                + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                        }
                                    } else if (MACRO_CALL_MEMBER(
                                                   OpenSHC::Map::TileMapState_Func::isWallCornerForCardinalDirection,
                                                   this)(this->DAT_SomeTile, this->DAT_SomeY, 2)
                                        != FALSE) {
                                        if (this->mapOrientation == OpenSHC::Map::Enums::MO_NORTH
                                            || this->mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) {
                                            if ((this->LogicLayer[this->DAT_SomeTile] & L_CRENEL_VARIATIONUnk) != 0) {
                                                this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12]
                                                    + 120 + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                            } else {
                                                this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12]
                                                    + 112 + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                            }
                                        } else if ((this->LogicLayer[this->DAT_SomeTile] & L_CRENEL_VARIATIONUnk)
                                            != 0) {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 124
                                                + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                        } else {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 116
                                                + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                        }
                                    } else if (MACRO_CALL_MEMBER(
                                                   OpenSHC::Map::TileMapState_Func::isWallCornerForDiagonalDirection,
                                                   this)(this->DAT_SomeTile, this->DAT_SomeY, 1)
                                        != FALSE) {
                                        if (this->mapOrientation == OpenSHC::Map::Enums::MO_NORTH) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 130;
                                        } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_EAST) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 129;
                                        } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 128;
                                        } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_WEST) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 131;
                                        }
                                        this->LogicLayer[this->DAT_SomeTile] |= L_CRENEL_VARIATIONUnk;
                                    } else if (MACRO_CALL_MEMBER(
                                                   OpenSHC::Map::TileMapState_Func::isWallCornerForDiagonalDirection,
                                                   this)(this->DAT_SomeTile, this->DAT_SomeY, 3)
                                        != FALSE) {
                                        if (this->mapOrientation == OpenSHC::Map::Enums::MO_NORTH) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 131;
                                        } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_EAST) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 130;
                                        } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 129;
                                        } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_WEST) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 128;
                                        }
                                        this->LogicLayer[this->DAT_SomeTile] |= L_CRENEL_VARIATIONUnk;
                                    } else if (MACRO_CALL_MEMBER(
                                                   OpenSHC::Map::TileMapState_Func::isWallCornerForDiagonalDirection,
                                                   this)(this->DAT_SomeTile, this->DAT_SomeY, 5)
                                        != FALSE) {
                                        if (this->mapOrientation == OpenSHC::Map::Enums::MO_NORTH) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 128;
                                        } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_EAST) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 131;
                                        } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 130;
                                        } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_WEST) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 129;
                                        }
                                        this->LogicLayer[this->DAT_SomeTile] |= L_CRENEL_VARIATIONUnk;
                                    } else if (MACRO_CALL_MEMBER(
                                                   OpenSHC::Map::TileMapState_Func::isWallCornerForDiagonalDirection,
                                                   this)(this->DAT_SomeTile, this->DAT_SomeY, 7)
                                        != FALSE) {
                                        if (this->mapOrientation == OpenSHC::Map::Enums::MO_NORTH) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 129;
                                        } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_EAST) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 128;
                                        } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 131;
                                        } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_WEST) {
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[12] + 130;
                                        }
                                        this->LogicLayer[this->DAT_SomeTile] |= L_CRENEL_VARIATIONUnk;
                                    } else {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 132;
                                        this->LogicLayer[this->DAT_SomeTile] |= L_CRENEL_VARIATIONUnk;
                                    }
                                } else if ((this->LogicLayer[this->DAT_SomeTile] & L_STAIRS) != 0) {
                                    if (MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::hasHigherNeighborWithStairs,
                                            this)(this->DAT_SomeTile, this->DAT_SomeY, 0)
                                        != FALSE) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 134;
                                    } else if (MACRO_CALL_MEMBER(
                                                   OpenSHC::Map::TileMapState_Func::hasHigherNeighborWithStairs, this)(
                                                   this->DAT_SomeTile, this->DAT_SomeY, 2)
                                        != FALSE) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 135;
                                    } else if (MACRO_CALL_MEMBER(
                                                   OpenSHC::Map::TileMapState_Func::hasHigherNeighborWithStairs, this)(
                                                   this->DAT_SomeTile, this->DAT_SomeY, 4)
                                        != FALSE) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 136;
                                    } else if (MACRO_CALL_MEMBER(
                                                   OpenSHC::Map::TileMapState_Func::hasHigherNeighborWithStairs, this)(
                                                   this->DAT_SomeTile, this->DAT_SomeY, 6)
                                        != FALSE) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 133;
                                    } else if (MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::
                                                                     hasHigherPlainNeighborWithWallOrGatehouse,
                                                   this)(this->DAT_SomeTile, this->DAT_SomeY, 0)
                                        != FALSE) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 134;
                                    } else if (MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::
                                                                     hasHigherPlainNeighborWithWallOrGatehouse,
                                                   this)(this->DAT_SomeTile, this->DAT_SomeY, 2)
                                        != FALSE) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 135;
                                    } else if (MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::
                                                                     hasHigherPlainNeighborWithWallOrGatehouse,
                                                   this)(this->DAT_SomeTile, this->DAT_SomeY, 4)
                                        != FALSE) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 136;
                                    } else if (MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::
                                                                     hasHigherPlainNeighborWithWallOrGatehouse,
                                                   this)(this->DAT_SomeTile, this->DAT_SomeY, 6)
                                        != FALSE) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 133;
                                    } else {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 104;
                                    }
                                } else if (this->LuminesenceLayer[this->DAT_SomeTile] >= 4) {
                                    this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 104
                                        + (this->RandomLayer[this->DAT_SomeTile] & 7);
                                } else {
                                    this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 96
                                        + (this->RandomLayer[this->DAT_SomeTile] & 7);
                                }
                                continue;
                            } else if ((this->LogicLayer[this->DAT_SomeTile]
                                           & (L_SEA | L_ROCKY | L_WALL_OR_GATEHOUSE | L_BUILDING | L_BOULDERS
                                               | L_PEBBLES | L_IRON | L_RIVER | L_FARM_FIELD_WHEAT | L_FARM_FIELD_HOP
                                               | L_FARM_FIELD_APPLE | L_FARM_FIELD_DAIRY | L_KEEP_NON_MANOR_HOUSE
                                               | L_MARSH | L_OIL))
                                == 0) {
                                cornerMain = WCT_NONE;
                                this->WallOwnerLayer[this->DAT_SomeTile] &= ~WO_DAMAGED_WALL_GFXUnk;
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(wall, L_WALL_OR_GATEHOUSE)
                                wallNeighboursIndex = this->bitFlag;
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(m1, L_STOCKPILEUnk)
                                wallNeighboursIndex = ~this->bitFlag & wallNeighboursIndex;
                                if (wallNeighboursIndex != 0) {
                                    cornerBitsVal = wallNeighboursIndex & NM_CARDINALS;
                                    switch (cornerBitsVal) {
                                    case NM_NORTH | NM_WEST:
                                        cornerMain = WCT_NORTHWEST;
                                        if ((wallNeighboursIndex & (NM_NORTHEAST | NM_SOUTHWEST | NM_NORTHWEST))
                                            == (NM_NORTHEAST | NM_SOUTHWEST | NM_NORTHWEST)) {
                                            cornerMain = WCT_NONE;
                                        }
                                        break;
                                    case NM_SOUTH | NM_WEST:
                                        cornerMain = WCT_SOUTHWEST;
                                        if ((wallNeighboursIndex & (NM_SOUTHEAST | NM_SOUTHWEST | NM_NORTHWEST))
                                            == (NM_SOUTHEAST | NM_SOUTHWEST | NM_NORTHWEST)) {
                                            cornerMain = WCT_NONE;
                                        }
                                        break;
                                    case NM_EAST | NM_SOUTH:
                                        cornerMain = WCT_SOUTHEAST;
                                        if ((wallNeighboursIndex & (NM_NORTHEAST | NM_SOUTHEAST | NM_SOUTHWEST))
                                            == (NM_NORTHEAST | NM_SOUTHEAST | NM_SOUTHWEST)) {
                                            cornerMain = WCT_NONE;
                                        }
                                        break;
                                    case NM_NORTH | NM_EAST:
                                        cornerMain = WCT_NORTHEAST;
                                        if ((wallNeighboursIndex & (NM_NORTHEAST | NM_NORTHWEST))
                                            == (NM_SOUTHEAST | NM_SOUTHWEST | NM_NORTHWEST)) {
                                            cornerMain = WCT_NONE;
                                        }
                                    }
                                    if (cornerMain != WCT_NONE) {
                                        MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(r1, L_STAIRS)
                                        if (this->bitFlag != 0) {
                                            cornerMain = WCT_NONE;
                                        }
                                    }
                                    if (cornerMain != WCT_NONE) {
                                        switch (cornerMain) {
                                        case WCT_SOUTHEAST:
                                            firstTile3 = this->DAT_SomeTile
                                                + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                                    + CD_EAST];
                                            secondTileTmp = this->DAT_SomeTile
                                                + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                                    + CD_SOUTH];
                                            diagonalTileTmp = this->DAT_SomeTile
                                                + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                                    + CD_SOUTHEAST];
                                            break;
                                        case WCT_SOUTHWEST:
                                            firstTile3 = this->DAT_SomeTile
                                                + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                                    + CD_WEST];
                                            secondTileTmp = this->DAT_SomeTile
                                                + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                                    + CD_SOUTH];
                                            diagonalTileTmp = this->DAT_SomeTile
                                                + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                                    + CD_SOUTHWEST];
                                            break;
                                        case WCT_NORTHWEST:
                                            firstTile3 = this->DAT_SomeTile
                                                + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                                    + CD_WEST];
                                            secondTileTmp = this->DAT_SomeTile
                                                + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                                    + CD_NORTH];
                                            diagonalTileTmp = this->DAT_SomeTile
                                                + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                                    + CD_NORTHWEST];
                                            break;
                                        case WCT_NORTHEAST:
                                            firstTile3 = this->DAT_SomeTile
                                                + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                                    + CD_EAST];
                                            secondTileTmp = this->DAT_SomeTile
                                                + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                                    + CD_NORTH];
                                            diagonalTileTmp = this->DAT_SomeTile
                                                + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                                    + CD_NORTHEAST];
                                        }
                                        firstHeightVal = this->HeightLayer[firstTile3];
                                        secondHeightHere = this->HeightLayer[secondTileTmp];
                                        diagonalHeightG = this->HeightLayer[diagonalTileTmp];
                                        if ((DAT_TileMapState::instance.LogicLayer[diagonalTileTmp]
                                                & L_WALL_OR_GATEHOUSE)
                                            == 0) {
                                            diagonalHeightG = secondHeightHere;
                                        }
                                        wallHeightIndex = min(min(firstHeightVal, secondHeightHere), diagonalHeightG);
                                        if (this->HeightLayer[this->DAT_SomeTile] >= wallHeightIndex) {
                                            cornerMain = WCT_NONE;
                                        } else {
                                            this->WallGFXLayer[this->DAT_SomeTile] = (byte)wallHeightIndex;
                                            if (DAT_TileMapState::instance.DamageLayer[firstTile3] != 0
                                                || DAT_TileMapState::instance.DamageLayer[secondTileTmp] != 0
                                                || (DAT_TileMapState::instance.DamageLayer[diagonalTileTmp] != 0
                                                    && (DAT_TileMapState::instance.LogicLayer[diagonalTileTmp]
                                                           & L_WALL_OR_GATEHOUSE)
                                                        != 0)) {
                                                this->WallOwnerLayer[this->DAT_SomeTile] |= WO_DAMAGED_WALL_GFXUnk;
                                            }
                                        }
                                    }
                                    if (cornerMain != WCT_NONE) {
                                        cornerMain = ((cornerMain + 3) - this->mapOrientation / 2) % 4 + 1;
                                        switch (cornerMain) {
                                        case WCT_SOUTHEAST:
                                            this->MiscDisplayLayer[this->DAT_SomeTile]
                                                = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_SEA_CLIFF;
                                            this->AlphaGFXLayer[this->DAT_SomeTile] = 47;
                                            break;
                                        case WCT_SOUTHWEST:
                                            this->MiscDisplayLayer[this->DAT_SomeTile]
                                                = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_SEA_SHORE_EDGE;
                                            this->AlphaGFXLayer[this->DAT_SomeTile] = 46;
                                            break;
                                        case WCT_NORTHWEST:
                                            this->MiscDisplayLayer[this->DAT_SomeTile]
                                                = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_SEA_UNNAMED_0x80;
                                            this->AlphaGFXLayer[this->DAT_SomeTile] = 49;
                                            break;
                                        case WCT_NORTHEAST:
                                            this->MiscDisplayLayer[this->DAT_SomeTile]
                                                = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_SEA_SHORE;
                                            this->AlphaGFXLayer[this->DAT_SomeTile] = 48;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        rotationNew = DAT_PathFindingState::instance.mappingYRelated % MC_MAP_SECTOR_SIZE;
        for (blockRowVal = this->someIndex; blockRowVal <= this->someLimit; blockRowVal++) {
            for (blockColumnRef = this->someYLike; blockColumnRef <= this->someYLikeLimit; blockColumnRef++) {
                if (DAT_TileMapState::instance.mapping40x40[blockRowVal][blockColumnRef] != 0) {
                    for (subRow2 = rotationNew, rotationNew = 0; subRow2 < MC_MAP_SECTOR_SIZE; subRow2++) {
                        for (subColumnId = 0, this->DAT_SomeY = blockRowVal * MC_MAP_SECTOR_SIZE + subRow2,
                            this->DAT_SomeX = blockColumnRef * MC_MAP_SECTOR_SIZE;
                            subColumnId < MC_MAP_SECTOR_SIZE; subColumnId++, this->DAT_SomeX++) {
                            if (MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY)
                                == FALSE) {
                                continue;
                            }
                            this->DAT_SomeTile
                                = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY);
                            if ((this->LogicLayer[this->DAT_SomeTile] & (L_SEA | L_CRENEL | L_RIVER)) == 0) {
                                continue;
                            }
                            if (this->ChangedLayer[this->DAT_SomeTile] == 0) {
                                continue;
                            }
                            if (this->BuildingLayer[this->DAT_SomeTile] != 0) {
                                continue;
                            }
                            if ((this->LogicLayer[this->DAT_SomeTile]
                                    & (L_BORDER | L_BORDER_EDGE | L_KEEP_NON_MANOR_HOUSE))
                                != 0) {
                                continue;
                            }
                            tileXTmp = this->DAT_SomeX;
                            if ((this->LogicLayer[this->DAT_SomeTile] & L_SEA) != 0) {
                                this->MiscDisplayLayer[this->DAT_SomeTile]
                                    = this->MiscDisplayLayer[this->DAT_SomeTile] & (ushort)~MD_PILLAR_SIDESUnk;
                                facingTile = this->DAT_SomeTile
                                    + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                        + this->mapOrientation];
                                this->gfxTileHeight = this->HeightLayer[facingTile];
                                if ((this->LogicLayer[facingTile] & L_SEA) != 0) {
                                    this->gfxTileHeight = 0;
                                }
                                if ((this->LogicLayer[facingTile] & L_ROCKY) != 0) {
                                    this->gfxTileHeight = 20;
                                }
                                if (this->gfxTileHeight >= 20) {
                                    if (this->gfxTileHeight > 90) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[166] + 1518;
                                    } else if (this->gfxTileHeight > 40) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[166] + 1506;
                                    } else {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[166] + 1500;
                                    }
                                    this->PillarGFXLayer[this->DAT_SomeTile] = GM_FIRST_PICTURE_INDEX(9);
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_SEA_CLIFF;
                                }
                                shallowMaskMain = 0;
                                this->bitFlag = 0;
                                for (directionTmp = 0; directionTmp < CD_UPPER_LIMIT; directionTmp++) {
                                    neighbourTilePos = this->DAT_SomeTile
                                        + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                            + directionTmp];
                                    if (DAT_TileMapState::instance.HeightLayer[neighbourTilePos] < 20) {
                                        if ((this->LogicLayer[neighbourTilePos]
                                                & (L_SEA | L_BORDER | L_BORDER_EDGE | L_RIVER))
                                            == 0) {
                                            this->bitFlag |= NM_NORTH >> directionTmp;
                                        }
                                        if ((this->LogicLayer[neighbourTilePos] & (L_SEA | L_RIVER)) == 0
                                            && (this->Logic2Layer[neighbourTilePos] & L2_BEACH) != 0) {
                                            shallowMaskMain = NM_NORTH >> directionTmp | shallowMaskMain;
                                        }
                                    }
                                }
                                if (this->bitFlag != 0) {
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_SEA_SHORE;
                                    this->CertainPathLayer[this->DAT_SomeTile]
                                        = this->bitFlag | shallowMaskMain << CD_UPPER_LIMIT;
                                }
                            } else if ((this->LogicLayer[this->DAT_SomeTile] & L_RIVER) != 0) {
                                MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::computeTileCliffEdgeFlags, this)(
                                    this->DAT_SomeTile, tileXTmp, this->DAT_SomeY);
                            }
                            if ((this->LogicLayer[this->DAT_SomeTile] & L_CRENEL) != 0) {
                                leftTile8 = this->DAT_SomeTile
                                    + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                        + (this->screenSouthEastDirection + 7) % CD_UPPER_LIMIT];
                                rightTileCalc = this->DAT_SomeTile
                                    + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                        + (this->screenSouthEastDirection + 1) % CD_UPPER_LIMIT];
                                if (((this->LogicLayer[leftTile8] | this->LogicLayer[rightTileCalc]) & L_SEA) == 0
                                    && (this->MiscDisplayLayer[leftTile8] & MD_SEA_EDGES) != 0
                                    && (this->MiscDisplayLayer[rightTileCalc] & MD_SEA_EDGES) != 0) {
                                    if (this->LuminesenceLayer[this->DAT_SomeTile] >= 4) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 104
                                            + (this->RandomLayer[this->DAT_SomeTile] & 7);
                                    } else {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 96
                                            + (this->RandomLayer[this->DAT_SomeTile] & 7);
                                    }
                                }
                                leftTile8 = this->DAT_SomeTile
                                    + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                        + (this->screenSouthEastDirection + 1) % CD_UPPER_LIMIT];
                                rightTileCalc = this->DAT_SomeTile
                                    + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                        + (this->screenSouthEastDirection + 3) % CD_UPPER_LIMIT];
                                if (((this->LogicLayer[leftTile8] | this->LogicLayer[rightTileCalc]) & L_SEA) == 0
                                    && (this->MiscDisplayLayer[leftTile8] & MD_SEA_EDGES) != 0
                                    && (this->MiscDisplayLayer[rightTileCalc] & MD_SEA_EDGES) != 0) {
                                    if ((this->DAT_SomeY & 1) != 0) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 311;
                                    } else {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 312;
                                    }
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_SEA_EDGES;
                                }
                                leftTile8 = this->DAT_SomeTile
                                    + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                        + (this->screenSouthEastDirection + 5) % CD_UPPER_LIMIT];
                                rightTileCalc = this->DAT_SomeTile
                                    + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                        + (this->screenSouthEastDirection + 7) % CD_UPPER_LIMIT];
                                if (((this->LogicLayer[leftTile8] | this->LogicLayer[rightTileCalc]) & L_SEA) == 0
                                    && (this->MiscDisplayLayer[leftTile8] & MD_SEA_EDGES) != 0
                                    && (this->MiscDisplayLayer[rightTileCalc] & MD_SEA_EDGES) != 0) {
                                    if ((this->DAT_SomeY & 1) != 0) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 313;
                                    } else {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[12] + 314;
                                    }
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_SEA_EDGES;
                                }
                                leftTile8 = this->DAT_SomeTile
                                    + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                        + (this->screenSouthEastDirection + 3) % CD_UPPER_LIMIT];
                                rightTileCalc = this->DAT_SomeTile
                                    + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                        + (this->screenSouthEastDirection + 5) % CD_UPPER_LIMIT];
                                if (((this->LogicLayer[leftTile8] | this->LogicLayer[rightTileCalc]) & L_SEA) == 0
                                    && (this->MiscDisplayLayer[leftTile8] & MD_SEA_EDGES) != 0
                                    && (this->MiscDisplayLayer[rightTileCalc] & MD_SEA_EDGES) != 0) {
                                    this->GfxLayer[this->DAT_SomeTile]
                                        = GMFirstPictureIndex::instance[12] + 303 + this->DAT_SomeY % 8;
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_SEA_EDGES;
                                }
                            }
                        }
                    }
                }
            }
        }
        rotationNew = DAT_PathFindingState::instance.mappingYRelated % MC_MAP_SECTOR_SIZE;
        for (blockRowVal = this->someIndex; blockRowVal <= this->someLimit; blockRowVal++) {
            for (blockColumnRef = this->someYLike; blockColumnRef <= this->someYLikeLimit; blockColumnRef++) {
                if (DAT_TileMapState::instance.mapping40x40[blockRowVal][blockColumnRef] != 0) {
                    for (subRow2 = rotationNew, rotationNew = 0; subRow2 < MC_MAP_SECTOR_SIZE; subRow2++) {
                        for (subColumnId = 0, this->DAT_SomeY = blockRowVal * MC_MAP_SECTOR_SIZE + subRow2,
                            this->DAT_SomeX = blockColumnRef * MC_MAP_SECTOR_SIZE;
                            subColumnId < MC_MAP_SECTOR_SIZE; subColumnId++, this->DAT_SomeX++) {
                            if (MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY)
                                == FALSE) {
                                continue;
                            }
                            this->DAT_SomeTile
                                = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY);
                            if ((this->LogicLayer[this->DAT_SomeTile] & L_SEA) == 0) {
                                continue;
                            }
                            if (this->ChangedLayer[this->DAT_SomeTile] == 0) {
                                continue;
                            }
                            if ((this->LogicLayer[this->DAT_SomeTile]
                                    & (L_BORDER | L_BORDER_EDGE | L_KEEP_NON_MANOR_HOUSE))
                                != 0) {
                                continue;
                            }
                            if (this->BuildingLayer[this->DAT_SomeTile] != 0) {
                                continue;
                            }
                            if ((this->MiscDisplayLayer[this->DAT_SomeTile] & MD_SEA_CLIFF) != 0) {
                            } else {
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_MISC_8(m2, MD_SEA_UNNAMED_0x80)
                                wallMaskId = this->bitFlag;
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_MISC_8(m3, MD_SEA_CLIFF)
                                this->bitFlag &= ~wallMaskId;
                                this->bitFlag &= NM_NORTH | NM_NORTHEAST | NM_EAST | NM_WEST | NM_NORTHWEST;
                                if (this->bitFlag != 0) {
                                    this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[166] + 1488;
                                    this->PillarGFXLayer[this->DAT_SomeTile] = GM_FIRST_PICTURE_INDEX(9);
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_SEA_UNNAMED_0x80;
                                }
                            }
                        }
                    }
                }
            }
        }
        rotationNew = DAT_PathFindingState::instance.mappingYRelated % MC_MAP_SECTOR_SIZE;
        for (blockRowVal = this->someIndex; blockRowVal <= this->someLimit; blockRowVal++) {
            for (blockColumnRef = this->someYLike; blockColumnRef <= this->someYLikeLimit; blockColumnRef++) {
                if (DAT_TileMapState::instance.mapping40x40[blockRowVal][blockColumnRef] != 0) {
                    for (subRow2 = rotationNew, rotationNew = 0; subRow2 < MC_MAP_SECTOR_SIZE; subRow2++) {
                        for (subColumnId = 0, this->DAT_SomeY = blockRowVal * MC_MAP_SECTOR_SIZE + subRow2,
                            this->DAT_SomeX = blockColumnRef * MC_MAP_SECTOR_SIZE;
                            subColumnId < MC_MAP_SECTOR_SIZE; subColumnId++, this->DAT_SomeX++) {
                            if (MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY)
                                == FALSE) {
                                continue;
                            }
                            this->DAT_SomeTile
                                = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY);
                            if ((this->LogicLayer[this->DAT_SomeTile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                                continue;
                            }
                            if (this->ChangedLayer[this->DAT_SomeTile] == 0) {
                                continue;
                            }
                            // -= 1, not --: the decrement compiles to different code here
                            this->ChangedLayer[this->DAT_SomeTile] -= 1;
                            tileXTmp = this->DAT_SomeX;
                            if ((this->LogicLayer[this->DAT_SomeTile] & L_SEA) != 0) {
                                this->Logic2Layer[this->DAT_SomeTile] &= ~L2_PLATEAU_HIGH;
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_4(sea1, L_RIVER)
                                if (this->bitFlag != 0) {
                                    this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 764;
                                    this->Logic2Layer[this->DAT_SomeTile] |= L2_PLATEAU_HIGH;
                                    continue;
                                }
                                if ((this->MiscDisplayLayer[this->DAT_SomeTile] & (MD_SEA_CLIFF | MD_SEA_UNNAMED_0x80))
                                    != 0) {
                                } else {
                                    MACRO_NEIGHBOUR_FLAGS_GLOBAL_MISC_8(sea2, MD_SEA_CLIFF)
                                    seaMask_ = this->bitFlag;
                                    MACRO_NEIGHBOUR_FLAGS_GLOBAL_MISC_8(sea3, MD_SEA_UNNAMED_0x80)
                                    this->bitFlag &= ~seaMask_;
                                    this->bitFlag &= NM_NORTH | NM_NORTHEAST | NM_EAST | NM_WEST | NM_NORTHWEST;
                                    if (this->bitFlag != 0) {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[166] + 1476;
                                        this->PillarGFXLayer[this->DAT_SomeTile] = GM_FIRST_PICTURE_INDEX(9);
                                        this->MiscDisplayLayer[this->DAT_SomeTile]
                                            = this->MiscDisplayLayer[this->DAT_SomeTile]
                                            | (MD_SEA_CLIFF | MD_SEA_UNNAMED_0x80);
                                    }
                                }
                                if (this->LuminesenceLayer[this->DAT_SomeTile] > 2) {
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] & ~MD_SEA_CLIFF;
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] & ~MD_SEA_UNNAMED_0x80;
                                }
                                shadeLevelRef = this->LuminesenceLayer[this->DAT_SomeTile] - 2;
                                if (shadeLevelRef < 0) {
                                    shadeLevelRef = 0;
                                }
                                if ((this->MiscDisplayLayer[this->DAT_SomeTile] & (MD_SEA_CLIFF | MD_SEA_UNNAMED_0x80))
                                    != 0) {
                                } else if ((this->MiscDisplayLayer[this->DAT_SomeTile] & MD_SEA_SHORE) != 0) {
                                    pathModulusWork = 2;
                                    pathLowPos = this->CertainPathLayer[this->DAT_SomeTile] & NM_ALL;
                                    pathHighMaskCur
                                        = this->CertainPathLayer[this->DAT_SomeTile] >> CD_UPPER_LIMIT & NM_ALL;
                                    pathSymmetricNow = 0;
                                    if (pathLowPos == pathHighMaskCur) {
                                        pathSymmetricNow = 1;
                                    }
                                    pathLowPos <<= DAT_TileMapState::instance.mapOrientation;
                                    pathLowPos = pathLowPos & NM_ALL | pathLowPos >> CD_UPPER_LIMIT;
                                    switch (pathLowPos) {
                                    case NM_NORTH:
                                    case NM_NORTH | NM_NORTHWEST:
                                    case NM_NORTH | NM_NORTHEAST:
                                    case NM_NORTH | NM_NORTHEAST | NM_NORTHWEST:
                                        pathOffsetVal = 0;
                                        pathModulusWork = 4;
                                        break;
                                    case NM_EAST:
                                    case NM_EAST | NM_SOUTHEAST:
                                    case NM_NORTHEAST | NM_EAST:
                                    case NM_NORTHEAST | NM_EAST | NM_SOUTHEAST:
                                        pathOffsetVal = 4;
                                        pathModulusWork = 4;
                                        break;
                                    case NM_SOUTH:
                                    case NM_SOUTH | NM_SOUTHWEST:
                                    case NM_SOUTHEAST | NM_SOUTH:
                                    case NM_SOUTHEAST | NM_SOUTH | NM_SOUTHWEST:
                                        pathOffsetVal = 8;
                                        pathModulusWork = 4;
                                        break;
                                    case NM_WEST:
                                    case NM_WEST | NM_NORTHWEST:
                                    case NM_SOUTHWEST | NM_WEST:
                                    case NM_SOUTHWEST | NM_WEST | NM_NORTHWEST:
                                        pathOffsetVal = 12;
                                        pathModulusWork = 4;
                                        break;
                                    case NM_NORTH | NM_WEST | NM_NORTHWEST:
                                    case NM_NORTH | NM_SOUTHWEST | NM_WEST | NM_NORTHWEST:
                                    case NM_NORTH | NM_NORTHEAST | NM_WEST | NM_NORTHWEST:
                                    case NM_NORTH | NM_NORTHEAST | NM_SOUTHWEST | NM_WEST | NM_NORTHWEST:
                                        pathOffsetVal = 16;
                                        break;
                                    case NM_NORTH | NM_NORTHEAST | NM_EAST:
                                    case NM_NORTH | NM_NORTHEAST | NM_EAST | NM_NORTHWEST:
                                    case NM_NORTH | NM_NORTHEAST | NM_EAST | NM_SOUTHEAST:
                                    case NM_NORTH | NM_NORTHEAST | NM_EAST | NM_SOUTHEAST | NM_NORTHWEST:
                                        pathOffsetVal = 18;
                                        break;
                                    case NM_EAST | NM_SOUTHEAST | NM_SOUTH:
                                    case NM_EAST | NM_SOUTHEAST | NM_SOUTH | NM_SOUTHWEST:
                                    case NM_NORTHEAST | NM_EAST | NM_SOUTHEAST | NM_SOUTH:
                                    case NM_NORTHEAST | NM_EAST | NM_SOUTHEAST | NM_SOUTH | NM_SOUTHWEST:
                                        pathOffsetVal = 20;
                                        break;
                                    case NM_SOUTH | NM_SOUTHWEST | NM_WEST:
                                    case NM_SOUTH | NM_SOUTHWEST | NM_WEST | NM_NORTHWEST:
                                    case NM_SOUTHEAST | NM_SOUTH | NM_SOUTHWEST | NM_WEST:
                                    case NM_SOUTHEAST | NM_SOUTH | NM_SOUTHWEST | NM_WEST | NM_NORTHWEST:
                                        pathOffsetVal = 22;
                                        break;
                                    case NM_SOUTHEAST:
                                        pathOffsetVal = 24;
                                        break;
                                    case NM_SOUTHWEST:
                                        pathOffsetVal = 26;
                                        break;
                                    case NM_NORTHWEST:
                                        pathOffsetVal = 28;
                                        break;
                                    case NM_NORTHEAST:
                                        pathOffsetVal = 30;
                                        break;
                                    default:
                                        pathBitsWork = 0;
                                        for (pathBitValue = 0; pathBitValue < CD_UPPER_LIMIT; pathBitValue++) {
                                            if ((1 << pathBitValue & pathLowPos) != 0) {
                                                pathBitsWork += 1;
                                            }
                                        }
                                        if (pathBitsWork < 4) {
                                            pathOffsetVal = 32;
                                        } else {
                                            pathOffsetVal = 33;
                                        }
                                        pathModulusWork = 1;
                                    }
                                    pathOffsetVal
                                        = this->RandomLayer[this->DAT_SomeTile] % pathModulusWork + pathOffsetVal;
                                    if (pathSymmetricNow == 0) {
                                        pathOffsetVal += 102;
                                    }
                                    this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[166]
                                        + (pathOffsetVal + 43) + shadeLevelRef * 246 - 1;
                                } else {
                                    MACRO_NEIGHBOUR_FLAGS_GLOBAL_MISC_8(sea4, MD_SEA_SHORE)
                                    if (this->bitFlag != 0) {
                                        edgeModulusWork = 2;
                                        edgeMaskD = this->bitFlag;
                                        edgeMaskD <<= DAT_TileMapState::instance.mapOrientation;
                                        edgeMaskD = edgeMaskD & NM_ALL | edgeMaskD >> CD_UPPER_LIMIT;
                                        switch (edgeMaskD) {
                                        case NM_NORTH:
                                        case NM_NORTH | NM_NORTHWEST:
                                        case NM_NORTH | NM_NORTHEAST:
                                        case NM_NORTH | NM_NORTHEAST | NM_NORTHWEST:
                                            edgeOffsetId = 0;
                                            edgeModulusWork = 4;
                                            break;
                                        case NM_EAST:
                                        case NM_EAST | NM_SOUTHEAST:
                                        case NM_NORTHEAST | NM_EAST:
                                        case NM_NORTHEAST | NM_EAST | NM_SOUTHEAST:
                                            edgeOffsetId = 4;
                                            edgeModulusWork = 4;
                                            break;
                                        case NM_SOUTH:
                                        case NM_SOUTH | NM_SOUTHWEST:
                                        case NM_SOUTHEAST | NM_SOUTH:
                                        case NM_SOUTHEAST | NM_SOUTH | NM_SOUTHWEST:
                                            edgeOffsetId = 8;
                                            edgeModulusWork = 4;
                                            break;
                                        case NM_WEST:
                                        case NM_WEST | NM_NORTHWEST:
                                        case NM_SOUTHWEST | NM_WEST:
                                        case NM_SOUTHWEST | NM_WEST | NM_NORTHWEST:
                                            edgeOffsetId = 12;
                                            edgeModulusWork = 4;
                                            break;
                                        case NM_NORTH | NM_WEST | NM_NORTHWEST:
                                        case NM_NORTH | NM_SOUTHWEST | NM_WEST | NM_NORTHWEST:
                                        case NM_NORTH | NM_NORTHEAST | NM_WEST | NM_NORTHWEST:
                                        case NM_NORTH | NM_NORTHEAST | NM_SOUTHWEST | NM_WEST | NM_NORTHWEST:
                                            edgeOffsetId = 16;
                                            break;
                                        case NM_NORTH | NM_NORTHEAST | NM_EAST:
                                        case NM_NORTH | NM_NORTHEAST | NM_EAST | NM_NORTHWEST:
                                        case NM_NORTH | NM_NORTHEAST | NM_EAST | NM_SOUTHEAST:
                                        case NM_NORTH | NM_NORTHEAST | NM_EAST | NM_SOUTHEAST | NM_NORTHWEST:
                                            edgeOffsetId = 18;
                                            break;
                                        case NM_EAST | NM_SOUTHEAST | NM_SOUTH:
                                        case NM_EAST | NM_SOUTHEAST | NM_SOUTH | NM_SOUTHWEST:
                                        case NM_NORTHEAST | NM_EAST | NM_SOUTHEAST | NM_SOUTH:
                                        case NM_NORTHEAST | NM_EAST | NM_SOUTHEAST | NM_SOUTH | NM_SOUTHWEST:
                                            edgeOffsetId = 20;
                                            break;
                                        case NM_SOUTH | NM_SOUTHWEST | NM_WEST:
                                        case NM_SOUTH | NM_SOUTHWEST | NM_WEST | NM_NORTHWEST:
                                        case NM_SOUTHEAST | NM_SOUTH | NM_SOUTHWEST | NM_WEST:
                                        case NM_SOUTHEAST | NM_SOUTH | NM_SOUTHWEST | NM_WEST | NM_NORTHWEST:
                                            edgeOffsetId = 22;
                                            break;
                                        case NM_SOUTHEAST:
                                            edgeOffsetId = 24;
                                            break;
                                        case NM_SOUTHWEST:
                                            edgeOffsetId = 26;
                                            break;
                                        case NM_NORTHWEST:
                                            edgeOffsetId = 28;
                                            break;
                                        case NM_NORTHEAST:
                                            edgeOffsetId = 30;
                                            break;
                                        default:
                                            edgeBitsValue = 0;
                                            for (edgeBitId = 0; edgeBitId < CD_UPPER_LIMIT; edgeBitId++) {
                                                if ((1 << edgeBitId & edgeMaskD) != 0) {
                                                    edgeBitsValue += 1;
                                                }
                                            }
                                            if (edgeBitsValue < 4) {
                                                edgeOffsetId = 32;
                                            } else {
                                                edgeOffsetId = 33;
                                            }
                                            edgeModulusWork = 1;
                                        }
                                        edgeOffsetId
                                            = this->RandomLayer[this->DAT_SomeTile] % edgeModulusWork + edgeOffsetId;
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[166]
                                            + (edgeOffsetId + 9) + shadeLevelRef * 246 - 1;
                                        this->MiscDisplayLayer[this->DAT_SomeTile]
                                            = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_SEA_SHORE_EDGE;
                                    }
                                }
                                if ((this->MiscDisplayLayer[this->DAT_SomeTile] & MD_SEA_EDGES) == 0) {
                                    this->GfxLayer[this->DAT_SomeTile] = (this->RandomLayer[this->DAT_SomeTile] & 7)
                                        + GMFirstPictureIndex::instance[166] + shadeLevelRef * 246;
                                    this->PillarGFXLayer[this->DAT_SomeTile] = GM_FIRST_PICTURE_INDEX(9);
                                }
                                continue;
                            } else if ((this->LogicLayer[this->DAT_SomeTile] & L_RIVER) != 0) {
                                this->Logic2Layer[this->DAT_SomeTile] &= ~L2_PLATEAU_HIGH;
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_4(riv1, L_SEA)
                                if (this->bitFlag != 0) {
                                    this->Logic2Layer[this->DAT_SomeTile] |= L2_PLATEAU_HIGH;
                                    if ((this->Logic2Layer[this->DAT_SomeTile] & L2_BEACH) != 0) {
                                        this->Logic2Layer[this->DAT_SomeTile]
                                            = this->Logic2Layer[this->DAT_SomeTile] & ~L2_BEACH;
                                        this->WallGFXLayer[this->DAT_SomeTile]
                                            = this->RandomLayer[this->DAT_SomeTile] & 7;
                                    }
                                }
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_4(
                                    riv2, L_SEA OR L_BORDER OR L_BORDER_EDGE OR L_RIVER)
                                this->bitFlag = ~this->bitFlag;
                                this->bitFlag &= NM_CARDINALS;
                                if (this->bitFlag == 0) {
                                    MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(
                                        riv3, L_SEA OR L_BORDER OR L_BORDER_EDGE OR L_RIVER)
                                    this->bitFlag = ~this->bitFlag;
                                    this->bitFlag &= NM_DIAGONALS;
                                }
                                if (this->mapOrientation == OpenSHC::Map::Enums::MO_NORTH) {
                                    this->bitFlag = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        &DAT_DirectionAlgorithmState::instance)(this->bitFlag, 0);
                                } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_EAST) {
                                    this->bitFlag = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        &DAT_DirectionAlgorithmState::instance)(this->bitFlag, 2);
                                } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) {
                                    this->bitFlag = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        &DAT_DirectionAlgorithmState::instance)(this->bitFlag, 4);
                                } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_WEST) {
                                    this->bitFlag = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        &DAT_DirectionAlgorithmState::instance)(this->bitFlag, 6);
                                }
                                MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::propagateCliffEdgeFlagFromNeighbor,
                                    this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY);
                                if (this->Logic2Layer[this->DAT_SomeTile] == 0) {
                                    this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 532
                                        + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                        + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                    // the last TerrainFlagGraphicLookup entry is zero padding
                                    for (local_14_f = 0; local_14_f
                                        < countof(DAT_TerrainDefinedData::instance.TerrainFlagGraphicLookup) - 1;
                                        local_14_f++) {
                                        if (DAT_TerrainDefinedData::instance.TerrainFlagGraphicLookup[local_14_f].unk1
                                            == this->bitFlag) {
                                            MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_4(riv4, L_FORD)
                                            if (local_14_f < 4) {
                                                if (this->bitFlag == 0) {
                                                    this->GfxLayer[this->DAT_SomeTile]
                                                        = GMFirstPictureIndex::instance[5] + 564
                                                        + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                                        + DAT_TerrainDefinedData::instance
                                                              .TerrainFlagGraphicLookup[local_14_f]
                                                              .unk2;
                                                } else {
                                                    this->GfxLayer[this->DAT_SomeTile]
                                                        = GMFirstPictureIndex::instance[5] + 732
                                                        + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                                        + DAT_TerrainDefinedData::instance
                                                              .TerrainFlagGraphicLookup[local_14_f]
                                                              .unk2;
                                                }
                                            } else if (this->bitFlag != 0) {
                                            } else if (local_14_f == 4) {
                                                this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5]
                                                    + 596 + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                                    + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                            } else if (local_14_f == 5) {
                                                this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5]
                                                    + 628 + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                                    + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                            } else if (local_14_f == 6) {
                                                this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5]
                                                    + 660 + this->LuminesenceLayer[this->DAT_SomeTile];
                                            }
                                            break;
                                        }
                                    }
                                }
                                if ((this->Logic2Layer[this->DAT_SomeTile] & L2_BEACH) != 0) {
                                    bankBase_ = (this->WallGFXLayer[this->DAT_SomeTile] & 8) * 8 + 909;
                                    switch (this->mapOrientation) {
                                    case OpenSHC::Map::Enums::MO_NORTH:
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5]
                                            + bankBase_ + ((this->WallGFXLayer[this->DAT_SomeTile] & 0x3e0) >> 5) * 8
                                            - 1;
                                        break;
                                    case OpenSHC::Map::Enums::MO_EAST:
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5]
                                            + bankBase_
                                            + (((this->WallGFXLayer[this->DAT_SomeTile] & 0x3e0) >> 5)
                                                      - OpenSHC::Map::Enums::MO_EAST
                                                  & CD_UPPER_LIMIT - 1)
                                                * 8
                                            - 1;
                                        break;
                                    case OpenSHC::Map::Enums::MO_SOUTH:
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5]
                                            + bankBase_
                                            + (((this->WallGFXLayer[this->DAT_SomeTile] & 0x3e0) >> 5)
                                                      - OpenSHC::Map::Enums::MO_SOUTH
                                                  & CD_UPPER_LIMIT - 1)
                                                * 8
                                            - 1;
                                        break;
                                    default:
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5]
                                            + bankBase_
                                            + (((this->WallGFXLayer[this->DAT_SomeTile] & 0x3e0) >> 5)
                                                      - OpenSHC::Map::Enums::MO_WEST
                                                  & CD_UPPER_LIMIT - 1)
                                                * 8
                                            - 1;
                                    }
                                }
                                if ((this->Logic2Layer[this->DAT_SomeTile]
                                        & (L2_OASIS_GRASS | L2_STONES_OR_DRIVEN_SANDUnk))
                                    != 0) {
                                    this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 764;
                                } else if ((this->Logic2Layer[this->DAT_SomeTile] & (L2_PLATEAU_HIGH | L2_THICK_SCRUB))
                                    != 0) {
                                    MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(riv5, L_SEA)
                                    riverMaskA = this->bitFlag;
                                    MACRO_NEIGHBOUR_FLAGS_GLOBAL_TERRAIN_8(
                                        riv6, L2_OASIS_GRASS OR L2_STONES_OR_DRIVEN_SANDUnk)
                                    this->bitFlag |= riverMaskA;
                                    bankDirection = -1;
                                    if (this->bitFlag != 0) {
                                        if ((this->bitFlag & NM_NORTH) != 0) {
                                            if ((this->bitFlag & NM_EAST) != 0) {
                                                bankDirection = CD_SOUTHWEST;
                                            } else if ((this->bitFlag & NM_WEST) != 0) {
                                                bankDirection = CD_SOUTHEAST;
                                            } else if ((this->bitFlag & (NM_NORTHEAST | NM_NORTHWEST))
                                                == (NM_NORTHEAST | NM_NORTHWEST)) {
                                                bankDirection = CD_SOUTH;
                                            } else {
                                                bankDirection = CD_SOUTH;
                                            }
                                        } else if ((this->bitFlag & NM_EAST) != 0) {
                                            if ((this->bitFlag & NM_SOUTH) != 0) {
                                                bankDirection = CD_NORTHWEST;
                                            } else if ((this->bitFlag & NM_NORTH) != 0) {
                                                bankDirection = CD_SOUTHWEST;
                                            } else if ((this->bitFlag & (NM_NORTHEAST | NM_SOUTHEAST))
                                                == (NM_NORTHEAST | NM_SOUTHEAST)) {
                                                bankDirection = CD_WEST;
                                            } else {
                                                bankDirection = CD_WEST;
                                            }
                                        } else if ((this->bitFlag & NM_SOUTH) != 0) {
                                            if ((this->bitFlag & NM_WEST) != 0) {
                                                bankDirection = CD_NORTHEAST;
                                            } else if ((this->bitFlag & NM_EAST) != 0) {
                                                bankDirection = CD_NORTHWEST;
                                            } else if ((this->bitFlag & (NM_SOUTHEAST | NM_SOUTHWEST))
                                                == (NM_SOUTHEAST | NM_SOUTHWEST)) {
                                                bankDirection = CD_NORTH;
                                            } else {
                                                bankDirection = CD_NORTH;
                                            }
                                        } else if ((this->bitFlag & NM_WEST) != 0) {
                                            if ((this->bitFlag & NM_NORTH) != 0) {
                                                bankDirection = CD_SOUTHEAST;
                                            } else if ((this->bitFlag & NM_SOUTH) != 0) {
                                                bankDirection = CD_NORTHEAST;
                                            } else if ((this->bitFlag & (NM_SOUTHWEST | NM_NORTHWEST))
                                                == (NM_SOUTHWEST | NM_NORTHWEST)) {
                                                bankDirection = CD_EAST;
                                            } else {
                                                bankDirection = CD_EAST;
                                            }
                                        } else if (this->bitFlag == NM_NORTHEAST) {
                                            bankDirection = CD_SOUTHWEST;
                                        } else if (this->bitFlag == NM_NORTHWEST) {
                                            bankDirection = CD_SOUTHEAST;
                                        } else if (this->bitFlag == NM_SOUTHWEST) {
                                            bankDirection = CD_NORTHEAST;
                                        } else if (this->bitFlag == NM_SOUTHEAST) {
                                            bankDirection = CD_NORTHWEST;
                                        } else if (this->bitFlag == (NM_NORTHEAST | NM_NORTHWEST)) {
                                            bankDirection = CD_SOUTH;
                                        } else if (this->bitFlag == (NM_NORTHEAST | NM_SOUTHEAST)) {
                                            bankDirection = CD_WEST;
                                        } else if (this->bitFlag == (NM_SOUTHEAST | NM_SOUTHWEST)) {
                                            bankDirection = CD_NORTH;
                                        } else if (this->bitFlag == (NM_SOUTHWEST | NM_NORTHWEST)) {
                                            bankDirection = CD_EAST;
                                        }
                                        if (bankDirection == -1) {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 532
                                                + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                                + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                            this->Logic2Layer[this->DAT_SomeTile]
                                                = this->Logic2Layer[this->DAT_SomeTile] & ~L2_THICK_SCRUB;
                                        } else {
                                            bankDirection = (bankDirection - this->mapOrientation + CD_UPPER_LIMIT)
                                                % CD_UPPER_LIMIT;
                                            this->GfxLayer[this->DAT_SomeTile]
                                                = GMFirstPictureIndex::instance[5] + bankDirection * 16 + 780;
                                        }
                                    } else {
                                        MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(riv7, L_RIVER)
                                        if (this->bitFlag != 0) {
                                            tileHeightAt = this->HeightLayer[this->DAT_SomeTile];
                                            for (local_14_f = 0;
                                                local_14_f < countof(DAT_TerrainDefinedData::instance.field_0x370c);
                                                local_14_f++) {
                                                if ((this->bitFlag & 1 << local_14_f) != 0) {
                                                    lowerTileIndex = this->DAT_SomeTile
                                                        + this->directionTranslationMatrix[0][this->DAT_SomeY
                                                                * CD_UPPER_LIMIT
                                                            + DAT_TerrainDefinedData::instance
                                                                .field_0x370c[local_14_f]];
                                                    if (this->HeightLayer[lowerTileIndex] <= tileHeightAt) {
                                                        this->bitFlag &= ~(1 << local_14_f);
                                                    }
                                                }
                                            }
                                            if (this->bitFlag != 0) {
                                                if ((this->bitFlag & NM_NORTH) != 0) {
                                                    if ((this->bitFlag & NM_EAST) != 0) {
                                                        bankDirection = CD_SOUTHWEST;
                                                    } else if ((this->bitFlag & NM_WEST) != 0) {
                                                        bankDirection = CD_SOUTHEAST;
                                                    } else if ((this->bitFlag & (NM_NORTHEAST | NM_NORTHWEST))
                                                        == (NM_NORTHEAST | NM_NORTHWEST)) {
                                                        bankDirection = CD_SOUTH;
                                                    } else {
                                                        bankDirection = CD_SOUTH;
                                                    }
                                                } else if ((this->bitFlag & NM_EAST) != 0) {
                                                    if ((this->bitFlag & NM_SOUTH) != 0) {
                                                        bankDirection = CD_NORTHWEST;
                                                    } else if ((this->bitFlag & NM_NORTH) != 0) {
                                                        bankDirection = CD_SOUTHWEST;
                                                    } else if ((this->bitFlag & (NM_NORTHEAST | NM_SOUTHEAST))
                                                        == (NM_NORTHEAST | NM_SOUTHEAST)) {
                                                        bankDirection = CD_WEST;
                                                    } else {
                                                        bankDirection = CD_WEST;
                                                    }
                                                } else if ((this->bitFlag & NM_SOUTH) != 0) {
                                                    if ((this->bitFlag & NM_WEST) != 0) {
                                                        bankDirection = CD_NORTHEAST;
                                                    } else if ((this->bitFlag & NM_EAST) != 0) {
                                                        bankDirection = CD_NORTHWEST;
                                                    } else if ((this->bitFlag & (NM_SOUTHEAST | NM_SOUTHWEST))
                                                        == (NM_SOUTHEAST | NM_SOUTHWEST)) {
                                                        bankDirection = CD_NORTH;
                                                    } else {
                                                        bankDirection = CD_NORTH;
                                                    }
                                                } else if ((this->bitFlag & NM_WEST) != 0) {
                                                    if ((this->bitFlag & NM_NORTH) != 0) {
                                                        bankDirection = CD_SOUTHEAST;
                                                    } else if ((this->bitFlag & NM_SOUTH) != 0) {
                                                        bankDirection = CD_NORTHEAST;
                                                    } else if ((this->bitFlag & (NM_SOUTHWEST | NM_NORTHWEST))
                                                        == (NM_SOUTHWEST | NM_NORTHWEST)) {
                                                        bankDirection = CD_EAST;
                                                    } else {
                                                        bankDirection = CD_EAST;
                                                    }
                                                } else if (this->bitFlag == (NM_NORTHEAST | NM_NORTHWEST)) {
                                                    bankDirection = CD_SOUTH;
                                                } else if (this->bitFlag == (NM_NORTHEAST | NM_SOUTHEAST)) {
                                                    bankDirection = CD_WEST;
                                                } else if (this->bitFlag == (NM_SOUTHEAST | NM_SOUTHWEST)) {
                                                    bankDirection = CD_NORTH;
                                                } else if (this->bitFlag == (NM_SOUTHWEST | NM_NORTHWEST)) {
                                                    bankDirection = CD_EAST;
                                                } else if ((this->bitFlag & NM_NORTHEAST) != 0) {
                                                    bankDirection = CD_SOUTHWEST;
                                                } else if ((this->bitFlag & NM_NORTHWEST) != 0) {
                                                    bankDirection = CD_SOUTHEAST;
                                                } else if ((this->bitFlag & NM_SOUTHWEST) != 0) {
                                                    bankDirection = CD_NORTHEAST;
                                                } else if ((this->bitFlag & NM_SOUTHEAST) != 0) {
                                                    bankDirection = CD_NORTHWEST;
                                                }
                                                bankDirection = (bankDirection - this->mapOrientation + CD_UPPER_LIMIT)
                                                    % CD_UPPER_LIMIT;
                                                this->GfxLayer[this->DAT_SomeTile]
                                                    = GMFirstPictureIndex::instance[5] + bankDirection * 16 + 780;
                                            }
                                        }
                                        if (bankDirection == -1) {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 532
                                                + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                                + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                            this->Logic2Layer[this->DAT_SomeTile]
                                                = this->Logic2Layer[this->DAT_SomeTile] & ~L2_THICK_SCRUB;
                                        }
                                    }
                                } else if ((this->Logic2Layer[this->DAT_SomeTile] & L2_SCRUB) != 0) {
                                    this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 1036;
                                } else if ((this->Logic2Layer[this->DAT_SomeTile] & L2_EARTH_AND_STONES) != 0) {
                                    this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 1044;
                                } else if ((this->Logic2Layer[this->DAT_SomeTile] & L2_PLATEAU_MEDIUM) != 0) {
                                    this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 1052;
                                }
                            } else if ((this->LogicLayer[this->DAT_SomeTile] & L_FORD) != 0) {
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_4(ford1, L_RIVER OR L_FORD)
                                this->bitFlag = ~this->bitFlag;
                                this->bitFlag &= NM_CARDINALS;
                                if (this->bitFlag == 0) {
                                    MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(ford2, L_RIVER OR L_FORD)
                                    this->bitFlag = ~this->bitFlag;
                                    this->bitFlag &= NM_DIAGONALS;
                                }
                                if (this->mapOrientation == OpenSHC::Map::Enums::MO_NORTH) {
                                    this->bitFlag = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        &DAT_DirectionAlgorithmState::instance)(this->bitFlag, 0);
                                } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_EAST) {
                                    this->bitFlag = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        &DAT_DirectionAlgorithmState::instance)(this->bitFlag, 2);
                                } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) {
                                    this->bitFlag = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        &DAT_DirectionAlgorithmState::instance)(this->bitFlag, 4);
                                } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_WEST) {
                                    this->bitFlag = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        &DAT_DirectionAlgorithmState::instance)(this->bitFlag, 6);
                                }
                                this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 668
                                    + this->LuminesenceLayer[this->DAT_SomeTile] * 8
                                    + (this->RandomLayer[this->DAT_SomeTile] & 7);
                                // the last TerrainFlagGraphicLookup entry is zero padding
                                for (local_14_f = 0;
                                    local_14_f < countof(DAT_TerrainDefinedData::instance.TerrainFlagGraphicLookup) - 1;
                                    local_14_f++) {
                                    if (DAT_TerrainDefinedData::instance.TerrainFlagGraphicLookup[local_14_f].unk1
                                        == this->bitFlag) {
                                        if (local_14_f < 4) {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 564
                                                + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                                + DAT_TerrainDefinedData::instance.TerrainFlagGraphicLookup[local_14_f]
                                                      .unk2;
                                        } else if (local_14_f == 4) {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 596
                                                + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                                + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                        } else if (local_14_f == 5) {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 628
                                                + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                                + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                        } else if (local_14_f == 6) {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 660
                                                + this->LuminesenceLayer[this->DAT_SomeTile];
                                        }
                                        break;
                                    }
                                }
                            } else if ((this->LogicLayer[this->DAT_SomeTile] & L_PLAIN2_AND_PITCH) != 0) {
                                this->MiscDisplayLayer[this->DAT_SomeTile]
                                    = this->MiscDisplayLayer[this->DAT_SomeTile] & ~MD_RUBBLE_EDGEUnk;
                                ditchIDCur = MACRO_CALL_MEMBER(
                                    OpenSHC::Map::TileMapState_Func::getPitchDitchIDForTile, this)(this->DAT_SomeTile);
                                if (ditchIDCur != 0) {
                                    if (this->pitchDitches[ditchIDCur].state < 2
                                        && MACRO_CALL_MEMBER(OpenSHC::Game::GameStateStructures_Func::isSameTeam,
                                               &DAT_GameState::instance)(this->pitchDitches[ditchIDCur].owner,
                                               DAT_GameSynchronyState::instance.currentPlayerSlotID)
                                            == FALSE
                                        && DAT_GameCore::instance.gameMode_2 != OpenSHC::Game::GM_EDITOR) {
                                        if ((this->LogicLayer[this->DAT_SomeTile] & L_DEFAULT_EARTH_OR_TEXTURE) != 0) {
                                            this->GfxLayer[this->DAT_SomeTile] = 0;
                                            continue;
                                        } else {
                                            goto plainTerrain;
                                        }
                                    }
                                    rampRotation
                                        = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::computeClimbRampRotation,
                                            this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY);
                                    this->PillarGFXLayer[this->DAT_SomeTile]
                                        = GMFirstPictureIndex::instance[9] + this->wallCornerRotation - 1;
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_PILLAR_Y_OFFSETUnk;
                                    this->GfxLayer[this->DAT_SomeTile]
                                        = (this->pitchDitches[ditchIDCur].rng & 7) + GMFirstPictureIndex::instance[140];
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_RUBBLE_EDGEUnk;
                                    if ((this->MiscDisplayLayer[this->DAT_SomeTile] & MD_SEA_UNNAMED_0x80) != 0) {
                                        goto wallAlpha;
                                    }
                                    continue;
                                }
                                goto plainTerrain;
                            } else if (this->BuildingLayer[this->DAT_SomeTile] != 0) {
                                buildingIDTmp = this->BuildingLayer[this->DAT_SomeTile];
                                if (DAT_BuildingsState::instance.buildings[buildingIDTmp].buildingType
                                    == OpenSHC::Map::Buildings::BT_STOCKPILE) {
                                    this->wallCornerRotation = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::TileMapState_Func::computeWallCornerRenderRotation, this)(
                                        tileXTmp);
                                    this->WallGFXLayer[this->DAT_SomeTile]
                                        = GMFirstPictureIndex::instance[10] + this->wallCornerRotation - 1;
                                }
                                rampRotation
                                    = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::computeClimbRampRotation,
                                        this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY);
                                switch (DAT_BuildingsState::instance.buildings[buildingIDTmp].buildingType) {
                                case OpenSHC::Map::Buildings::BT_FIREBALLISTA:
                                case OpenSHC::Map::Buildings::BT_CATAPULT:
                                case OpenSHC::Map::Buildings::BT_TREBUCHET:
                                case OpenSHC::Map::Buildings::BT_BATTERINGRAM:
                                case OpenSHC::Map::Buildings::BT_SIEGETOWER:
                                case OpenSHC::Map::Buildings::BT_SHIELD:
                                    if (rampRotation == 0) {
                                        heightPicture_ = (this->HeightLayer[this->DAT_SomeTile] / 8 - 1) * 64 + 1;
                                        this->PillarGFXLayer[this->DAT_SomeTile] = (heightPicture_ - 1) / 2
                                            + GMFirstPictureIndex::instance[3]
                                            + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                            + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                        break;
                                    }
                                default:
                                    this->PillarGFXLayer[this->DAT_SomeTile]
                                        = GMFirstPictureIndex::instance[9] + this->wallCornerRotation - 1;
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_PILLAR_Y_OFFSETUnk;
                                }
                                if (DAT_BuildingsState::instance.buildings[buildingIDTmp].buildingType
                                        == OpenSHC::Map::Buildings::BT_KILLINGPIT
                                    && DAT_BuildingsState::instance.buildings[buildingIDTmp].state <= 0
                                    && MACRO_CALL_MEMBER(OpenSHC::Game::GameStateStructures_Func::isSameTeam,
                                           &DAT_GameState::instance)(
                                           DAT_BuildingsState::instance.buildings[buildingIDTmp].owner,
                                           DAT_GameSynchronyState::instance.currentPlayerSlotID)
                                        == FALSE
                                    && DAT_GameCore::instance.gameMode_2 != OpenSHC::Game::GM_EDITOR) {
                                    if ((this->LogicLayer[this->DAT_SomeTile] & L_DEFAULT_EARTH_OR_TEXTURE) != 0) {
                                        this->GfxLayer[this->DAT_SomeTile] = 0;
                                        continue;
                                    }
                                    goto plainTerrain;
                                }
                                if (DAT_BuildingsState::instance.buildings[buildingIDTmp].buildingType
                                    == OpenSHC::Map::Buildings::BT_SIEGETOWER_PLACED) {
                                    goto plainTerrain;
                                }
                                if (DAT_BuildingsState::instance.buildings[buildingIDTmp].currentTilePositionAdjusted
                                    != this->DAT_SomeTile) {
                                    continue;
                                }
                                MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::updateBuildingGraphicsLayer, this)(
                                    buildingIDTmp);
                            } else if ((this->LogicLayer[this->DAT_SomeTile] & L_KEEP_NON_MANOR_HOUSE) != 0) {
                                buildingIDTmp = this->BuildingLayer[this->DAT_SomeTile];
                                if (DAT_BuildingsState::instance.buildings[buildingIDTmp].currentTilePositionAdjusted
                                    != this->DAT_SomeTile) {
                                    continue;
                                }
                                MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::updateBuildingGraphicsLayer, this)(
                                    buildingIDTmp);
                            } else if ((this->LogicLayer[this->DAT_SomeTile] & L_ROCKY) != 0
                                && (this->LogicLayer[this->DAT_SomeTile] & L_WALL_OR_GATEHOUSE) == 0) {
                                rampRotation
                                    = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::computeClimbRampRotation,
                                        this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY);
                                this->PillarGFXLayer[this->DAT_SomeTile]
                                    = GMFirstPictureIndex::instance[9] + this->wallCornerRotation - 1;
                                this->MiscDisplayLayer[this->DAT_SomeTile]
                                    = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_PILLAR_Y_OFFSETUnk;
                                rockIndexId = this->OrganismLayer[this->DAT_SomeTile];
                                if (rockIndexId >= 2000) {
                                    rockIndexId -= 2000;
                                    if (DAT_LandscapeState::instance.rocks[rockIndexId].tile != this->DAT_SomeTile) {
                                        continue;
                                    }
                                    MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::applyRockGraphicsToFootprint,
                                        this)(rockIndexId);
                                    continue;
                                }
                                this->wallCornerRotation = this->RandomLayer[this->DAT_SomeTile] & 7;
                                this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[56]
                                    + this->LuminesenceLayer[this->DAT_SomeTile] * 8 + this->wallCornerRotation;
                            } else if ((this->LogicLayer[this->DAT_SomeTile] & L_BOULDERS) != 0) {
                                rampRotation
                                    = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::computeClimbRampRotation,
                                        this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY);
                                this->PillarGFXLayer[this->DAT_SomeTile]
                                    = GMFirstPictureIndex::instance[9] + this->wallCornerRotation - 1;
                                this->MiscDisplayLayer[this->DAT_SomeTile]
                                    = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_PILLAR_Y_OFFSETUnk;
                                this->wallCornerRotation = this->RandomLayer[this->DAT_SomeTile] & 0xf;
                                if (this->LuminesenceLayer[this->DAT_SomeTile] >= 6) {
                                    this->GfxLayer[this->DAT_SomeTile]
                                        = GMFirstPictureIndex::instance[12] + 80 + this->wallCornerRotation;
                                } else {
                                    this->GfxLayer[this->DAT_SomeTile]
                                        = GMFirstPictureIndex::instance[12] + 64 + this->wallCornerRotation;
                                }
                            } else if ((this->LogicLayer[this->DAT_SomeTile] & L_PEBBLES) != 0) {
                                rampRotation
                                    = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::computeClimbRampRotation,
                                        this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY);
                                this->PillarGFXLayer[this->DAT_SomeTile]
                                    = GMFirstPictureIndex::instance[9] + this->wallCornerRotation - 1;
                                this->MiscDisplayLayer[this->DAT_SomeTile]
                                    = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_PILLAR_Y_OFFSETUnk;
                                this->wallCornerRotation = this->RandomLayer[this->DAT_SomeTile] & 0xf;
                                if (this->LuminesenceLayer[this->DAT_SomeTile] >= 6) {
                                    this->GfxLayer[this->DAT_SomeTile]
                                        = GMFirstPictureIndex::instance[12] + 48 + this->wallCornerRotation;
                                } else {
                                    this->GfxLayer[this->DAT_SomeTile]
                                        = GMFirstPictureIndex::instance[12] + 32 + this->wallCornerRotation;
                                }
                            } else if ((this->LogicLayer[this->DAT_SomeTile] & L_IRON) != 0) {
                                rampRotation
                                    = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::computeClimbRampRotation,
                                        this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY);
                                this->PillarGFXLayer[this->DAT_SomeTile]
                                    = GMFirstPictureIndex::instance[9] + this->wallCornerRotation - 1;
                                this->MiscDisplayLayer[this->DAT_SomeTile]
                                    = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_PILLAR_Y_OFFSETUnk;
                                this->wallCornerRotation = this->RandomLayer[this->DAT_SomeTile] & 0xf;
                                this->GfxLayer[this->DAT_SomeTile]
                                    = GMFirstPictureIndex::instance[12] + 238 + this->wallCornerRotation;
                            } else if ((this->LogicLayer[this->DAT_SomeTile] & L_OIL) != 0) {
                                this->PillarGFXLayer[this->DAT_SomeTile] = GM_FIRST_PICTURE_INDEX(9);
                                this->wallCornerRotation = this->RandomLayer[this->DAT_SomeTile] & 7;
                                this->GfxLayer[this->DAT_SomeTile]
                                    = GMFirstPictureIndex::instance[55] + 1064 + this->wallCornerRotation * 16;
                                if (this->wallCornerRotation == 0) {
                                    this->WallGFXLayer[this->DAT_SomeTile]
                                        = (this->RandomLayer[this->DAT_SomeTile] + this->DAT_SomeX + this->DAT_SomeY)
                                        & 0x1ff;
                                } else if (this->wallCornerRotation == 1) {
                                    this->WallGFXLayer[this->DAT_SomeTile]
                                        = (this->RandomLayer[this->DAT_SomeTile] + this->DAT_SomeX + this->DAT_SomeY)
                                        & 0x1ff;
                                } else if (this->wallCornerRotation == 2) {
                                    this->WallGFXLayer[this->DAT_SomeTile]
                                        = (this->RandomLayer[this->DAT_SomeTile] + this->DAT_SomeX + this->DAT_SomeY)
                                        & 0x7f;
                                } else if (this->wallCornerRotation == 3) {
                                    this->WallGFXLayer[this->DAT_SomeTile]
                                        = (this->RandomLayer[this->DAT_SomeTile] + this->DAT_SomeX + this->DAT_SomeY)
                                        & 0x7f;
                                } else if (this->wallCornerRotation == 4) {
                                    this->WallGFXLayer[this->DAT_SomeTile]
                                        = (this->RandomLayer[this->DAT_SomeTile] + this->DAT_SomeX + this->DAT_SomeY)
                                        & 0xff;
                                } else if (this->wallCornerRotation == 5) {
                                    this->WallGFXLayer[this->DAT_SomeTile]
                                        = (this->RandomLayer[this->DAT_SomeTile] + this->DAT_SomeX + this->DAT_SomeY)
                                        & 0xff;
                                } else if (this->wallCornerRotation == 6) {
                                    this->WallGFXLayer[this->DAT_SomeTile]
                                        = (this->RandomLayer[this->DAT_SomeTile] + this->DAT_SomeX + this->DAT_SomeY)
                                        & 0x7f;
                                } else if (this->wallCornerRotation == 7) {
                                    this->WallGFXLayer[this->DAT_SomeTile]
                                        = (this->RandomLayer[this->DAT_SomeTile] + this->DAT_SomeX + this->DAT_SomeY)
                                        & 0x7f;
                                }
                            } else if ((this->LogicLayer[this->DAT_SomeTile] & L_MOAT) != 0) {
                                this->bitFlag = 0;
                                for (moatDirectionValue = 0; moatDirectionValue < CD_UPPER_LIMIT;
                                    moatDirectionValue += 2) {
                                    moatTile6 = this->DAT_SomeTile
                                        + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                            + moatDirectionValue];
                                    if ((this->LogicLayer[moatTile6] & L_MOAT) != 0) {
                                        this->bitFlag |= NM_NORTH >> moatDirectionValue;
                                    } else if (this->BuildingLayer[moatTile6] != 0) {
                                        buildingIDTmp = this->BuildingLayer[moatTile6];
                                        if (DAT_BuildingsState::instance.buildings[buildingIDTmp].buildingType
                                                == OpenSHC::Map::Buildings::BT_DRAWBRIDGE
                                            && MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::returnOwnedMoatAtTile,
                                                   this)(moatTile6)
                                                != 0) {
                                            this->bitFlag |= NM_NORTH >> moatDirectionValue;
                                        }
                                    }
                                }
                                this->bitFlag = ~this->bitFlag;
                                this->bitFlag &= NM_CARDINALS;
                                if (this->bitFlag == 0) {
                                    this->bitFlag = 0;
                                    for (moatDirectionValue = 1; moatDirectionValue < CD_UPPER_LIMIT;
                                        moatDirectionValue += 2) {
                                        moatTile6 = this->DAT_SomeTile
                                            + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                                + moatDirectionValue];
                                        if ((this->LogicLayer[moatTile6] & L_MOAT) != 0) {
                                            this->bitFlag |= NM_NORTH >> moatDirectionValue;
                                        } else if (this->BuildingLayer[moatTile6] != 0) {
                                            buildingIDTmp = this->BuildingLayer[moatTile6];
                                            if (DAT_BuildingsState::instance.buildings[buildingIDTmp].buildingType
                                                    == OpenSHC::Map::Buildings::BT_DRAWBRIDGE
                                                && MACRO_CALL_MEMBER(
                                                       OpenSHC::Map::TileMapState_Func::returnOwnedMoatAtTile, this)(
                                                       moatTile6)
                                                    != 0) {
                                                this->bitFlag |= NM_NORTH >> moatDirectionValue;
                                            }
                                        }
                                    }
                                    this->bitFlag = ~this->bitFlag;
                                    this->bitFlag &= NM_DIAGONALS;
                                }
                                if (this->mapOrientation == OpenSHC::Map::Enums::MO_NORTH) {
                                    this->bitFlag = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        &DAT_DirectionAlgorithmState::instance)(this->bitFlag, 0);
                                } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_EAST) {
                                    this->bitFlag = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        &DAT_DirectionAlgorithmState::instance)(this->bitFlag, 2);
                                } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) {
                                    this->bitFlag = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        &DAT_DirectionAlgorithmState::instance)(this->bitFlag, 4);
                                } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_WEST) {
                                    this->bitFlag = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        &DAT_DirectionAlgorithmState::instance)(this->bitFlag, 6);
                                }
                                this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 204
                                    + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                    + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                // the last TerrainFlagGraphicLookup entry is zero padding
                                for (local_14_f = 0;
                                    local_14_f < countof(DAT_TerrainDefinedData::instance.TerrainFlagGraphicLookup) - 1;
                                    local_14_f++) {
                                    if (DAT_TerrainDefinedData::instance.TerrainFlagGraphicLookup[local_14_f].unk1
                                        == this->bitFlag) {
                                        if (local_14_f < 4) {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 236
                                                + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                                + DAT_TerrainDefinedData::instance.TerrainFlagGraphicLookup[local_14_f]
                                                      .unk2;
                                        } else if (local_14_f == 4) {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 268
                                                + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                                + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                        } else if (local_14_f == 5) {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 300
                                                + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                                + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                        } else if (local_14_f == 6) {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[5] + 332
                                                + this->LuminesenceLayer[this->DAT_SomeTile];
                                        }
                                        break;
                                    }
                                }
                                if ((this->MiscDisplayLayer[this->DAT_SomeTile] & MD_SEA_UNNAMED_0x80) != 0) {
                                    goto wallAlpha;
                                }
                            } else if ((this->LogicLayer[this->DAT_SomeTile]
                                           & (L_WALL_OR_GATEHOUSE | L_FARM_FIELD_WHEAT | L_FARM_FIELD_HOP
                                               | L_FARM_FIELD_APPLE | L_FARM_FIELD_DAIRY))
                                    == 0
                                || (this->LogicLayer[this->DAT_SomeTile] & L_FARM_FIELD_APPLE) != 0) {
                                alphaBaseCur = 0;
                                if ((this->WallOwnerLayer[this->DAT_SomeTile] & WO_DAMAGED_WALL_GFXUnk) != 0) {
                                    alphaBaseCur = 45;
                                }
                                if ((this->MiscDisplayLayer[this->DAT_SomeTile] & MD_SEA_UNNAMED_0x80) != 0) {
                                wallAlpha:
                                    leftAlphaTileRef = this->DAT_SomeTile
                                        + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                            + (CD_UPPER_LIMIT + CD_SOUTHWEST - this->mapOrientation) % CD_UPPER_LIMIT];
                                    rightAlphaTile = this->DAT_SomeTile
                                        + this->directionTranslationMatrix[0][this->DAT_SomeY * CD_UPPER_LIMIT
                                            + (CD_UPPER_LIMIT + CD_NORTHEAST - this->mapOrientation) % CD_UPPER_LIMIT];
                                    if ((this->MiscDisplayLayer[leftAlphaTileRef] & MD_SEA_UNNAMED_0x80) != 0) {
                                        if ((this->MiscDisplayLayer[rightAlphaTile] & MD_SEA_UNNAMED_0x80) != 0) {
                                            if (this->mapOrientation == OpenSHC::Map::Enums::MO_NORTH
                                                || this->mapOrientation == OpenSHC::Map::Enums::MO_WEST) {
                                                this->AlphaGFXLayer[this->DAT_SomeTile]
                                                    = 0x3e - this->DAT_SomeY % 8 + alphaBaseCur;
                                            } else {
                                                this->AlphaGFXLayer[this->DAT_SomeTile]
                                                    = this->DAT_SomeY % 8 + alphaBaseCur + 55;
                                            }
                                        } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_NORTH
                                            || this->mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) {
                                            this->AlphaGFXLayer[this->DAT_SomeTile]
                                                = ((tileXTmp ^ this->DAT_SomeY) & 1) + alphaBaseCur + 53;
                                        } else {
                                            this->AlphaGFXLayer[this->DAT_SomeTile]
                                                = ((tileXTmp ^ this->DAT_SomeY) & 1) + alphaBaseCur + 51;
                                        }
                                    } else if ((this->MiscDisplayLayer[rightAlphaTile] & MD_SEA_UNNAMED_0x80) != 0) {
                                        if (this->mapOrientation == OpenSHC::Map::Enums::MO_NORTH
                                            || this->mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) {
                                            this->AlphaGFXLayer[this->DAT_SomeTile]
                                                = ((tileXTmp ^ this->DAT_SomeY) & 1) + alphaBaseCur + 51;
                                        } else {
                                            this->AlphaGFXLayer[this->DAT_SomeTile]
                                                = ((tileXTmp ^ this->DAT_SomeY) & 1) + alphaBaseCur + 53;
                                        }
                                    } else {
                                        this->AlphaGFXLayer[this->DAT_SomeTile] += (tileXTmp ^ this->DAT_SomeY) & 1;
                                    }
                                    MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(alpha, L_CRENEL)
                                    if (this->bitFlag != 0) {
                                        switch (this->mapOrientation) {
                                        case OpenSHC::Map::Enums::MO_NORTH:
                                            if ((this->bitFlag & (NM_NORTH | NM_WEST)) == (NM_NORTH | NM_WEST)) {
                                                this->AlphaGFXLayer[this->DAT_SomeTile] += 14;
                                            }
                                            break;
                                        case OpenSHC::Map::Enums::MO_SOUTH:
                                            if ((this->bitFlag & (NM_EAST | NM_SOUTH)) == (NM_EAST | NM_SOUTH)) {
                                                this->AlphaGFXLayer[this->DAT_SomeTile] += 14;
                                            }
                                            break;
                                        case OpenSHC::Map::Enums::MO_WEST:
                                            if ((this->bitFlag & (NM_SOUTH | NM_WEST)) == (NM_SOUTH | NM_WEST)) {
                                                this->AlphaGFXLayer[this->DAT_SomeTile] += 14;
                                            }
                                            break;
                                        case OpenSHC::Map::Enums::MO_EAST:
                                            if ((this->bitFlag & (NM_NORTH | NM_EAST)) == (NM_NORTH | NM_EAST)) {
                                                this->AlphaGFXLayer[this->DAT_SomeTile] += 14;
                                            }
                                        }
                                    }
                                    if ((this->LogicLayer[this->DAT_SomeTile] & (L_MOAT | L_PLAIN2_AND_PITCH)) == 0) {
                                        goto plainTerrain;
                                    }
                                } else if ((this->LogicLayer[this->DAT_SomeTile]
                                               & (L_WALL_OR_GATEHOUSE | L_BUILDING | L_KEEP_NON_MANOR_HOUSE))
                                        == 0
                                    && this->BuildingWasLayer[this->DAT_SomeTile] != 0
                                    && (this->MiscDisplayLayer[this->DAT_SomeTile] & MD_BATCHED_SPRITES) != 0) {
                                } else {
                                plainTerrain:
                                    heightStepA = (this->HeightLayer[this->DAT_SomeTile] / 8 - 1) % 16;
                                    heightPicture_ = heightStepA * 64 + 1;
                                    rampRotation
                                        = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::computeClimbRampRotation,
                                            this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY);
                                    if (this->HeightLayer[this->DAT_SomeTile] >= 136 || rampRotation != 0) {
                                        this->PillarGFXLayer[this->DAT_SomeTile]
                                            = GMFirstPictureIndex::instance[9] + this->wallCornerRotation - 1;
                                        this->MiscDisplayLayer[this->DAT_SomeTile]
                                            = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_PILLAR_Y_OFFSETUnk;
                                        cliffDropValue = 1;
                                    } else {
                                        if (heightPicture_ <= 0) {
                                            heightPicture_ = 1;
                                        }
                                        this->PillarGFXLayer[this->DAT_SomeTile] = (heightPicture_ - 1) / 2
                                            + GMFirstPictureIndex::instance[3]
                                            + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                            + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                        if (MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::isCliffDropInDirection,
                                                this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY)
                                            != 0) {
                                            cliffDropValue = 1;
                                        } else {
                                            cliffDropValue = 0;
                                        }
                                    }
                                    heightPicture_ = (this->HeightLayer[this->DAT_SomeTile] / 8 - 1) * 32 + 1;
                                    if ((this->Logic2Layer[this->DAT_SomeTile] & L2_BEACH) != 0) {
                                        this->GfxLayer[this->DAT_SomeTile] = 0;
                                    } else if (this->HeightLayer[this->DAT_SomeTile] < 8) {
                                        if ((this->Logic2Layer[this->DAT_SomeTile] & L2_EARTH_AND_STONES) != 0) {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[55] + 180
                                                + (this->RandomLayer[this->DAT_SomeTile] & 7);
                                        } else {
                                            this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[2]
                                                + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                                + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                        }
                                    } else if ((this->LogicLayer[this->DAT_SomeTile] & L_DEFAULT_EARTH_OR_TEXTURE)
                                        != 0) {
                                        this->GfxLayer[this->DAT_SomeTile] = 0;
                                    } else if (cliffDropValue != 0
                                        && DAT_GameCore::instance.gameMode_2 == OpenSHC::Game::GM_EDITOR) {
                                        this->LogicLayer[this->DAT_SomeTile] |= L_ROCKY;
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[56]
                                            + this->LuminesenceLayer[this->DAT_SomeTile] * 8
                                            + (this->RandomLayer[this->DAT_SomeTile] & 7);
                                    } else {
                                        this->GfxLayer[this->DAT_SomeTile] = GMFirstPictureIndex::instance[2]
                                            + heightPicture_ + (this->LuminesenceLayer[this->DAT_SomeTile] * 4 - 1)
                                            + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                    }
                                }
                            }
                            if ((this->LogicLayer[this->DAT_SomeTile] & (L_WALL_OR_GATEHOUSE | L_KEEP_NON_MANOR_HOUSE))
                                != 0) {
                                heightPicture_ = (this->DefaultHeightLayer[this->DAT_SomeTile] / 8 - 1) * 64 + 1;
                                rampRotation
                                    = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::computeClimbRampRotation,
                                        this)(this->DAT_SomeTile, tileXTmp, this->DAT_SomeY);
                                if (this->DefaultHeightLayer[this->DAT_SomeTile] >= 136) {
                                    this->PillarGFXLayer[this->DAT_SomeTile]
                                        = GMFirstPictureIndex::instance[9] + this->wallCornerRotation - 1;
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_PILLAR_Y_OFFSETUnk;
                                } else if (rampRotation != 0) {
                                    this->PillarGFXLayer[this->DAT_SomeTile]
                                        = GMFirstPictureIndex::instance[9] + this->wallCornerRotation - 1;
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_PILLAR_Y_OFFSETUnk;
                                } else if ((this->Logic2Layer[this->DAT_SomeTile] & L2_EARTH_AND_STONES) != 0) {
                                    this->PillarGFXLayer[this->DAT_SomeTile]
                                        = GMFirstPictureIndex::instance[9] + this->wallCornerRotation - 1;
                                    this->MiscDisplayLayer[this->DAT_SomeTile]
                                        = this->MiscDisplayLayer[this->DAT_SomeTile] | MD_PILLAR_Y_OFFSETUnk;
                                } else {
                                    this->PillarGFXLayer[this->DAT_SomeTile] = (heightPicture_ - 1) / 2
                                        + GMFirstPictureIndex::instance[3]
                                        + this->LuminesenceLayer[this->DAT_SomeTile] * 4
                                        + (this->RandomLayer[this->DAT_SomeTile] & 3);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

}
}

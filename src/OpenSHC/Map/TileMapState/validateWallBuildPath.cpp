#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Buildings/BuildingFailReasonEnum.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingPlacementFailState.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::Enums::BPFS_BLOCKED;
    using OpenSHC::Map::Buildings::Enums::BPFS_NONE;

    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_FORD;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_MARSH;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_PLAIN1_AND_FARM;
    using OpenSHC::Map::LogicHelpers::L_RIVER;
    using OpenSHC::Map::LogicHelpers::L_ROCKY;
    using OpenSHC::Map::LogicHelpers::L_SEA;
    using OpenSHC::Map::LogicHelpers::L_TREE;
    using OpenSHC::Map::LogicHelpers::L_TREE_VARIATION;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    using OpenSHC::Game::GameMode;
    using OpenSHC::Game::GameMode2;
    using OpenSHC::Map::Buildings::BuildingFailReasonEnum;
    using OpenSHC::Map::Units::UnitType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00502D50
    // FUNCTION: STRONGHOLDCRUSADER 0x005029D0
    void TileMapState::validateWallBuildPath(int playerID, int x1, int y1, int x2, int y2, MappersEnumShort command)
    {
        int overshoot = 2;
        int budget = 0;
        int enemyRange;
        int searchRange;
        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
            enemyRange = PLED_UNIT_MULTIPLAYER;
            searchRange = PLED_BUILDING_MULTIPLAYER;
        } else {
            enemyRange = PLED_UNIT_SOLITARY;
            searchRange = PLED_BUILDING_SOLITARY;
        }
        this->buildingPlacementFail = BPFS_NONE;
        this->illegalBuild = TRUE;
        this->wallPathStartValid = 0;
        if (!DAT_ViewportRenderState.xyAreValid(x1, y1)) {
            this->buildingPlacementFail = BPFS_BLOCKED;
            return;
        }
        if (!DAT_ViewportRenderState.xyAreValid(x2, y2)) {
            this->buildingPlacementFail = BPFS_BLOCKED;
            return;
        }

        this->scanTile = DAT_ViewportRenderState.translationMatrix[y1].addXgetTile + x1;
        this->scanTileY = y1;
        if (command == OpenSHC::Map::M_MAPPER_STAIR) {
            if (this->isTileEnclosedByWallsOrGates(this->scanTile, y1) == FALSE) {
                return;
            }
            int const height = this->getMaxWallHeightInBrushArea(this->scanTile, y1);
            this->maxWallHeightInPath = height;
            if (height <= 16) {
                return;
            }
            budget = height;
            overshoot = 2;
        } else if (command == OpenSHC::Map::M_MAPPER_CRENAL
            && this->isTileEnclosedByWalls(this->scanTile, y1) == FALSE) {
            this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_NOT_NEXT_TO_WALL;
            return;
        }

        this->wallPathStartValid = 1;
        int upY = y1 - y2;
        int leftX = x1 - x2;
        int downY = y2 - y1;
        int rightX = x2 - x1;
        int x = x1;
        int y = y1;
        do {
            int const tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            uint const logic = this->LogicLayer[tile];
            if ((logic & (L_PLAIN1_AND_FARM | L_BORDER)) != 0) {
                return;
            }
            if ((logic & (L_SEA | L_BUILDING | L_KEEP_NON_MANOR_HOUSE | L_MARSH | L_MOAT)) != 0) {
                return;
            }
            if (this->BuildingLayer[tile] != 0) {
                return;
            }
            if ((logic & (L_TREE | L_TREE_VARIATION)) != 0) {
                int const organism = this->OrganismLayer[tile];
                if (organism != 0 && organism < 2000) {
                    switch (DAT_LandscapeState.trees[organism].treeType) {
                    case OpenSHC::Map::Trees::TT_SHRUB_NEEDLE_PALM_A:
                    case OpenSHC::Map::Trees::TT_SHRUB_NEEDLE_PALM_B:
                    case OpenSHC::Map::Trees::TT_SHRUB_NEEDLE_PALM_C:
                    case OpenSHC::Map::Trees::TT_SHRUB_NEEDLE_PALM_D:
                    case OpenSHC::Map::Trees::TT_SHRUB_NEEDLE_PALM_E:
                    case OpenSHC::Map::Trees::TT_SHRUB_PYGMY_A:
                    case OpenSHC::Map::Trees::TT_SHRUB_PYGMY_B:
                    case OpenSHC::Map::Trees::TT_SHRUB_PYGMY_C:
                    case OpenSHC::Map::Trees::TT_SHRUB_PYGMY_D:
                    case OpenSHC::Map::Trees::TT_SHRUB_PYGMY_E:
                    case OpenSHC::Map::Trees::TT_SHRUB_PIPE_CACTUS:
                    case OpenSHC::Map::Trees::TT_SHRUB_SUCCULENT:
                    case OpenSHC::Map::Trees::TT_SHRUB_CYCAD:
                    case OpenSHC::Map::Trees::TT_SHRUB_PRICKLYPEAR:
                        break;
                    default:
                        return;
                    }
                }
            }
            if ((logic & (L_RIVER | L_FORD)) != 0) {
                return;
            }
            if ((logic & L_ROCKY) != 0) {
                return;
            }
            if (this->UnitLayer[tile] != 0 && (logic & L_WALL_OR_GATEHOUSE) == 0
                && DAT_UnitsState.units[this->UnitLayer[tile]].unitType != OpenSHC::Map::Units::UT_CHICKEN) {
                return;
            }
            if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR
                && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT
                && DAT_PathFindingState.isEnemyUnitWithinDistance(playerID, x, y, enemyRange) != FALSE) {
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_CLOSE_TO_ENEMY;
                return;
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                if (DAT_PathFindingState.isOpponentBuildingInRange(playerID, x, y, searchRange, -1, -1, -1) != FALSE) {
                    if (this->buildingPlacementFailReason == OpenSHC::Map::Buildings::BFRE_TOO_FAR_FROM_CASTLE) {
                        return;
                    }
                    this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_NOT_NEXT_TO_WALL;
                    return;
                }
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                    int buildRange = this->getCastleBuildRangeForMapSize();
                    if (DAT_PathFindingState.isTileInRangeOfKeepRange(playerID, x, y, buildRange) != FALSE) {
                        if (this->buildingPlacementFailReason == OpenSHC::Map::Buildings::BFRE_TOO_FAR_FROM_CASTLE) {
                            return;
                        }
                        this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_NOT_NEXT_TO_WALL;
                        return;
                    }
                }
            }
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR
                && DAT_PathFindingState.isOpponentBuildingInRange(playerID, x, y, PLED_BUILDING_EDITOR, -1, -1, -1)
                    != FALSE) {
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_CLOSE_TO_ENEMY;
                return;
            }
            if (DAT_PathFindingState.isEnemyStructureWithinDistance(playerID, x, y, PLED_ENEMY_STRUCTURE) != FALSE) {
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_CLOSE_TO_ENEMY;
                return;
            }
            if (DAT_PathFindingState.isSignPostWithinDistance(
                    x, y, DAT_GameState.mapAndTime.signpostNoBuildDistance + SNBD_PLACEMENT_MARGIN)
                != FALSE) {
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_CLOSE_TO_SIGNPOST;
                return;
            }
            if (command == OpenSHC::Map::M_MAPPER_CRENAL) {
                if (this->isTileEnclosedByWalls(tile, y) == FALSE) {
                    this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_NOT_NEXT_TO_WALL;
                    return;
                }
            } else if (command == OpenSHC::Map::M_MAPPER_STAIR
                && (budget <= 16 || (this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) != 0)) {
                break;
            }

            int stepX = leftX;
            if (x < x2) {
                stepX = rightX;
            }
            int stepY = upY;
            if (y < y2) {
                stepY = downY;
            }
            if (command == OpenSHC::Map::M_MAPPER_STAIR) {
                if (stepX > stepY) {
                    if (x >= x2) {
                        leftX -= 1;
                        x -= 1;
                        rightX += 1;
                    } else {
                        leftX += 1;
                        x += 1;
                        rightX -= 1;
                    }
                } else if (stepY > 0) {
                    if (y >= y2) {
                        y -= 1;
                        upY -= 1;
                        downY += 1;
                    } else {
                        y += 1;
                        upY += 1;
                        downY -= 1;
                    }
                } else {
                    overshoot -= 1;
                }
            } else {
                if (stepX != 0) {
                    if (x >= x2) {
                        leftX -= 1;
                        x -= 1;
                        rightX += 1;
                    } else {
                        leftX += 1;
                        x += 1;
                        rightX -= 1;
                    }
                }
                if (stepY != 0) {
                    if (y >= y2) {
                        y -= 1;
                        upY -= 1;
                        downY += 1;
                    } else {
                        y += 1;
                        upY += 1;
                        downY -= 1;
                    }
                }
                if (x == x2 && y == y2) {
                    overshoot -= 1;
                }
            }
            if (budget > 16) {
                budget -= 16;
            }
        } while (x != x2 || y != y2 || overshoot != 0);
        this->illegalBuild = FALSE;
    }

}
}

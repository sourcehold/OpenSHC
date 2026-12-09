#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Buildings/BuildingFailReasonEnum.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingPlacementFailState.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADER 0x005029D0
    void TileMapState::validateWallBuildPath(int playerID, int x1, int y1, int x2, int y2, MappersEnumShort command)
    {
        int overshoot = 2;
        int budget = 0;
        int enemyRange;
        int searchRange;
        if (DAT_GameSynchronyState::instance.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
            enemyRange = 15;
            searchRange = 7;
        } else {
            enemyRange = 30;
            searchRange = 30;
        }
        this->buildingPlacementFail = BPFS_NONE;
        this->illegalBuild = TRUE;
        this->field_0x554920 = 0;
        if (x1 < 0 || x1 > MC_MAP_XY_LIMIT_INCLUSIVE || y1 < 0 || y1 > MC_MAP_XY_LIMIT_INCLUSIVE) {
            this->buildingPlacementFail = BPFS_BLOCKED;
            return;
        }
        if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y1 * MC_MAP_XY_LIMIT + x1] == 0) {
            this->buildingPlacementFail = BPFS_BLOCKED;
            return;
        }
        bool const endOutsideMap = x2 < 0 || x2 > MC_MAP_XY_LIMIT_INCLUSIVE || y2 < 0 || y2 > MC_MAP_XY_LIMIT_INCLUSIVE;
        if (endOutsideMap) {
            this->buildingPlacementFail = BPFS_BLOCKED;
            return;
        }
        if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y2 * MC_MAP_XY_LIMIT + x2] == 0) {
            this->buildingPlacementFail = BPFS_BLOCKED;
            return;
        }

        this->DAT_SomeTile = DAT_ViewportRenderState::instance.translationMatrix[y1].addXgetTile + x1;
        this->DAT_SomeY = y1;
        if (command == OpenSHC::Commands::M_MAPPER_STAIR) {
            if (MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::isTileEnclosedByWallsOrGates, this)(
                    this->DAT_SomeTile, y1)
                == FALSE) {
                return;
            }
            int const height = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getMaxWallHeightInBrushArea, this)(
                this->DAT_SomeTile, y1);
            this->maxWallHeightInPath = height;
            if (height <= 16) {
                return;
            }
            budget = height;
            overshoot = 2;
        } else if (command == OpenSHC::Commands::M_MAPPER_CRENAL
            && MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::isTileEnclosedByWalls, this)(this->DAT_SomeTile, y1)
                == FALSE) {
            this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BRE_UNKNOWN_19;
            return;
        }

        this->field_0x554920 = 1;
        int upY = y1 - y2;
        int leftX = x1 - x2;
        int downY = y2 - y1;
        int rightX = x2 - x1;
        int x = x1;
        int y = y1;
        do {
            int const tile = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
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
                    switch (DAT_LandscapeState::instance.trees[organism].treeType) {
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
                && DAT_UnitsState::instance.units[this->UnitLayer[tile]].unitType != OpenSHC::Map::Units::UT_CHICKEN) {
                return;
            }
            if (DAT_GameCore::instance.gameMode_2 != OpenSHC::Game::GM_EDITOR
                && DAT_GameCore::instance.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT
                && MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::isEnemyTooCloseUnk,
                       DAT_PathFindingState::ptr)(playerID, x, y, enemyRange)
                    != FALSE) {
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BRE_UNKNOWN_17;
                return;
            }
            if (DAT_GameSynchronyState::instance.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                if (MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::isOpponentBuildingInRange,
                        DAT_PathFindingState::ptr)(playerID, x, y, searchRange, -1, -1, -1)
                    != FALSE) {
                    if (this->buildingPlacementFailReason == OpenSHC::Map::Buildings::BRE_UNKNOWN_18) {
                        return;
                    }
                    this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BRE_UNKNOWN_19;
                    return;
                }
                if (DAT_GameSynchronyState::instance.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                    int buildRange
                        = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getCastleBuildRangeForMapSize, this)();
                    if (MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::isTileInRangeOfKeepRange,
                            DAT_PathFindingState::ptr)(playerID, x, y, buildRange)
                        != FALSE) {
                        if (this->buildingPlacementFailReason == OpenSHC::Map::Buildings::BRE_UNKNOWN_18) {
                            return;
                        }
                        this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BRE_UNKNOWN_19;
                        return;
                    }
                }
            }
            if (DAT_GameCore::instance.gameMode_2 == OpenSHC::Game::GM_EDITOR
                && MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::isOpponentBuildingInRange,
                       DAT_PathFindingState::ptr)(playerID, x, y, 7, -1, -1, -1)
                    != FALSE) {
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BRE_UNKNOWN_17;
                return;
            }
            if (MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::findSomeSuitableLocationUnk,
                    DAT_PathFindingState::ptr)(playerID, x, y, 2)
                != FALSE) {
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BRE_UNKNOWN_17;
                return;
            }
            if (MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::isSignPostWithinDistance,
                    DAT_PathFindingState::ptr)(x, y, DAT_GameState::instance.mapAndTime.unk_signpostDistance + 5)
                != FALSE) {
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BRE_UNKNOWN_21;
                return;
            }
            if (command == OpenSHC::Commands::M_MAPPER_CRENAL) {
                if (MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::isTileEnclosedByWalls, this)(tile, y) == FALSE) {
                    this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BRE_UNKNOWN_19;
                    return;
                }
            } else if (command == OpenSHC::Commands::M_MAPPER_STAIR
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
            if (command == OpenSHC::Commands::M_MAPPER_STAIR) {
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

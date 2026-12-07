#include "../TileMapState.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Commands/MappersEnum.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingPlacementWarning.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingTilePlacementResult.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_APPLE;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_DAIRY;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_WHEAT;
    using OpenSHC::Map::LogicHelpers::L_FORD;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_MARSH;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_PLAIN1_AND_FARM;
    using OpenSHC::Map::LogicHelpers::L_PLAIN2_AND_PITCH;
    using OpenSHC::Map::LogicHelpers::L_RIVER;
    using OpenSHC::Map::LogicHelpers::L_ROCKY;
    using OpenSHC::Map::LogicHelpers::L_SEA;
    using OpenSHC::Map::LogicHelpers::L_TREE;
    using OpenSHC::Map::LogicHelpers::L_TREE_VARIATION;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
    using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;

    using OpenSHC::Map::Buildings::Enums::BPW_APPLE_FARM_TOO_HIGH;
    using OpenSHC::Map::Buildings::Enums::BPW_CATTLE_FARM_TOO_HIGH;
    using OpenSHC::Map::Buildings::Enums::BPW_HOPS_FARM_TOO_HIGH;
    using OpenSHC::Map::Buildings::Enums::BPW_WHEAT_FARM_TOO_HIGH;
    using OpenSHC::Map::Buildings::Enums::BTPR_ALLOWED;
    using OpenSHC::Map::Buildings::Enums::BTPR_BLOCKED;
    using OpenSHC::Map::Buildings::Enums::BTPR_OCCUPIED_BY_BUILDING;

    // FUNCTION: STRONGHOLDCRUSADER 0x004F9A60
    BuildingTilePlacementResult TileMapState::isBuildingPlacementAllowedAtTile(
        int tile, int playerID, MappersEnum commandBuildingType, BOOLEnum ignoreFarmland)
    {
        uint const logic = this->LogicLayer[tile];
        int const building = this->BuildingLayer[tile];
        BOOLEnum onRock = FALSE;
        BOOLEnum onMarsh = FALSE;
        BOOLEnum onMoat = FALSE;
        int height = this->HeightLayer[tile];
        if ((logic & L_WALL_OR_GATEHOUSE) != 0 && (this->WallOwnerLayer[tile] & WO_OWNER_MASK) + 1 == playerID) {
            switch (commandBuildingType) {
            case OpenSHC::Commands::M_MAPPER_GATEHOUSE:
            case OpenSHC::Commands::M_MAPPER_GATE_MAIN:
            case OpenSHC::Commands::M_MAPPER_GATE_INNER:
            case OpenSHC::Commands::M_MAPPER_GATE_WOOD:
            case OpenSHC::Commands::M_MAPPER_GATE_POSTERN:
            case OpenSHC::Commands::M_MAPPER_TOWER1:
            case OpenSHC::Commands::M_MAPPER_TOWER2:
            case OpenSHC::Commands::M_MAPPER_TOWER3:
            case OpenSHC::Commands::M_MAPPER_TOWER4:
            case OpenSHC::Commands::M_MAPPER_TOWER5:
            case OpenSHC::Commands::M_MAPPER_GATE_WOOD1A:
            case OpenSHC::Commands::M_MAPPER_GATE_WOOD1B:
            case OpenSHC::Commands::M_MAPPER_GATE_WOOD1C:
            case OpenSHC::Commands::M_MAPPER_GATE_WOOD1D:
            case OpenSHC::Commands::M_MAPPER_GATE_STONE1A:
            case OpenSHC::Commands::M_MAPPER_GATE_STONE1B:
            case OpenSHC::Commands::M_MAPPER_GATE_STONE2A:
            case OpenSHC::Commands::M_MAPPER_GATE_STONE2B:
                height = this->DefaultHeightLayer[tile];
            }
        }

        if (this->buildingHeightLimit >= 0) {
            if (height > this->buildingHeightLimit) {
                if (commandBuildingType == OpenSHC::Commands::M_MAPPER_CATTLEFARM) {
                    this->placementWarning = BPW_CATTLE_FARM_TOO_HIGH;
                } else if (commandBuildingType == OpenSHC::Commands::M_MAPPER_APPLEFARM) {
                    this->placementWarning = BPW_APPLE_FARM_TOO_HIGH;
                } else if (commandBuildingType == OpenSHC::Commands::M_MAPPER_HOPSFARM) {
                    this->placementWarning = BPW_HOPS_FARM_TOO_HIGH;
                } else if (commandBuildingType == OpenSHC::Commands::M_MAPPER_WHEATFARM) {
                    this->placementWarning = BPW_WHEAT_FARM_TOO_HIGH;
                }
                return BTPR_BLOCKED;
            }
        } else if (height < -this->buildingHeightLimit) {
            return BTPR_BLOCKED;
        }
        if (height > this->buildingMaxHeightDifference + this->buildingMinHeight) {
            return BTPR_BLOCKED;
        }
        if ((logic & L_PLAIN2_AND_PITCH) != 0 && commandBuildingType == OpenSHC::Commands::M_MAPPER_PITCH_DITCH) {
            return BTPR_BLOCKED;
        }
        if (building != 0) {
            return BTPR_OCCUPIED_BY_BUILDING;
        }

        if (this->UnitLayer[tile] != 0) {
            int const unitID = this->UnitLayer[tile];
            if (MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::isAIPlayer, DAT_GameSynchronyState::ptr)(
                    playerID)) {
                if (DAT_UnitsState::instance.units[unitID].unitType == OpenSHC::Map::Units::UT_LORD) {
                    return BTPR_BLOCKED;
                }
                if (DAT_UnitsState::instance.units[unitID].isSelectable_OR_matchTime != 0
                    && DAT_UnitsState::instance.units[unitID].owner != playerID) {
                    return BTPR_BLOCKED;
                }
            } else if (DAT_UnitsState::instance.units[unitID].unitType != OpenSHC::Map::Units::UT_CHICKEN) {
                return BTPR_BLOCKED;
            }
        }

        if ((logic & L_SEA) != 0) {
            return BTPR_BLOCKED;
        }
        if ((logic & (L_BORDER | L_BORDER_EDGE)) != 0) {
            return BTPR_BLOCKED;
        }
        if ((logic & L_RIVER) != 0) {
            return BTPR_BLOCKED;
        }
        if ((logic & L_WALL_OR_GATEHOUSE) != 0) {
            if ((this->WallOwnerLayer[tile] & WO_OWNER_MASK) + 1 != playerID) {
                return BTPR_BLOCKED;
            }
            switch (commandBuildingType) {
            case OpenSHC::Commands::M_MAPPER_GATEHOUSE:
            case OpenSHC::Commands::M_MAPPER_GATE_MAIN:
            case OpenSHC::Commands::M_MAPPER_GATE_INNER:
            case OpenSHC::Commands::M_MAPPER_GATE_WOOD:
            case OpenSHC::Commands::M_MAPPER_GATE_POSTERN:
            case OpenSHC::Commands::M_MAPPER_TOWER1:
            case OpenSHC::Commands::M_MAPPER_TOWER2:
            case OpenSHC::Commands::M_MAPPER_TOWER3:
            case OpenSHC::Commands::M_MAPPER_TOWER4:
            case OpenSHC::Commands::M_MAPPER_TOWER5:
            case OpenSHC::Commands::M_MAPPER_GATE_WOOD1A:
            case OpenSHC::Commands::M_MAPPER_GATE_WOOD1B:
            case OpenSHC::Commands::M_MAPPER_GATE_WOOD1C:
            case OpenSHC::Commands::M_MAPPER_GATE_WOOD1D:
            case OpenSHC::Commands::M_MAPPER_GATE_STONE1A:
            case OpenSHC::Commands::M_MAPPER_GATE_STONE1B:
            case OpenSHC::Commands::M_MAPPER_GATE_STONE2A:
            case OpenSHC::Commands::M_MAPPER_GATE_STONE2B:
                break;
            default:
                return BTPR_BLOCKED;
            }
        }
        if ((logic & L_PLAIN1_AND_FARM) != 0 && !ignoreFarmland) {
            return BTPR_BLOCKED;
        }
        if ((logic & (L_BUILDING | L_KEEP_NON_MANOR_HOUSE)) != 0) {
            return BTPR_BLOCKED;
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
                    if (DAT_GameSynchronyState::instance.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                        return BTPR_BLOCKED;
                    }
                    if (!MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::isAIPlayer,
                            DAT_GameSynchronyState::ptr)(playerID)) {
                        return BTPR_BLOCKED;
                    }
                }
            }
        }

        if ((logic & (L_FARM_FIELD_WHEAT | L_FARM_FIELD_HOP | L_FARM_FIELD_APPLE | L_FARM_FIELD_DAIRY)) != 0
            && !ignoreFarmland) {
            return BTPR_BLOCKED;
        }
        if ((logic & L_FORD) != 0) {
            return BTPR_BLOCKED;
        }

        if ((logic & L_ROCKY) != 0 && (logic & L_WALL_OR_GATEHOUSE) == 0) {
            onRock = TRUE;
        }
        if ((logic & L_MARSH) != 0) {
            onMarsh = TRUE;
        }
        if ((logic & L_MOAT) != 0) {
            onMoat = TRUE;
        }
        if (onRock && this->buildingPlacementProperty_4 == 0) {
            return BTPR_BLOCKED;
        }
        if (onMoat && this->buildingPlacementProperty_7 == 0) {
            return BTPR_BLOCKED;
        }
        if (this->buildingPlacementProperty_6 != 2 && onMarsh && this->buildingPlacementProperty_6 == 0) {
            return BTPR_BLOCKED;
        }
        return BTPR_ALLOWED;
    }

}
}

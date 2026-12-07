#include "../TileMapState.func.hpp"

#include "OpenSHC/Game.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/WallAndPitchState.func.hpp"
#include "OpenSHC/UI/Helpers.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Commands/MappersEnum.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/Map/Trees/TreeType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WallAndPitchState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_CRENEL;
    using OpenSHC::Map::LogicHelpers::L_CRENEL_VARIATIONUnk;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED;
    using OpenSHC::Map::LogicHelpers::L_PLAIN2_AND_PITCH;
    using OpenSHC::Map::LogicHelpers::L_ROCKY;
    using OpenSHC::Map::LogicHelpers::L_STAIRS;
    using OpenSHC::Map::LogicHelpers::L_TREE;
    using OpenSHC::Map::LogicHelpers::L_UNKNOWN_WALL_RELATED;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    using OpenSHC::Game::GameMode;
    using OpenSHC::Game::GameMode2;
    using OpenSHC::Game::Resources::RT_STONE;
    using OpenSHC::Map::Enums::MO_NONE;
    using OpenSHC::Map::LogicHelpers::MD_SEA_EDGES;

    // FUNCTION: STRONGHOLDCRUSADER 0x005162D0
    void TileMapState::placeBuilding(
        int playerID, int x, int y, MappersEnum cbt, int buildingSize, int buildingOrientation)
    {
        MappersEnum command = (MappersEnum)(short)cbt;
        if (this->skipPlacementCheck == 0) {
            if (buildingOrientation == MO_NONE) {
                this->DAT_TempBuildingRotation = 0;
            } else {
                this->DAT_TempBuildingRotation = buildingOrientation / 2;
            }
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::checkBuildingCanBePlacedHere, this)(
                playerID, x, y, cbt, buildingSize);
            if (this->buildingPlacementFail != FALSE) {
                return;
            }
        }
        this->skipPlacementCheck = 0;
        int pitchDitchID = 0;

        BuildingType buildingType = (BuildingType)(ushort)MACRO_CALL_MEMBER(
            OpenSHC::Map::Buildings::BuildingsState_Func::convertCommandBuildingTypeToBuildingType,
            DAT_BuildingsState::ptr)(command);
        short shortType = buildingType;
        if (DAT_GameCore::instance.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
            if (MACRO_CALL(OpenSHC::Game_Func::Tutorial_IsActionAllowed)(2, shortType) == FALSE) {
                MACRO_CALL(OpenSHC::UI::Helpers_Func::SetTutorialHintActiveWithTimestamp)();
                return;
            }
            MACRO_CALL(OpenSHC::UI::Helpers_Func::SetTutorialBuildingActionState)(7, (BuildingType)shortType);
        }

        int index = 0;
        do {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(
                index, buildingSize);
            int tile = DAT_ViewportRenderState::instance.translationMatrix[this->buildingY + y].addXgetTile
                + this->buildingX + x;
            if (DAT_GameCore::instance.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT
                && (this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) != 0) {
                DAT_GameState::instance.playerDataArray[playerID].startResources[RT_STONE] += 1;
            }
            if ((this->LogicLayer[tile] & L_ROCKY) != 0) {
                int rock = this->OrganismLayer[tile];
                if (rock >= 2000) {
                    MACRO_CALL_MEMBER(OpenSHC::Map::LandscapeState_Func::removeRock, DAT_LandscapeState::ptr)(
                        rock - 2000);
                    MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(
                        index, buildingSize);
                    MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::updateWalkAndPathLayer,
                        DAT_PathFindingState::ptr)(8, this->buildingX + x, this->buildingY + y);
                }
            }
            this->LogicLayer[tile] &= ~(L_CRENEL_VARIATIONUnk | L_UNKNOWN_WALL_RELATED | L_STAIRS | L_CRENEL
                | L_WALL_OR_GATEHOUSE | L_PLAIN2_AND_PITCH);
            this->HeightLayer[tile] = DAT_TileMapState::instance.DefaultHeightLayer[tile];
            this->DamageLayer[tile] = 0;
            if ((this->LogicLayer[tile] & L_TREE) != 0) {
                int tree = this->OrganismLayer[tile];
                if (tree < 2000) {
                    switch (DAT_LandscapeState::instance.trees[tree].treeType) {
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
                        MACRO_CALL_MEMBER(OpenSHC::Map::LandscapeState_Func::removeTree, DAT_LandscapeState::ptr)(tree);
                        MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::updateWalkAndPathLayer,
                            DAT_PathFindingState::ptr)(3, x, y);
                        MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(
                            index, buildingSize);
                        break;
                    default:
                        MACRO_CALL_MEMBER(OpenSHC::Map::LandscapeState_Func::removeTree, DAT_LandscapeState::ptr)(tree);
                        MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::updateWalkAndPathLayer,
                            DAT_PathFindingState::ptr)(3, x, y);
                        MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(
                            index, buildingSize);
                        break;
                    }
                }
            }
            int unit = this->UnitLayer[tile];
            if (unit != 0) {
                switch (shortType) {
                case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
                case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
                case OpenSHC::Map::Buildings::BT_DRAWBRIDGE:
                case OpenSHC::Map::Buildings::BT_CAMPFIRE:
                case OpenSHC::Map::Buildings::BT_PARADEGROUND:
                case OpenSHC::Map::Buildings::BT_CAMPGROUND:
                case OpenSHC::Map::Buildings::BT_PARADEGROUND2:
                case OpenSHC::Map::Buildings::BT_PARADEGROUND3:
                case OpenSHC::Map::Buildings::BT_PARADEGROUND4:
                case OpenSHC::Map::Buildings::BT_PARADEGROUND5:
                case OpenSHC::Map::Buildings::BT_KILLINGPIT:
                case OpenSHC::Map::Buildings::BT_PITCHDITCH:
                case OpenSHC::Map::Buildings::BT_SIEGETOWER_PLACED:
                case OpenSHC::Map::Buildings::BT_TOWER1:
                case OpenSHC::Map::Buildings::BT_TOWER2:
                case OpenSHC::Map::Buildings::BT_TOWER3:
                case OpenSHC::Map::Buildings::BT_TOWER4:
                case OpenSHC::Map::Buildings::BT_TOWER5:
                    break;
                default:
                    MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::deleteUnit, DAT_UnitsState::ptr)(unit);
                }
            }
            if ((this->LogicLayer[tile] & (L_MOAT | L_MOAT_DUG_OR_PLANNED)) != 0) {
                MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::clearMoatDataAtTile, this)(
                    this->buildingX + x, this->buildingY + y);
                this->LogicLayer[tile] &= ~(L_MOAT | L_MOAT_DUG_OR_PLANNED);
            }
            this->MiscDisplayLayer[tile] &= ~MD_SEA_EDGES;
            index++;
            DAT_PathFindingState::instance.toggleUpdateSeparateAreaTileMap = 1;
            DAT_TileMapState::instance.field_0x554a30 = 1;
        } while (index < this->constructionTileCount);

        int highest = 0;
        int lowest = 1000;
        index = 0;
        do {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(
                index, buildingSize);
            int tileHeight
                = this->HeightLayer[DAT_ViewportRenderState::instance.translationMatrix[this->buildingY + y].addXgetTile
                    + this->buildingX + x];
            if (tileHeight > highest) {
                highest = tileHeight;
            }
            if (tileHeight < lowest) {
                lowest = tileHeight;
            }
            index++;
        } while (index < this->constructionTileCount);
        int averageHeight = (highest - lowest) / 2 + lowest;

        if (shortType == OpenSHC::Map::Buildings::BT_TUNNEL
            && playerID == DAT_GameSynchronyState::instance.currentPlayerSlotID) {
            MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::playTunnelerCommandSpeech, DAT_TribesState::ptr)();
        }

        switch (shortType) {
        case OpenSHC::Map::Buildings::BT_UNKNOWN1:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::stampBuildingOntoTileMap, this)(playerID, x, y,
                buildingType, command - OpenSHC::Commands::M_MAPPER_UNKNOWN_248, buildingSize, buildingOrientation,
                averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_GARDEN:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placePositiveFearfactor, this)(playerID, x, y,
                buildingType, command - OpenSHC::Commands::M_MAPPER_GARDEN1, buildingSize, buildingOrientation,
                averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_CESSPIT:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placePositiveFearfactor, this)(playerID, x, y,
                buildingType, command - OpenSHC::Commands::M_MAPPER_CESS_PIT1, buildingSize, buildingOrientation,
                averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_STATUE:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placePositiveFearfactor, this)(playerID, x, y,
                buildingType, command - OpenSHC::Commands::M_MAPPER_STATUE1, buildingSize, buildingOrientation,
                averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_SHRINE:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placePositiveFearfactor, this)(playerID, x, y,
                buildingType, command - OpenSHC::Commands::M_MAPPER_SHRINE1, buildingSize, buildingOrientation,
                averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_POND:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placePositiveFearfactor, this)(playerID, x, y,
                buildingType, command - OpenSHC::Commands::M_MAPPER_POND1, buildingSize, buildingOrientation,
                averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_STOCKPILE:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeStockpile, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_QUARRY:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeQuarry, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_WHEATFARM:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeWheatfarm, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_HOPFARM:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeHopfarm, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_DAIRYFARM:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeDairyfarm, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_APPLEFARM:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeApplefarm, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_MERCENARYPOST:
        case OpenSHC::Map::Buildings::BT_BARRACKS:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeBarracks, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_ENGINEERSGUILD:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeEngineersguild, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_TUNNELERSGUILD:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeTunnelersguild, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_OILSMELTER:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeOilsmelter, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_MANORHOUSE:
        case OpenSHC::Map::Buildings::BT_STONEKEEP:
        case OpenSHC::Map::Buildings::BT_STRONGHOLD:
        case OpenSHC::Map::Buildings::BT_KEEPFOUR:
        case OpenSHC::Map::Buildings::BT_KEEPFIVE:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeKeep, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_TOWER1:
        case OpenSHC::Map::Buildings::BT_TOWER2:
        case OpenSHC::Map::Buildings::BT_TOWER3:
        case OpenSHC::Map::Buildings::BT_TOWER4:
        case OpenSHC::Map::Buildings::BT_TOWER5:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeTower, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeGatehouseLarge, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeGatehouseSmall, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_DRAWBRIDGE:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeDrawbridge, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_FIREBALLISTA:
        case OpenSHC::Map::Buildings::BT_CATAPULT:
        case OpenSHC::Map::Buildings::BT_TREBUCHET:
        case OpenSHC::Map::Buildings::BT_BATTERINGRAM:
        case OpenSHC::Map::Buildings::BT_SIEGETOWER:
        case OpenSHC::Map::Buildings::BT_SHIELD:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeSiegeTent, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_KILLINGPIT:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeKillingPit, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_PITCHDITCH:
            pitchDitchID = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placePitchDitch, this)(playerID, x, y);
            break;
        case OpenSHC::Map::Buildings::BT_SIEGETOWER_PLACED:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeSiegetowerPlaced, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        default:
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeWorkshopOrHovel, this)(
                playerID, x, y, buildingType, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_WOODGATE1:
            break;
        }

        if (playerID == DAT_GameSynchronyState::instance.currentPlayerSlotID) {
            if (shortType != OpenSHC::Map::Buildings::BT_PITCHDITCH) {
                MACRO_CALL_MEMBER(OpenSHC::Map::WallAndPitchState_Func::startBuildingDestructionConfirmation,
                    DAT_WallAndPitchState::ptr)(this->placedBuildingID);
            } else if (pitchDitchID != 0) {
                MACRO_CALL_MEMBER(OpenSHC::Map::WallAndPitchState_Func::placePitchDitch, DAT_WallAndPitchState::ptr)(
                    pitchDitchID);
            }
        }
        MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::processPlacementResourceLossForBuildingType,
            DAT_BuildingsState::ptr)(playerID, (BuildingType)shortType, 0);
        if (MACRO_CALL_MEMBER(
                OpenSHC::Map::Buildings::BuildingsState_Func::hasLessWoodThanTheCostOfAWoodcuttersHutAndNoWoodcutters,
                DAT_BuildingsState::ptr)(playerID, shortType)
            != 0) {
            DAT_BuildingsState::instance.buildings[this->placedBuildingID].suppressDestroyRefund = 1;
        }
        MACRO_CALL_MEMBER(OpenSHC::UI::MinimapViewState_Func::triggerMinimapRedraw, DAT_MinimapViewState::ptr)(1);
        int radius;
        if (buildingSize <= 5) {
            radius = 9;
        } else {
            radius = buildingSize + 5;
        }
        MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::updateWalkAndPathLayer,
            DAT_PathFindingState::ptr)(radius, x, y);
        DAT_PathFindingState::instance.toggleUpdateSeparateAreaTileMap = 1;
        DAT_TileMapState::instance.field_0x554a30 = 1;
        if (DAT_GameSynchronyState::instance.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
            this->forceUpdateMacroLayerFlag = 1;
            this->field_0x55487c = 200;
        }
    }

}
}

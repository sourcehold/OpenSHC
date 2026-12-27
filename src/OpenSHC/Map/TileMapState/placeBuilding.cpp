#include "../TileMapState.func.hpp"

#include "OpenSHC/Game.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/WallAndPitchState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/UI/Tutorial.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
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
    using OpenSHC::Map::LogicHelpers::L_CRENEL_MERLON;
    using OpenSHC::Map::LogicHelpers::L_LOW_WALL;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED;
    using OpenSHC::Map::LogicHelpers::L_PLAIN2_AND_PITCH;
    using OpenSHC::Map::LogicHelpers::L_ROCKY;
    using OpenSHC::Map::LogicHelpers::L_STAIRS;
    using OpenSHC::Map::LogicHelpers::L_TREE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    using OpenSHC::Game::GameMode;
    using OpenSHC::Game::GameMode2;
    using OpenSHC::Game::Resources::RT_STONE;
    using OpenSHC::Map::Enums::MO_NONE;
    using OpenSHC::Map::LogicHelpers::MD_SEA_EDGES;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00516650
    // FUNCTION: STRONGHOLDCRUSADER 0x005162D0
    void TileMapState::placeBuilding(
        int playerID, int x, int y, MappersEnum cbt, int buildingSize, int buildingOrientation)
    {
        MappersEnum command = (MappersEnum)(short)cbt;
        int pitchDitchID = 0;
        if (this->skipPlacementCheck == 0) {
            if (buildingOrientation == MO_NONE) {
                this->DAT_TempBuildingRotation = 0;
            } else {
                this->DAT_TempBuildingRotation = buildingOrientation / 2;
            }
            this->checkBuildingCanBePlacedHere(playerID, x, y, cbt, buildingSize);
            if (this->buildingPlacementFail != FALSE) {
                return;
            }
        }
        this->skipPlacementCheck = 0;

        // the parameter is reused for the building type (it lives in the parameter's stack home)
        cbt = (MappersEnum)(ushort)DAT_BuildingsState.convertCommandBuildingTypeToBuildingType(command);
        short shortType = (short)cbt;
        if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
            if (OpenSHC::UI::Tutorial::Tutorial_IsActionAllowed(2, shortType) == FALSE) {
                OpenSHC::UI::Tutorial::SetTutorialHintActiveWithTimestamp();
                return;
            }
            // match-driven: identical arms of an arbitrary test, merged again after register allocation. The extra
            // block lowers the colouring key of the zero (live across it unused) below command's, so that command
            // keeps ebx across checkBuildingCanBePlacedHere and the zero stays in a scratch register.
            if (this->constructionTileCount == 77) {
                OpenSHC::UI::Tutorial::SetTutorialBuildingActionState(7, (BuildingType)shortType);
            } else {
                OpenSHC::UI::Tutorial::SetTutorialBuildingActionState(7, (BuildingType)shortType);
            }
        }

        int index = 0;
        do {
            this->getBuildingSizeIndexMappingData(index, buildingSize);
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT
                && (this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) != 0) {
                DAT_GameState.playerDataArray[playerID].startResources[RT_STONE] += 1;
            }
            if ((this->LogicLayer[tile] & L_ROCKY) != 0) {
                int rock = this->OrganismLayer[tile];
                if (rock >= 2000) {
                    DAT_LandscapeState.removeRock(rock - 2000);
                    this->getBuildingSizeIndexMappingData(index, buildingSize);
                    DAT_PathFindingState.updateWalkAndPathLayer(8, this->buildingX + x, this->buildingY + y);
                }
            }
            this->LogicLayer[tile]
                &= ~(L_CRENEL_MERLON | L_LOW_WALL | L_STAIRS | L_CRENEL | L_WALL_OR_GATEHOUSE | L_PLAIN2_AND_PITCH);
            this->HeightLayer[tile] = DAT_TileMapState.DefaultHeightLayer[tile];
            this->DamageLayer[tile] = 0;
            if ((this->LogicLayer[tile] & L_TREE) != 0) {
                int tree = this->OrganismLayer[tile];
                if (tree < 2000) {
                    switch (DAT_LandscapeState.trees[tree].treeType) {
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
                        DAT_LandscapeState.removeTree(tree);
                        DAT_PathFindingState.updateWalkAndPathLayer(3, x, y);
                        this->getBuildingSizeIndexMappingData(index, buildingSize);
                        break;
                    default:
                        DAT_LandscapeState.removeTree(tree);
                        DAT_PathFindingState.updateWalkAndPathLayer(3, x, y);
                        this->getBuildingSizeIndexMappingData(index, buildingSize);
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
                    DAT_UnitsState.deleteUnit(unit);
                }
            }
            if ((this->LogicLayer[tile] & (L_MOAT | L_MOAT_DUG_OR_PLANNED)) != 0) {
                this->clearMoatDataAtTile(this->buildingX + x, this->buildingY + y);
                this->LogicLayer[tile] &= ~(L_MOAT | L_MOAT_DUG_OR_PLANNED);
            }
            this->MiscDisplayLayer[tile] &= ~MD_SEA_EDGES;
            index++;
            DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
            DAT_TileMapState.mapLayoutChanged = 1;
        } while (index < this->constructionTileCount);

        // lowest first: the two stores tie in the scheduler, which then keeps this order (the original's)
        int lowest = 1000;
        int highest = 0;
        index = 0;
        do {
            this->getBuildingSizeIndexMappingData(index, buildingSize);
            int tileHeight
                = this->HeightLayer[DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile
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

        if (shortType == OpenSHC::Map::Buildings::BT_TUNNEL && playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
            DAT_TribesState.playTunnelerCommandSpeech();
        }

        switch (shortType) {
        case OpenSHC::Map::Buildings::BT_RUINS:
            this->stampBuildingOntoTileMap(playerID, x, y, (BuildingType)cbt, command - OpenSHC::Map::M_MAPPER_RUINS1,
                buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_GARDEN:
            this->placePositiveFearfactor(playerID, x, y, (BuildingType)cbt, command - OpenSHC::Map::M_MAPPER_GARDEN1,
                buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_CESSPIT:
            this->placePositiveFearfactor(playerID, x, y, (BuildingType)cbt, command - OpenSHC::Map::M_MAPPER_CESS_PIT1,
                buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_STATUE:
            this->placePositiveFearfactor(playerID, x, y, (BuildingType)cbt, command - OpenSHC::Map::M_MAPPER_STATUE1,
                buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_SHRINE:
            this->placePositiveFearfactor(playerID, x, y, (BuildingType)cbt, command - OpenSHC::Map::M_MAPPER_SHRINE1,
                buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_POND:
            this->placePositiveFearfactor(playerID, x, y, (BuildingType)cbt, command - OpenSHC::Map::M_MAPPER_POND1,
                buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_STOCKPILE:
            this->placeStockpile(playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_QUARRY:
            this->placeQuarry(playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_WHEATFARM:
            this->placeWheatfarm(playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_HOPFARM:
            this->placeHopfarm(playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_DAIRYFARM:
            this->placeDairyfarm(playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_APPLEFARM:
            this->placeApplefarm(playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_MERCENARYPOST:
        case OpenSHC::Map::Buildings::BT_BARRACKS:
            this->placeBarracks(playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_ENGINEERSGUILD:
            this->placeEngineersguild(
                playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_TUNNELERSGUILD:
            this->placeTunnelersguild(
                playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_OILSMELTER:
            this->placeOilsmelter(playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_MANORHOUSE:
        case OpenSHC::Map::Buildings::BT_STONEKEEP:
        case OpenSHC::Map::Buildings::BT_STRONGHOLD:
        case OpenSHC::Map::Buildings::BT_KEEPFOUR:
        case OpenSHC::Map::Buildings::BT_KEEPFIVE:
            this->placeKeep(playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_TOWER1:
        case OpenSHC::Map::Buildings::BT_TOWER2:
        case OpenSHC::Map::Buildings::BT_TOWER3:
        case OpenSHC::Map::Buildings::BT_TOWER4:
        case OpenSHC::Map::Buildings::BT_TOWER5:
            this->placeTower(playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
            this->placeGatehouseLarge(
                playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
            this->placeGatehouseSmall(
                playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_DRAWBRIDGE:
            this->placeDrawbridge(playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_FIREBALLISTA:
        case OpenSHC::Map::Buildings::BT_CATAPULT:
        case OpenSHC::Map::Buildings::BT_TREBUCHET:
        case OpenSHC::Map::Buildings::BT_SIEGE_TOWER:
        case OpenSHC::Map::Buildings::BT_BATTERING_RAM:
        case OpenSHC::Map::Buildings::BT_SHIELD:
            this->placeSiegeTent(playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_KILLINGPIT:
            this->placeKillingPit(playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_PITCHDITCH:
            pitchDitchID = this->placePitchDitch(playerID, x, y);
            break;
        case OpenSHC::Map::Buildings::BT_SIEGETOWER_PLACED:
            this->placeSiegetowerPlaced(
                playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        default:
            this->placeWorkshopOrHovel(
                playerID, x, y, (BuildingType)cbt, buildingSize, buildingOrientation, averageHeight);
            break;
        case OpenSHC::Map::Buildings::BT_WOODGATE1:
            break;
        }

        if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
            if (shortType != OpenSHC::Map::Buildings::BT_PITCHDITCH) {
                DAT_WallAndPitchState.startBuildingDestructionConfirmation(this->placedBuildingID);
            } else if (pitchDitchID != 0) {
                DAT_WallAndPitchState.placePitchDitch(pitchDitchID);
            }
        }
        DAT_BuildingsState.processPlacementResourceLossForBuildingType(playerID, (BuildingType)shortType, 0);
        if (DAT_BuildingsState.hasLessWoodThanTheCostOfAWoodcuttersHutAndNoWoodcutters(playerID, shortType) != 0) {
            DAT_BuildingsState.buildings[this->placedBuildingID].suppressDestroyRefund = 1;
        }
        DAT_MinimapViewState.triggerMinimapRedraw(1);
        int radius;
        if (buildingSize <= 5) {
            radius = 9;
        } else {
            radius = buildingSize + 5;
        }
        DAT_PathFindingState.updateWalkAndPathLayer(radius, x, y);
        DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
        DAT_TileMapState.mapLayoutChanged = 1;
        if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
            this->forceUpdateMacroLayerFlag = 1;
            this->field_0x55487c = 200;
        }
    }

}
}

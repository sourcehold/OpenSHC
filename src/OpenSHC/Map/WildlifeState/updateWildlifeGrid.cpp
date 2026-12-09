#include "../WildlifeState.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/Enums/OrganismLayerConstants.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Trees/TreeType.hpp"
#include "OpenSHC/Map/Trees/TreeTypeShort.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitTypeShort.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using Map::Trees::TreeType;
    using Map::Trees::TreeTypeShort;
    using Map::Units::UnitTypeShort;

    // FUNCTION: STRONGHOLDCRUSADER 0x0052BA10
    void WildlifeState::updateWildlifeGrid(int gridY)
    {
        int const tileY10 = gridY * MC_MAP_SECTOR_SIZE;
        // indexed by player ID, slot 0 unused
        int campgroundAreaIDs[countof(DAT_GameState::instance.playerDataArray)];
        for (int playerID = 1; playerID < countof(campgroundAreaIDs); playerID++) {
            campgroundAreaIDs[playerID] = -1;
            if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] != -1) {
                campgroundAreaIDs[playerID]
                    = (short)DAT_TileMapState::instance
                          .PathConnectionLayer[DAT_GameState::instance.playerDataArray[playerID]
                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                  .tileEntry];
            }
        }
        if (DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY) {
            return;
        }
        for (int x = 0; x < MC_MAP_XY_LIMIT; x += MC_MAP_SECTOR_SIZE) {
            int const gridX = x / MC_MAP_SECTOR_SIZE;
            this->grid[gridX][gridY].firstMember = 0;
            this->grid[gridX][gridY].separateAreaID = 0;
            this->grid[gridX][gridY].unclaimedArea = 0;
            this->grid[gridX][gridY].buildingTiles = 0;
            this->grid[gridX][gridY].keeps = 0;
            this->grid[gridX][gridY].wallTiles = 0;
            this->grid[gridX][gridY].trees = 0;
            this->grid[gridX][gridY].unitCount = 0;
            this->grid[gridX][gridY].unstalkedUnitCount = 0;
            this->grid[gridX][gridY].stalkedUnitCount = 0;
            this->grid[gridX][gridY].camelCount = 0;
            this->grid[gridX][gridY].lionCount = 0;
            this->grid[gridX][gridY].deerCount = 0;
            this->grid[gridX][gridY].rabbitCount = 0;
            this->grid[gridX][gridY].marshTiles = 0;
            this->grid[gridX][gridY].rockyTiles = 0;
            this->grid[gridX][gridY].field_0x48 = 0;
            this->grid[gridX][gridY].farmFieldTiles = 0;
            this->grid[gridX][gridY].chimps = 0;
            this->grid[gridX][gridY].castlebuildings = 0;
            this->grid[gridX][gridY].field_0x70 = 0;
            int areaCounts[100][2];
            for (int k = 0; k < countof(areaCounts); k++) {
                areaCounts[k][0] = -1;
                areaCounts[k][1] = 0;
            }
            for (int dy = 0; dy < MC_MAP_SECTOR_SIZE; dy++) {
                for (int dx = 0; dx < MC_MAP_SECTOR_SIZE; dx++) {
                    uint const tileX = dx + x;
                    uint const tileY = dy + tileY10;
                    if (tileX > MC_MAP_XY_LIMIT_INCLUSIVE || tileY > MC_MAP_XY_LIMIT_INCLUSIVE
                        || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[tileY * MC_MAP_XY_LIMIT + tileX]
                            == 0) {
                        continue;
                    }
                    this->grid[gridX][gridY].firstMember++;
                    int const tile = DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile + dx + x;
                    int const areaID = (short)DAT_TileMapState::instance.PathConnectionLayer[tile];
                    if (areaID == 0) {
                        this->grid[gridX][gridY].unclaimedArea++;
                    }
                    for (int k = 0; k < countof(areaCounts); k++) {
                        if (areaCounts[k][0] == areaID) {
                            areaCounts[k][1]++;
                            break;
                        }
                        if (areaCounts[k][0] == -1) {
                            areaCounts[k][0] = areaID;
                            areaCounts[k][1] = 1;
                            break;
                        }
                    }
                    if (areaID != 0) {
                        for (int playerID = 1; playerID < countof(campgroundAreaIDs); playerID++) {
                            if (areaID == campgroundAreaIDs[playerID]) {
                                this->grid[gridX][gridY].chimps++;
                            }
                        }
                    }
                    this->grid[gridX][gridY].field_0x70 += DAT_TileMapState::instance.HeightLayer[tile];
                    uint const logic = DAT_TileMapState::instance.LogicLayer[tile];
                    if (logic & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) {
                        this->grid[gridX][gridY].wallTiles++;
                        this->grid[gridX][gridY].castlebuildings++;
                    }
                    if (logic & Map::LogicHelpers::L_MARSH) {
                        this->grid[gridX][gridY].marshTiles++;
                    }
                    if (logic & Map::LogicHelpers::L_BOULDERS) {
                        this->grid[gridX][gridY].rockyTiles++;
                    }
                    if (logic & Map::LogicHelpers::L_ROCKY) {
                        this->grid[gridX][gridY].rockyTiles++;
                    }
                    if (logic & Map::LogicHelpers::L_PEBBLES) {
                        this->grid[gridX][gridY].rockyTiles++;
                    }
                    if (logic & Map::LogicHelpers::L_FARM_FIELD_WHEAT) {
                        this->grid[gridX][gridY].farmFieldTiles++;
                    }
                    if (logic & Map::LogicHelpers::L_FARM_FIELD_HOP) {
                        this->grid[gridX][gridY].farmFieldTiles++;
                    }
                    int const treeID = DAT_TileMapState::instance.OrganismLayer[tile];
                    if (treeID > 0 && treeID < Map::Enums::OLC_ROCK_ID_OFFSET) {
                        TreeTypeShort const treeType = DAT_LandscapeState::instance.trees[treeID].treeType;
                        if (treeType == Map::Trees::TT_TREE_OLIVE || treeType == Map::Trees::TT_TREE_DATE
                            || treeType == Map::Trees::TT_TREE_COCONUT || treeType == Map::Trees::TT_TREE_CHERRY) {
                            this->grid[gridX][gridY].trees++;
                        }
                    }
                    int const buildingID = DAT_TileMapState::instance.BuildingLayer[tile];
                    if (buildingID != 0) {
                        if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_MANORHOUSE) {
                            this->grid[gridX][gridY].keeps++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_STONEKEEP) {
                            this->grid[gridX][gridY].keeps++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_STRONGHOLD) {
                            this->grid[gridX][gridY].keeps++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_KEEPFOUR) {
                            this->grid[gridX][gridY].keeps++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_KEEPFIVE) {
                            this->grid[gridX][gridY].keeps++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_CAMPGROUND) {
                            this->grid[gridX][gridY].keeps++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_GATEHOUSELARGE) {
                            this->grid[gridX][gridY].castlebuildings++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_GATEHOUSESMALL) {
                            this->grid[gridX][gridY].castlebuildings++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_WOODGATE1) {
                            this->grid[gridX][gridY].castlebuildings++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_WOODGATE2) {
                            this->grid[gridX][gridY].castlebuildings++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_DRAWBRIDGE) {
                            this->grid[gridX][gridY].castlebuildings++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_TOWER1) {
                            this->grid[gridX][gridY].castlebuildings++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_TOWER2) {
                            this->grid[gridX][gridY].castlebuildings++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_TOWER3) {
                            this->grid[gridX][gridY].castlebuildings++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_TOWER4) {
                            this->grid[gridX][gridY].castlebuildings++;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_TOWER5) {
                            this->grid[gridX][gridY].castlebuildings++;
                        }
                        if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            != Map::Buildings::BT_SIGNPOST) {
                            this->grid[gridX][gridY].buildingTiles++;
                        }
                    }
                    int const unitID = DAT_TileMapState::instance.UnitLayer[tile];
                    if (unitID == 0) {
                        continue;
                    }
                    this->grid[gridX][gridY].unitCount++;
                    if (DAT_UnitsState::instance.units[unitID].isStalked != 0) {
                        this->grid[gridX][gridY].stalkedUnitCount++;
                        UnitTypeShort const unitType = DAT_UnitsState::instance.units[unitID].unitType;
                        if (unitType == Map::Units::UT_ANTELOPESHDEER) {
                            this->grid[gridX][gridY].deerCount++;
                            if (DAT_TribesState::instance.tribes[DAT_UnitsState::instance.units[unitID].tribeID]
                                    .predatorNearby
                                != 0) {
                                this->grid[gridX][gridY].field_0x48++;
                            }
                        } else if (unitType == Map::Units::UT_RABBIT) {
                            this->grid[gridX][gridY].rabbitCount++;
                        } else if (unitType == Map::Units::UT_CAMELSHBEAR) {
                            this->grid[gridX][gridY].camelCount++;
                        } else if (unitType == Map::Units::UT_LIONSHWOLF) {
                            this->grid[gridX][gridY].lionCount++;
                        }
                    } else {
                        this->grid[gridX][gridY].unstalkedUnitCount++;
                        this->grid[gridX][gridY].field_0x48++;
                    }
                }
            }
            int separateAreaID = 0;
            int bestCount = 0;
            for (int k = 0; k < countof(areaCounts); k++) {
                if (areaCounts[k][0] == -1) {
                    break;
                }
                if (areaCounts[k][1] > bestCount) {
                    separateAreaID = areaCounts[k][0];
                    bestCount = areaCounts[k][1];
                }
            }
            this->grid[gridX][gridY].separateAreaID = separateAreaID;
        }
    }

}
}

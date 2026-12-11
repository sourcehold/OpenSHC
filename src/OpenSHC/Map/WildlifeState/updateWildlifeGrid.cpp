#include "../../Map.func.hpp"
#include "../WildlifeState.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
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

    using Game::GameMode;
    using Map::Buildings::BuildingType;
    using Map::Buildings::BuildingTypeShort;
    using Map::Trees::TreeType;
    using Map::Trees::TreeTypeShort;
    using Map::Units::UnitType;
    using Map::Units::UnitTypeShort;

    // FUNCTION: STRONGHOLDCRUSADER 0x0052BA10
    void WildlifeState::updateWildlifeGrid(int _y10)
    {
        int const tileY10 = _y10 * 10;
        // indexed by player ID, slot 0 unused
        int campgroundAreaIDs[9];
        for (int playerID = 1; playerID < 9; playerID++) {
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
        for (int x = 0; x < 400; x += 10) {
            int const gridX = x / 10;
            this->grid[gridX][_y10].firstMember = 0;
            this->grid[gridX][_y10].separateAreaID = 0;
            this->grid[gridX][_y10].unclaimedArea = 0;
            this->grid[gridX][_y10].buildingTiles = 0;
            this->grid[gridX][_y10].keeps = 0;
            this->grid[gridX][_y10].wallTiles = 0;
            this->grid[gridX][_y10].trees = 0;
            this->grid[gridX][_y10].unitCount = 0;
            this->grid[gridX][_y10].unstalkedUnitCount = 0;
            this->grid[gridX][_y10].stalkedUnitCount = 0;
            this->grid[gridX][_y10].camelCount = 0;
            this->grid[gridX][_y10].lionCount = 0;
            this->grid[gridX][_y10].deerCount = 0;
            this->grid[gridX][_y10].rabbitCount = 0;
            this->grid[gridX][_y10].marshTiles = 0;
            this->grid[gridX][_y10].rockyTiles = 0;
            this->grid[gridX][_y10].field_0x48 = 0;
            this->grid[gridX][_y10].farmFieldTiles = 0;
            this->grid[gridX][_y10].chimps = 0;
            this->grid[gridX][_y10].castlebuildings = 0;
            this->grid[gridX][_y10].field_0x70 = 0;
            int areaCounts[100][2];
            for (int k = 0; k < 100; k++) {
                areaCounts[k][0] = -1;
                areaCounts[k][1] = 0;
            }
            for (int dy = 0; dy < 10; dy++) {
                for (int dx = 0; dx < 10; dx++) {
                    uint const tileX = dx + x;
                    uint const tileY = dy + tileY10;
                    if (tileX > 399 || tileY > 399
                        || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[tileY * 400 + tileX] == '\0') {
                        continue;
                    }
                    this->grid[gridX][_y10].firstMember = this->grid[gridX][_y10].firstMember + 1;
                    int const tile = DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile + dx + x;
                    int const areaID = (short)DAT_TileMapState::instance.PathConnectionLayer[tile];
                    if (areaID == 0) {
                        this->grid[gridX][_y10].unclaimedArea = this->grid[gridX][_y10].unclaimedArea + 1;
                    }
                    for (int k = 0; k < 100; k++) {
                        if (areaCounts[k][0] == areaID) {
                            areaCounts[k][1] = areaCounts[k][1] + 1;
                            break;
                        }
                        if (areaCounts[k][0] == -1) {
                            areaCounts[k][0] = areaID;
                            areaCounts[k][1] = 1;
                            break;
                        }
                    }
                    if (areaID != 0) {
                        for (int playerID = 1; playerID < 9; playerID++) {
                            if (areaID == campgroundAreaIDs[playerID]) {
                                this->grid[gridX][_y10].chimps = this->grid[gridX][_y10].chimps + 1;
                            }
                        }
                    }
                    this->grid[gridX][_y10].field_0x70
                        = this->grid[gridX][_y10].field_0x70 + DAT_TileMapState::instance.HeightLayer[tile];
                    uint const logic = DAT_TileMapState::instance.LogicLayer[tile];
                    if (logic & 0x100) {
                        this->grid[gridX][_y10].wallTiles = this->grid[gridX][_y10].wallTiles + 1;
                        this->grid[gridX][_y10].castlebuildings = this->grid[gridX][_y10].castlebuildings + 1;
                    }
                    if (logic & 0x20000000) {
                        this->grid[gridX][_y10].marshTiles = this->grid[gridX][_y10].marshTiles + 1;
                    }
                    if (logic & 0x20000) {
                        this->grid[gridX][_y10].rockyTiles = this->grid[gridX][_y10].rockyTiles + 1;
                    }
                    if (logic & 0x80) {
                        this->grid[gridX][_y10].rockyTiles = this->grid[gridX][_y10].rockyTiles + 1;
                    }
                    if (logic & 0x40000) {
                        this->grid[gridX][_y10].rockyTiles = this->grid[gridX][_y10].rockyTiles + 1;
                    }
                    if (logic & 0x1000000) {
                        this->grid[gridX][_y10].farmFieldTiles = this->grid[gridX][_y10].farmFieldTiles + 1;
                    }
                    if (logic & 0x2000000) {
                        this->grid[gridX][_y10].farmFieldTiles = this->grid[gridX][_y10].farmFieldTiles + 1;
                    }
                    int const treeID = DAT_TileMapState::instance.OrganismLayer[tile];
                    if (treeID > 0 && treeID < 2000) {
                        TreeTypeShort const treeType = DAT_LandscapeState::instance.trees[treeID].treeType;
                        if (treeType == (TreeType)1 || treeType == (TreeType)2 || treeType == (TreeType)3
                            || treeType == (TreeType)4) {
                            this->grid[gridX][_y10].trees = this->grid[gridX][_y10].trees + 1;
                        }
                    }
                    int const buildingID = DAT_TileMapState::instance.BuildingLayer[tile];
                    if (buildingID != 0) {
                        if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_MANORHOUSE) {
                            this->grid[gridX][_y10].keeps = this->grid[gridX][_y10].keeps + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_STONEKEEP) {
                            this->grid[gridX][_y10].keeps = this->grid[gridX][_y10].keeps + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_STRONGHOLD) {
                            this->grid[gridX][_y10].keeps = this->grid[gridX][_y10].keeps + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_KEEPFOUR) {
                            this->grid[gridX][_y10].keeps = this->grid[gridX][_y10].keeps + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_KEEPFIVE) {
                            this->grid[gridX][_y10].keeps = this->grid[gridX][_y10].keeps + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_CAMPGROUND) {
                            this->grid[gridX][_y10].keeps = this->grid[gridX][_y10].keeps + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_GATEHOUSELARGE) {
                            this->grid[gridX][_y10].castlebuildings = this->grid[gridX][_y10].castlebuildings + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_GATEHOUSESMALL) {
                            this->grid[gridX][_y10].castlebuildings = this->grid[gridX][_y10].castlebuildings + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_WOODGATE1) {
                            this->grid[gridX][_y10].castlebuildings = this->grid[gridX][_y10].castlebuildings + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_WOODGATE2) {
                            this->grid[gridX][_y10].castlebuildings = this->grid[gridX][_y10].castlebuildings + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_DRAWBRIDGE) {
                            this->grid[gridX][_y10].castlebuildings = this->grid[gridX][_y10].castlebuildings + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_TOWER1) {
                            this->grid[gridX][_y10].castlebuildings = this->grid[gridX][_y10].castlebuildings + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_TOWER2) {
                            this->grid[gridX][_y10].castlebuildings = this->grid[gridX][_y10].castlebuildings + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_TOWER3) {
                            this->grid[gridX][_y10].castlebuildings = this->grid[gridX][_y10].castlebuildings + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_TOWER4) {
                            this->grid[gridX][_y10].castlebuildings = this->grid[gridX][_y10].castlebuildings + 1;
                        } else if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            == Map::Buildings::BT_TOWER5) {
                            this->grid[gridX][_y10].castlebuildings = this->grid[gridX][_y10].castlebuildings + 1;
                        }
                        if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                            != Map::Buildings::BT_SIGNPOST) {
                            this->grid[gridX][_y10].buildingTiles = this->grid[gridX][_y10].buildingTiles + 1;
                        }
                    }
                    int const unitID = DAT_TileMapState::instance.UnitLayer[tile];
                    if (unitID == 0) {
                        continue;
                    }
                    this->grid[gridX][_y10].unitCount = this->grid[gridX][_y10].unitCount + 1;
                    if (DAT_UnitsState::instance.units[unitID].isStalked != 0) {
                        this->grid[gridX][_y10].stalkedUnitCount = this->grid[gridX][_y10].stalkedUnitCount + 1;
                        UnitTypeShort const unitType = DAT_UnitsState::instance.units[unitID].unitType;
                        if (unitType == Map::Units::UT_ANTELOPESHDEER) {
                            this->grid[gridX][_y10].deerCount = this->grid[gridX][_y10].deerCount + 1;
                            if (DAT_TribesState::instance.tribes[DAT_UnitsState::instance.units[unitID].tribeID]
                                    .predatorNearby
                                != 0) {
                                this->grid[gridX][_y10].field_0x48 = this->grid[gridX][_y10].field_0x48 + 1;
                            }
                        } else if (unitType == Map::Units::UT_RABBIT) {
                            this->grid[gridX][_y10].rabbitCount = this->grid[gridX][_y10].rabbitCount + 1;
                        } else if (unitType == Map::Units::UT_CAMELSHBEAR) {
                            this->grid[gridX][_y10].camelCount = this->grid[gridX][_y10].camelCount + 1;
                        } else if (unitType == Map::Units::UT_LIONSHWOLF) {
                            this->grid[gridX][_y10].lionCount = this->grid[gridX][_y10].lionCount + 1;
                        }
                    } else {
                        this->grid[gridX][_y10].unstalkedUnitCount = this->grid[gridX][_y10].unstalkedUnitCount + 1;
                        this->grid[gridX][_y10].field_0x48 = this->grid[gridX][_y10].field_0x48 + 1;
                    }
                }
            }
            int separateAreaID = 0;
            int bestCount = 0;
            for (int k = 0; k < 100; k++) {
                if (areaCounts[k][0] == -1) {
                    break;
                }
                if (areaCounts[k][1] > bestCount) {
                    separateAreaID = areaCounts[k][0];
                    bestCount = areaCounts[k][1];
                }
            }
            this->grid[gridX][_y10].separateAreaID = separateAreaID;
        }
    }

}
}

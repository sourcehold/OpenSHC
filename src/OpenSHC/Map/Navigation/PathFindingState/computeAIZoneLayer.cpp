#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Buildings::BuildingType;
        using OpenSHC::Map::Buildings::BuildingTypeShort;

        /*
          Computes the AI zone layer: a flood fill from the attacked player's keep. Each round first spreads value 1
          over everything reachable by normal pathing (and through gatehouses), then gives the ring of tiles around that
          a distance: walls and gatehouses count 6 further, moat tiles one nearer on every other round. canReachKeep
          stops the fill after 2000 queued tiles instead of 6000.
         */
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A45E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004A4470
        void PathFindingState::computeAIZoneLayer(int attackedPlayerID, int canReachKeep, int param_3)
        {
            if (DAT_GameState.playerDataArray[attackedPlayerID]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                    .id
                == 0) {
                return;
            }
            this->searchQueue.currentDistance = 1;
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            // the campfire tile in front of the keep
            this->searchQueue.yQueue[0] = DAT_GameState.playerDataArray[attackedPlayerID]
                                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                              .yEntry;
            this->searchQueue.tilesQueue[0] = DAT_GameState.playerDataArray[attackedPlayerID]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                  .xEntry
                + DAT_ViewportRenderState
                      .translationMatrix[DAT_GameState.playerDataArray[attackedPlayerID]
                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                              .yEntry]
                      .addXgetTile;
            DAT_TileMapState.AIZoneLayer[this->searchQueue.tilesQueue[0]] = (byte)this->searchQueue.currentDistance;
            int parity = 0;
            BOOLEnum full = FALSE;
            DAT_BuildingsState.updatePathLinkageTileMap(1);
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                this->searchQueue.previousReadIndex = this->searchQueue.readIndex;
                while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                    int const y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                    int const tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    for (int direction = 0; direction < 8; ++direction) {
                        int const neighbour = DAT_TileMapState.directionTranslationMatrix[y][direction] + tile;
                        if ((char)DAT_TileMapState.AIZoneLayer[neighbour] > 0) {
                            continue;
                        }
                        // Match-driven: the original tests the connection as an int in a register (movsx, test)
                        // and keeps the direction in edx. Two tests on the value in front of three identical
                        // copies of the linkage block keep it in a register; the copies and both tests are
                        // removed by the late flow passes.
                        int const connection = DAT_TileMapState.PathConnectionLayer[neighbour];
                        if (connection == 0) {
                            continue;
                        }
                        if (connection == 1234567) {
                            if ((DAT_TileMapState.PathLinkageLayer[tile]
                                    & DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[direction])
                                == 0) {
                                if (DAT_TileMapState.BuildingLayer[neighbour] == 0) {
                                    continue;
                                }
                                BuildingTypeShort const buildingType
                                    = DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[neighbour]]
                                          .buildingType;
                                if (buildingType != OpenSHC::Map::Buildings::BT_GATEHOUSELARGE
                                    && buildingType != OpenSHC::Map::Buildings::BT_GATEHOUSESMALL) {
                                    continue;
                                }
                            }
                        } else if (connection == 7654321) {
                            if ((DAT_TileMapState.PathLinkageLayer[tile]
                                    & DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[direction])
                                == 0) {
                                if (DAT_TileMapState.BuildingLayer[neighbour] == 0) {
                                    continue;
                                }
                                BuildingTypeShort const buildingType
                                    = DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[neighbour]]
                                          .buildingType;
                                if (buildingType != OpenSHC::Map::Buildings::BT_GATEHOUSELARGE
                                    && buildingType != OpenSHC::Map::Buildings::BT_GATEHOUSESMALL) {
                                    continue;
                                }
                            }
                        } else {
                            if ((DAT_TileMapState.PathLinkageLayer[tile]
                                    & DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[direction])
                                == 0) {
                                if (DAT_TileMapState.BuildingLayer[neighbour] == 0) {
                                    continue;
                                }
                                BuildingTypeShort const buildingType
                                    = DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[neighbour]]
                                          .buildingType;
                                if (buildingType != OpenSHC::Map::Buildings::BT_GATEHOUSELARGE
                                    && buildingType != OpenSHC::Map::Buildings::BT_GATEHOUSESMALL) {
                                    continue;
                                }
                            }
                        }
                        // Match-driven: two tests on y that fall away (three identical arms). As extra uses of y at
                        // register colouring they give y ebp and the tile ebx, as in the original.
                        if (y > 12345678) {
                            DAT_TileMapState.AIZoneLayer[neighbour] = 1;
                        } else if (y > 87654321) {
                            DAT_TileMapState.AIZoneLayer[neighbour] = 1;
                        } else {
                            DAT_TileMapState.AIZoneLayer[neighbour] = 1;
                        }
                        this->searchQueue.yQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].short_.yOffset + y;
                        this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = neighbour;
                        this->searchQueue.writeIndex++;
                        if (this->searchQueue.writeIndex >= 80400) {
                            full = TRUE;
                            break;
                        }
                    }
                    if (full) {
                        break;
                    }
                    this->searchQueue.readIndex++;
                    if (this->searchQueue.readIndex >= 80400) {
                        this->searchQueue.readIndex = 0;
                    }
                    if ((canReachKeep != 0 && this->searchQueue.writeIndex >= 2000)
                        || this->searchQueue.writeIndex >= 6000) {
                        full = TRUE;
                        break;
                    }
                }
                if (full) {
                    break;
                }
                this->searchQueue.readIndex = this->searchQueue.previousReadIndex;
                this->searchQueue.nextWriteIndex = this->searchQueue.writeIndex;
                while (this->searchQueue.readIndex != this->searchQueue.nextWriteIndex) {
                    int const tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    int const y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                    this->searchQueue.currentDistance = (char)DAT_TileMapState.AIZoneLayer[tile] + 1;
                    for (int direction = 0; direction < 8; ++direction) {
                        int const neighbour = DAT_TileMapState.directionTranslationMatrix[y][direction] + tile;
                        if ((char)DAT_TileMapState.AIZoneLayer[neighbour] > 0) {
                            continue;
                        }
                        uint const logic = DAT_TileMapState.LogicLayer[neighbour];
                        if ((logic & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE))
                            != 0) {
                            continue;
                        }
                        if (DAT_TileMapState.BuildingLayer[neighbour] != 0
                            && DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[neighbour]].isFortification
                                != 0) {
                            continue;
                        }
                        if ((logic & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                            // walls and gatehouses
                            DAT_TileMapState.AIZoneLayer[neighbour] = (byte)this->searchQueue.currentDistance + 6;
                        } else if ((logic & LogicHelpers::L_MOAT) != 0) {
                            // moat
                            if (parity == 0) {
                                DAT_TileMapState.AIZoneLayer[neighbour] = (byte)this->searchQueue.currentDistance;
                            } else {
                                DAT_TileMapState.AIZoneLayer[neighbour] = (byte)this->searchQueue.currentDistance - 1;
                            }
                        } else {
                            DAT_TileMapState.AIZoneLayer[neighbour] = (byte)this->searchQueue.currentDistance;
                        }
                    }
                    this->searchQueue.readIndex++;
                    if (this->searchQueue.readIndex >= 80400) {
                        this->searchQueue.readIndex = 0;
                    }
                }
                parity++;
                if (parity >= 2) {
                    parity = 0;
                }
            }
            DAT_BuildingsState.updatePathLinkageTileMap(0);
        }

    }
}
}

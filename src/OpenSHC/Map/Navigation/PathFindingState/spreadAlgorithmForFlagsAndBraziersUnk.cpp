#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8ShortXY.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Game::Resources::RT_GOLD;
        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::LogicHelpers::L_BORDER;
        using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A2A90
        BOOLEnum PathFindingState::spreadAlgorithmForFlagsAndBraziersUnk(
            int playerID, uint x, uint y, int maxDistance, int destroyFound)
        {
            if (x > MC_MAP_XY_LIMIT_INCLUSIVE || y > MC_MAP_XY_LIMIT_INCLUSIVE) {
                return FALSE;
            }
            if (DAT_ViewportRenderState.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
                return FALSE;
            }
            this->calculations++;
            this->searchGeneration++;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = y;
            this->searchQueue.xQueue[0] = x;
            this->searchQueue.tilesQueue[0] = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            DAT_TileMapState.CertainPathLayer[this->searchQueue.tilesQueue[0]] = this->searchQueue.currentDistance;
            DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = this->searchGeneration;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                int const tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (tile < 0) {
                    return FALSE;
                }
                if (tile >= MC_MAP_TILES_COUNT) {
                    return FALSE;
                }
                int const curX = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const curY = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState.CertainPathLayer[tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT) {
                    return FALSE;
                }
                if (this->searchQueue.currentDistance > maxDistance) {
                    return FALSE;
                }
                int entityID = DAT_TileMapState.EntityLayer[tile];
                // at most nine entities per tile, and a self-linked entity ends the list
                int count = 0;
                while (entityID != 0) {
                    count++;
                    if (count >= 10) {
                        break;
                    }
                    if (DAT_EntityState.entityArray[entityID].owner == playerID) {
                        switch (DAT_EntityState.entityArray[entityID].entityType) {
                        case OpenSHC::Map::Entities::ET_BRAZIER:
                            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT
                                && DAT_EntityState.entityArray[entityID].logicalState
                                    != OpenSHC::Map::Entities::Enums::ELS_REMOVE) {
                                if (!destroyFound) {
                                    return TRUE;
                                }
                                // a brazier removed in a Siege That game refunds its gold
                                int stoneCost = 0;
                                int goldCost = 0;
                                DAT_BuildingsState.getBuildingCost(
                                    OpenSHC::Map::M_MAPPER_BRAZIER, &stoneCost, &goldCost);
                                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                    .startResources[RT_GOLD] += goldCost;
                            }
                            // fall through
                        case OpenSHC::Map::Entities::ET_FLAG_1:
                        case OpenSHC::Map::Entities::ET_FLAG_4:
                        case OpenSHC::Map::Entities::ET_FLAG_2:
                        case OpenSHC::Map::Entities::ET_FLAG_3:
                        case OpenSHC::Map::Entities::ET_HEADS_ON_SPIKES:
                            if (!destroyFound) {
                                return TRUE;
                            }
                            DAT_EntityState.destroyEntitiesOnTile(tile);
                        }
                    }
                    if (entityID == DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID) {
                        break;
                    }
                    entityID = DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction += 2) {
                    int const neighbour = DAT_TileMapState.directionTranslationMatrix[curY][_direction] + tile;
                    if (DAT_TileMapState.WalkLayer[neighbour] != this->searchGeneration
                        && (DAT_TileMapState.LogicLayer[neighbour] & (L_BORDER | L_BORDER_EDGE)) == 0) {
                        DAT_TileMapState.CertainPathLayer[neighbour] = this->searchQueue.currentDistance + 1;
                        DAT_TileMapState.WalkLayer[neighbour] = this->searchGeneration;
                        this->searchQueue.xQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset
                            + curX;
                        this->searchQueue.yQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset
                            + curY;
                        this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = neighbour;
                        this->searchQueue.writeIndex++;
                        if (this->searchQueue.writeIndex >= MC_MAP_TILES_COUNT) {
                            this->searchQueue.writeIndex = 0;
                        }
                    }
                }

                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            return FALSE;
        }

    }
}
}

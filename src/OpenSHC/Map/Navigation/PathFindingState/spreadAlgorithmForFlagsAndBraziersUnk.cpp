#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Commands/MappersEnum.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8ShortXY.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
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
            int playerID, uint x, uint y, int param_4, int param_5)
        {
            if (x > MC_MAP_XY_LIMIT_INCLUSIVE || y > MC_MAP_XY_LIMIT_INCLUSIVE) {
                return FALSE;
            }
            if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
                return FALSE;
            }
            this->calculations++;
            this->searchGeneration++;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, DAT_TileMapState::instance.WalkLayer);
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = (short)y;
            this->searchQueue.xQueue[0] = (short)x;
            this->searchQueue.tilesQueue[0] = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
            DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[0]]
                = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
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
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT) {
                    return FALSE;
                }
                if (this->searchQueue.currentDistance > param_4) {
                    return FALSE;
                }
                int entityID = DAT_TileMapState::instance.EntityLayer[tile];
                // at most nine entities per tile, and a self-linked entity ends the list
                int count = 0;
                while (entityID != 0) {
                    count++;
                    if (count >= 10) {
                        break;
                    }
                    if (DAT_EntityState::instance.entityArray[entityID].owner == playerID) {
                        switch (DAT_EntityState::instance.entityArray[entityID].entityType) {
                        case OpenSHC::Map::Entities::ET_BRAZIER:
                            if (DAT_GameCore::instance.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT
                                && DAT_EntityState::instance.entityArray[entityID].logicalState
                                    != OpenSHC::Map::Entities::Enums::ELS_REMOVE) {
                                if (param_5 == 0) {
                                    return TRUE;
                                }
                                // a brazier removed in a Siege That game refunds its gold
                                int stoneCost = 0;
                                int goldCost = 0;
                                MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingCost,
                                    DAT_BuildingsState::ptr)(
                                    OpenSHC::Commands::M_MAPPER_BRAZIER, &stoneCost, &goldCost);
                                DAT_GameState::instance
                                    .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                    .startResources[RT_GOLD] += goldCost;
                            }
                            // fall through
                        case OpenSHC::Map::Entities::ET_FLAG_1:
                        case OpenSHC::Map::Entities::ET_FLAG_4:
                        case OpenSHC::Map::Entities::ET_FLAG_2:
                        case OpenSHC::Map::Entities::ET_FLAG_3:
                        case OpenSHC::Map::Entities::ET_HEADS_ON_SPIKES:
                            if (param_5 == 0) {
                                return TRUE;
                            }
                            MACRO_CALL_MEMBER(OpenSHC::Map::Entities::EntityState_Func::destroyEntitiesOnTile,
                                DAT_EntityState::ptr)(tile);
                        }
                    }
                    if (entityID == DAT_EntityState::instance.entityArray[entityID].nextEntityOnThisTileByID) {
                        break;
                    }
                    entityID = DAT_EntityState::instance.entityArray[entityID].nextEntityOnThisTileByID;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction += 2) {
                    int const neighbour
                        = DAT_TileMapState::instance.directionTranslationMatrix[curY][_direction] + tile;
                    if (DAT_TileMapState::instance.WalkLayer[neighbour] != this->searchGeneration
                        && (DAT_TileMapState::instance.LogicLayer[neighbour] & (L_BORDER | L_BORDER_EDGE)) == 0) {
                        DAT_TileMapState::instance.CertainPathLayer[neighbour]
                            = (short)this->searchQueue.currentDistance + 1;
                        DAT_TileMapState::instance.WalkLayer[neighbour] = (short)this->searchGeneration;
                        this->searchQueue.xQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                  .short_.xOffset
                            + curX;
                        this->searchQueue.yQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                  .short_.yOffset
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

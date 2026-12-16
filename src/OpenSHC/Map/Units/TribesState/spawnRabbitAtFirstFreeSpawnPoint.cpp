#include "../TribesState.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x005262A0
        void TribesState::spawnRabbitAtFirstFreeSpawnPoint()
        {
            if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
                || 160 <= DAT_GameState.mapAndTime.wildlifeCount) {
                return;
            }
            for (int _slot = 0; _slot
                < countof(DAT_GameState.mapAndTime.rabbitSpawnXY) + countof(DAT_GameState.mapAndTime.signpostsMapEdge);
                ++_slot) {
                uint x;
                uint y;
                if (_slot < countof(DAT_GameState.mapAndTime.rabbitSpawnXY)) {
                    x = DAT_GameState.mapAndTime.rabbitSpawnXY[_slot][0];
                    y = DAT_GameState.mapAndTime.rabbitSpawnXY[_slot][1];
                } else {
                    if (DAT_GameState.mapAndTime.signpostIDs[_slot - 4] == 0) {
                        continue;
                    }
                    x = DAT_GameState.mapAndTime.signpostsMapEdge[_slot - 4][0].x;
                    y = DAT_GameState.mapAndTime.signpostsMapEdge[_slot - 4][0].y;
                }
                if (x <= OpenSHC::Map::MC_MAP_XY_LIMIT_MIN_1 && y <= OpenSHC::Map::MC_MAP_XY_LIMIT_MIN_1
                    && DAT_ViewportRenderState.DAT_BinaryTileMap400x400[y * OpenSHC::Map::MC_MAP_XY_LIMIT + x] != 0) {
                    int const _tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
                    if ((DAT_TileMapState.LogicLayer[_tile]
                            & (LogicHelpers::L_SEA | LogicHelpers::L_ROCKY | LogicHelpers::L_WALL_OR_GATEHOUSE
                                | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE | LogicHelpers::L_RIVER
                                | LogicHelpers::L_CRENEL_VARIATIONUnk | LogicHelpers::L_KEEP_NON_MANOR_HOUSE
                                | LogicHelpers::L_MOAT))
                        == 0) {
                        this->createAnimal(Map::M_MAPPER_RABBIT, x, y, DAT_TileMapState.HeightLayer[_tile]);
                        this->unknownX_01 = x;
                        this->unknownY_01 = y;
                        return;
                    }
                }
            }
        }

    }
}
}

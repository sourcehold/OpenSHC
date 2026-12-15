#include "../Version.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00501350
    void Version::UpgradeMapLogicToVersion_Unknown2()
    {
        for (int tile = 0; tile < OpenSHC::Map::MC_MAP_TILES_COUNT; ++tile) {
            if ((DAT_TileMapState::instance.LogicLayer[tile] & LogicHelpers::L_STAIRS) != 0
                && DAT_TileMapState::instance.HeightLayer[tile]
                    <= DAT_TileMapState::instance.DefaultHeightLayer[tile]) {
                DAT_TileMapState::instance.HeightLayer[tile] = DAT_TileMapState::instance.DefaultHeightLayer[tile];
                DAT_TileMapState::instance.LogicLayer[tile] &= ~LogicHelpers::L_WALL_OR_GATEHOUSE;
                DAT_TileMapState::instance.LogicLayer[tile] &= ~LogicHelpers::L_CRENEL;
                DAT_TileMapState::instance.LogicLayer[tile] &= ~LogicHelpers::L_STAIRS;
                DAT_TileMapState::instance.LogicLayer[tile] &= ~LogicHelpers::L_UNKNOWN_WALL_RELATED;
                DAT_TileMapState::instance.LogicLayer[tile] &= ~LogicHelpers::L_CRENEL_VARIATIONUnk;
            }
        }
    }

}
}

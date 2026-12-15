#include "../Version.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic2.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x005016D0
    void Version::UpgradeMapLogicToVersion_145()
    {
        for (int tile = 0; tile < OpenSHC::Map::MC_MAP_TILES_COUNT; ++tile) {
            if ((DAT_TileMapState::instance.LogicLayer[tile] & LogicHelpers::L_SEA) != 0) {
                DAT_TileMapState::instance.HeightLayer[tile] = 0;
                DAT_TileMapState::instance.DefaultHeightLayer[tile] = 0;
            }
            if ((DAT_TileMapState::instance.LogicLayer[tile] & LogicHelpers::L_RIVER) == 0
                && (DAT_TileMapState::instance.Logic2Layer[tile] & LogicHelpers::L2_BEACH) != 0) {
                DAT_TileMapState::instance.HeightLayer[tile] = 0;
                DAT_TileMapState::instance.DefaultHeightLayer[tile] = 0;
            }
            DAT_TileMapState::instance.LogicLayer[tile]
                &= ~(LogicHelpers::L_PLAIN1_AND_FARM | LogicHelpers::L_PLAIN2_AND_PITCH | LogicHelpers::L_UNNAMED_0x40);
        }
    }

}
}

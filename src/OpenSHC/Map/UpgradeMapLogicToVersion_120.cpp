#include "../Map.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501870
// FUNCTION: STRONGHOLDCRUSADER 0x005014F0
void Map::UpgradeMapLogicToVersion_120()
{
    for (int tile = 0; tile < OpenSHC::Map::MC_MAP_TILES_COUNT; ++tile) {
        byte height = DAT_TileMapState.HeightLayer[tile];
        DAT_TileMapState.DefaultHeightLayer[tile] = height;
        int logic = DAT_TileMapState.LogicLayer[tile];
        if ((logic & LogicHelpers::L_CRENEL) != 0) {
            DAT_TileMapState.DefaultHeightLayer[tile] = height - 98;
        } else if ((logic & LogicHelpers::L_STAIRS) != 0) {
            int y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            int count = 0;
            int sum = 0;
            int i;
            for (i = 0; i < 8; ++i) {
                int neighbour
                    = ((int*)DAT_TileMapState
                              .directionTranslationMatrix)[DAT_UnitPropertiesDefinedData.field_0x11cb4[i] + y * 8]
                    + i;
                int neighbourLogic = DAT_TileMapState.LogicLayer[neighbour];
                if ((neighbourLogic & LogicHelpers::L_STAIRS) == 0) {
                    if ((neighbourLogic & LogicHelpers::L_CRENEL) != 0) {
                        sum += DAT_TileMapState.HeightLayer[neighbour] - 98;
                    } else if ((neighbourLogic & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                        sum += DAT_TileMapState.HeightLayer[neighbour] - 90;
                    } else {
                        sum += DAT_TileMapState.HeightLayer[neighbour];
                    }
                    count += 1;
                }
            }
            // Faithful quirk: the result is stored at the loop index, not at the tile
            if (count == 0) {
                DAT_TileMapState.DefaultHeightLayer[i] = 8;
            } else {
                DAT_TileMapState.DefaultHeightLayer[i] = (byte)(sum / count);
            }
        } else if ((logic & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
            DAT_TileMapState.DefaultHeightLayer[tile] = height - 90;
        }
    }
}

}

#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00496FB0
        // FUNCTION: STRONGHOLDCRUSADER 0x00496E40
        void PathFindingState::clearPathFindingTileMaps()
        {
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_TileMapState.PathConnectionLayer), 0, DAT_TileMapState.PathConnectionLayer);
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_TileMapState.PathLinkageLayer), 0, DAT_TileMapState.PathLinkageLayer);
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_TileMapState.CertainPathLayer), 0, DAT_TileMapState.CertainPathLayer);
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
        }

    }
}
}

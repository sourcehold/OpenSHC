#include "../PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x00499DC0
        void PathFindingState::updatePathLinkageLayerAtTileForSomeLogicalReason(int tile, int y)
        {
            int linkage = (char)DAT_TileMapState::instance.PathLinkageLayer[tile];
            int opposite = 4;
            int* offset = DAT_TileMapState::instance.directionTranslationMatrix[y];
            unsigned char* flag = DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage;
            for (int dir = 0; dir < 8; dir++) {
                int neighbour = *offset + tile;
                if ((DAT_TileMapState::instance.LogicLayer[neighbour] & 0x30) == 0
                    && (DAT_TileMapState::instance.LogicLayer[neighbour] & 0x4a5014b1) == 0) {
                    if ((linkage & (char)*flag) == 0) {
                        DAT_TileMapState::instance.PathLinkageLayer[neighbour]
                            &= ~DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[opposite % 8];
                    } else {
                        DAT_TileMapState::instance.PathLinkageLayer[neighbour]
                            |= DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[opposite % 8];
                    }
                }
                opposite++;
                offset++;
                flag++;
            }
        }

    }
}
}

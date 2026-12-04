#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Enums/MapOrientation.hpp"

#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x004036F0
        void EntityState::calculateEntityDrawOffset(int entityID)
        {
            uint x = (byte)this->entityArray[entityID].microX & 7;
            uint y = (byte)this->entityArray[entityID].microY & 7;
            // The gotos keep the original's two shared blocks (rotate, lookup) emitted once.
            if (DAT_TileMapState::instance.mapOrientation == Enums::MO_SOUTH) {
                x = 7 - x;
                y = 7 - y;
            } else {
                if (DAT_TileMapState::instance.mapOrientation == Enums::MO_EAST) {
                    x = 7 - x;
                    goto rotate;
                }
                if (DAT_TileMapState::instance.mapOrientation == Enums::MO_WEST) {
                    y = 7 - y;
                    goto rotate;
                }
                if (DAT_TileMapState::instance.mapOrientation != Enums::MO_NORTH) {
                rotate:
                    x = x << 4;
                    y = y * 2;
                    goto lookup;
                }
            }
            x = x << 1;
            y = y << 4;
        lookup:
            this->entityArray[entityID].x1 = DAT_EntityDefinedData::instance.EntitySubTileDrawOffsets[y + x].x;
            this->entityArray[entityID].y1 = DAT_EntityDefinedData::instance.EntitySubTileDrawOffsets[y + x + 1].x;
        }

    }
}
}

#include "../../../Map.func.hpp"
#include "../EntityState.func.hpp"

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
            if (DAT_TileMapState::instance.mapOrientation == 4) {
                x = 7 - x;
                y = 7 - y;
            } else {
                if (DAT_TileMapState::instance.mapOrientation == 2) {
                    x = 7 - x;
                    goto rotate;
                }
                if (DAT_TileMapState::instance.mapOrientation == 6) {
                    y = 7 - y;
                    goto rotate;
                }
                if (DAT_TileMapState::instance.mapOrientation) {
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

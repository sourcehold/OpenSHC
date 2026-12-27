#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FBFB0
    // FUNCTION: STRONGHOLDCRUSADER 0x004FBC30
    int TileMapState::getCastleBuildRangeForMapSize()
    {
        switch (this->mapSize) {
        case MC_MAP_SIZE_160:
            return CBRG_MAP_SIZE_160;
        case MC_MAP_SIZE_200:
            return CBRG_MAP_SIZE_200;
        case MC_MAP_SIZE_300:
            return CBRG_MAP_SIZE_300;
        case MC_MAP_SIZE_400:
            return CBRG_MAP_SIZE_400;
        }
        return CBRG_OTHER_MAP_SIZE;
    }

}
}

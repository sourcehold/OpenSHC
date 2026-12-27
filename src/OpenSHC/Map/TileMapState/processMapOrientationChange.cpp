#include "../TileMapState.func.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00512CA0
    // FUNCTION: STRONGHOLDCRUSADER 0x00512920
    void TileMapState::processMapOrientationChange()
    {
        if ((int)this->DAT_FutureMapOrientation < OpenSHC::Map::Enums::MO_UPPER_LIMIT) {
            this->changeMapOrientation((MapOrientation)this->DAT_FutureMapOrientation);
            this->DAT_FutureMapOrientation = OpenSHC::Map::Enums::MO_UPPER_LIMIT;
        }
    }

}
}

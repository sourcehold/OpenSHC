#include "../TileMapState.func.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F7440
    // FUNCTION: STRONGHOLDCRUSADER 0x004F70B0
    void TileMapState::toggleFlatView(BOOLEnum flatView)
    {
        if (flatView != this->flatViewToggleValue1) {
            this->flatViewToggleValue1 = flatView;
            this->flatViewToggleValue2 = flatView;
        }
    }

}
}

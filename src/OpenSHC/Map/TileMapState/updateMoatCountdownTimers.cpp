#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Moat.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Moat;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005009C0
    // FUNCTION: STRONGHOLDCRUSADER 0x00500640
    void TileMapState::updateMoatCountdownTimers()
    {
        this->recountTotalOwnedMoats();
        for (int i = 0; i < this->currentMoatCount; ++i) {
            if (this->moats[i].owner != 0 && this->moats[i].diggerCrowding > 0) {
                this->moats[i].diggerCrowding -= 1;
            }
        }
    }

}
}

#include "../MinimapViewState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B67F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004B6680
    void MinimapViewState::setTileColorsDependingOnMapSize(int x, uint y)
    {
        if (DAT_TileMapState.mapSize > 200) {
            this->renderMinimapTileColors(4, 2, 1, x, y);
            return;
        }
        this->renderMinimapTileColors(4, 4, 2, x, y);
    }

}
}

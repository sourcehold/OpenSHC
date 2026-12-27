#include "../MinimapViewState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B67B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004B6640
    void MinimapViewState::setMapPropertyDependingOnMapSize(uint x, int y)
    {
        if (DAT_TileMapState.mapSize > 200) {
            this->renderMinimapTileStripWithLuminescence(4, 2, 1, x, y);
            return;
        }
        this->renderMinimapTileStripWithLuminescence(4, 4, 2, x, y);
    }

}
}

#include "../TileMapState.func.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501B20
    // FUNCTION: STRONGHOLDCRUSADER 0x005017A0
    void TileMapState::forceFullTileMapRedraw()
    {
        this->forceUpdateLogicalAndMiscDisplayLayers = TRUE;
        this->forceUpdateTextureTilemap = TRUE;
        this->forceUpdateGFXLayers = TRUE;
        this->markAllTilesAndSectionsChanged();
    }

}
}

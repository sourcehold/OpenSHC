#include "../TileMapState.func.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L2_BEACH;
    using OpenSHC::Map::LogicHelpers::L2_EARTH_AND_STONES;
    using OpenSHC::Map::LogicHelpers::L2_NONE;
    using OpenSHC::Map::LogicHelpers::L2_OASIS_GRASS;
    using OpenSHC::Map::LogicHelpers::L2_PLATEAU_HIGH;
    using OpenSHC::Map::LogicHelpers::L2_PLATEAU_MEDIUM;
    using OpenSHC::Map::LogicHelpers::L2_SCRUB;
    using OpenSHC::Map::LogicHelpers::L_DEFAULT_EARTH_OR_TEXTURE;
    using OpenSHC::Map::LogicHelpers::L_MARSH;
    using OpenSHC::Map::LogicHelpers::L_NONE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005113A0
    // FUNCTION: STRONGHOLDCRUSADER 0x00511020
    void TileMapState::updateMacroLayer()
    {
        if (this->forceUpdateMacroLayerFlag <= 0) {
            return;
        }

        this->forceUpdateMacroLayerFlag = FALSE;
        this->updateTerrainMacroTiles(L_DEFAULT_EARTH_OR_TEXTURE, L2_SCRUB, 0);
        this->updateTerrainMacroTiles(L_MARSH, L2_NONE, 0);
        this->updateTerrainMacroTiles(L_NONE, L2_EARTH_AND_STONES, 0);
        this->updateTerrainMacroTiles(L_NONE, L2_OASIS_GRASS, 0);
        this->updateTerrainMacroTiles(L_NONE, L2_BEACH, 0);
        this->updateTerrainMacroTiles(L_NONE, L2_PLATEAU_MEDIUM, 0);
        this->updateTerrainMacroTiles(L_NONE, L2_PLATEAU_HIGH, 0);
        this->updateSeaMacroTiles();
        this->forceUpdateTextureTilemap = TRUE;
    }

}
}

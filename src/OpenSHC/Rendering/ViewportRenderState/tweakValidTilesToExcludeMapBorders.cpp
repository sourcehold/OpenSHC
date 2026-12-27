#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E2930
    // FUNCTION: STRONGHOLDCRUSADER 0x004E25A0
    void ViewportRenderState::tweakValidTilesToExcludeMapBorders()
    {
        for (int y = 0; y < Map::MC_MAP_XY_LIMIT; y++) {
            for (int x = 0; x < Map::MC_MAP_XY_LIMIT; x++) {
                if (!this->validTiles[y * Map::MC_MAP_XY_LIMIT + x]) {
                    continue;
                }
                int tile = this->translationMatrix[y].addXgetTile + x;
                this->tileTranslationMatrix_YComponent[tile] = (short)y;
                if (DAT_TileMapState.LogicLayer[tile]
                    & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE)) {
                    this->validTiles[y * Map::MC_MAP_XY_LIMIT + x] = 0;
                }
            }
        }
    }

}
}

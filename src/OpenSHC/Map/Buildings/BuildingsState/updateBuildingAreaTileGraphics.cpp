#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040EFE0
        // FUNCTION: STRONGHOLDCRUSADER 0x0040EFD0
        void BuildingsState::updateBuildingAreaTileGraphics(int param_1)
        {
            for (int i = 0; i < 23; ++i) {
                int tile = this->buildings[param_1].tileRefs[4 + i];
                int const damage = (char)DAT_TileMapState.DamageLayer[tile];
                int const stage = DAT_TileMapState.getRubbleGraphicStageForDamageLevel(damage);
                int gfx = GMFirstPictureIndex[14] + 55 + stage;
                if (gfx != DAT_TileMapState.GfxLayer[tile]) {
                    DAT_TileMapState.GfxLayer[tile] = gfx;
                    // 0xfff3 is ~MD_BUILDING_TILES; MiscDisplay.hpp for its name moves UpdateCatapultBuilding, a later
                    // member of this unit: 100% -> 99.6%
                    DAT_TileMapState.MiscDisplayLayer[tile] &= 0xfff3;
                }
            }
        }

    }
}
}

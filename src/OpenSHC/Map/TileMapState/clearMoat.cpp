#include "../TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00500970
    // FUNCTION: STRONGHOLDCRUSADER 0x005005F0
    void TileMapState::clearMoat(int tile)
    {
        if ((this->LogicLayer[tile] & L_MOAT_DUG_OR_PLANNED) == 0) {
            return;
        }

        this->clearMoatDataAtTile(tile
                - DAT_ViewportRenderState
                    .translationMatrix[DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile]]
                    .addXgetTile,
            DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile]);
        this->LogicLayer[tile] &= ~L_MOAT_DUG_OR_PLANNED;
    }

}
}

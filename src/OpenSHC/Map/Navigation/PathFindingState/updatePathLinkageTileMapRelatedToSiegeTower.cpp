#include "../PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x0049A2E0
        void PathFindingState::updatePathLinkageTileMapRelatedToSiegeTower(int param_1)
        {
            int const x = DAT_BuildingsState::instance.buildings[param_1].x;
            int const y = DAT_BuildingsState::instance.buildings[param_1].y;
            int tile = DAT_ViewportRenderState::instance.translationMatrix[y - 1].addXgetTile + x + 1;
            DAT_TileMapState::instance.PathLinkageLayer[tile] |= 0x10;
            tile = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x + 1;
            DAT_TileMapState::instance.PathLinkageLayer[tile] |= 0x11;
            tile = DAT_ViewportRenderState::instance.translationMatrix[y + 2].addXgetTile + x + 1;
            DAT_TileMapState::instance.PathLinkageLayer[tile] |= 0x11;
            tile = DAT_ViewportRenderState::instance.translationMatrix[y + 3].addXgetTile + x + 1;
            int const rowTile = DAT_ViewportRenderState::instance.translationMatrix[y + 1].addXgetTile + x;
            DAT_TileMapState::instance.PathLinkageLayer[tile] |= 1;
            DAT_TileMapState::instance.PathLinkageLayer[rowTile - 1] |= 4;
            DAT_TileMapState::instance.PathLinkageLayer[rowTile] |= 0x44;
            DAT_TileMapState::instance.PathLinkageLayer[rowTile + 2] |= 0x44;
            // Through a reference the store stays behind the two 0x44 stores as in the original; written on
            // the array directly the compiler's scheduler moves it in front of them.
            byte& lastLinkage = DAT_TileMapState::instance.PathLinkageLayer[rowTile + 3];
            lastLinkage |= 0x40;
        }

    }
}
}

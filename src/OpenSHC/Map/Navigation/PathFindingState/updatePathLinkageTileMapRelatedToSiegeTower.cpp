#include "../PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x0049A2E0
        void PathFindingState::updatePathLinkageTileMapRelatedToSiegeTower(int buildingID)
        {
            // PathLinkageLayer bits: 0x01 north, 0x04 east, 0x10 south, 0x40 west
            int const x = DAT_BuildingsState::instance.buildings[buildingID].x;
            int const y = DAT_BuildingsState::instance.buildings[buildingID].y;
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
            // via tile: indexed with rowTile + 3 the store is moved before the 0x44 ones
            tile = rowTile + 3;
            DAT_TileMapState::instance.PathLinkageLayer[tile] |= 0x40;
        }

    }
}
}

#include "../PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0049A450
        // FUNCTION: STRONGHOLDCRUSADER 0x0049A2E0
        void PathFindingState::linkPlacedSiegeTowerPathLinkage(int buildingID)
        {
            // PathLinkageLayer bits: 0x01 north, 0x04 east, 0x10 south, 0x40 west
            int const x = DAT_BuildingsState.buildings[buildingID].x;
            int const y = DAT_BuildingsState.buildings[buildingID].y;
            int tile = DAT_ViewportRenderState.translationMatrix[y - 1].addXgetTile + x + 1;
            DAT_TileMapState.PathLinkageLayer[tile] |= 0x10;
            tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x + 1;
            DAT_TileMapState.PathLinkageLayer[tile] |= 0x11;
            tile = DAT_ViewportRenderState.translationMatrix[y + 2].addXgetTile + x + 1;
            DAT_TileMapState.PathLinkageLayer[tile] |= 0x11;
            tile = DAT_ViewportRenderState.translationMatrix[y + 3].addXgetTile + x + 1;
            int const rowTile = DAT_ViewportRenderState.translationMatrix[y + 1].addXgetTile + x;
            DAT_TileMapState.PathLinkageLayer[tile] |= 1;
            DAT_TileMapState.PathLinkageLayer[rowTile - 1] |= 4;
            DAT_TileMapState.PathLinkageLayer[rowTile] |= 0x44;
            DAT_TileMapState.PathLinkageLayer[rowTile + 2] |= 0x44;
            // via tile: indexed with rowTile + 3 the store is moved before the 0x44 ones
            tile = rowTile + 3;
            DAT_TileMapState.PathLinkageLayer[tile] |= 0x40;
        }

    }
}
}

#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Enums/MapOrientation.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::MO_EAST;
        using OpenSHC::Map::Enums::MO_SOUTH;
        using OpenSHC::Map::Enums::MO_WEST;

        // FUNCTION: STRONGHOLDCRUSADER 0x0049A1C0
        void PathFindingState::updatePathLinkageTileMapRelatedToKeeps(int buildingID)
        {
            // links the tile in front of the keep's entrance with the entrance tile, on the side it faces
            short const orientation = DAT_BuildingsState::instance.buildings[buildingID].orientation;
            if (orientation == MO_SOUTH) {
                int const row = DAT_BuildingsState::instance.buildings[buildingID].y - 1;
                int const x = DAT_BuildingsState::instance.buildings[buildingID].widthOrHeight / 2
                    + DAT_BuildingsState::instance.buildings[buildingID].x;
                int const tile = DAT_ViewportRenderState::instance.translationMatrix[row].addXgetTile + x;
                DAT_TileMapState::instance.PathLinkageLayer[tile] |= 0x10;
                int const tileBelow = DAT_ViewportRenderState::instance.translationMatrix[row + 1].addXgetTile + x;
                DAT_TileMapState::instance.PathLinkageLayer[tileBelow] |= 1;
            } else if (orientation == MO_WEST) {
                int const x = DAT_BuildingsState::instance.buildings[buildingID].x - 1;
                int const row = DAT_BuildingsState::instance.buildings[buildingID].widthOrHeight / 2
                    + DAT_BuildingsState::instance.buildings[buildingID].y;
                DAT_TileMapState::instance
                    .PathLinkageLayer[DAT_ViewportRenderState::instance.translationMatrix[row].addXgetTile + x] |= 4;
                DAT_TileMapState::instance
                    .PathLinkageLayer[DAT_ViewportRenderState::instance.translationMatrix[row].addXgetTile + x + 1]
                    |= 0x40;
            } else if (orientation == MO_EAST) {
                int const x = DAT_BuildingsState::instance.buildings[buildingID].x
                    + DAT_BuildingsState::instance.buildings[buildingID].widthOrHeight - 1;
                int const row = DAT_BuildingsState::instance.buildings[buildingID].y
                    + DAT_BuildingsState::instance.buildings[buildingID].widthOrHeight / 2;
                DAT_TileMapState::instance
                    .PathLinkageLayer[DAT_ViewportRenderState::instance.translationMatrix[row].addXgetTile + x] |= 4;
                DAT_TileMapState::instance
                    .PathLinkageLayer[DAT_ViewportRenderState::instance.translationMatrix[row].addXgetTile + x + 1]
                    |= 0x40;
            } else {
                int const row = DAT_BuildingsState::instance.buildings[buildingID].y
                    + DAT_BuildingsState::instance.buildings[buildingID].widthOrHeight - 1;
                int const x = DAT_BuildingsState::instance.buildings[buildingID].x
                    + DAT_BuildingsState::instance.buildings[buildingID].widthOrHeight / 2;
                int const tile = DAT_ViewportRenderState::instance.translationMatrix[row].addXgetTile + x;
                DAT_TileMapState::instance.PathLinkageLayer[tile] |= 0x10;
                int const tileBelow = DAT_ViewportRenderState::instance.translationMatrix[row + 1].addXgetTile + x;
                DAT_TileMapState::instance.PathLinkageLayer[tileBelow] |= 1;
            }
        }

    }
}
}

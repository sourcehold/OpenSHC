#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathLinkageConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::MO_EAST;
        using OpenSHC::Map::Enums::MO_SOUTH;
        using OpenSHC::Map::Enums::MO_WEST;
        using OpenSHC::Map::Navigation::Enums::PLC_EAST;
        using OpenSHC::Map::Navigation::Enums::PLC_NORTH;
        using OpenSHC::Map::Navigation::Enums::PLC_SOUTH;
        using OpenSHC::Map::Navigation::Enums::PLC_WEST;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0049A330
        // FUNCTION: STRONGHOLDCRUSADER 0x0049A1C0
        void PathFindingState::linkKeepEntrancePathLinkage(int buildingID)
        {
            // links the tile in front of the keep's entrance with the entrance tile, on the side it faces
            short const orientation = DAT_BuildingsState.buildings[buildingID].orientation;
            if (orientation == MO_SOUTH) {
                int const row = DAT_BuildingsState.buildings[buildingID].y - 1;
                int const x = DAT_BuildingsState.buildings[buildingID].widthOrHeight / 2
                    + DAT_BuildingsState.buildings[buildingID].x;
                int const tile = DAT_ViewportRenderState.translationMatrix[row].addXgetTile + x;
                DAT_TileMapState.PathLinkageLayer[tile] |= PLC_SOUTH;
                int const tileBelow = DAT_ViewportRenderState.translationMatrix[row + 1].addXgetTile + x;
                DAT_TileMapState.PathLinkageLayer[tileBelow] |= PLC_NORTH;
            } else if (orientation == MO_WEST) {
                int const x = DAT_BuildingsState.buildings[buildingID].x - 1;
                int const row = DAT_BuildingsState.buildings[buildingID].widthOrHeight / 2
                    + DAT_BuildingsState.buildings[buildingID].y;
                DAT_TileMapState.PathLinkageLayer[DAT_ViewportRenderState.translationMatrix[row].addXgetTile + x]
                    |= PLC_EAST;
                DAT_TileMapState.PathLinkageLayer[DAT_ViewportRenderState.translationMatrix[row].addXgetTile + x + 1]
                    |= PLC_WEST;
            } else if (orientation == MO_EAST) {
                int const x = DAT_BuildingsState.buildings[buildingID].x
                    + DAT_BuildingsState.buildings[buildingID].widthOrHeight - 1;
                int const row = DAT_BuildingsState.buildings[buildingID].y
                    + DAT_BuildingsState.buildings[buildingID].widthOrHeight / 2;
                DAT_TileMapState.PathLinkageLayer[DAT_ViewportRenderState.translationMatrix[row].addXgetTile + x]
                    |= PLC_EAST;
                DAT_TileMapState.PathLinkageLayer[DAT_ViewportRenderState.translationMatrix[row].addXgetTile + x + 1]
                    |= PLC_WEST;
            } else {
                int const row = DAT_BuildingsState.buildings[buildingID].y
                    + DAT_BuildingsState.buildings[buildingID].widthOrHeight - 1;
                int const x = DAT_BuildingsState.buildings[buildingID].x
                    + DAT_BuildingsState.buildings[buildingID].widthOrHeight / 2;
                int const tile = DAT_ViewportRenderState.translationMatrix[row].addXgetTile + x;
                DAT_TileMapState.PathLinkageLayer[tile] |= PLC_SOUTH;
                int const tileBelow = DAT_ViewportRenderState.translationMatrix[row + 1].addXgetTile + x;
                DAT_TileMapState.PathLinkageLayer[tileBelow] |= PLC_NORTH;
            }
        }

    }
}
}

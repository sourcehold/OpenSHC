#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingPlacementFailState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::Enums::BPFS_BLOCKED;
    using OpenSHC::Map::Buildings::Enums::BPFS_NONE;

    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;

    using OpenSHC::Map::Buildings::BuildingLogicalState;

    static __forceinline BOOLEnum isOnMap(uint x, uint y)
    {
        return x <= MC_MAP_XY_LIMIT_INCLUSIVE && y <= MC_MAP_XY_LIMIT_INCLUSIVE
            && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x];
    }

    // FUNCTION: STRONGHOLDCRUSADER 0x004FA2D0
    void TileMapState::checkDrawbridgePlacement(int x, int y)
    {
        if (this->buildingPlacementFail != BPFS_NONE) {
            return;
        }
        this->buildingPlacementFail = BPFS_BLOCKED;

        for (int rotation = 0; rotation < countof(DAT_TerrainDefinedData::instance.drawBridgeOffsets); rotation++) {
            int buildings[countof(DAT_TerrainDefinedData::instance.drawBridgeOffsets[0])];
            for (int count = 0; count < countof(buildings); count++) {
                buildings[count] = 0;
                if (!isOnMap(DAT_TerrainDefinedData::instance.drawBridgeOffsets[rotation][count].x + x,
                        DAT_TerrainDefinedData::instance.drawBridgeOffsets[rotation][count].y + y)) {
                    break;
                }
                int const tile
                    = DAT_ViewportRenderState::instance
                          .translationMatrix[DAT_TerrainDefinedData::instance.drawBridgeOffsets[rotation][count].y + y]
                          .addXgetTile
                    + DAT_TerrainDefinedData::instance.drawBridgeOffsets[rotation][count].x + x;
                if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                    break;
                }
                buildings[count] = this->BuildingLayer[tile];
            }

            if (buildings[0] == 0) {
                continue;
            }
            if (DAT_BuildingsState::instance.buildings[buildings[0]].logicalState
                != OpenSHC::Map::Buildings::BLS_NORMAL) {
                continue;
            }
            int span;
            if (DAT_BuildingsState::instance.buildings[buildings[0]].buildingType
                == OpenSHC::Map::Buildings::BT_GATEHOUSELARGE) {
                span = 7;
            } else if (DAT_BuildingsState::instance.buildings[buildings[0]].buildingType
                == OpenSHC::Map::Buildings::BT_GATEHOUSESMALL) {
                span = 5;
            } else {
                continue;
            }
            if (DAT_BuildingsState::instance.buildings[buildings[0]].buildingVariation == 81) {
                if (rotation == 1 || rotation == 3) {
                    continue;
                }
            } else if (DAT_BuildingsState::instance.buildings[buildings[0]].buildingVariation == 80) {
                if (rotation == 0 || rotation == 2) {
                    continue;
                }
            }

            int i = 0;
            int matching = 0;
            for (; i < span; i++) {
                if (buildings[i] == buildings[0]) {
                    matching++;
                }
            }
            if (matching != span) {
                continue;
            }
            this->uiBuildingRotation = rotation * 2;
            this->field_0x554944 = this->uiBuildingRotation * 25;
            this->buildingPlacementFail = BPFS_NONE;
            return;
        }
    }

}
}

#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040E750
        // FUNCTION: STRONGHOLDCRUSADER 0x0040E740
        void BuildingsState::setTileRefsForOilSmelter(int buildingID)
        {
            for (int i = 0; i < countof(DAT_BuildingDefinedData.OilSmelterTileOffsets); ++i) {
                uint x = DAT_BuildingDefinedData.OilSmelterTileOffsets[i].x + (short)this->buildings[buildingID].x;
                uint y = DAT_BuildingDefinedData.OilSmelterTileOffsets[i].y + (short)this->buildings[buildingID].y;
                if (x <= OpenSHC::Map::MC_MAP_XY_LIMIT_MIN_1 && y <= OpenSHC::Map::MC_MAP_XY_LIMIT_MIN_1
                    && DAT_ViewportRenderState.validTiles[x + y * OpenSHC::Map::MC_MAP_XY_LIMIT] != 0) {
                    this->buildings[buildingID].tileRefs[i]
                        = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
                }
            }
        }

    }
}
}

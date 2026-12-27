#include "../TileMapState.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FB260
    // FUNCTION: STRONGHOLDCRUSADER 0x004FAEE0
    BOOLEnum TileMapState::isUnitBlockingSizeFiveFootprint(int buildingID)
    {
        int const buildingX = DAT_BuildingsState.buildings[buildingID].x;
        int const buildingY = DAT_BuildingsState.buildings[buildingID].y;
        int const variation = DAT_BuildingsState.buildings[buildingID].buildingVariation / 2;
        int buildingSizeTileIndex = 0;
        int const* mapping = DAT_TerrainDefinedData.field_0x21ec[variation];
        do {
            this->getBuildingSizeIndexMappingData(buildingSizeTileIndex, 5);
            if (*mapping == 0
                && this->UnitLayer[DAT_ViewportRenderState.translationMatrix[this->buildingY + buildingY].addXgetTile
                       + this->buildingX + buildingX]
                    != 0) {
                return TRUE;
            }
            buildingSizeTileIndex++;
            mapping++;
        } while (buildingSizeTileIndex < this->constructionTileCount);
        return FALSE;
    }

}
}

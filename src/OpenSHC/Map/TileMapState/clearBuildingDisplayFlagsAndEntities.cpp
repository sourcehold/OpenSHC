#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::MD_BUILDING_TILES;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FB6E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004FB360
    void TileMapState::clearBuildingDisplayFlagsAndEntities(int buildingID, int destroyEntities)
    {
        int buildingSizeTileIndex = 0;
        int buildingX = DAT_BuildingsState.buildings[buildingID].x;
        int buildingY = DAT_BuildingsState.buildings[buildingID].y;
        uint widthOrHeight = DAT_BuildingsState.buildings[buildingID].widthOrHeight;

        do {
            this->getBuildingSizeIndexMappingData(buildingSizeTileIndex, widthOrHeight);
            int tileUnk = DAT_ViewportRenderState.translationMatrix[this->buildingY + buildingY].addXgetTile
                + this->buildingX + buildingX;
            this->MiscDisplayLayer[tileUnk] &= ~MD_BUILDING_TILES;
            if (destroyEntities == 1) {
                DAT_EntityState.destroyEntitiesOnTile(tileUnk);
            }
            buildingSizeTileIndex++;
        } while (buildingSizeTileIndex < this->constructionTileCount);
    }

}
}

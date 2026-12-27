#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00410A00
        // FUNCTION: STRONGHOLDCRUSADER 0x004109F0
        void BuildingsState::extinguishBuildingFire(int buildingID)
        {
            if (this->buildings[buildingID].fireDuration == 0) {
                return;
            }
            int const x = this->buildings[buildingID].x;
            int const y = this->buildings[buildingID].y;
            int size = this->buildings[buildingID].widthOrHeight;
            this->buildings[buildingID].fireDuration = 0;
            this->buildings[buildingID].cooldownTimer = BFC_AFTER_EXTINGUISHED;
            if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_WHEATFARM) {
                size = 9;
            } else if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_HOPFARM) {
                size = 9;
            } else if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_DAIRYFARM) {
                size = 10;
            } else if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_APPLEFARM) {
                size = 11;
            }
            int tile = 0;
            do {
                DAT_TileMapState.getBuildingSizeIndexMappingData(tile, size);
                DAT_EntityState.updateAllFireEntitiesAtTile(
                    DAT_ViewportRenderState.translationMatrix[y + DAT_TileMapState.buildingY].addXgetTile
                    + DAT_TileMapState.buildingX + x);
                ++tile;
            } while (tile < DAT_TileMapState.constructionTileCount);
            int const tileCount = DAT_BuildingDefinedData.BuildingAccessibleTilesCount[size];
            for (int try_ = 0; try_ < tileCount; ++try_) {
                this->setupBuildingEntrancesOffset(size, 1, try_, 0);
                int const rowTile
                    = DAT_ViewportRenderState.translationMatrix[this->DAT_TempYOffset + y].addXgetTile + x;
                DAT_EntityState.updateAllFireEntitiesAtTile(rowTile + this->DAT_TempXOffset);
            }
        }

    }
}
}

#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::Map::Entities::EntityType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040A270
        // FUNCTION: STRONGHOLDCRUSADER 0x0040A260
        void BuildingsState::spawnDemolitionSmokeForBuilding(int buildingID)
        {
            switch (this->buildings[buildingID].buildingType) {
            case BT_DRAWBRIDGE:
            case BT_TUNNEL:
            case BT_CAMPFIRE:
            case BT_SIGNPOST:
            case BT_PARADEGROUND:
            case BT_FIREBALLISTA:
            case BT_CAMPGROUND:
            case BT_PARADEGROUND2:
            case BT_PARADEGROUND3:
            case BT_PARADEGROUND4:
            case BT_PARADEGROUND5:
            case BT_KILLINGPIT:
            case BT_CATAPULT:
            case BT_TREBUCHET:
            case BT_SIEGE_TOWER:
            case BT_BATTERING_RAM:
            case BT_SHIELD:
            case BT_TUNNEL_CONSTRUCTION:
            case BT_DANCINGBEAR:
                break;
            default: {
                // One crow in the middle of the building and some more on random tiles of it
                int const halfSize = this->buildings[buildingID].widthOrHeight / 2;
                int const microX = (this->buildings[buildingID].x + halfSize) * 8;
                int const microY = (this->buildings[buildingID].y + halfSize) * 8;
                DAT_EntityState.spawnProjectileEntity(0, 0, 0, microX, microY,
                    DAT_TileMapState.DefaultHeightLayer[this->buildings[buildingID].currentTilePositionAdjusted],
                    microX + 1, microY + 1,
                    DAT_TileMapState.DefaultHeightLayer[this->buildings[buildingID].currentTilePositionAdjusted],
                    OpenSHC::Map::Entities::ET_SMOKE_PUFF, 0);

                int t = 0;
                do {
                    DAT_TileMapState.getBuildingSizeIndexMappingData(t, this->buildings[buildingID].widthOrHeight);
                    int const tile = DAT_ViewportRenderState
                                         .translationMatrix[this->buildings[buildingID].y + DAT_TileMapState.buildingY]
                                         .addXgetTile
                        + this->buildings[buildingID].x + DAT_TileMapState.buildingX;
                    if (DAT_TileMapState.RandomLayer[tile] % 5 == 0) {
                        DAT_EntityState.spawnProjectileEntity(0, 0, 0,
                            (this->buildings[buildingID].x + DAT_TileMapState.buildingX) * 8,
                            (this->buildings[buildingID].y + DAT_TileMapState.buildingY) * 8,
                            DAT_TileMapState
                                .DefaultHeightLayer[this->buildings[buildingID].currentTilePositionAdjusted],
                            (this->buildings[buildingID].x + DAT_TileMapState.buildingX) * 8 + 1,
                            (this->buildings[buildingID].y + DAT_TileMapState.buildingY) * 8 + 1,
                            DAT_TileMapState
                                .DefaultHeightLayer[this->buildings[buildingID].currentTilePositionAdjusted],
                            OpenSHC::Map::Entities::ET_SMOKE_PUFF, -((DAT_TileMapState.RandomLayer[tile] >> 4) % 20));
                    }
                    ++t;
                } while (t < DAT_TileMapState.constructionTileCount);
                break;
            }
            }
        }

    }
}
}

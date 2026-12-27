#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

#include <stdlib.h>

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040EA10
        // FUNCTION: STRONGHOLDCRUSADER 0x0040EA00
        BOOLEnum BuildingsState::setNewOnFarmDestination(int buildingID)
        {
            uint const entryX = this->buildings[buildingID].buildingEntryX;
            uint const entryY = this->buildings[buildingID].buildingEntryY;
            bool const onMap
                = entryX <= 399 && entryY <= 399 && DAT_ViewportRenderState.validTiles[entryY * 400 + entryX] != 0;
            if (!onMap) {
                return FALSE;
            }
            int const entryArea
                = (short)DAT_TileMapState
                      .PathConnectionLayer[DAT_ViewportRenderState.translationMatrix[entryY].addXgetTile + entryX];
            // The header has no field for the short at 0x26e.
            int direction = this->buildings[buildingID].hopFarmLayoutCode == 81 ? 4 : 2;
            for (int i = 0; i < 24; ++i) {
                int const tile = this->buildings[buildingID].tileRefs[i];
                int const row = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                int const damage = (char)DAT_TileMapState.DamageLayer[tile];
                DAT_BuildingsState.farmerDestinationTile = tile;
                int const height = DAT_TileMapState.getTotalHeightAtTile(tile);
                if (this->buildings[buildingID].farmerNextState == 5) {
                    if (damage < 14 || damage > 27) {
                        continue;
                    }
                    for (int k = 0; k < 4; ++k) {
                        int const target = DAT_TileMapState.directionTranslationMatrix[row][direction] + tile;
                        DAT_BuildingsState.hopFarmerDestinationOffsetX
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.xOffset;
                        DAT_BuildingsState.hopFarmerDestinationOffsetY
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.yOffset;
                        if (DAT_TileMapState.PathConnectionLayer[target] == entryArea
                            && abs(DAT_TileMapState.getTotalHeightAtTile(target) - height) < 16) {
                            return TRUE;
                        }
                        direction += 2;
                        if (direction >= 8) {
                            direction = 0;
                        }
                    }
                } else if (this->buildings[buildingID].farmerNextState == 3) {
                    if (damage < 0 || damage > 1) {
                        continue;
                    }
                    for (int k = 0; k < 4; ++k) {
                        int const target = DAT_TileMapState.directionTranslationMatrix[row][direction] + tile;
                        DAT_BuildingsState.hopFarmerDestinationOffsetX
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.xOffset;
                        DAT_BuildingsState.hopFarmerDestinationOffsetY
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.yOffset;
                        if (DAT_TileMapState.PathConnectionLayer[target] == entryArea
                            && abs(DAT_TileMapState.getTotalHeightAtTile(target) - height) < 16) {
                            return TRUE;
                        }
                        direction += 2;
                        if (direction >= 8) {
                            direction = 0;
                        }
                    }
                } else {
                    return FALSE;
                }
            }
            return FALSE;
        }

    }
}
}

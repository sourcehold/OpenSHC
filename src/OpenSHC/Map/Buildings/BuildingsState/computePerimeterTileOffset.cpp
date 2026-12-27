#include "../BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040BC50
        // FUNCTION: STRONGHOLDCRUSADER 0x0040BC40
        void BuildingsState::computePerimeterTileOffset(int buildingSize, int nudge, int try_, int offset)
        {
            switch (buildingSize) {
            case 1:
                this->DAT_TempXOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize1[try_].x;
                this->DAT_TempYOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize1[try_].y;
                break;
            case 2:
                this->DAT_TempXOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize2[try_].x;
                this->DAT_TempYOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize2[try_].y;
                break;
            case 3:
                this->DAT_TempXOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize3[try_].x;
                this->DAT_TempYOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize3[try_].y;
                break;
            case 4:
                this->DAT_TempXOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize4[try_].x;
                this->DAT_TempYOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize4[try_].y;
                break;
            case 5:
                this->DAT_TempXOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize5[try_].x;
                this->DAT_TempYOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize5[try_].y;
                break;
            case 6:
                this->DAT_TempXOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize6[try_].x;
                this->DAT_TempYOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize6[try_].y;
                break;
            case 7:
                this->DAT_TempXOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize7[try_].x;
                this->DAT_TempYOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize7[try_].y;
                break;
            case 8:
                this->DAT_TempXOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize8[try_].x;
                this->DAT_TempYOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize8[try_].y;
                break;
            case 9:
                this->DAT_TempXOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize9[try_].x;
                this->DAT_TempYOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize9[try_].y;
                break;
            case 10:
                this->DAT_TempXOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize10[try_].x;
                this->DAT_TempYOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize10[try_].y;
                break;
            case 11:
                this->DAT_TempXOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize11[try_].x;
                this->DAT_TempYOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize11[try_].y;
                break;
            case 12:
                this->DAT_TempXOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize12[try_].x;
                this->DAT_TempYOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize12[try_].y;
                break;
            case 13:
                this->DAT_TempXOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize13[try_].x;
                this->DAT_TempYOffset = DAT_BuildingDefinedData.SurroundingTileOffsetsSize13[try_].y;
                break;
            }
            switch (try_ / buildingSize * 2) {
            case 0:
                this->DAT_TempYOffset -= offset;
                break;
            case 4:
                this->DAT_TempYOffset += offset;
                break;
            case 2:
                this->DAT_TempXOffset += offset;
                break;
            case 6:
                this->DAT_TempXOffset -= offset;
                break;
            }
            if (this->DAT_TempXOffset < buildingSize && this->DAT_TempYOffset < buildingSize) {
                if (this->DAT_TempXOffset <= -1) {
                    this->DAT_TempXOffset = this->DAT_TempXOffset - nudge + 1;
                } else if (this->DAT_TempYOffset <= -1) {
                    this->DAT_TempYOffset = this->DAT_TempYOffset - nudge + 1;
                }
            }
        }

    }
}
}

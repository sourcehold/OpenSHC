#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADER 0x004FA760
    void TileMapState::demolishBuildingsInKeepsConstructionFootprint(
        int param_1, int x, int y, BuildingType buildingType, int sizeIndex, int param_6, int param_7)
    {
        int keepX = x;
        int keepY = y;
        int index = 0;
        do {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(index, sizeIndex);
            int tileUnk = DAT_ViewportRenderState::instance.translationMatrix[this->buildingY + y].addXgetTile
                + this->buildingX + x;
            if (this->BuildingLayer[tileUnk] != 0) {
                this->showNoRubbleWhenDestroyingBuilding = 1;
                MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::destroyBuilding,
                    DAT_BuildingsState::ptr)(this->BuildingLayer[tileUnk]);
            }
            index++;
        } while (index < this->constructionTileCount);

        /* the keep drags three towers and two outbuildings with it, laid out per keep variant */
        int variant = (short)buildingType - 0x28;
        {
            int tileUnk = DAT_ViewportRenderState::instance
                              .translationMatrix[DAT_TerrainDefinedData::instance.keepDoorOffsets[variant][0][0].y + y]
                              .addXgetTile
                + DAT_TerrainDefinedData::instance.keepDoorOffsets[variant][0][0].x + x;
            if (this->BuildingLayer[tileUnk] != 0) {
                this->showNoRubbleWhenDestroyingBuilding = 1;
                MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::destroyBuilding,
                    DAT_BuildingsState::ptr)(this->BuildingLayer[tileUnk]);
            }
        }

        {
            int tileUnk = DAT_ViewportRenderState::instance
                              .translationMatrix[DAT_TerrainDefinedData::instance.keepDoorOffsets[variant][0][1].y + y]
                              .addXgetTile
                + DAT_TerrainDefinedData::instance.keepDoorOffsets[variant][0][1].x + x;
            if (this->BuildingLayer[tileUnk] != 0) {
                this->showNoRubbleWhenDestroyingBuilding = 1;
                MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::destroyBuilding,
                    DAT_BuildingsState::ptr)(this->BuildingLayer[tileUnk]);
            }
        }

        {
            int tileUnk = DAT_ViewportRenderState::instance
                              .translationMatrix[DAT_TerrainDefinedData::instance.keepDoorOffsets[variant][0][2].y + y]
                              .addXgetTile
                + DAT_TerrainDefinedData::instance.keepDoorOffsets[variant][0][2].x + x;
            if (this->BuildingLayer[tileUnk] != 0) {
                this->showNoRubbleWhenDestroyingBuilding = 1;
                MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::destroyBuilding,
                    DAT_BuildingsState::ptr)(this->BuildingLayer[tileUnk]);
            }
        }

        x = x + DAT_TerrainDefinedData::instance.keepOutbuildingOffsets_0x384[variant][0].xOffset;
        y = y + DAT_TerrainDefinedData::instance.keepOutbuildingOffsets_0x384[variant][0].yOffset;
        index = 0;
        do {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(index, 7);
            int tileUnk = DAT_ViewportRenderState::instance.translationMatrix[this->buildingY + y].addXgetTile
                + this->buildingX + x;
            if (this->BuildingLayer[tileUnk] != 0) {
                this->showNoRubbleWhenDestroyingBuilding = 1;
                MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::destroyBuilding,
                    DAT_BuildingsState::ptr)(this->BuildingLayer[tileUnk]);
            }
            index++;
        } while (index < this->constructionTileCount);

        x = keepX + DAT_TerrainDefinedData::instance.keepOutbuildingOffsets_0x3e4[variant][0].xOffset;
        y = keepY + DAT_TerrainDefinedData::instance.keepOutbuildingOffsets_0x3e4[variant][0].yOffset;
        index = 0;
        do {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(index, 5);
            int tileUnk = DAT_ViewportRenderState::instance.translationMatrix[this->buildingY + y].addXgetTile
                + this->buildingX + x;
            if (this->BuildingLayer[tileUnk] != 0) {
                this->showNoRubbleWhenDestroyingBuilding = 1;
                MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::destroyBuilding,
                    DAT_BuildingsState::ptr)(this->BuildingLayer[tileUnk]);
            }
            index++;
        } while (index < this->constructionTileCount);

        for (int buildingID = 1; buildingID < 2000; buildingID++) {
            if (DAT_BuildingsState::instance.buildings[buildingID].logicalState
                == OpenSHC::Map::Buildings::BLS_REMOVE) {
                MACRO_CALL_MEMBER(
                    OpenSHC::Map::Buildings::BuildingsState_Func::deleteBuilding, DAT_BuildingsState::ptr)(buildingID);
            }
        }
    }

}
}

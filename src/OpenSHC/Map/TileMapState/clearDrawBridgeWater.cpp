#include "../TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_MOAT;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00508BF0
    // FUNCTION: STRONGHOLDCRUSADER 0x00508870
    void TileMapState::clearDrawBridgeWater(int x, int y)
    {
        int buildingSizeTileIndex = 0;

        do {
            this->getBuildingSizeIndexMappingData(buildingSizeTileIndex, 5);
            int targetedTile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            this->LogicLayer[targetedTile] &= ~L_MOAT;
            this->HeightLayer[targetedTile] = 8;
            uint moatID = this->returnOwnedMoatAtTile(targetedTile);
            if (moatID != 0) {
                this->clearMoatData(moatID);
                this->LogicLayer[targetedTile] &= ~L_MOAT;
                this->BuildingWasLayer[targetedTile] = 0;
            }
            this->BuildingLayer[targetedTile] = 0;
            buildingSizeTileIndex++;
            this->BuildingWasLayer[targetedTile] = 0;
            this->ChangedLayer[targetedTile] = 2;
        } while (buildingSizeTileIndex < this->constructionTileCount);
    }

}
}

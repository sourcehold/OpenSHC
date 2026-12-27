#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_STOCKPILE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
    using OpenSHC::Map::LogicHelpers::MD_RUBBLE_INNER;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FB2F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004FAF70
    void TileMapState::clearStockpileFootprintTiles(int x, int y)
    {
        for (int i = 0; i < countof(DAT_TerrainDefinedData.StockpilePathableOffsets); ++i) {
            int const tile
                = DAT_ViewportRenderState.translationMatrix[y + DAT_TerrainDefinedData.StockpilePathableOffsets[i].y]
                      .addXgetTile
                + x + DAT_TerrainDefinedData.StockpilePathableOffsets[i].x;
            this->LogicLayer[tile] &= ~(L_STOCKPILE | L_WALL_OR_GATEHOUSE);
            this->HeightLayer[tile] = this->DefaultHeightLayer[tile];
            if (DAT_BuildingsState.buildings[this->AlphaGFXLayer[tile]].noRubble == 0) {
                this->BuildingWasLayer[tile] = 0;
            } else {
                this->MiscDisplayLayer[tile] |= MD_RUBBLE_INNER;
            }
            this->AlphaGFXLayer[tile] = 0;
        }
    }

} // namespace Map
} // namespace OpenSHC

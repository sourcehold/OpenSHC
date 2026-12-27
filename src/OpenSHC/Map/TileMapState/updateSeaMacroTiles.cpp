#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/MacroLayerTile.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_SEA;
    using OpenSHC::Map::LogicHelpers::MLT_MACRO_4X4;
    using OpenSHC::Map::LogicHelpers::MLT_MACRO_CANDIDATE;
    using OpenSHC::Map::LogicHelpers::MLT_PART_STEP;
    using OpenSHC::Map::LogicHelpers::MLT_PLAIN;
    using OpenSHC::Map::LogicHelpers::MLT_VARIANT_STEP;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FF400
    // FUNCTION: STRONGHOLDCRUSADER 0x004FF080
    void TileMapState::updateSeaMacroTiles()
    {
        int block;
        int sub;
        int startRow = DAT_PathFindingState.dirtyMinY % MC_MAP_SECTOR_SIZE;
        for (block = this->dirtySectionMinRow; block <= this->dirtySectionMaxRow; block++) {
            for (sub = this->dirtySectionMinColumn; sub <= this->dirtySectionMaxColumn; sub++) {
                if (DAT_TileMapState.mapping40x40[block][sub] == 0) {
                    continue;
                }
                int row = startRow;
                startRow = 0;
                for (; row < MC_MAP_SECTOR_SIZE; row++) {
                    this->scanTileY = block * MC_MAP_SECTOR_SIZE + row;
                    this->scanTileX = sub * MC_MAP_SECTOR_SIZE;
                    for (int column = 0; column < MC_MAP_SECTOR_SIZE; column++, this->scanTileX++) {
                        uint const x = this->scanTileX;
                        uint const y = this->scanTileY;
                        if (!DAT_ViewportRenderState.xyAreValid(x, y)) {
                            continue;
                        }
                        this->scanTile
                            = DAT_ViewportRenderState.translationMatrix[this->scanTileY].addXgetTile + this->scanTileX;
                        if (this->ChangedLayer[this->scanTile] != 0
                            && (this->LogicLayer[this->scanTile] & L_SEA) != 0) {
                            this->MacroLayer[this->scanTile] = MLT_MACRO_CANDIDATE;
                        }
                    }
                }
            }
        }

        startRow = DAT_PathFindingState.dirtyMinY % MC_MAP_SECTOR_SIZE;
        for (block = this->dirtySectionMinRow; block <= this->dirtySectionMaxRow; block++) {
            for (sub = this->dirtySectionMinColumn; sub <= this->dirtySectionMaxColumn; sub++) {
                if (DAT_TileMapState.mapping40x40[block][sub] == 0) {
                    continue;
                }
                int row = startRow;
                startRow = 0;
                for (; row < MC_MAP_SECTOR_SIZE; row++) {
                    this->scanTileY = block * MC_MAP_SECTOR_SIZE + row;
                    this->scanTileX = sub * MC_MAP_SECTOR_SIZE;
                    for (int column = 0; column < MC_MAP_SECTOR_SIZE; column++, this->scanTileX++) {
                        uint const x = this->scanTileX;
                        uint const y = this->scanTileY;
                        if (!DAT_ViewportRenderState.xyAreValid(x, y)) {
                            continue;
                        }
                        this->scanTile
                            = DAT_ViewportRenderState.translationMatrix[this->scanTileY].addXgetTile + this->scanTileX;
                        if (this->MacroLayer[this->scanTile] != MLT_MACRO_CANDIDATE
                            || (this->LogicLayer[this->scanTile] & L_SEA) == 0) {
                            continue;
                        }
                        int const corner
                            = this->scanTile - DAT_ViewportRenderState.translationMatrix[this->scanTileY].addXgetTile;
                        int const random = this->RandomLayer[this->scanTile] & 0xf;
                        int i;
                        for (i = 0; i < countof(DAT_TerrainDefinedData.MacroLayerScanOffsets4x4); i++) {
                            int const scanTile
                                = DAT_ViewportRenderState
                                      .translationMatrix[DAT_TerrainDefinedData.MacroLayerScanOffsets4x4[i].y
                                          + this->scanTileY]
                                      .addXgetTile
                                + DAT_TerrainDefinedData.MacroLayerScanOffsets4x4[i].x + corner;
                            if (this->MacroLayer[scanTile] != MLT_MACRO_CANDIDATE) {
                                break;
                            }
                        }
                        if (i < countof(DAT_TerrainDefinedData.MacroLayerScanOffsets4x4)) {
                            continue;
                        }
                        for (i = 0; i < countof(DAT_TerrainDefinedData.MacroLayerScanOffsets4x4); i++) {
                            int const scanTile
                                = DAT_ViewportRenderState
                                      .translationMatrix[DAT_TerrainDefinedData.MacroLayerScanOffsets4x4[i].y
                                          + this->scanTileY]
                                      .addXgetTile
                                + DAT_TerrainDefinedData.MacroLayerScanOffsets4x4[i].x + corner;
                            this->MacroLayer[scanTile] = random * MLT_VARIANT_STEP;
                            this->MacroLayer[scanTile] += i * MLT_PART_STEP + MLT_MACRO_4X4;
                        }
                    }
                }
            }
        }

        startRow = DAT_PathFindingState.dirtyMinY % MC_MAP_SECTOR_SIZE;
        for (block = this->dirtySectionMinRow; block <= this->dirtySectionMaxRow; block++) {
            for (sub = this->dirtySectionMinColumn; sub <= this->dirtySectionMaxColumn; sub++) {
                if (DAT_TileMapState.mapping40x40[block][sub] == 0) {
                    continue;
                }
                int row = startRow;
                startRow = 0;
                for (; row < MC_MAP_SECTOR_SIZE; row++) {
                    this->scanTileY = block * MC_MAP_SECTOR_SIZE + row;
                    this->scanTileX = sub * MC_MAP_SECTOR_SIZE;
                    for (int column = 0; column < MC_MAP_SECTOR_SIZE; column++, this->scanTileX++) {
                        uint const x = this->scanTileX;
                        uint const y = this->scanTileY;
                        if (!DAT_ViewportRenderState.xyAreValid(x, y)) {
                            continue;
                        }
                        this->scanTile
                            = DAT_ViewportRenderState.translationMatrix[this->scanTileY].addXgetTile + this->scanTileX;
                        if (this->MacroLayer[this->scanTile] == MLT_MACRO_CANDIDATE) {
                            this->MacroLayer[this->scanTile] = MLT_PLAIN;
                        }
                    }
                }
            }
        }
    }

}
}

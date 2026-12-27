#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Map/Enums/NeighbourMask.hpp"
#include "OpenSHC/Map/LogicHelpers/MacroLayerTile.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/TileMapState/NeighbourFlagsGlobalAsm.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::NM_ALL;
    using OpenSHC::Map::LogicHelpers::L2_BEACH;
    using OpenSHC::Map::LogicHelpers::L2_EARTH_AND_STONES;
    using OpenSHC::Map::LogicHelpers::L2_OASIS_GRASS;
    using OpenSHC::Map::LogicHelpers::L2_PLATEAU_HIGH;
    using OpenSHC::Map::LogicHelpers::L2_PLATEAU_MEDIUM;
    using OpenSHC::Map::LogicHelpers::L2_SCRUB;
    using OpenSHC::Map::LogicHelpers::L2_STONES_OR_DUNES;
    using OpenSHC::Map::LogicHelpers::L2_THICK_SCRUB;
    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
    using OpenSHC::Map::LogicHelpers::L_DEFAULT_EARTH_OR_TEXTURE;
    using OpenSHC::Map::LogicHelpers::L_MARSH;
    using OpenSHC::Map::LogicHelpers::L_OIL;
    using OpenSHC::Map::LogicHelpers::L_SEA;
    using OpenSHC::Map::LogicHelpers::MLT_EDGE;
    using OpenSHC::Map::LogicHelpers::MLT_MACRO_2X2;
    using OpenSHC::Map::LogicHelpers::MLT_MACRO_3X3;
    using OpenSHC::Map::LogicHelpers::MLT_MACRO_4X4;
    using OpenSHC::Map::LogicHelpers::MLT_MACRO_CANDIDATE;
    using OpenSHC::Map::LogicHelpers::MLT_PART_STEP;
    using OpenSHC::Map::LogicHelpers::MLT_PLAIN;
    using OpenSHC::Map::LogicHelpers::MLT_VARIANT_STEP;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FDE80
    // FUNCTION: STRONGHOLDCRUSADER 0x004FDB00
    void TileMapState::updateTerrainMacroTiles(uint logic1, uint logic2, int clearMacroFirst)
    {
        // declared ahead of their first assignment: folding them in changes the code (each one measured)
        int oldMacro;
        int rotation;
        int sectorColumn;
        int tileRow;
        int offsetTile;
        int sectorRow;
        int scanIndex;
        int savedBitFlag;
        int tileX;
        int offsetX;
        int randomVal;
        int tableY;
        int tileColumn;

        rotation = DAT_PathFindingState.dirtyMinY % MC_MAP_SECTOR_SIZE;
        for (sectorRow = this->dirtySectionMinRow; sectorRow <= this->dirtySectionMaxRow; sectorRow++) {
            for (sectorColumn = this->dirtySectionMinColumn; sectorColumn <= this->dirtySectionMaxColumn;
                sectorColumn++) {
                if (DAT_TileMapState.mapping40x40[sectorRow][sectorColumn] != 0) {
                    tileRow = rotation;
                    rotation = 0;
                    for (; tileRow < MC_MAP_SECTOR_SIZE; tileRow++) {
                        for (tileColumn = 0, this->scanTileY = sectorRow * MC_MAP_SECTOR_SIZE + tileRow,
                            this->scanTileX = sectorColumn * MC_MAP_SECTOR_SIZE;
                            tileColumn < MC_MAP_SECTOR_SIZE; tileColumn++, this->scanTileX++) {
                            if (DAT_ViewportRenderState.xyAreValid(this->scanTileX, this->scanTileY) == FALSE) {
                                continue;
                            }
                            this->scanTile
                                = DAT_ViewportRenderState.translateXYToTile(this->scanTileX, this->scanTileY);
                            if (this->ChangedLayer[this->scanTile] == 0) {
                                continue;
                            }
                            oldMacro = this->MacroLayer[this->scanTile];
                            if (clearMacroFirst != 0) {
                                this->MacroLayer[this->scanTile] = 0;
                            }
                            if ((this->LogicLayer[this->scanTile] & logic1) != 0) {
                            } else if ((this->Logic2Layer[this->scanTile] & logic2) != 0) {
                            } else {
                                continue;
                            }
                            if ((this->LogicLayer[this->scanTile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                                this->bitFlag = 0;
                            } else if (logic1 == L_DEFAULT_EARTH_OR_TEXTURE) {
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(1, L_DEFAULT_EARTH_OR_TEXTURE)
                            } else if (logic1 == L_MARSH) {
                                if ((this->LogicLayer[this->scanTile] & L_OIL) != 0) {
                                    continue;
                                }
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(2, L_MARSH)
                            } else if (logic2 == L2_EARTH_AND_STONES) {
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_TERRAIN_8(3, L2_EARTH_AND_STONES)
                            } else if (logic2 == L2_OASIS_GRASS) {
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_TERRAIN_8(4, L2_OASIS_GRASS)
                            } else if (logic2 == L2_SCRUB) {
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_TERRAIN_8(5, L2_SCRUB)
                            } else if (logic2 == L2_THICK_SCRUB) {
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_TERRAIN_8(6, L2_THICK_SCRUB)
                            } else if (logic2 == L2_STONES_OR_DUNES) {
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_TERRAIN_8(7, L2_STONES_OR_DUNES)
                            } else if (logic2 == L2_BEACH) {
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_TERRAIN_8(8, L2_BEACH)
                                savedBitFlag = this->bitFlag;
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(9, L_SEA)
                                this->bitFlag |= savedBitFlag;
                            } else if (logic2 == L2_PLATEAU_MEDIUM) {
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_TERRAIN_8(10, L2_PLATEAU_MEDIUM)
                            } else if (logic2 == L2_PLATEAU_HIGH) {
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_TERRAIN_8(11, L2_PLATEAU_HIGH)
                            } else {
                                this->bitFlag = 0;
                            }
                            if (this->bitFlag != NM_ALL) {
                                this->MacroLayer[this->scanTile] = MLT_EDGE;
                            } else if ((this->RandomLayer[this->scanTile] & 0xf) == 0) {
                                this->MacroLayer[this->scanTile] = MLT_PLAIN;
                            } else {
                                this->MacroLayer[this->scanTile] = MLT_MACRO_CANDIDATE;
                            }
                            if (oldMacro != this->MacroLayer[this->scanTile]) {
                                DAT_PathFindingState.updateWalkAndPathLayer(1, this->scanTileX, this->scanTileY);
                            }
                        }
                    }
                }
            }
        }
        rotation = DAT_PathFindingState.dirtyMinY % MC_MAP_SECTOR_SIZE;
        for (sectorRow = this->dirtySectionMinRow; sectorRow <= this->dirtySectionMaxRow; sectorRow++) {
            for (sectorColumn = this->dirtySectionMinColumn; sectorColumn <= this->dirtySectionMaxColumn;
                sectorColumn++) {
                if (DAT_TileMapState.mapping40x40[sectorRow][sectorColumn] != 0) {
                    tileRow = rotation;
                    rotation = 0;
                    for (; tileRow < MC_MAP_SECTOR_SIZE; tileRow++) {
                        for (tileColumn = 0, this->scanTileY = sectorRow * MC_MAP_SECTOR_SIZE + tileRow,
                            this->scanTileX = sectorColumn * MC_MAP_SECTOR_SIZE;
                            tileColumn < MC_MAP_SECTOR_SIZE; tileColumn++, this->scanTileX++) {
                            if (DAT_ViewportRenderState.xyAreValid(this->scanTileX, this->scanTileY) == FALSE) {
                                continue;
                            }
                            this->scanTile
                                = DAT_ViewportRenderState.translateXYToTile(this->scanTileX, this->scanTileY);
                            if (this->MacroLayer[this->scanTile] != MLT_MACRO_CANDIDATE) {
                                continue;
                            }
                            tileX = DAT_ViewportRenderState.computeTileXOffset(this->scanTile, this->scanTileY);
                            randomVal = this->RandomLayer[this->scanTile] & 0xf;
                            for (scanIndex = 0; scanIndex < countof(DAT_TerrainDefinedData.MacroLayerScanOffsets4x4);
                                scanIndex++) {
                                offsetX = DAT_TerrainDefinedData.MacroLayerScanOffsets4x4[scanIndex].x;
                                tableY = DAT_TerrainDefinedData.MacroLayerScanOffsets4x4[scanIndex].y;
                                offsetTile = DAT_ViewportRenderState.translateXYToTile(
                                    tileX + offsetX, this->scanTileY + tableY);
                                if (this->MacroLayer[offsetTile] != MLT_MACRO_CANDIDATE) {
                                    break;
                                }
                            }
                            if (scanIndex < countof(DAT_TerrainDefinedData.MacroLayerScanOffsets4x4)) {
                                continue;
                            }
                            for (scanIndex = 0; scanIndex < countof(DAT_TerrainDefinedData.MacroLayerScanOffsets4x4);
                                scanIndex++) {
                                offsetX = DAT_TerrainDefinedData.MacroLayerScanOffsets4x4[scanIndex].x;
                                tableY = DAT_TerrainDefinedData.MacroLayerScanOffsets4x4[scanIndex].y;
                                offsetTile = DAT_ViewportRenderState.translateXYToTile(
                                    tileX + offsetX, this->scanTileY + tableY);
                                this->MacroLayer[offsetTile] = MLT_MACRO_4X4;
                                this->MacroLayer[offsetTile] += scanIndex * MLT_PART_STEP;
                                this->MacroLayer[offsetTile] += randomVal * MLT_VARIANT_STEP;
                            }
                        }
                    }
                }
            }
        }
        rotation = DAT_PathFindingState.dirtyMinY % MC_MAP_SECTOR_SIZE;
        for (sectorRow = this->dirtySectionMinRow; sectorRow <= this->dirtySectionMaxRow; sectorRow++) {
            for (sectorColumn = this->dirtySectionMinColumn; sectorColumn <= this->dirtySectionMaxColumn;
                sectorColumn++) {
                if (DAT_TileMapState.mapping40x40[sectorRow][sectorColumn] != 0) {
                    tileRow = rotation;
                    rotation = 0;
                    for (; tileRow < MC_MAP_SECTOR_SIZE; tileRow++) {
                        for (tileColumn = 0, this->scanTileY = sectorRow * MC_MAP_SECTOR_SIZE + tileRow,
                            this->scanTileX = sectorColumn * MC_MAP_SECTOR_SIZE;
                            tileColumn < MC_MAP_SECTOR_SIZE; tileColumn++, this->scanTileX++) {
                            if (DAT_ViewportRenderState.xyAreValid(this->scanTileX, this->scanTileY) == FALSE) {
                                continue;
                            }
                            this->scanTile
                                = DAT_ViewportRenderState.translateXYToTile(this->scanTileX, this->scanTileY);
                            if (this->MacroLayer[this->scanTile] != MLT_MACRO_CANDIDATE) {
                                continue;
                            }
                            tileX = DAT_ViewportRenderState.computeTileXOffset(this->scanTile, this->scanTileY);
                            randomVal = this->RandomLayer[this->scanTile] & 0xf;
                            for (scanIndex = 0; scanIndex < countof(DAT_TerrainDefinedData.MacroLayerScanOffsets3x3);
                                scanIndex++) {
                                offsetX = DAT_TerrainDefinedData.MacroLayerScanOffsets3x3[scanIndex].x;
                                tableY = DAT_TerrainDefinedData.MacroLayerScanOffsets3x3[scanIndex].y;
                                offsetTile = DAT_ViewportRenderState.translateXYToTile(
                                    tileX + offsetX, this->scanTileY + tableY);
                                if (this->MacroLayer[offsetTile] != MLT_MACRO_CANDIDATE) {
                                    break;
                                }
                            }
                            if (scanIndex < countof(DAT_TerrainDefinedData.MacroLayerScanOffsets3x3)) {
                                continue;
                            }
                            for (scanIndex = 0; scanIndex < countof(DAT_TerrainDefinedData.MacroLayerScanOffsets3x3);
                                scanIndex++) {
                                offsetX = DAT_TerrainDefinedData.MacroLayerScanOffsets3x3[scanIndex].x;
                                tableY = DAT_TerrainDefinedData.MacroLayerScanOffsets3x3[scanIndex].y;
                                offsetTile = DAT_ViewportRenderState.translateXYToTile(
                                    tileX + offsetX, this->scanTileY + tableY);
                                this->MacroLayer[offsetTile] = MLT_MACRO_3X3;
                                this->MacroLayer[offsetTile] += scanIndex * MLT_PART_STEP;
                                this->MacroLayer[offsetTile] += randomVal * MLT_VARIANT_STEP;
                            }
                        }
                    }
                }
            }
        }
        rotation = DAT_PathFindingState.dirtyMinY % MC_MAP_SECTOR_SIZE;
        for (sectorRow = this->dirtySectionMinRow; sectorRow <= this->dirtySectionMaxRow; sectorRow++) {
            for (sectorColumn = this->dirtySectionMinColumn; sectorColumn <= this->dirtySectionMaxColumn;
                sectorColumn++) {
                if (DAT_TileMapState.mapping40x40[sectorRow][sectorColumn] != 0) {
                    tileRow = rotation;
                    rotation = 0;
                    for (; tileRow < MC_MAP_SECTOR_SIZE; tileRow++) {
                        for (tileColumn = 0, this->scanTileY = sectorRow * MC_MAP_SECTOR_SIZE + tileRow,
                            this->scanTileX = sectorColumn * MC_MAP_SECTOR_SIZE;
                            tileColumn < MC_MAP_SECTOR_SIZE; tileColumn++, this->scanTileX++) {
                            if (DAT_ViewportRenderState.xyAreValid(this->scanTileX, this->scanTileY) == FALSE) {
                                continue;
                            }
                            this->scanTile
                                = DAT_ViewportRenderState.translateXYToTile(this->scanTileX, this->scanTileY);
                            if (this->MacroLayer[this->scanTile] != MLT_MACRO_CANDIDATE) {
                                continue;
                            }
                            tileX = DAT_ViewportRenderState.computeTileXOffset(this->scanTile, this->scanTileY);
                            randomVal = this->RandomLayer[this->scanTile] & 0xf;
                            for (scanIndex = 0; scanIndex < countof(DAT_TerrainDefinedData.MacroLayerScanOffsets2x2);
                                scanIndex++) {
                                offsetX = DAT_TerrainDefinedData.MacroLayerScanOffsets2x2[scanIndex].x;
                                tableY = DAT_TerrainDefinedData.MacroLayerScanOffsets2x2[scanIndex].y;
                                offsetTile = DAT_ViewportRenderState.translateXYToTile(
                                    tileX + offsetX, this->scanTileY + tableY);
                                if (this->MacroLayer[offsetTile] != MLT_MACRO_CANDIDATE) {
                                    break;
                                }
                            }
                            if (scanIndex < countof(DAT_TerrainDefinedData.MacroLayerScanOffsets2x2)) {
                                continue;
                            }
                            for (scanIndex = 0; scanIndex < countof(DAT_TerrainDefinedData.MacroLayerScanOffsets2x2);
                                scanIndex++) {
                                offsetX = DAT_TerrainDefinedData.MacroLayerScanOffsets2x2[scanIndex].x;
                                tableY = DAT_TerrainDefinedData.MacroLayerScanOffsets2x2[scanIndex].y;
                                offsetTile = DAT_ViewportRenderState.translateXYToTile(
                                    tileX + offsetX, this->scanTileY + tableY);
                                this->MacroLayer[offsetTile] = MLT_MACRO_2X2;
                                this->MacroLayer[offsetTile] += scanIndex * MLT_PART_STEP;
                                this->MacroLayer[offsetTile] += randomVal * MLT_VARIANT_STEP;
                            }
                        }
                    }
                }
            }
        }
        rotation = DAT_PathFindingState.dirtyMinY % MC_MAP_SECTOR_SIZE;
        for (sectorRow = this->dirtySectionMinRow; sectorRow <= this->dirtySectionMaxRow; sectorRow++) {
            for (sectorColumn = this->dirtySectionMinColumn; sectorColumn <= this->dirtySectionMaxColumn;
                sectorColumn++) {
                if (DAT_TileMapState.mapping40x40[sectorRow][sectorColumn] != 0) {
                    tileRow = rotation;
                    rotation = 0;
                    for (; tileRow < MC_MAP_SECTOR_SIZE; tileRow++) {
                        for (tileColumn = 0, this->scanTileY = sectorRow * MC_MAP_SECTOR_SIZE + tileRow,
                            this->scanTileX = sectorColumn * MC_MAP_SECTOR_SIZE;
                            tileColumn < MC_MAP_SECTOR_SIZE; tileColumn++, this->scanTileX++) {
                            if (DAT_ViewportRenderState.xyAreValid(this->scanTileX, this->scanTileY) == FALSE) {
                                continue;
                            }
                            this->scanTile
                                = DAT_ViewportRenderState.translateXYToTile(this->scanTileX, this->scanTileY);
                            if (this->MacroLayer[this->scanTile] != MLT_MACRO_CANDIDATE) {
                                continue;
                            }
                            this->MacroLayer[this->scanTile] = MLT_PLAIN;
                        }
                    }
                }
            }
        }
    }

}
}

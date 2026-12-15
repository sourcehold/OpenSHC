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
    using OpenSHC::Map::LogicHelpers::L2_STONES_OR_DRIVEN_SANDUnk;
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

    // FUNCTION: STRONGHOLDCRUSADER 0x004FDB00
    void TileMapState::updateMacroLayerRelated(uint logic1, uint logic2, int clearMacroFirst)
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

        rotation = DAT_PathFindingState::instance.mappingYRelated % MC_MAP_SECTOR_SIZE;
        for (sectorRow = this->someIndex; sectorRow <= this->someLimit; sectorRow++) {
            for (sectorColumn = this->someYLike; sectorColumn <= this->someYLikeLimit; sectorColumn++) {
                if (DAT_TileMapState::instance.mapping40x40[sectorRow][sectorColumn] != 0) {
                    tileRow = rotation;
                    rotation = 0;
                    for (; tileRow < MC_MAP_SECTOR_SIZE; tileRow++) {
                        for (tileColumn = 0, this->DAT_SomeY = sectorRow * MC_MAP_SECTOR_SIZE + tileRow,
                            this->DAT_SomeX = sectorColumn * MC_MAP_SECTOR_SIZE;
                            tileColumn < MC_MAP_SECTOR_SIZE; tileColumn++, this->DAT_SomeX++) {
                            if (MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY)
                                == FALSE) {
                                continue;
                            }
                            this->DAT_SomeTile
                                = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY);
                            if (this->ChangedLayer[this->DAT_SomeTile] == 0) {
                                continue;
                            }
                            oldMacro = this->MacroLayer[this->DAT_SomeTile];
                            if (clearMacroFirst != 0) {
                                this->MacroLayer[this->DAT_SomeTile] = 0;
                            }
                            if ((this->LogicLayer[this->DAT_SomeTile] & logic1) != 0) {
                            } else if ((this->Logic2Layer[this->DAT_SomeTile] & logic2) != 0) {
                            } else {
                                continue;
                            }
                            if ((this->LogicLayer[this->DAT_SomeTile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                                this->bitFlag = 0;
                            } else if (logic1 == L_DEFAULT_EARTH_OR_TEXTURE) {
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_LOGIC_8(1, L_DEFAULT_EARTH_OR_TEXTURE)
                            } else if (logic1 == L_MARSH) {
                                if ((this->LogicLayer[this->DAT_SomeTile] & L_OIL) != 0) {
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
                            } else if (logic2 == L2_STONES_OR_DRIVEN_SANDUnk) {
                                MACRO_NEIGHBOUR_FLAGS_GLOBAL_TERRAIN_8(7, L2_STONES_OR_DRIVEN_SANDUnk)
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
                                this->MacroLayer[this->DAT_SomeTile] = MLT_EDGE;
                            } else if ((this->RandomLayer[this->DAT_SomeTile] & 0xf) == 0) {
                                this->MacroLayer[this->DAT_SomeTile] = MLT_PLAIN;
                            } else {
                                this->MacroLayer[this->DAT_SomeTile] = MLT_MACRO_CANDIDATE;
                            }
                            if (oldMacro != this->MacroLayer[this->DAT_SomeTile]) {
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Map::Navigation::PathFindingState_Func::updateWalkAndPathLayer,
                                    &DAT_PathFindingState::instance)(1, this->DAT_SomeX, this->DAT_SomeY);
                            }
                        }
                    }
                }
            }
        }
        rotation = DAT_PathFindingState::instance.mappingYRelated % MC_MAP_SECTOR_SIZE;
        for (sectorRow = this->someIndex; sectorRow <= this->someLimit; sectorRow++) {
            for (sectorColumn = this->someYLike; sectorColumn <= this->someYLikeLimit; sectorColumn++) {
                if (DAT_TileMapState::instance.mapping40x40[sectorRow][sectorColumn] != 0) {
                    tileRow = rotation;
                    rotation = 0;
                    for (; tileRow < MC_MAP_SECTOR_SIZE; tileRow++) {
                        for (tileColumn = 0, this->DAT_SomeY = sectorRow * MC_MAP_SECTOR_SIZE + tileRow,
                            this->DAT_SomeX = sectorColumn * MC_MAP_SECTOR_SIZE;
                            tileColumn < MC_MAP_SECTOR_SIZE; tileColumn++, this->DAT_SomeX++) {
                            if (MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY)
                                == FALSE) {
                                continue;
                            }
                            this->DAT_SomeTile
                                = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY);
                            if (this->MacroLayer[this->DAT_SomeTile] != MLT_MACRO_CANDIDATE) {
                                continue;
                            }
                            tileX = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::computeTileXOffset,
                                &DAT_ViewportRenderState::instance)(this->DAT_SomeTile, this->DAT_SomeY);
                            randomVal = this->RandomLayer[this->DAT_SomeTile] & 0xf;
                            for (scanIndex = 0;
                                scanIndex < countof(DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4);
                                scanIndex++) {
                                offsetX = DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4[scanIndex].x;
                                tableY = DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4[scanIndex].y;
                                offsetTile
                                    = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                        &DAT_ViewportRenderState::instance)(tileX + offsetX, this->DAT_SomeY + tableY);
                                if (this->MacroLayer[offsetTile] != MLT_MACRO_CANDIDATE) {
                                    break;
                                }
                            }
                            if (scanIndex < countof(DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4)) {
                                continue;
                            }
                            for (scanIndex = 0;
                                scanIndex < countof(DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4);
                                scanIndex++) {
                                offsetX = DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4[scanIndex].x;
                                tableY = DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4[scanIndex].y;
                                offsetTile
                                    = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                        &DAT_ViewportRenderState::instance)(tileX + offsetX, this->DAT_SomeY + tableY);
                                this->MacroLayer[offsetTile] = MLT_MACRO_4X4;
                                this->MacroLayer[offsetTile] += scanIndex * MLT_PART_STEP;
                                this->MacroLayer[offsetTile] += randomVal * MLT_VARIANT_STEP;
                            }
                        }
                    }
                }
            }
        }
        rotation = DAT_PathFindingState::instance.mappingYRelated % MC_MAP_SECTOR_SIZE;
        for (sectorRow = this->someIndex; sectorRow <= this->someLimit; sectorRow++) {
            for (sectorColumn = this->someYLike; sectorColumn <= this->someYLikeLimit; sectorColumn++) {
                if (DAT_TileMapState::instance.mapping40x40[sectorRow][sectorColumn] != 0) {
                    tileRow = rotation;
                    rotation = 0;
                    for (; tileRow < MC_MAP_SECTOR_SIZE; tileRow++) {
                        for (tileColumn = 0, this->DAT_SomeY = sectorRow * MC_MAP_SECTOR_SIZE + tileRow,
                            this->DAT_SomeX = sectorColumn * MC_MAP_SECTOR_SIZE;
                            tileColumn < MC_MAP_SECTOR_SIZE; tileColumn++, this->DAT_SomeX++) {
                            if (MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY)
                                == FALSE) {
                                continue;
                            }
                            this->DAT_SomeTile
                                = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY);
                            if (this->MacroLayer[this->DAT_SomeTile] != MLT_MACRO_CANDIDATE) {
                                continue;
                            }
                            tileX = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::computeTileXOffset,
                                &DAT_ViewportRenderState::instance)(this->DAT_SomeTile, this->DAT_SomeY);
                            randomVal = this->RandomLayer[this->DAT_SomeTile] & 0xf;
                            for (scanIndex = 0;
                                scanIndex < countof(DAT_TerrainDefinedData::instance.MacroLayerScanOffsets3x3);
                                scanIndex++) {
                                offsetX = DAT_TerrainDefinedData::instance.MacroLayerScanOffsets3x3[scanIndex].x;
                                tableY = DAT_TerrainDefinedData::instance.MacroLayerScanOffsets3x3[scanIndex].y;
                                offsetTile
                                    = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                        &DAT_ViewportRenderState::instance)(tileX + offsetX, this->DAT_SomeY + tableY);
                                if (this->MacroLayer[offsetTile] != MLT_MACRO_CANDIDATE) {
                                    break;
                                }
                            }
                            if (scanIndex < countof(DAT_TerrainDefinedData::instance.MacroLayerScanOffsets3x3)) {
                                continue;
                            }
                            for (scanIndex = 0;
                                scanIndex < countof(DAT_TerrainDefinedData::instance.MacroLayerScanOffsets3x3);
                                scanIndex++) {
                                offsetX = DAT_TerrainDefinedData::instance.MacroLayerScanOffsets3x3[scanIndex].x;
                                tableY = DAT_TerrainDefinedData::instance.MacroLayerScanOffsets3x3[scanIndex].y;
                                offsetTile
                                    = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                        &DAT_ViewportRenderState::instance)(tileX + offsetX, this->DAT_SomeY + tableY);
                                this->MacroLayer[offsetTile] = MLT_MACRO_3X3;
                                this->MacroLayer[offsetTile] += scanIndex * MLT_PART_STEP;
                                this->MacroLayer[offsetTile] += randomVal * MLT_VARIANT_STEP;
                            }
                        }
                    }
                }
            }
        }
        rotation = DAT_PathFindingState::instance.mappingYRelated % MC_MAP_SECTOR_SIZE;
        for (sectorRow = this->someIndex; sectorRow <= this->someLimit; sectorRow++) {
            for (sectorColumn = this->someYLike; sectorColumn <= this->someYLikeLimit; sectorColumn++) {
                if (DAT_TileMapState::instance.mapping40x40[sectorRow][sectorColumn] != 0) {
                    tileRow = rotation;
                    rotation = 0;
                    for (; tileRow < MC_MAP_SECTOR_SIZE; tileRow++) {
                        for (tileColumn = 0, this->DAT_SomeY = sectorRow * MC_MAP_SECTOR_SIZE + tileRow,
                            this->DAT_SomeX = sectorColumn * MC_MAP_SECTOR_SIZE;
                            tileColumn < MC_MAP_SECTOR_SIZE; tileColumn++, this->DAT_SomeX++) {
                            if (MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY)
                                == FALSE) {
                                continue;
                            }
                            this->DAT_SomeTile
                                = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY);
                            if (this->MacroLayer[this->DAT_SomeTile] != MLT_MACRO_CANDIDATE) {
                                continue;
                            }
                            tileX = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::computeTileXOffset,
                                &DAT_ViewportRenderState::instance)(this->DAT_SomeTile, this->DAT_SomeY);
                            randomVal = this->RandomLayer[this->DAT_SomeTile] & 0xf;
                            for (scanIndex = 0;
                                scanIndex < countof(DAT_TerrainDefinedData::instance.MacroLayerScanOffsets2x2);
                                scanIndex++) {
                                offsetX = DAT_TerrainDefinedData::instance.MacroLayerScanOffsets2x2[scanIndex].x;
                                tableY = DAT_TerrainDefinedData::instance.MacroLayerScanOffsets2x2[scanIndex].y;
                                offsetTile
                                    = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                        &DAT_ViewportRenderState::instance)(tileX + offsetX, this->DAT_SomeY + tableY);
                                if (this->MacroLayer[offsetTile] != MLT_MACRO_CANDIDATE) {
                                    break;
                                }
                            }
                            if (scanIndex < countof(DAT_TerrainDefinedData::instance.MacroLayerScanOffsets2x2)) {
                                continue;
                            }
                            for (scanIndex = 0;
                                scanIndex < countof(DAT_TerrainDefinedData::instance.MacroLayerScanOffsets2x2);
                                scanIndex++) {
                                offsetX = DAT_TerrainDefinedData::instance.MacroLayerScanOffsets2x2[scanIndex].x;
                                tableY = DAT_TerrainDefinedData::instance.MacroLayerScanOffsets2x2[scanIndex].y;
                                offsetTile
                                    = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                        &DAT_ViewportRenderState::instance)(tileX + offsetX, this->DAT_SomeY + tableY);
                                this->MacroLayer[offsetTile] = MLT_MACRO_2X2;
                                this->MacroLayer[offsetTile] += scanIndex * MLT_PART_STEP;
                                this->MacroLayer[offsetTile] += randomVal * MLT_VARIANT_STEP;
                            }
                        }
                    }
                }
            }
        }
        rotation = DAT_PathFindingState::instance.mappingYRelated % MC_MAP_SECTOR_SIZE;
        for (sectorRow = this->someIndex; sectorRow <= this->someLimit; sectorRow++) {
            for (sectorColumn = this->someYLike; sectorColumn <= this->someYLikeLimit; sectorColumn++) {
                if (DAT_TileMapState::instance.mapping40x40[sectorRow][sectorColumn] != 0) {
                    tileRow = rotation;
                    rotation = 0;
                    for (; tileRow < MC_MAP_SECTOR_SIZE; tileRow++) {
                        for (tileColumn = 0, this->DAT_SomeY = sectorRow * MC_MAP_SECTOR_SIZE + tileRow,
                            this->DAT_SomeX = sectorColumn * MC_MAP_SECTOR_SIZE;
                            tileColumn < MC_MAP_SECTOR_SIZE; tileColumn++, this->DAT_SomeX++) {
                            if (MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY)
                                == FALSE) {
                                continue;
                            }
                            this->DAT_SomeTile
                                = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::translateXYToTile,
                                    &DAT_ViewportRenderState::instance)(this->DAT_SomeX, this->DAT_SomeY);
                            if (this->MacroLayer[this->DAT_SomeTile] != MLT_MACRO_CANDIDATE) {
                                continue;
                            }
                            this->MacroLayer[this->DAT_SomeTile] = MLT_PLAIN;
                        }
                    }
                }
            }
        }
    }

}
}

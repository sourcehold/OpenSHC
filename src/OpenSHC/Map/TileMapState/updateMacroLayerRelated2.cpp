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

    // FUNCTION: STRONGHOLDCRUSADER 0x004FF080
    void TileMapState::updateMacroLayerRelated2()
    {
        int block;
        int sub;
        int startRow = DAT_PathFindingState::instance.mappingYRelated % MC_MAP_SECTOR_SIZE;
        for (block = this->someIndex; block <= this->someLimit; block++) {
            for (sub = this->someYLike; sub <= this->someYLikeLimit; sub++) {
                if (DAT_TileMapState::instance.mapping40x40[block][sub] == 0) {
                    continue;
                }
                int row = startRow;
                startRow = 0;
                for (; row < MC_MAP_SECTOR_SIZE; row++) {
                    this->DAT_SomeY = block * MC_MAP_SECTOR_SIZE + row;
                    this->DAT_SomeX = sub * MC_MAP_SECTOR_SIZE;
                    for (int column = 0; column < MC_MAP_SECTOR_SIZE; column++, this->DAT_SomeX++) {
                        uint const x = this->DAT_SomeX;
                        uint const y = this->DAT_SomeY;
                        if (x > MC_MAP_XY_LIMIT_MIN_1 || y > MC_MAP_XY_LIMIT_MIN_1
                            || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x]
                                == 0) {
                            continue;
                        }
                        this->DAT_SomeTile
                            = DAT_ViewportRenderState::instance.translationMatrix[this->DAT_SomeY].addXgetTile
                            + this->DAT_SomeX;
                        if (this->ChangedLayer[this->DAT_SomeTile] != 0
                            && (this->LogicLayer[this->DAT_SomeTile] & L_SEA) != 0) {
                            this->MacroLayer[this->DAT_SomeTile] = MLT_MACRO_CANDIDATE;
                        }
                    }
                }
            }
        }

        startRow = DAT_PathFindingState::instance.mappingYRelated % MC_MAP_SECTOR_SIZE;
        for (block = this->someIndex; block <= this->someLimit; block++) {
            for (sub = this->someYLike; sub <= this->someYLikeLimit; sub++) {
                if (DAT_TileMapState::instance.mapping40x40[block][sub] == 0) {
                    continue;
                }
                int row = startRow;
                startRow = 0;
                for (; row < MC_MAP_SECTOR_SIZE; row++) {
                    this->DAT_SomeY = block * MC_MAP_SECTOR_SIZE + row;
                    this->DAT_SomeX = sub * MC_MAP_SECTOR_SIZE;
                    for (int column = 0; column < MC_MAP_SECTOR_SIZE; column++, this->DAT_SomeX++) {
                        uint const x = this->DAT_SomeX;
                        uint const y = this->DAT_SomeY;
                        if (x > MC_MAP_XY_LIMIT_MIN_1 || y > MC_MAP_XY_LIMIT_MIN_1
                            || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x]
                                == 0) {
                            continue;
                        }
                        this->DAT_SomeTile
                            = DAT_ViewportRenderState::instance.translationMatrix[this->DAT_SomeY].addXgetTile
                            + this->DAT_SomeX;
                        if (this->MacroLayer[this->DAT_SomeTile] != MLT_MACRO_CANDIDATE
                            || (this->LogicLayer[this->DAT_SomeTile] & L_SEA) == 0) {
                            continue;
                        }
                        int const corner = this->DAT_SomeTile
                            - DAT_ViewportRenderState::instance.translationMatrix[this->DAT_SomeY].addXgetTile;
                        int const random = this->RandomLayer[this->DAT_SomeTile] & 0xf;
                        int i;
                        for (i = 0; i < countof(DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4); i++) {
                            int const scanTile
                                = DAT_ViewportRenderState::instance
                                      .translationMatrix[DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4[i].y
                                          + this->DAT_SomeY]
                                      .addXgetTile
                                + DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4[i].x + corner;
                            if (this->MacroLayer[scanTile] != MLT_MACRO_CANDIDATE) {
                                break;
                            }
                        }
                        if (i < countof(DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4)) {
                            continue;
                        }
                        for (i = 0; i < countof(DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4); i++) {
                            int const scanTile
                                = DAT_ViewportRenderState::instance
                                      .translationMatrix[DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4[i].y
                                          + this->DAT_SomeY]
                                      .addXgetTile
                                + DAT_TerrainDefinedData::instance.MacroLayerScanOffsets4x4[i].x + corner;
                            this->MacroLayer[scanTile] = random * MLT_VARIANT_STEP;
                            this->MacroLayer[scanTile] += i * MLT_PART_STEP + MLT_MACRO_4X4;
                        }
                    }
                }
            }
        }

        startRow = DAT_PathFindingState::instance.mappingYRelated % MC_MAP_SECTOR_SIZE;
        for (block = this->someIndex; block <= this->someLimit; block++) {
            for (sub = this->someYLike; sub <= this->someYLikeLimit; sub++) {
                if (DAT_TileMapState::instance.mapping40x40[block][sub] == 0) {
                    continue;
                }
                int row = startRow;
                startRow = 0;
                for (; row < MC_MAP_SECTOR_SIZE; row++) {
                    this->DAT_SomeY = block * MC_MAP_SECTOR_SIZE + row;
                    this->DAT_SomeX = sub * MC_MAP_SECTOR_SIZE;
                    for (int column = 0; column < MC_MAP_SECTOR_SIZE; column++, this->DAT_SomeX++) {
                        uint const x = this->DAT_SomeX;
                        uint const y = this->DAT_SomeY;
                        if (x > MC_MAP_XY_LIMIT_MIN_1 || y > MC_MAP_XY_LIMIT_MIN_1
                            || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x]
                                == 0) {
                            continue;
                        }
                        this->DAT_SomeTile
                            = DAT_ViewportRenderState::instance.translationMatrix[this->DAT_SomeY].addXgetTile
                            + this->DAT_SomeX;
                        if (this->MacroLayer[this->DAT_SomeTile] == MLT_MACRO_CANDIDATE) {
                            this->MacroLayer[this->DAT_SomeTile] = MLT_PLAIN;
                        }
                    }
                }
            }
        }
    }

}
}

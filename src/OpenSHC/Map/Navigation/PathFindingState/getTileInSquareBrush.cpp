#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        /*
          WARNING: Function: __alloca_probe replaced with injection: alloca_probe
         */
        /*
          WARNING: Enum "MappersEnum": Some values do not have unique names
         */
        /*
          fixme:bug: the index parameter is off by -1 for brush indices larger than 6. Phrased differently,   index 7 is
          faulty   decompilerscript: committed: 2025-01-30 21:57:43.216000
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x0049BE60
        void PathFindingState::getTileInSquareBrush(int brushTileIndex, uint ySpace, uint y)
        {
            // declared ahead of their first assignment: folding them in changes the code (each one measured)
            int _index_3;
            int _tracker_3;
            uint _yArray[1000];
            int _tileArray[1000];
            uint _y;
            int _tile_2;
            int _tracker = 0;
            _tracker_3 = 0;
            _index_3 = 1;
            this->calculations++;
            this->searchGeneration++;
            if (32000 < this->searchGeneration) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    160800, '\0', (void*)((int)(DAT_TileMapState::instance.WalkLayer)));
            }
            this->resultTile = 0;
            this->resultY = 0;
            this->resultX = 0;
            if (ySpace <= 399 && y <= 399
                && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * 400 + ySpace] != '\0') {
                _yArray[0] = y;
                _tileArray[0] = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + ySpace;
                if (brushTileIndex <= 0) {
                    this->resultY = y;
                    this->resultTile = _tileArray[0];
                    return;
                }
                for (; _tracker_3 != _index_3;) {
                    _tile_2 = _tileArray[_tracker_3];
                    if (_tile_2 < 0 || _tile_2 >= 80400) {
                        break;
                    }
                    _y = _yArray[_tracker_3];
                    if ((DAT_TileMapState::instance.LogicLayer[_tile_2]
                            & (LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE))
                        == 0) {
                        for (int _direction = 0; _direction < 8; _direction = _direction + 2) {
                            int _currentTile
                                = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile_2;
                            if (DAT_TileMapState::instance.WalkLayer[_currentTile] != this->searchGeneration) {
                                _tracker++;
                                if (_tracker >= brushTileIndex) {
                                    this->resultY = DAT_TerrainDefinedData::instance
                                                        .clockwiseCardinalTranslationMatrix[_direction]
                                                        .int_.yOffset
                                        + _y;
                                    this->resultTile = _currentTile;
                                    return;
                                }
                                DAT_TileMapState::instance.WalkLayer[_currentTile] = (short)this->searchGeneration;
                                _yArray[_index_3]
                                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                          .int_.yOffset
                                    + _y;
                                _tileArray[_index_3] = _currentTile;
                                _index_3++;
                                if (_index_3 >= 80400) {
                                    _index_3 = 0;
                                }
                            }
                        }
                    }
                    _tracker_3++;
                    if (_tracker_3 >= 80400) {
                        _tracker_3 = 0;
                    }
                }
            }
        }

    }
}
}

#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0051F5C0
        void TroopValueState::scanForSiegeTentPoints()
        {
            DAT_TroopValueState::instance.attackInfo.tentPoints = 0;
            for (int _candidateTile = 0; _candidateTile < 80400; ++_candidateTile) {
                if (DAT_TileMapState::instance.AIInfoLayer[_candidateTile] != 8) {
                    continue;
                }
                // Counts the flat, free and reachable tiles around the candidate: 8 neighbours, 8 each.
                int _flatTileCount = 0;
                if (DAT_TileMapState::instance.UnitLayer[_candidateTile] != 0) {
                    continue;
                }
                int const _y = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[_candidateTile];
                int const _baseHeight = DAT_TileMapState::instance.HeightLayer[_candidateTile];
                for (int _outerDirection = 0; _outerDirection < 8; _outerDirection++) {
                    int const _neighbourTile
                        = DAT_TileMapState::instance.directionTranslationMatrix[_y][_outerDirection] + _candidateTile;
                    int _height = DAT_TileMapState::instance.HeightLayer[_neighbourTile];
                    if (_height > _baseHeight + 6 || _height < _baseHeight - 6
                        || DAT_TileMapState::instance.UnitLayer[_neighbourTile] != 0
                        || (short)DAT_TileMapState::instance.PathConnectionLayer[_neighbourTile]
                            != DAT_TroopValueState::instance.attackInfo.startCon
                        || (DAT_TileMapState::instance.LogicLayer[_neighbourTile] & 0xa0002400U)) {
                        break;
                    }
                    int _inner;
                    uint _logic;
                    for (int _innerDirection = 0; _innerDirection < 8; _innerDirection += 4) {
                        _inner = DAT_TileMapState::instance.directionTranslationMatrix[_y][_innerDirection]
                            + _neighbourTile;
                        _height = DAT_TileMapState::instance.HeightLayer[_inner];
                        if (_height > _baseHeight + 8 || _height < _baseHeight - 8
                            || DAT_TileMapState::instance.UnitLayer[_inner] != 0
                            || (short)DAT_TileMapState::instance.PathConnectionLayer[_inner]
                                != DAT_TroopValueState::instance.attackInfo.startCon
                            || (DAT_TileMapState::instance.LogicLayer[_inner] & 0xa0002400U)) {
                            break;
                        }
                        _inner = DAT_TileMapState::instance.directionTranslationMatrix[_y][_innerDirection + 1]
                            + _neighbourTile;
                        _height = DAT_TileMapState::instance.HeightLayer[_inner];
                        if (_height > _baseHeight + 8 || _height < _baseHeight - 8
                            || DAT_TileMapState::instance.UnitLayer[_inner] != 0
                            || (short)DAT_TileMapState::instance.PathConnectionLayer[_inner]
                                != DAT_TroopValueState::instance.attackInfo.startCon
                            || ((_logic = DAT_TileMapState::instance.LogicLayer[_inner]) & 0x2000)) {
                            _flatTileCount += 1;
                            break;
                        }
                        if (_logic & 0x20000000) {
                            _flatTileCount += 1;
                            break;
                        }
                        if (_logic & 0x80000000) {
                            _flatTileCount += 1;
                            break;
                        }
                        if (_logic & 0x400) {
                            _flatTileCount += 1;
                            break;
                        }
                        _inner = DAT_TileMapState::instance.directionTranslationMatrix[_y][_innerDirection + 2]
                            + _neighbourTile;
                        _height = DAT_TileMapState::instance.HeightLayer[_inner];
                        if (_height > _baseHeight + 8 || _height < _baseHeight - 8
                            || DAT_TileMapState::instance.UnitLayer[_inner] != 0
                            || (short)DAT_TileMapState::instance.PathConnectionLayer[_inner]
                                != DAT_TroopValueState::instance.attackInfo.startCon
                            || ((_logic = DAT_TileMapState::instance.LogicLayer[_inner]) & 0x2000)) {
                            _flatTileCount += 2;
                            break;
                        }
                        if (_logic & 0x20000000) {
                            _flatTileCount += 2;
                            break;
                        }
                        if (_logic & 0x80000000) {
                            _flatTileCount += 2;
                            break;
                        }
                        if (_logic & 0x400) {
                            _flatTileCount += 2;
                            break;
                        }
                        _inner = DAT_TileMapState::instance.directionTranslationMatrix[_y][_innerDirection + 3]
                            + _neighbourTile;
                        _height = DAT_TileMapState::instance.HeightLayer[_inner];
                        if (_height > _baseHeight + 8 || _height < _baseHeight - 8
                            || DAT_TileMapState::instance.UnitLayer[_inner] != 0
                            || (short)DAT_TileMapState::instance.PathConnectionLayer[_inner]
                                != DAT_TroopValueState::instance.attackInfo.startCon
                            || ((_logic = DAT_TileMapState::instance.LogicLayer[_inner]) & 0x2000)) {
                            _flatTileCount += 3;
                            break;
                        }
                        if (_logic & 0x20000000) {
                            _flatTileCount += 3;
                            break;
                        }
                        if (_logic & 0x80000000) {
                            _flatTileCount += 3;
                            break;
                        }
                        if (_logic & 0x400) {
                            _flatTileCount += 3;
                            break;
                        }
                        _flatTileCount += 4;
                    }
                }
                if (_flatTileCount < 64) {
                    continue;
                }
                int const _x = _candidateTile - DAT_ViewportRenderState::instance.translationMatrix[_y].addXgetTile;
                if (MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::findAIZoneWithFlags,
                        DAT_PathFindingState::ptr)(6, _x, _y, 0x80)) {
                    continue;
                }
                DAT_TileMapState::instance.AIInfoLayer[_candidateTile] |= 0x80;
                int const _sIndex
                    = MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::getSiegeIndexForTile, this)(_candidateTile);
                if (_sIndex) {
                    DAT_TroopValueState::instance.attackInfo.tentPointsValues[_sIndex].someCounter
                        = DAT_TroopValueState::instance.attackInfo.someCounter1;
                } else {
                    int const _index = DAT_TroopValueState::instance.attackInfo.tentPointsNext;
                    DAT_TroopValueState::instance.attackInfo.tentPointsValues[_index].x = _x;
                    DAT_TroopValueState::instance.attackInfo.tentPointsValues[_index].y = _y;
                    DAT_TroopValueState::instance.attackInfo.tentPointsValues[_index].tile = _candidateTile;
                    DAT_TroopValueState::instance.attackInfo.tentPointsValues[_index].someCounter
                        = DAT_TroopValueState::instance.attackInfo.someCounter1;
                    DAT_TroopValueState::instance.attackInfo.tentPointsValues[_index].zero = 0;
                    DAT_TroopValueState::instance.attackInfo.tentPointsValues[_index].three = 0;
                    DAT_TroopValueState::instance.attackInfo.tentPointsValues[_index].tribeUID = 0;
                    DAT_TroopValueState::instance.attackInfo.tentPointsValues[_index].tribeID = 0;
                }
                DAT_TroopValueState::instance.attackInfo.tentPoints
                    = DAT_TroopValueState::instance.attackInfo.tentPoints + 1;
                if (2000 <= DAT_TroopValueState::instance.attackInfo.tentPoints) {
                    return;
                }
            }
        }

    }
}
}

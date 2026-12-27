#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051F940
        // FUNCTION: STRONGHOLDCRUSADER 0x0051F5C0
        void TroopValueState::scanForSiegeTentPoints()
        {
            DAT_TroopValueState.attackInfo.tentPoints = 0;
            for (int _candidateTile = 0; _candidateTile < Map::MC_MAP_TILES_COUNT; ++_candidateTile) {
                if (DAT_TileMapState.AIInfoLayer[_candidateTile] != 8) {
                    continue;
                }
                if (DAT_TileMapState.UnitLayer[_candidateTile] != 0) {
                    continue;
                }
                // counts the flat, free and reachable tiles around the candidate: 8 neighbours, 8 each
                int _flatTileCount = 0;
                int const _y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_candidateTile];
                int const _baseHeight = DAT_TileMapState.HeightLayer[_candidateTile];
                for (int _outerDirection = 0; _outerDirection < 8; _outerDirection++) {
                    int const _neighbourTile
                        = DAT_TileMapState.directionTranslationMatrix[_y][_outerDirection] + _candidateTile;
                    int _height = DAT_TileMapState.HeightLayer[_neighbourTile];
                    if (_height > _baseHeight + STSP_MAX_HEIGHT_DIFFERENCE_NEAR
                        || _height < _baseHeight - STSP_MAX_HEIGHT_DIFFERENCE_NEAR
                        || DAT_TileMapState.UnitLayer[_neighbourTile] != 0
                        || (short)DAT_TileMapState.PathConnectionLayer[_neighbourTile]
                            != DAT_TroopValueState.attackInfo.startCon
                        || (DAT_TileMapState.LogicLayer[_neighbourTile]
                            & (LogicHelpers::L_OIL | LogicHelpers::L_MARSH | LogicHelpers::L_TREE_VARIATION
                                | LogicHelpers::L_BUILDING))) {
                        break;
                    }
                    for (int _innerDirection = 0; _innerDirection < 8; _innerDirection++) {
                        int const _inner
                            = DAT_TileMapState.directionTranslationMatrix[_y][_innerDirection] + _neighbourTile;
                        _height = DAT_TileMapState.HeightLayer[_inner];
                        // the four LogicLayer tests stay separate: one combined mask unrolls differently
                        if (_height > _baseHeight + STSP_MAX_HEIGHT_DIFFERENCE_FAR
                            || _height < _baseHeight - STSP_MAX_HEIGHT_DIFFERENCE_FAR
                            || DAT_TileMapState.UnitLayer[_inner] != 0
                            || (short)DAT_TileMapState.PathConnectionLayer[_inner]
                                != DAT_TroopValueState.attackInfo.startCon
                            || (DAT_TileMapState.LogicLayer[_inner] & LogicHelpers::L_TREE_VARIATION)
                            || (DAT_TileMapState.LogicLayer[_inner] & LogicHelpers::L_MARSH)
                            || (DAT_TileMapState.LogicLayer[_inner] & LogicHelpers::L_OIL)
                            || (DAT_TileMapState.LogicLayer[_inner] & LogicHelpers::L_BUILDING)) {
                            break;
                        }
                        _flatTileCount++;
                    }
                }
                if (_flatTileCount < 64) {
                    continue;
                }
                int const _x = _candidateTile - DAT_ViewportRenderState.translationMatrix[_y].addXgetTile;
                if (DAT_PathFindingState.findAIZoneWithFlags(STSP_SPACING_RADIUS, _x, _y, 128)) {
                    continue;
                }
                // AIInfoLayer bit 0x80: a tent point, also what findAIZoneWithFlags looks for above
                DAT_TileMapState.AIInfoLayer[_candidateTile] |= 0x80;
                int const _sIndex = this->getSiegeIndexForTile(_candidateTile);
                if (_sIndex) {
                    DAT_TroopValueState.attackInfo.tentPointsValues[_sIndex].lastSeenCounter
                        = DAT_TroopValueState.attackInfo.attackStageCounter;
                } else {
                    int const _index = DAT_TroopValueState.attackInfo.tentPointsNext;
                    DAT_TroopValueState.attackInfo.tentPointsValues[_index].x = _x;
                    DAT_TroopValueState.attackInfo.tentPointsValues[_index].y = _y;
                    DAT_TroopValueState.attackInfo.tentPointsValues[_index].tile = _candidateTile;
                    DAT_TroopValueState.attackInfo.tentPointsValues[_index].lastSeenCounter
                        = DAT_TroopValueState.attackInfo.attackStageCounter;
                    DAT_TroopValueState.attackInfo.tentPointsValues[_index].zero = 0;
                    DAT_TroopValueState.attackInfo.tentPointsValues[_index].claimCooldown = 0;
                    DAT_TroopValueState.attackInfo.tentPointsValues[_index].tribeUID = 0;
                    DAT_TroopValueState.attackInfo.tentPointsValues[_index].tribeID = 0;
                }
                DAT_TroopValueState.attackInfo.tentPoints++;
                if (2000 <= DAT_TroopValueState.attackInfo.tentPoints) {
                    return;
                }
            }
        }

    }
}
}

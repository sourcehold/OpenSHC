#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00537C10
        int UnitsState::findClosestEnemyByAreaAndRange(int range, uint x, uint y, int playerID)
        {
            int _bestScore = 10000;
            int _bestUnitID = 0;
            if (x > MC_MAP_XY_LIMIT_INCLUSIVE) {
            } else if (y > MC_MAP_XY_LIMIT_INCLUSIVE) {
            } else if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
            } else {
                dword _areaOfOrigin
                    = DAT_TileMapState::instance
                          .PathConnectionLayer[DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x];
                this->unusedUnitIDArrayIndex = 0;
                for (int unitID = 1; unitID < this->maxUnitCount; ++unitID) {
                    if (this->units[unitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                        continue;
                    }
                    if (this->units[unitID].dying != 0) {
                        continue;
                    }
                    if (this->units[unitID].unknownTestAgainst0_2 != 0) {
                        continue;
                    }
                    if (this->units[unitID].state.generic == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
                        continue;
                    }
                    if (this->units[unitID].isStalked != 0) {
                        continue;
                    }
                    if (DAT_GameState::instance.mapAndTime.playerTeams[playerID]
                        == DAT_GameState::instance.mapAndTime.playerTeams[this->units[unitID].owner]) {
                        continue;
                    }
                    MACRO_CALL_MEMBER(
                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::setAxisBasedDistanceResult,
                        DAT_DirectionAlgorithmState::ptr)(x, y, this->units[unitID].x, this->units[unitID].y);
                    int _distance = DAT_DirectionAlgorithmState::instance.distanceHigh;
                    if (_distance > range) {
                        continue;
                    }
                    if (DAT_TileMapState::instance.PathConnectionLayer[this->units[unitID].tile] != _areaOfOrigin) {
                        continue;
                    }
                    _distance += this->units[unitID].huntedBy * 3;
                    if (_distance < _bestScore) {
                        _bestScore = _distance;
                        _bestUnitID = unitID;
                    }
                }
                return _bestUnitID;
            }
            return 0;
        }

    }
}
}

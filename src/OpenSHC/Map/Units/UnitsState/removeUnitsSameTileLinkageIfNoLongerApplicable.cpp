#include "../UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052FB50
        // FUNCTION: STRONGHOLDCRUSADER 0x0052F730
        void UnitsState::removeUnitsSameTileLinkageIfNoLongerApplicable()
        {
            if (DAT_GameState.mapAndTime.multiplayerUnitSameTileLinkageTimeWindow <= 0) {
                DAT_GameState.mapAndTime.multiplayerUnitSameTileLinkageTimeWindow = 0;
                return;
            }
            if (DAT_GameState.mapAndTime.multiplayerUnitSameTileLinkageTimeWindow < 100) {
                ++DAT_GameState.mapAndTime.multiplayerUnitSameTileLinkageTimeWindow;
                if (DAT_GameState.mapAndTime.multiplayerUnitSameTileLinkageTimeWindow >= 50) {
                    DAT_GameState.mapAndTime.multiplayerUnitSameTileLinkageTimeWindow = 0;
                }
                return;
            }
            DAT_GameState.mapAndTime.multiplayerUnitSameTileLinkageTimeWindow = 0;
            for (int tile = 0; tile < countof(DAT_TileMapState.UnitLayer); ++tile) {
                int unitID = DAT_TileMapState.UnitLayer[tile];
                /* the window was reset to 0 above; comparing against it keeps the signed jl/jge pair */
                if (unitID < DAT_GameState.mapAndTime.multiplayerUnitSameTileLinkageTimeWindow
                    || unitID >= OPENSHC_MAX_UNITS) {
                    DAT_TileMapState.UnitLayer[tile] = 0;
                    continue;
                }
                for (; unitID != 0; unitID = this->units[unitID].nextUnitOnTheSameTile) {
                    if (this->units[unitID].tile != tile && this->units[unitID].usingTeleport == 0
                        && this->units[unitID].isRopeClimbing == 0) {
                        DAT_TileMapState.UnitLayer[tile] = this->units[unitID].nextUnitOnTheSameTile;
                        break;
                    }
                }
            }
        }

    }
}
}

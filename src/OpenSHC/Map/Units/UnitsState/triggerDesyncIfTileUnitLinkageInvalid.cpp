#include "../UnitsState.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052FAA0
        // FUNCTION: STRONGHOLDCRUSADER 0x0052F680
        void UnitsState::triggerDesyncIfTileUnitLinkageInvalid(int tile)
        {
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                && (DAT_GameSynchronyState.syncStatus != 0 || DAT_GameSynchronyState.isSaveInProgress != 0)) {
                return;
            }
            if (DAT_GameState.mapAndTime.multiplayerUnitSameTileLinkageTimeWindow != 0) {
                return;
            }
            int unitID = DAT_TileMapState.UnitLayer[tile];
            if (unitID >= 0 && unitID < countof(this->units)) {
                for (; unitID != 0; unitID = this->units[unitID].nextUnitOnTheSameTile) {
                    if (this->units[unitID].tile != tile && this->units[unitID].usingTeleport == 0
                        && this->units[unitID].isRopeClimbing == 0) {
                        DAT_GameState.mapAndTime.multiplayerUnitSameTileLinkageTimeWindow = 1;
                        DAT_GameSynchronyState.queueCommand(
                            OpenSHC::Synchrony::GCT_TRIGGER_UNIT_SAME_TILE_LINKAGE_RECALCULATION);
                        return;
                    }
                }
                return;
            }
            DAT_GameState.mapAndTime.multiplayerUnitSameTileLinkageTimeWindow = 1;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_TRIGGER_UNIT_SAME_TILE_LINKAGE_RECALCULATION);
        }

    }
}
}

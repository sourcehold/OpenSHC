#include "../TribesState.func.hpp"

#include "OpenSHC/Game/GameModeInt.hpp"
#include "OpenSHC/Map/Units/TribesStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // Slots 4..11 read [i*4 + 0x117F094] (0x52356C) = mapAndTime.signpostIDs[i - 4].
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005238A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00523520
        BOOLEnum TribesState::hasAvailableSpawnSlotForWildlifeOrMercs()
        {
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                return FALSE;
            }
            if (DAT_GameState.mapAndTime.wildlifeCount >= WLDL_ANIMALS) {
                return FALSE;
            }
            for (int i = 0; i < 12; ++i) {
                if (i < 4) {
                    uint const spawnX = DAT_GameState.mapAndTime.rabbitSpawnXY[i][0];
                    uint const spawnY = DAT_GameState.mapAndTime.rabbitSpawnXY[i][1];
                    if (DAT_ViewportRenderState.xyAreValid(spawnX, spawnY)) {
                        return TRUE;
                    }
                } else if (DAT_GameState.mapAndTime.signpostIDs[i - 4] != 0) {
                    return TRUE;
                }
            }
            return FALSE;
        }

    } // namespace Units
} // namespace Map
} // namespace OpenSHC

#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AIVUnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::AI::AIVUnitType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D31B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D2E00
    void AICState::sendTribeToAIVLocationSlot(int tribeID, AIVUnitType aivUnitType, int slotIndex)
    {
        int const owner = DAT_TribesState.tribes[tribeID].owner;

        // Find the slotIndex-th non-empty slot
        int tile = 0;
        for (int i = 0; i < countof(DAT_GameState.playerDataArray[owner].aivUnitLocationSlots[aivUnitType]); i++) {
            if (DAT_GameState.playerDataArray[owner].aivUnitLocationSlots[aivUnitType][i] == 0) {
                continue;
            }
            slotIndex--;
            if (slotIndex < 0) {
                tile = DAT_GameState.playerDataArray[owner].aivUnitLocationSlots[aivUnitType][i];
                break;
            }
        }

        int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
        int const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;

        if (this->canNavigateUnitsFromTileToTargetTile(tribeID, tile)) {
            DAT_TribesState.commandUnitsToLocation(tribeID, x, y, 0);
            return;
        }

        this->sendUnitsToKeep(tribeID, owner);
    }
}
}

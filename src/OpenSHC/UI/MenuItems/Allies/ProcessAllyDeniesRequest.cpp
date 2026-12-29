#include "../Allies.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AE180
        // FUNCTION: STRONGHOLDCRUSADER 0x004AE010
        void Allies::ProcessAllyDeniesRequest(int fromPlayerID, int toPlayerID)
        {
            DAT_GameState.playerDataArray[toPlayerID].goodsRequestTypeByPlayer[fromPlayerID] = 0;
            DAT_GameState.playerDataArray[toPlayerID].goodsRequestAmountByPlayer[fromPlayerID] = 0;
            if (fromPlayerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ALLIES2, 0));
                DAT_GameSynchronyState.addChatMessageToDisplayList(fromPlayerID, 0);
            }
        }

    }
}
}

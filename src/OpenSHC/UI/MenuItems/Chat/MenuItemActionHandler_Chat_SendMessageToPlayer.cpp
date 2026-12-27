#include "../Chat.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace Chat {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00480170
            // FUNCTION: STRONGHOLDCRUSADER 0x0047FFA0
            void MenuItemActionHandler_Chat_SendMessageToPlayer(int receiver)
            {
                if (receiver < 0) {
                    unsigned int const playerID = -receiver;
                    DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[playerID] ^= 1;
                }
                DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[DAT_GameSynchronyState.currentPlayerSlotID] = 1;
            }

        }
    }
}
}

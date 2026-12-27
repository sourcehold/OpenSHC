#include "../AiLordSelect.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Rendering/Bink.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LobbyAddAICurrentlyHoveredAI.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AE940
        // FUNCTION: STRONGHOLDCRUSADER 0x004AE7D0
        void AiLordSelect::MenuItemActionHandler_AiLordSelect_Main(int buttonID)
        {
            if (buttonID == 100) {
                DAT_MouseState.resetMouseButtonStates();
                DAT_MenuModalComposition1.activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
                return;
            }
            if (buttonID > DAT_GameCore.numberOfAIsWithAIV) {
                return;
            }
            DAT_LobbyAddAICurrentlyHoveredAI = DAT_GameCore.aiIDsWithAIV[buttonID - 1];
            int slot = 0;
            // player slots 1 to 8 (0 is unused): the original compares with <= 8, which countof() would change
            for (int candidate = 1; candidate <= 8; ++candidate) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[candidate] == -1
                    && DAT_GameSynchronyState.currentAIArray[candidate] == 0) {
                    slot = candidate;
                    break;
                }
            }
            if (slot == 0) {
                DAT_MenuModalComposition1.activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
                return;
            }
            DAT_GameSynchronyState.currentAIArray[slot] = DAT_LobbyAddAICurrentlyHoveredAI;
            OpenSHC::UI::MenuItems::LobbyMenu::ResetAiVariationArrayValue(slot);
            DAT_GameSynchronyState.isPlayerReady[slot] = 1;
            DAT_GameSynchronyState.DAT_GameCommandParam0 = slot;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ADD_AI_PLAYER);
            DAT_GameSynchronyState.reparseMaps = TRUE;
            // message 22: the lord's line when he is added to the lobby
            OpenSHC::Rendering::Bink::PlayAMessageFromAI(DAT_GameSynchronyState.currentAIArray[slot], 22);
            DAT_GameSynchronyState.reorderTeamsAndPositions();
            int occupied = 0;
            // slots 1 to 8 again, compared with <= 8 as above
            for (int candidate = 1; candidate <= 8; ++candidate) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[candidate] != -1
                    || DAT_GameSynchronyState.currentAIArray[candidate] != 0) {
                    ++occupied;
                }
            }
            if (occupied != 8) {
                return;
            }
            DAT_MouseState.resetMouseButtonStates();
            DAT_MenuModalComposition1.activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
        }

    }
}
}

#include "../Commands.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/IO/Enums/BitmapConstants.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Synchrony {

    using OpenSHC::IO::Enums::BC_FACE_HEIGHT;
    using OpenSHC::IO::Enums::BC_FACE_SIZE;
    using OpenSHC::IO::Enums::BC_FACE_WIDTH;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048F980
    // FUNCTION: STRONGHOLDCRUSADER 0x0048F870
    void Commands::AskForPlayerSlotAssignment()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 1;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.isHost, 1,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
            // alone, the player takes slot 1 and every other slot is empty
            for (int slot = 0; slot < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++slot) {
                DAT_GameSynchronyState.currentPlayerFullIDArray[slot] = -1;
            }
            DAT_GameSynchronyState.currentPlayerSlotID = 1;
            DAT_GameSynchronyState.currentPlayerFullIDArray[1] = 1;
            // the chosen lord's face becomes the slot's face (the players' faces follow the 20 lords' faces; the slots
            // start at 1)
            OpenSHC::OS::_memcpy(DAT_TextureRenderCoreObject.bitmapsFaces_0x94
                    + (DAT_GameSynchronyState.currentPlayerSlotID + 19) * BC_FACE_HEIGHT * BC_FACE_WIDTH,
                DAT_TextureRenderCoreObject.bitmapsFaces_0x94
                    + (DAT_GameCore.lordIcon - 2) * BC_FACE_HEIGHT * BC_FACE_WIDTH,
                BC_FACE_SIZE);
            DAT_TextureRenderCoreObject.bitmapFaceSizes[DAT_GameSynchronyState.currentPlayerSlotID + 19] = BC_FACE_SIZE;
            return;
        }
        char senderIsHost;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&senderIsHost, sizeof(senderIsHost),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        if (senderIsHost) {
            DAT_GameSynchronyState.DAT_TwoIfNotHost = 2;
        }
        if (!DAT_GameSynchronyState.isHost) {
            return;
        }
        // the host gives the sender a slot; in a single player skirmish the sender is player 1
        if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
            DAT_GameSynchronyState.protocolInvokerPlayerID = DAT_GameSynchronyState.addPlayerToCurrentPlayerArray(1);
        } else {
            DAT_GameSynchronyState.protocolInvokerPlayerID
                = DAT_GameSynchronyState.addPlayerToCurrentPlayerArray(DAT_GameSynchronyState.DPLAYX_ReceivedPlayerID);
        }
        OpenSHC::UI::MenuItems::LobbyMenu::PutPlayerIntoRandomSlot(DAT_GameSynchronyState.protocolInvokerPlayerID);
        // clearing the command entry must not lose the new slot
        int const senderSlot = DAT_GameSynchronyState.protocolInvokerPlayerID;
        DAT_GameSynchronyState.clearGameCommandEntry(DAT_GameSynchronyState.DAT_CurrentGameCommandID);
        DAT_GameSynchronyState.protocolInvokerPlayerID = senderSlot;
        if (DAT_GameSynchronyState.currentPlayerSlotID == 0) {
            // the host itself had no slot yet
            DAT_GameSynchronyState.currentPlayerSlotID = senderSlot;
            if (DAT_GameCore.lordIcon >= 2) {
                DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SHARE_AIV_HASH);
            }
            OpenSHC::OS::_memcpy(DAT_TextureRenderCoreObject.bitmapsFaces_0x94
                    + (DAT_GameSynchronyState.currentPlayerSlotID + 19) * BC_FACE_HEIGHT * BC_FACE_WIDTH,
                DAT_TextureRenderCoreObject.bitmapsFaces_0x94
                    + (DAT_GameCore.lordIcon - 2) * BC_FACE_HEIGHT * BC_FACE_WIDTH,
                BC_FACE_SIZE);
            DAT_TextureRenderCoreObject.bitmapFaceSizes[DAT_GameSynchronyState.currentPlayerSlotID + 19] = BC_FACE_SIZE;
        } else {
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ASSIGN_PLAYERID_TO_PLAYER_SLOT);
        }
        DAT_GameSynchronyState.isPlayerReady[senderSlot] = 0;
        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_HOST_SHARE_LOBBY_STATE);
        DAT_GameSynchronyState.DAT_GameCommandParam0 = 1;
        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_TRIGGER_LOBBY_PLAYER_INFORMATION_REFRESH);
        if (DAT_GameCore.currentMenuViewType != OpenSHC::UI::Enums::MVT_CRUSADE_MISSION_INTRO
            || DAT_GameCore.menuSwitchDelay > -1) {
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_CHANGE_MAP_SELECTION);
        }
        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_CHANGE_GAME_INTENSITY_OR_BALANCE);
        DAT_GameSynchronyState.reorderTeamsAndPositions();
        DAT_GameSynchronyState.reparseMaps = TRUE;
    }

}
}

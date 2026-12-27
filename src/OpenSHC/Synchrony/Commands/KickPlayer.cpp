#include "../Commands.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/UI/MenuItems/OnlineVoteQuitAndQuitGame.func.hpp"
#include "OpenSHC/Audio/mss/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00485160
    // FUNCTION: STRONGHOLDCRUSADER 0x00484F30
    void Commands::KickPlayer()
    {
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        DAT_GameSynchronyState.DAT_CommandSize = 4;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        if (DAT_GameSynchronyState.DAT_GameCommandParam0 == DAT_GameSynchronyState.currentPlayerSlotID) {
            // the kicked player hears an insult and leaves the game
            // "insult1.wav"
            DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_GFX_SPEECH, s_insult1_wav_005a6e14);
            DAT_SoundSystemState.playSoundOnSpeechStream1(DAT_ResourceManager.getFileNameOfCurrentActiveResource(),
                OpenSHC::Audio::MSS::FLAG_SOUND_UNINTERRUPTABLE | OpenSHC::Audio::MSS::FLAG_SOUND_INTERRUPT_CURRENT
                    | OpenSHC::Audio::MSS::FLAG_SOUND_LOWER_MUSIC_VOLUME | 1);
            DAT_GameSynchronyState.kickedAtTime = timeGetTime();
            DAT_GameSynchronyState.currentGameMode = OpenSHC::Game::GM_MULTIPLAYER_END_OF_GAME;
            DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 7;
            OpenSHC::UI::MenuItems::OnlineVoteQuitAndQuitGame::MenuItemActionHandler_General_ConfirmationDialogAnswer(
                22);
        } else if (DAT_GameSynchronyState.currentAIArray[DAT_GameSynchronyState.DAT_GameCommandParam0] != 0) {
            // an AI player's slot is cleared, tested before the store (a plain store loses the match)
            DAT_GameSynchronyState.currentAIArray[DAT_GameSynchronyState.DAT_GameCommandParam0] = 0;
        }
        OpenSHC::UI::MenuItems::LobbyMenu::RemovePositionOfPlayer(DAT_GameSynchronyState.DAT_GameCommandParam0);
    }

}
}

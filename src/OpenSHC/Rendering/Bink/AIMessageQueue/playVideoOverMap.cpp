// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../AIMessageQueue.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Audio/MSS/enums/SHC_SoundStream.hpp"
#include "OpenSHC/Audio/mss/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace Rendering {
    namespace Bink {

        using UI::Enums::MenuViewType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B7C60
        // FUNCTION: STRONGHOLDCRUSADER 0x004B7AF0
        void AIMessageQueue::playVideoOverMap(char* binkFileName, char* sfxFileName)
        {
            strcpy(this->currentMessageVfxFile_0xc, binkFileName);
            strcpy(this->currentMessageSfxFile_0x70, sfxFileName);
            this->shieldPlayerID_0x928 = this->senderPlayerID_0xd4;
            DAT_MenuModalComposition2.setExtraActiveModalDialog(UI::Enums::MMT_DISPLAY_AI_LORD_MESSAGE,
                DAT_MenuHandlerState.x + 725, DAT_WindowAndDirectDraw.resolutionY - 153);
            if (this->currentMessageVfxFile_0xc[0] != '\0') {
                DAT_GameCore.isBinkVideoPlaying = 1;
                if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_BUILD_MENU
                    && (DAT_GameCore.activeMenuTab.buildMenuTab == UI::Enums::BMTT_MENU_HIDDEN
                        || DAT_GameCore.activeMenuTab.buildMenuTab == 62)) {
                    DAT_GameCore.swapBuildMenuTab();
                    if (DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab == UI::Enums::BMTT_MENU_HIDDEN) {
                        if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_BUILD_MENU) {
                            DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab = UI::Enums::BMTT_CASTLE;
                        } else if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                            DAT_GameCore.landscapingmenuMenuTabToSwitchTo.buildMenuTab = 231;
                        }
                    }
                    DAT_GameCore.switchToMenuView((UI::Enums::MenuViewType)DAT_GameCore.currentMenuViewType, 0);
                }
                DAT_BinkControlState.playBINK(
                    1, binkFileName, 0, 0, DAT_MenuHandlerState.x + 571, DAT_MenuHandlerState.y + 465, 1);
            }
            if (this->currentMessageSfxFile_0x70[0] != '\0') {
                DAT_ResourceManager.resolveResourceFileName(IO::FRT_GFX_SPEECH, this->currentMessageSfxFile_0x70);
                DAT_SoundSystemState.endSoundStream(Audio::MSS::enums::SND_STR_SPEECH_1);
                DAT_SoundSystemState.endSoundStream(Audio::MSS::enums::SND_STR_SPEECH_2);
                DAT_SoundSystemState.playSoundOnSpeechStream1(DAT_ResourceManager.getFileNameOfCurrentActiveResource(),
                    Audio::MSS::FLAG_SOUND_UNINTERRUPTABLE | Audio::MSS::FLAG_SOUND_INTERRUPT_CURRENT
                        | Audio::MSS::FLAG_SOUND_LOWER_MUSIC_VOLUME | 1);
                this->speechFinished_0x92c = 0;
                if (this->currentMessageVfxFile_0xc[0] != '\0'
                    && DAT_SoundSystemState.isSampleOrStreamPlaying(Audio::MSS::enums::SND_STR_SPEECH_1)) {
                    DAT_BinkControlState.setBinkSndStreamAndStartTime(1, Audio::MSS::enums::SND_STR_SPEECH_1);
                }
            }
            this->messagePlaying_0x0 = TRUE;
            this->videoStartTime_0xd8 = timeGetTime();
        }

    }
}
}

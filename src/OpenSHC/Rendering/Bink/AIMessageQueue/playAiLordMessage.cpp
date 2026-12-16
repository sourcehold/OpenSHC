#include "../AIMessageQueue.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/Text/FontSizeClass.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Audio/MSS/enums/SHC_SoundStream.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Rendering {
    namespace Bink {

        using Rendering::Colors::COL_CCFAFF;

        // FUNCTION: STRONGHOLDCRUSADER 0x004B7C90
        void AIMessageQueue::playAiLordMessage(int x, int y)
        {
            DWORD const now = timeGetTime();
            int yOffset = 0;
            if (!DAT_GameCore.getAreWeInAInGameMenu()) {
                return;
            }
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_BUILDING_AND_STATUS_MENU) {
                // two arms with the same value: joined with || the original's second compare and store are lost
                if (DAT_GameCore.activeMenuTab.tabType == UI::Enums::BASMTT_BARRACKS_OR_MPMENU_MODEM) {
                    yOffset = -40;
                } else if (DAT_GameCore.activeMenuTab.tabType == UI::Enums::BASMTT_MERCENARYPOST) {
                    yOffset = -40;
                } else {
                    yOffset = -20;
                }
            }
            if (UI::DisplayElements::GetIfDisplayElementStateNotZero(UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO)) {
                yOffset -= 40;
            }
            int textHeight;
            int textWidth;
            // both arms measure the message with the same arguments; the original loads the text once for that
            // shared first call and re-reads the member for the later ones
            char* const message = this->currentMessageText_0x8;
            if (!this->currentMessageUnknownValue_0x4) {
                textHeight = DAT_TextManagerObject.fontSizeClassArray[18].renderMultilineWideTextUnk(
                    (WCHAR*)message, 0, 0, 580, 0, 0, 1);
                textWidth = DAT_TextManagerObject.fontSizeClassArray[18].renderMultilineWideTextUnk(
                    (WCHAR*)this->currentMessageText_0x8, 0, 0, 580, 0, 0, 2);
                DAT_TextManagerObject.renderMultilineWideTextUnk((WCHAR*)this->currentMessageText_0x8, x - textWidth,
                    yOffset - textHeight + y, 580, COL_CCFAFF, 0, 18, 0);
            } else {
                textHeight
                    = DAT_TextManagerObject.fontSizeClassArray[18].renderMultilineTextUnk(message, 0, 0, 580, 0, 0, 1);
                textWidth = DAT_TextManagerObject.fontSizeClassArray[18].renderMultilineTextUnk(
                    this->currentMessageText_0x8, 0, 0, 580, 0, 0, 2);
                DAT_TextManagerObject.renderMultilineText6Unk(
                    this->currentMessageText_0x8, x - textWidth, yOffset - textHeight + y, 580, COL_CCFAFF, 0, 18, 0);
            }
            // the sending player
            if (this->currentMessageUnknownValue2_0xd4 > 0) {
                // The original reuses the width variable for the sender's name and puts the message's width back
                // afterwards (one stack slot written here and read at the end of this block). A separate nameWidth
                // local, and locals for the face position below, compile to other registers (74.5%).
                int const savedTextWidth = textWidth;
                int const nameHeight = DAT_TextManagerObject.fontSizeClassArray[18].renderMultilineTextUnk(
                    DAT_GameSynchronyState.DAT_PlayerNames[this->currentMessageUnknownValue2_0xd4], 0, 0, 580, 0, 0, 1);
                textWidth = DAT_TextManagerObject.fontSizeClassArray[18].renderMultilineTextUnk(
                    DAT_GameSynchronyState.DAT_PlayerNames[this->currentMessageUnknownValue2_0xd4], 0, 0, 580, 0, 0, 2);
                DAT_TextManagerObject.renderMultilineText6Unk(
                    DAT_GameSynchronyState.DAT_PlayerNames[this->currentMessageUnknownValue2_0xd4], x - textWidth,
                    yOffset - nameHeight + y, 580, COL_CCFAFF, 0, 18, 0);
                int aiCharacter = 0;
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[this->currentMessageUnknownValue2_0xd4] == -1) {
                    aiCharacter = DAT_GameSynchronyState.currentAIArray[this->currentMessageUnknownValue2_0xd4];
                }
                DAT_TextureRenderCoreObject.renderGM(DE::SHCDE::GM_INTERFACE_ICONS2,
                    this->currentMessageUnknownValue2_0xd4 + 546, x - textWidth - 80, y - nameHeight - 48);
                if (!aiCharacter) {
                    DAT_TextureRenderCoreObject.renderGM(
                        DE::SHCDE::GM_INTERFACE_ICONS2, 539, x - textWidth - 80, y - nameHeight - 48);
                } else {
                    DAT_TextureRenderCoreObject.renderGM(
                        DE::SHCDE::GM_INTERFACE_ICONS2, aiCharacter + 522, x - textWidth - 80, y - nameHeight - 48);
                }
                textWidth = savedTextWidth;
            }
            if (!DAT_SoundSystemState.isSampleOrStreamPlaying(Audio::MSS::enums::SND_STR_SPEECH_1)) {
                this->mbr_0x92c = 1;
            }
            if ((int)(now - this->videoStartTimeUnk_0xd8) <= 10000 && textWidth != 0) {
                return;
            }
            if (this->currentMessageVfxFile_0xc[0] != '\0') {
                if (DAT_BinkControlState.binkObjPtrArray[1] != NULL) {
                    return;
                }
            } else if (this->currentMessageSfxFile_0x70[0] != '\0' && DAT_SoundSystemState.waveOutOpenUnk_0x8
                && DAT_SoundSystemState.soundActiveUnk_0x0 && !this->mbr_0x92c) {
                return;
            }
            if (DAT_GameCore.gamePausedLogical) {
                return;
            }
            this->mbr_0x928 = 0;
            DAT_GameCore.countdown = 2;
            DAT_MenuModalComposition2.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
        }

    }
}
}

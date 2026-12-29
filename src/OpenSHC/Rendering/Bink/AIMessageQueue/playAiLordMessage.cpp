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

        // Mode 1 gives the text's height, 2 its width. Inlined, so the text is read before the constant arguments.
        inline static int measureText(char* text, int mode)
        {
            return DAT_TextManagerObject.fontSizeClassArray[18].renderOrMeasureMultilineText(
                text, 0, 0, 580, 0, 0, mode);
        }

#ifdef UNICODE
        // the language versions measure wide text with the generic function
        inline static int measureWideText(WCHAR* text, int mode)
        {
            return DAT_TextManagerObject.fontSizeClassArray[18].renderOrMeasureMultilineText(
                text, 0, 0, 580, 0, 0, mode);
        }

        inline static int measureText(WCHAR* text, int mode)
        {
            return measureWideText(text, mode);
        }
#else
        inline static int measureWideText(WCHAR* text, int mode)
        {
            return DAT_TextManagerObject.fontSizeClassArray[18].renderOrMeasureMultilineWideText(
                text, 0, 0, 580, 0, 0, mode);
        }
#endif

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B7E00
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
            if (!this->isNarrowText_0x4) {
                textHeight = measureWideText((WCHAR*)this->currentMessageText_0x8, 1);
                textWidth = measureWideText((WCHAR*)this->currentMessageText_0x8, 2);
#ifdef UNICODE
                DAT_TextManagerObject.renderMultilineTextWithShadow((WCHAR*)this->currentMessageText_0x8,
                    x - textWidth, yOffset - textHeight + y, 580, COL_CCFAFF, 0, 18, 0);
#else
                DAT_TextManagerObject.renderMultilineWideTextWithShadow((WCHAR*)this->currentMessageText_0x8,
                    x - textWidth, yOffset - textHeight + y, 580, COL_CCFAFF, 0, 18, 0);
#endif
            } else {
                textHeight = measureText(this->currentMessageText_0x8, 1);
                textWidth = measureText(this->currentMessageText_0x8, 2);
                DAT_TextManagerObject.renderMultilineTextWithShadow(
                    this->currentMessageText_0x8, x - textWidth, yOffset - textHeight + y, 580, COL_CCFAFF, 0, 18, 0);
            }
            // the sending player
            if (this->senderPlayerID_0xd4 > 0) {
                // The original reuses the width variable for the sender's name and puts the message's width back
                // afterwards (one stack slot written here and read at the end of this block). A separate nameWidth
                // local, and locals for the face position below, compile to other registers (74.5%).
                int const savedTextWidth = textWidth;
                int const nameHeight
                    = measureText(DAT_GameSynchronyState.DAT_PlayerNames[this->senderPlayerID_0xd4], 1);
                textWidth = measureText(DAT_GameSynchronyState.DAT_PlayerNames[this->senderPlayerID_0xd4], 2);
                DAT_TextManagerObject.renderMultilineTextWithShadow(
                    DAT_GameSynchronyState.DAT_PlayerNames[this->senderPlayerID_0xd4], x - textWidth,
                    yOffset - nameHeight + y, 580, COL_CCFAFF, 0, 18, 0);
                int aiCharacter = 0;
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[this->senderPlayerID_0xd4] == -1) {
                    aiCharacter = DAT_GameSynchronyState.currentAIArray[this->senderPlayerID_0xd4];
                }
                DAT_TextureRenderCoreObject.renderGM(DE::SHCDE::GM_INTERFACE_ICONS2, this->senderPlayerID_0xd4 + 546,
                    x - textWidth - 80, y - nameHeight - 48);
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
                this->speechFinished_0x92c = 1;
            }
            if ((int)(now - this->videoStartTime_0xd8) <= 10000 && textWidth != 0) {
                return;
            }
            if (this->currentMessageVfxFile_0xc[0] != '\0') {
                if (DAT_BinkControlState.binkObjPtrArray[1] != NULL) {
                    return;
                }
            } else if (this->currentMessageSfxFile_0x70[0] != '\0' && DAT_SoundSystemState.isWaveOutOpen
                && DAT_SoundSystemState.isSoundEnabled && !this->speechFinished_0x92c) {
                return;
            }
            if (DAT_GameCore.gamePausedLogical) {
                return;
            }
            this->shieldPlayerID_0x928 = 0;
            DAT_GameCore.countdown = 2;
            DAT_MenuModalComposition2.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
        }

    }
}
}

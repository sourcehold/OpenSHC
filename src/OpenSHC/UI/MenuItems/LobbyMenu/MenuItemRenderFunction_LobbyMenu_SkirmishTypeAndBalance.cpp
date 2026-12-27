#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData2.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042A4B0
        // FUNCTION: STRONGHOLDCRUSADER 0x0042A480
        void LobbyMenu::MenuItemRenderFunction_LobbyMenu_SkirmishTypeAndBalance(int buttonID)
        {
            if (OpenSHC::UI::MenuItems::LobbyMenu::AModalDialogIsActiveButIsNotQuitting()) {
                return;
            }
            // DAT_ButtonUnknownZero is set for the host while one of three AI setup dialogs is open, and for a guest
            BOOLEnum const aiSetupOpen
                = DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_ROUNDTABLE
                || DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_BASIC_AI_LORD_SELECT
                || DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_EXTENDED_AI_LORD_SELECT;
            if (aiSetupOpen) {
                DAT_ButtonUnknownZero = TRUE;
            }
            if (!aiSetupOpen || !DAT_GameSynchronyState.isHost) {
                DAT_ButtonUnknownZero = FALSE;
                if (!DAT_GameSynchronyState.isHost) {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    DAT_ButtonUnknownZero = TRUE;
                }
            }
            // the balance buttons (10 on) draw nothing; button 4 draws the bar
            if (buttonID < 20 && buttonID >= 10) {
                return;
            }
            // the fade is written the long way round, as the original computes it; it comes back to the blend strength
            // 4: the balance bar and its marker
            if (buttonID == 4) {
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 674,
                    DAT_ButtonX, DAT_ButtonY, (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                    DAT_GameSynchronyState.skirmishCurrentAdvantageBalance + 674,
                    DAT_GameSynchronyState.skirmishCurrentAdvantageBalance * 70 - 50 + DAT_ButtonX, DAT_ButtonY,
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                return;
            }
            // 20: the game type, who the balance favours, and each side's starting gold
            if (buttonID == 20) {
                // the arguments in locals, in the order they are pushed (written into the call, the match is lost)
                int const blend = (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32;
                int const y = DAT_ButtonY + 1;
                int const x = DAT_ButtonX + 180;
                int const index = DAT_GameSynchronyState.skirmishGameIntensityType - 1;
                // "Normal Game", "Crusader Game" or "Deathmatch Game"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_TYPE, index), x, y,
                    OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, blend);
                if ((int)DAT_GameSynchronyState.skirmishCurrentAdvantageBalance < 3) {
                    // "Human Advantage"
                    DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_GAME_TYPE, 3,
                        DAT_ButtonX + 180, DAT_ButtonY + 26, OpenSHC::Text::TTA_CENTER,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 19, FALSE,
                        (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                }
                if ((int)DAT_GameSynchronyState.skirmishCurrentAdvantageBalance > 3) {
                    // "Computer Advantage"
                    DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_GAME_TYPE, 4,
                        DAT_ButtonX + 180, DAT_ButtonY + 26, OpenSHC::Text::TTA_CENTER,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 19, FALSE,
                        (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 730,
                    DAT_ButtonX + 165, DAT_ButtonY + 41, (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // the extreme trail's skirmishes start with three times the gold; the original compares the flag with 1
                int goldMultiplier = 1;
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER
                    && DAT_GameCore.isSkirmishTrail == TRUE
                    && DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                    goldMultiplier = 3;
                }
                // the human side's starting gold, then the computer side's
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    DAT_RenderingDefinedData2.StartGoldPerFairnessLevel[DAT_GameSynchronyState.skirmishGameIntensityType
                        - 1][DAT_GameSynchronyState.skirmishCurrentAdvantageBalance - 1][0]
                        * goldMultiplier,
                    DAT_ButtonX + 110, DAT_ButtonY + 48, OpenSHC::Text::TTA_CENTER,
                    OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE,
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    DAT_RenderingDefinedData2.StartGoldPerFairnessLevel[DAT_GameSynchronyState.skirmishGameIntensityType
                        - 1][DAT_GameSynchronyState.skirmishCurrentAdvantageBalance - 1][1]
                        * goldMultiplier,
                    DAT_ButtonX + 250, DAT_ButtonY + 48, OpenSHC::Text::TTA_CENTER,
                    OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE,
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                return;
            }
            if (buttonID > 3) {
                return;
            }
            // 1 to 3: the game types, the chosen one drawn pressed
            if (buttonID == DAT_GameSynchronyState.skirmishGameIntensityType) {
                int const picture
                    = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4 + 1;
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                        .gmId_0x0,
                    picture, DAT_ButtonX, DAT_ButtonY, (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                DAT_CurrentButtonPictureInGm = picture;
                // the original reads the type again behind the draw. The draw target goes back in both arms: set back
                // once, in front of this test, the match is lost
                if (buttonID == DAT_GameSynchronyState.skirmishGameIntensityType) {
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    return;
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            // not the chosen type, or no longer after the draw: the plain button
            OpenSHC::UI::MenuItems::ButtonRenderers::RenderCurrentButtonToScreenMenuWithBlending(
                (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
        }

    }
}
}

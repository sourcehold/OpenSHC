#include "../OptionsMenu.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x00491840
        void OptionsMenu::MenuItemRenderFunction_OptionsMenu_Buttons(int button, ...)
        {
            // "Load" from the main menu skips the tests: it is always drawn enabled
            if (!(button == 2 && DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_MAIN_MENU)) {
                // 2 "Load", 3 "Save", 39 "Briefing": greyed by the player's death, the game mode or not being the host,
                // in one condition (as separate returns each case gets its own code, which loses the match)
                if (((button == 2 || button == 3)
                        && DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                        && DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState != 0)
                    // a ?: on the game mode (two tests, one for each mode, lose the match)
                    || (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                            ? (button == 39
                                  && !(DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION
                                      || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_ECONOMIC_CAMPAIGN_SH1
                                      || (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_BUILDERUnk
                                          && DAT_MapPropertiesState.scenarionMissionType != 0)))
                            : ((button == 2
                                   && DAT_GameSynchronyState.currentGameMode
                                       != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER)
                                  || button == 39 || (button == 3 && !DAT_GameSynchronyState.isHost)))
                    || ((DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR
                            || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT
                            || DAT_GameCore.isTestingEditorMap != 0
                            || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL)
                        && (button == 2 || button == 39 || button == 3))) {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    // in locals as below (inlined, two pushes move ahead of this arithmetic and it loses the match)
                    int const textY = DAT_ButtonY + 7;
                    int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                    DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                 OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, button),
                        textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_7F7F7F, 18, FALSE, 0);
                    return;
                }
                // "Restart Mission", for campaign missions, plain scenarios and skirmishes
                if (button == 44
                    && !(DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION
                        || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_ECONOMIC_CAMPAIGN_SH1
                        || (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_BUILDERUnk
                            && DAT_GameCore.isTestingEditorMap == 0)
                        || DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER)) {
                    AlphaAndButtonSurfaceObj.renderNonInteractingButtonBackground(0);
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 44,
                        DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 7, OpenSHC::Text::TTA_CENTER,
                        OpenSHC::Rendering::Colors::COL_7F7F7F, 18, FALSE);
                    return;
                }
            }
            // enabled
            AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
            int const textY = DAT_ButtonY + 7;
            int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
            if (!DAT_ButtonCurrentlyInteracting) {
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, button),
                    textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 4);
            } else {
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, button),
                    textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 2);
            }
        }

    }
}
}

#include "../ButtonRenderers.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/ButtonGmData.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuViews/InGamePanel.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"
#include "OpenSHC/Globals/DAT_WallAndPitchState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00464600
        // FUNCTION: STRONGHOLDCRUSADER 0x004643F0
        void ButtonRenderers::MenuItemRenderFunction_InGameMenu_MainButtons(int button)
        {
            int pictureOffset = 0;
            DAT_ButtonUnknownZero = FALSE;
            // in the barracks and the mercenary post only the scribe, -4 and the buttons from -10 down stay active
            if (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU
                && (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_BARRACKS_OR_MPMENU_MODEM
                    || DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_MERCENARYPOST)
                && button != 71 && button != -4 && button > -10) {
                DAT_ButtonUnknownZero = TRUE;
                return;
            }
            // the open tab's button is drawn pressed
            if (DAT_GameCore.activeMenuTab.tabType == button && button != 71) {
                pictureOffset = 2;
                DAT_ButtonCurrentlyInteracting = FALSE;
            }
            if (button == 71
                && (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR
                    || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT)) {
                DAT_ButtonUnknownZero = TRUE;
                return;
            }
            if (button == -4) {
                if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR
                    && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
            } else {
                if (button == -5) {
                    if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION
                        && DAT_GameCore.isTestingEditorMap != 0) {
                        DAT_ButtonUnknownZero = TRUE;
                        DAT_ButtonCurrentlyInteracting = FALSE;
                    } else if ((DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                                   && (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL
                                       || (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_CAMPAIGN_MISSION
                                           && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_CUSTOM_MAP)))
                        || (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                            && (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER
                                || (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_CAMPAIGN_MISSION
                                    // != TRUE rather than == FALSE: the original compares the flag with 1
                                    && DAT_GameCore.isSkirmishTrail != TRUE)))) {
                        DAT_ButtonUnknownZero = TRUE;
                        DAT_ButtonCurrentlyInteracting = FALSE;
                    }
                }
                // the editor's player buttons: in an invasion players 1 to 5, in other single-player maps only player
                // 1, the current player's drawn pressed
                if (button <= -10 && button != -90 && button != -91) {
                    if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR) {
                        DAT_ButtonUnknownZero = TRUE;
                        return;
                    }
                    if (button > -100) {
                        int const player = -9 - button;
                        if (DAT_GameCore.U2_mapType_singleOrMulti == 0) {
                            if (DAT_MapPropertiesState.SEC_U3_MapType2_1 == OpenSHC::Map::MT_INVASION) {
                                if (player > 5) {
                                    DAT_ButtonUnknownZero = TRUE;
                                    return;
                                }
                            } else if (player != 1) {
                                DAT_ButtonUnknownZero = TRUE;
                                return;
                            }
                        }
                        if (player == DAT_GameSynchronyState.currentPlayerSlotID) {
                            pictureOffset = 8;
                        }
                    }
                }
                if (button == -1) {
                    if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR
                        || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                        DAT_ButtonUnknownZero = TRUE;
                        DAT_ButtonCurrentlyInteracting = FALSE;
                    }
                    if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_QUIT_DIALOG
                        && DAT_MenuTextInputState.DAT_MenuOptionsActionParameter == 47) {
                        DAT_ButtonUnknownZero = TRUE;
                        DAT_ButtonCurrentlyInteracting = FALSE;
                    }
                } else if (button == -6) {
                    if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR
                        && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT) {
                        DAT_ButtonUnknownZero = TRUE;
                        DAT_ButtonCurrentlyInteracting = FALSE;
                    }
                } else if ((button == OpenSHC::UI::Enums::BMTT_ARAB_SOLDIERS
                               || button == OpenSHC::UI::Enums::BMTT_EUROP_SOLDIERS
                               || (button == OpenSHC::UI::Enums::BMTT_RUINS
                                   && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT))
                    && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR
                    && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT) {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                if (button < 0 && button > -10 && DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILD_MENU
                    && DAT_GameCore.activeMenuTab.buildMenuTab == OpenSHC::UI::Enums::BMTT_SOLDIERS) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                if ((button == -90 || button == -91)
                    && (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                        || (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION
                            && DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER
                            && button == -90))) {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                // the build menu's buttons: without a keep and a granary (or in the stocks tab) they are drawn greyed
                if (button == -90 || button == -91
                    || (button >= OpenSHC::UI::Enums::BMTT_CASTLE
                        && button <= OpenSHC::UI::Enums::BMTT_GRANARY_PLACEMENT)) {
                    if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR
                        || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                        if (DAT_GameCore.activeMenuTab.buildMenuTab == OpenSHC::UI::Enums::BMTT_SOLDIERS) {
                            DAT_ButtonUnknownZero = TRUE;
                            return;
                        }
                    } else {
                        if (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILD_MENU
                            && DAT_GameCore.activeMenuTab.buildMenuTab == OpenSHC::UI::Enums::BMTT_SOLDIERS) {
                            DAT_ButtonUnknownZero = TRUE;
                            return;
                        }
                        if (DAT_GameState.singlePlayerHasKeepAndGranaryCheck() <= 0
                            || (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILD_MENU
                                && DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_STOCKS)) {
                            if (button == -90 || button == -91) {
                                OpenSHC::UI::MenuItems::ButtonRenderers::
                                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                                return;
                            }
                            DAT_ButtonUnknownZero = TRUE;
                            DAT_ButtonCurrentlyInteracting = FALSE;
                            DAT_TextureRenderCoreObject.drawBufferChoiceValue
                                = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                            int picture = 1;
                            switch (button) {
                            case OpenSHC::UI::Enums::BMTT_CASTLE:
                                picture = 54;
                                break;
                            case OpenSHC::UI::Enums::BMTT_INDUSTRY:
                                picture = 55;
                                break;
                            case OpenSHC::UI::Enums::BMTT_FARMS:
                                picture = 56;
                                break;
                            case OpenSHC::UI::Enums::BMTT_TOWN:
                                picture = 57;
                                break;
                            case OpenSHC::UI::Enums::BMTT_WEAPONS:
                                picture = 58;
                                break;
                            case OpenSHC::UI::Enums::BMTT_FOOD:
                                picture = 59;
                                break;
                            }
                            DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)DAT_UIButtonDefinedData
                                                                     .ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                                                                     .gmId_0x0,
                                picture, DAT_ButtonX, DAT_ButtonY);
                            DAT_CurrentButtonPictureInGm = picture;
                            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                            return;
                        }
                    }
                }
                if (button == -2 && DAT_WallAndPitchState.countdown == 0) {
                    DAT_ButtonUnknownZero = TRUE;
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    pictureOffset = 2;
                }
            }
            // held as a pointer: the original keeps it in ecx across the getPictureNumberInGm call
            OpenSHC::UI::Drawing::ButtonGmData* const buttonGmData
                = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)buttonGmData->gmId_0x0,
                buttonGmData->getPictureNumberInGm(DAT_ButtonCurrentlyInteracting) + pictureOffset, DAT_ButtonX,
                DAT_ButtonY);
            // read through the index again, not buttonGmData: the original reloads it after the draw call
            DAT_CurrentButtonPictureInGm
                = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4
                + pictureOffset;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            if (button == -4) {
                DAT_PencilRenderCore.drawLine(DAT_ButtonX - 1, DAT_ButtonY + 17, DAT_ButtonX - 1,
                    DAT_ButtonH + DAT_ButtonY - 1, COL_BLACK.shortValue);
                DAT_PencilRenderCore.drawLine(DAT_ButtonX - 2, DAT_ButtonY + 17, DAT_ButtonX - 2,
                    DAT_ButtonH + DAT_ButtonY - 1, COL_BLACK.shortValue);
                return;
            }
            if (button == 71) {
                OpenSHC::UI::MenuViews::InGamePanel::RenderScribeFrame();
                OpenSHC::UI::MenuViews::InGamePanel::RenderGoldValue();
            }
        }

    }
}
}

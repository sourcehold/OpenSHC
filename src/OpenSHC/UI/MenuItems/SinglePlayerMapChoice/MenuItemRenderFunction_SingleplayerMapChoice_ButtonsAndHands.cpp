#include "../SinglePlayerMapChoice.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_00b960dc.hpp"
#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapMissionType.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_SH1_SiegeAdvancedMode.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042D170
        // FUNCTION: STRONGHOLDCRUSADER 0x0042D140
        void SinglePlayerMapChoice::MenuItemRenderFunction_SingleplayerMapChoice_ButtonsAndHands(int button)
        {
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            switch (button) {
            // the scroll arrows of the two lists
            case -10:
                DAT_PencilRenderCore.renderScrollArrowButton(0, DAT_ButtonBackgroundBlendStrength);
                break;
            case -11:
                DAT_PencilRenderCore.renderScrollArrowButton(1, DAT_ButtonBackgroundBlendStrength);
                break;
            case -100:
                DAT_PencilRenderCore.renderScrollArrowButton(0, DAT_ButtonBackgroundBlendStrength);
                break;
            case -101:
                DAT_PencilRenderCore.renderScrollArrowButton(1, DAT_ButtonBackgroundBlendStrength);
                break;
            case 2:
                // the blend strength goes through * 32 / 32, as the original computes it (shl 5, then a signed divide)
                DAT_ButtonUnknownZero = FALSE;
                OpenSHC::UI::MenuItems::ButtonRenderers::RenderCurrentButtonToScreenMenuWithBlending(
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                break;
            case 69:
                // "Difficulty" and its setting, where the mission has one
                if (DAT_MapMissionType != 0 && DAT_GameCore.mapU4Int1_2 == 0) {
                    AlphaAndButtonSurfaceObj.renderBasicButton(
                        DAT_ButtonBackgroundBlendStrength, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    if (DAT_ButtonCurrentlyInteracting) {
                        DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 24,
                            DAT_ButtonX + 10, DAT_ButtonY + 8, OpenSHC::Text::TTA_LEFT,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE,
                            (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                    } else {
                        DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 24,
                            DAT_ButtonX + 10, DAT_ButtonY + 8, OpenSHC::Text::TTA_LEFT,
                            OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE,
                            (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                    }
                    DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS,
                        DAT_GameState.mapAndTime.difficulty + 19, DAT_ButtonX + DAT_ButtonW - 10, DAT_ButtonY + 8,
                        OpenSHC::Text::TTA_RIGHT, OpenSHC::Rendering::Colors::COL_00FF00, 18, FALSE,
                        (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                }
                break;
            case 74:
                // "Advanced", for the second player of a siege; shown as pressed while the advanced mode is on
                if (DAT_MapMissionType == 2 && DAT_GameSynchronyState.currentPlayerSlotID == 2
                    && DAT_GameCore.mapU4Int1_2 == 0) {
                    if (DAT_SH1_SiegeAdvancedMode != 0 && DAT_00b960dc == 0) {
                        DAT_ButtonCurrentlyInteracting = TRUE;
                        AlphaAndButtonSurfaceObj.renderBasicButton(
                            DAT_ButtonBackgroundBlendStrength, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                        DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM,
                            button, DAT_ButtonX + DAT_ButtonW / 2, DAT_ButtonY + 7, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE,
                            (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                    } else if (!DAT_ButtonCurrentlyInteracting) {
                        AlphaAndButtonSurfaceObj.renderBasicButton(
                            DAT_ButtonBackgroundBlendStrength, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                        DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM,
                            button, DAT_ButtonX + DAT_ButtonW / 2, DAT_ButtonY + 7, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE,
                            (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                    } else {
                        AlphaAndButtonSurfaceObj.renderBasicButton(
                            DAT_ButtonBackgroundBlendStrength, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                        DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM,
                            button, DAT_ButtonX + DAT_ButtonW / 2, DAT_ButtonY + 7, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE,
                            (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                    }
                }
                break;
            case 77:
                // the side the player is on: text 77, or 78 for the first player
                if (DAT_MapMissionType == 2) {
                    if (DAT_GameSynchronyState.currentPlayerSlotID == 1) {
                        button = 78;
                    }
                    if (DAT_GameCore.mapU4Int1_2 == 0) {
                        if (!DAT_ButtonCurrentlyInteracting) {
                            AlphaAndButtonSurfaceObj.renderBasicButton(
                                DAT_ButtonBackgroundBlendStrength, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                            DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM,
                                button, DAT_ButtonX + DAT_ButtonW / 2, DAT_ButtonY + 7, OpenSHC::Text::TTA_CENTER,
                                OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE,
                                (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                        } else {
                            AlphaAndButtonSurfaceObj.renderBasicButton(
                                DAT_ButtonBackgroundBlendStrength, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                            DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM,
                                button, DAT_ButtonX + DAT_ButtonW / 2, DAT_ButtonY + 7, OpenSHC::Text::TTA_CENTER,
                                OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE,
                                (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                        }
                    }
                }
                break;
            case 65: {
                // at half strength, and never as pressed, while no map is selected
                DAT_ButtonUnknownZero = FALSE;
                int factor = 32;
                if (DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                        + DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected
                    < 0) {
                    factor = 16;
                    DAT_ButtonCurrentlyInteracting = FALSE;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::RenderCurrentButtonToScreenMenuWithBlending(
                    32 - (32 - DAT_ButtonBackgroundBlendStrength) * factor / 32);
                break;
            }
            case 78:
                // nothing to draw; written out, since the original's switch has this case of its own
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                return;
            }
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    }
}
}

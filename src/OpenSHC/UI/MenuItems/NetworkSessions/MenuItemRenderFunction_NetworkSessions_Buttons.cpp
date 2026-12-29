#include "../NetworkSessions.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047C840
        // FUNCTION: STRONGHOLDCRUSADER 0x0047C670
        void NetworkSessions::MenuItemRenderFunction_NetworkSessions_Buttons(int button)
        {
            if (button == -10000) {
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                return;
            }
            if (button == 10000) {
                // the second "Join" button, greyed out while no session is selected
                button = 8;
                if (DAT_GameSynchronyState.scrollBarIndex == -1) {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    // y and x go through locals as in the original: inlining them loses the match
                    int const textY = DAT_ButtonY + OPENSHC_BUTTON_TEXT_Y;
                    int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                    // "Join"
                    DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                 OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 8),
                        textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_7F7F7F,
                        OPENSHC_BUTTON_FONT_SIZE, FALSE, 0);
                    return;
                }
            } else {
                // "No configuration needed", "Configuration is done later"
                if (button == 9 || button == 10) {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                }
                if (button == -10) {
                    if (DAT_GameSynchronyState.gameSpyArcadeAvailable != 0) {
                        OpenSHC::UI::MenuItems::ButtonRenderers::
                            MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                    }
                    return;
                }
                if (button == -1000) {
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    return;
                }
            }
            if (button >= 0) {
                DAT_ButtonUnknownZero = 0;
                // "Host" and "Join" over a modem, greyed out while no modem is found
                if ((button == 7 || button == 8)
                    && DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_BARRACKS_OR_MPMENU_MODEM
                    && DAT_GameSynchronyState.modemScrollbarCount == 0) {
                    DAT_ButtonUnknownZero = 1;
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(
                        OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, button, DAT_ButtonW / 2 + DAT_ButtonX,
                        DAT_ButtonY + OPENSHC_BUTTON_TEXT_Y, OpenSHC::Text::TTA_CENTER,
                        OpenSHC::Rendering::Colors::COL_7F7F7F, OPENSHC_BUTTON_FONT_SIZE, FALSE);
                    return;
                }
                AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                if (!DAT_ButtonCurrentlyInteracting) {
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(
                        OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, button, DAT_ButtonW / 2 + DAT_ButtonX,
                        DAT_ButtonY + OPENSHC_BUTTON_TEXT_Y, OpenSHC::Text::TTA_CENTER,
                        OpenSHC::Rendering::Colors::COL_C2F0EB, OPENSHC_BUTTON_FONT_SIZE, FALSE);
                    return;
                }
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION,
                    button, DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + OPENSHC_BUTTON_TEXT_Y,
                    OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, OPENSHC_BUTTON_FONT_SIZE, FALSE);
                return;
            }
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            if (button == -1) {
                DAT_PencilRenderCore.renderScrollArrowButton(0, 0);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                return;
            }
            DAT_PencilRenderCore.renderScrollArrowButton(1, 0);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    }
}
}

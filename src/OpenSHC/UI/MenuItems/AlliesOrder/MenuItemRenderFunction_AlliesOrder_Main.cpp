#include "../AlliesOrder.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_00df51f8.hpp"
#include "OpenSHC/Globals/DAT_00df51fc.hpp"
#include "OpenSHC/Globals/DAT_00df5200.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_EnemyArrayIndex.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RequestedGoodsByWhoArray.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AD5F0
        // FUNCTION: STRONGHOLDCRUSADER 0x004AD480
        void AlliesOrder::MenuItemRenderFunction_AlliesOrder_Main(int button)
        {
            if (button == -2) {
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    RenderCurrentNotActiveButtonWithPossibleAlphaTexOnCurrentSurfaceUnk();
                return;
            }
            if (button >= 10) {
                // the dialog's other buttons; hovered, 10 and 11 set the tooltip
                if (button == 10) {
                    DAT_00df5200 = 0;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    RenderCurrentNotActiveButtonWithPossibleAlphaTexOnCurrentSurfaceUnk();
                if (DAT_ButtonCurrentlyInteracting) {
                    if (button == 10) {
                        // "Clear Orders"
                        DAT_00df5200 = OpenSHC::DE::SHCDE::TEXT_ALLIES;
                        DAT_00df51fc = 8;
                        return;
                    }
                    if (button == 11) {
                        // "Defend Me"
                        DAT_00df5200 = OpenSHC::DE::SHCDE::TEXT_ALLIES;
                        DAT_00df51fc = 9;
                        return;
                    }
                }
            }
            // buttons 1 to 6 are the enemies' portraits; button turns into the row, then the player (one register)
            if (button <= 6 && button != -1) {
                --button;
                if (button >= DAT_EnemyArrayIndex) {
                    DAT_PencilRenderCore.drawBorderBox(
                        DAT_ButtonX, DAT_ButtonY, DAT_ButtonX + 71, DAT_ButtonY + 71, COL_BLACK.shortValue);
                } else {
                    button = DAT_RequestedGoodsByWhoArray[button + 1];
                    int ai = 0;
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[button] == -1) {
                        ai = DAT_GameSynchronyState.currentAIArray[button];
                    }
                    DAT_TextureRenderCoreObject.renderGM(
                        OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, button + 546, DAT_ButtonX, DAT_ButtonY);
                    if (ai == 0) {
                        // a human: the lord's icon, or the own face
                        if (DAT_GameCore.lordIcons[button] == 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 539, DAT_ButtonX, DAT_ButtonY);
                        } else if (DAT_GameCore.lordIcons[button] == 1) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 540, DAT_ButtonX, DAT_ButtonY);
                        } else if (DAT_TextureRenderCoreObject.bitmapFaceSizes[button + 19] > 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 541, DAT_ButtonX, DAT_ButtonY);
                            DAT_TextureRenderCoreObject.drawBitmapFace(button + 19, DAT_ButtonX + 4, DAT_ButtonY + 4);
                        }
                    } else {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, ai + 522, DAT_ButtonX, DAT_ButtonY);
                    }
                    if (DAT_ButtonCurrentlyInteracting) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                            514, DAT_ButtonX - 6, DAT_ButtonY - 6, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 513,
                            0);
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                            574, DAT_ButtonX - 10, DAT_ButtonY - 8, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 575,
                            0);
                        // "Attack"
                        DAT_00df5200 = OpenSHC::DE::SHCDE::TEXT_ALLIES;
                        DAT_00df51fc = 10;
                        DAT_00df51f8 = button;
                    }
                }
            }
            if (button != -1) {
                return;
            }
            // -1 draws the tooltip set by the hovered button, for a portrait with the player's name
            if (DAT_00df5200 == 0) {
                return;
            }
            int const x = DAT_ButtonX;
            int const y = DAT_ButtonY;
            DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            DAT_TextManagerObject.renderInGameTextWithShadow(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    (OpenSHC::DE::SHCDE::eTextSections)DAT_00df5200, DAT_00df51fc),
                x, y, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 17, FALSE, 0);
            if (DAT_00df51fc == 10) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_00df51f8] != -1) {
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_GameSynchronyState.DAT_PlayerNames[DAT_00df51f8], x + 5, y, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 17, TRUE, 0);
                    DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    return;
                }
                // the AI's name
                DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(
                    OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM,
                    DAT_GameSynchronyState.currentAIArray[DAT_00df51f8] * 8
                        + DAT_GameSynchronyState.aiVariationArray[DAT_00df51f8] + 103,
                    x + 5, y, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 17, TRUE);
            }
            DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        }

    }
}
}

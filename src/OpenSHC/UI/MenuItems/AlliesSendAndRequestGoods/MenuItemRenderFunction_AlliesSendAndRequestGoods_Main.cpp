#include "../AlliesSendAndRequestGoods.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RequestedGoodsByWhoArray.hpp"
#include "OpenSHC/Globals/DAT_SentOrRequestedGoodsAmount.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ADA90
        // FUNCTION: STRONGHOLDCRUSADER 0x004AD920
        void AlliesSendAndRequestGoods::MenuItemRenderFunction_AlliesSendAndRequestGoods_Main(int actionParam)
        {
            // a resource's button: its picture, pressed or not, and how much of it the player has
            if (actionParam <= 20) {
                int xOffset = 0;
                if (actionParam == 6 || actionParam == 11 || actionParam == 20) {
                    xOffset = 8;
                }
                // from the button's number to the resource's: two numbers are skipped, and 14 stands for 23
                if (actionParam >= 4) {
                    ++actionParam;
                }
                if (actionParam >= 6) {
                    ++actionParam;
                }
                if (actionParam == 14) {
                    actionParam = 23;
                }
                // the call stands in each arm (one call with the picture chosen in it measures lower)
                if (!DAT_ButtonCurrentlyInteracting) {
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, actionParam * 2 + 617,
                        DAT_ButtonX + xOffset, DAT_ButtonY);
                } else {
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, actionParam * 2 + 618,
                        DAT_ButtonX + xOffset, DAT_ButtonY);
                }
                // the partial pitch's slot shows the pitch count
                if (actionParam + 1 == OpenSHC::Game::Resources::RT_PARTIALPITCH) {
                    --actionParam;
                }
                DAT_TextManagerObject.renderNumberWithShadow(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .currentResources[actionParam + 1],
                    DAT_ButtonX + 21, DAT_ButtonY + 40, OpenSHC::Text::TTA_CENTER,
                    OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 19, FALSE, 0);
            } else if (actionParam == 21) {
                // the gold button
                if (!DAT_ButtonCurrentlyInteracting) {
                    DAT_TextureRenderCoreObject.renderGM(
                        OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 645, DAT_ButtonX, DAT_ButtonY);
                } else {
                    DAT_TextureRenderCoreObject.renderGM(
                        OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 646, DAT_ButtonX, DAT_ButtonY);
                }
                DAT_TextManagerObject.renderNumberWithShadow(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .currentResources[OpenSHC::Game::Resources::RT_GOLD],
                    DAT_ButtonX + 21, DAT_ButtonY + 20, OpenSHC::Text::TTA_CENTER,
                    OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 19, FALSE, 0);
                return;
            }
            if (actionParam == 40) {
                // the panel: a frame of 24-pixel pieces, a dark box in it, and what is being sent or asked for
                int const x = DAT_ButtonX;
                int const y = DAT_ButtonY;
                for (int row = 0; row < DAT_ButtonH; row += 24) {
                    int picture;
                    if (row == 0) {
                        picture = 1;
                    } else if (row == DAT_ButtonH - 24) {
                        picture = 13;
                    } else {
                        picture = 7;
                    }
                    for (int column = 0; column < 552; column += 24) {
                        // the left and right ends of every row, and all of the first and the last row
                        int piece = picture;
                        if (column != 0) {
                            if (column == 528) {
                                piece = picture + 2;
                            } else if (picture == 7) {
                                continue;
                            } else {
                                piece = picture + 1;
                            }
                        }
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                            piece, column + x, row + y, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, piece + 3, 0);
                    }
                }
                DAT_PencilRenderCore.drawBlendedBlackBox(x + 24, y + 24, x + 527, DAT_ButtonH - 25 + y, 20);
                int goods = DAT_RequestedGoodsByWhoArray[0];
                if (goods == 6) {
                    goods = 7;
                } else if (goods <= 0) {
                    // here and below y, x and the text index are taken before the text is looked up, in this order
                    int const textY = DAT_ButtonY + 36;
                    int const textX = DAT_ButtonX + 36;
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ALLIES, 13), textX,
                        textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                    return;
                }
                if (DAT_SentOrRequestedGoodsAmount == 0) {
                    DAT_TextureRenderCoreObject.renderGM(
                        OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, goods * 2 + 618, DAT_ButtonX + 36, DAT_ButtonY + 24);
                    int const textY = DAT_ButtonY + 36;
                    int const textX = DAT_ButtonX + 84;
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ALLIES, 14), textX,
                        textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                    return;
                }
                DAT_TextManagerObject.renderNumberWithShadow(DAT_SentOrRequestedGoodsAmount, DAT_ButtonX + 36,
                    DAT_ButtonY + 36, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 17, FALSE, 0);
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, goods * 2 + 618,
                    DAT_TextManagerObject.currentXOffset + 46 + DAT_ButtonX, DAT_ButtonY + 24);
                int const textY = DAT_ButtonY + 36;
                int const textX = DAT_ButtonX + 96;
                int const nameIndex = DAT_RequestedGoodsByWhoArray[0] + 1;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GOODS, nameIndex),
                    textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, TRUE, 0);
                return;
            }
            // the amount buttons
            if (actionParam >= 100) {
                OpenSHC::UI::MenuItems::ButtonRenderers::RenderButtonImageWithBlending();
                return;
            }
            if (actionParam < 50) {
                return;
            }
            OpenSHC::UI::MenuItems::ButtonRenderers::
                RenderCurrentNotActiveButtonWithPossibleAlphaTexOnCurrentSurfaceUnk();
            if (actionParam == 50) {
                DAT_TextManagerObject.renderNumberWithShadow(10, DAT_ButtonX + 18, DAT_ButtonY + 16,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 17, FALSE, 0);
                return;
            }
            if (actionParam == 51) {
                DAT_TextManagerObject.renderNumberWithShadow(25, DAT_ButtonX + 15, DAT_ButtonY + 16,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 17, FALSE, 0);
                return;
            }
            if (actionParam == 52) {
                DAT_TextManagerObject.renderNumberWithShadow(100, DAT_ButtonX + 12, DAT_ButtonY + 16,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 17, FALSE, 0);
                return;
            }
            if (actionParam == 53) {
                DAT_TextManagerObject.renderNumberWithShadow(5, DAT_ButtonX + 21, DAT_ButtonY + 16,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 17, FALSE, 0);
                return;
            }
            if (actionParam == 54) {
                DAT_TextManagerObject.renderNumberWithShadow(500, DAT_ButtonX + 11, DAT_ButtonY + 16,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 17, FALSE, 0);
            }
        }

    }
}
}

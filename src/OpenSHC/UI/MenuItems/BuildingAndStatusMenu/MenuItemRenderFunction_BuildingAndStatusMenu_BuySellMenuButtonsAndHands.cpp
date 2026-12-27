#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465C30
            // FUNCTION: STRONGHOLDCRUSADER 0x00465A20
            void MenuItemRenderFunction_BuildingAndStatusMenu_BuySellMenuButtonsAndHands(int button)
            {
                // 2 and 3 are the hands, shown only while some goods may be sold.
                if (button == 2 || button == 3) {
                    DAT_ButtonUnknownZero = 1;
                    if (!DAT_GameState.anyGoodsAreAllowedForSale()) {
                        return;
                    }
                    DAT_ButtonUnknownZero = 0;
                    if (DAT_ButtonCurrentlyInteracting && button == 2) {
                        DAT_ButtonX -= 4;
                    }
                    OpenSHC::UI::MenuItems::ButtonRenderers::
                        MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                    return;
                }
                // 0 is buy and 1 is sell: the label and the price of the selected goods, centred on the button.
                // The text number stays written out as button + 5: a local for it moves the registers.
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                if (!DAT_ButtonCurrentlyInteracting) {
                    int const width
                        = DAT_TextManagerObject.computeTextWidth(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                     DE::SHCDE::TEXT_IN_TRADEPOST, button + 5),
                              17)
                        + 53;
                    // y before x, as the original loads them.
                    int const labelY = DAT_ButtonY + 11;
                    int const labelX = (DAT_ButtonW - width) / 2 + DAT_ButtonX;
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_IN_TRADEPOST, button + 5),
                        labelX, labelY, Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 0, 17, FALSE, 0);
                    int price;
                    if (button == 0) {
                        price = DAT_GameState.getBatchBuyPrice(DAT_GameSynchronyState.currentPlayerSlotID,
                            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .marketSelectedResourceType);
                    } else {
                        price = DAT_GameState.getSalesPrice(DAT_GameSynchronyState.currentPlayerSlotID,
                            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .marketSelectedResourceType);
                    }
                    // The x is written out again in both branches: labelX + 20 loses the match.
                    DAT_TextManagerObject.renderNumberToScreenWithBlend(price,
                        (DAT_ButtonW - width) / 2 + DAT_ButtonX + 20, DAT_ButtonY + 10, Text::TTA_LEFT, 0, 17, TRUE, 0);
                    return;
                }
                // Hovered: the same again (drawn once before the test, it loses the match), then the deal.
                int const width
                    = DAT_TextManagerObject.computeTextWidth(
                          DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_IN_TRADEPOST, button + 5),
                          17)
                    + 53;
                // y before x, as the original loads them.
                int const labelY = DAT_ButtonY + 11;
                int const labelX = (DAT_ButtonW - width) / 2 + DAT_ButtonX;
                DAT_TextManagerObject.renderInGameTextWithShadow(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_IN_TRADEPOST, button + 5),
                    labelX, labelY, Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 0, 17, FALSE, 0);
                int price;
                if (button == 0) {
                    price = DAT_GameState.getBatchBuyPrice(DAT_GameSynchronyState.currentPlayerSlotID,
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .marketSelectedResourceType);
                } else {
                    price = DAT_GameState.getSalesPrice(DAT_GameSynchronyState.currentPlayerSlotID,
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .marketSelectedResourceType);
                }
                DAT_TextManagerObject.renderNumberToScreenWithBlend(price, (DAT_ButtonW - width) / 2 + DAT_ButtonX + 20,
                    DAT_ButtonY + 10, Text::TTA_LEFT, 0, 17, TRUE, 0);
                // Before the fail test, as in the original; amount = 5 first and the call after it loses the match.
                int amount;
                if (button == 1) {
                    amount = DAT_GameState.getSellResourceAmount(DAT_GameSynchronyState.currentPlayerSlotID,
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .marketSelectedResourceType);
                } else {
                    amount = 5;
                }
                int const failState
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].storageMarketFailState;
                if (failState != Game::Player::Enums::SMFS_NONE) {
                    // Why the last deal failed, for a second: 9 "Not enough gold", 10 "Not enough goods", 13 to 18
                    // "No Granary built" to "No space in Armory".
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(DE::SHCDE::TEXT_IN_TRADEPOST, failState + 8,
                        DAT_MenuHandlerState.x + 220, DAT_MenuHandlerState.y + 579, Text::TTA_LEFT, 0, 18, FALSE);
                    // The call comes before the field load, as in the original.
                    DWORD const now = timeGetTime();
                    if ((int)(now
                            - DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .timeStorageMarketFailState)
                        > 1000) {
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].storageMarketFailState
                            = Game::Player::Enums::SMFS_NONE;
                    }
                    return;
                }
                // "Buy" or "Sell", the amount, the goods, the price, "gold"
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(DE::SHCDE::TEXT_IN_TRADEPOST, button + 5,
                    DAT_MenuHandlerState.x + 220, DAT_MenuHandlerState.y + 579, Text::TTA_LEFT, 0, 18, FALSE);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    amount, DAT_MenuHandlerState.x + 222, DAT_MenuHandlerState.y + 579, Text::TTA_LEFT, 0, 18, TRUE, 0);
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(DE::SHCDE::TEXT_GOODS,
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .marketSelectedResourceType,
                    DAT_MenuHandlerState.x + 224, DAT_MenuHandlerState.y + 579, Text::TTA_LEFT, 0, 18, TRUE);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    price, DAT_MenuHandlerState.x + 240, DAT_MenuHandlerState.y + 579, Text::TTA_LEFT, 0, 18, TRUE, 0);
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(DE::SHCDE::TEXT_IN_TRADEPOST, 12,
                    DAT_MenuHandlerState.x + 244, DAT_MenuHandlerState.y + 579, Text::TTA_LEFT, 0, 18, TRUE);
            }

        }
    }
}
}

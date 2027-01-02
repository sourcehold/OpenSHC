#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MarketStonksOrder.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::DE::SHCDE::eGM;
    using OpenSHC::DE::SHCDE::eTextSections;
    using OpenSHC::Game::Resources::ResourceType;
    using OpenSHC::IO::Graphics::GmID;
    using OpenSHC::Rendering::Colors::BGR24;
    using OpenSHC::Rendering::Enums::RenderTarget;
    using OpenSHC::Text::TextAlignment;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x0043CE30
    void BuildingMenus::RenderBuildingMenu_Marketplace_Stonks()
    {
        int blendStrengthOrPriceY = 0;
        BOOLEnum keepOffsetXOrTradeable = FALSE;
        int fontSizeOrPriceX = OPENSHC_LARGER_TEXT_FONT_SIZE;
        BGR24 color = 0;
        TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
        int yOrColumnX = DAT_MenuHandlerState.y + 468;
        int xOrRowY = DAT_MenuHandlerState.x + 25;
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        // "Here's what I sell and what they cost."
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_TRADEPOST, 1), xOrRowY,
            yOrColumnX, alignment, color, fontSizeOrPriceX, keepOffsetXOrTradeable, blendStrengthOrPriceY);
        for (int index = 0; index < 20; ++index) {
            ResourceType resourceType = (OpenSHC::Game::Resources::ResourceType)(DAT_MarketStonksOrder[index]);
            if (resourceType != ((ResourceType)0)) {
                if (index >= 13) {
                    yOrColumnX = index - 11;
                    xOrRowY = 100;
                } else if (index >= 10) {
                    yOrColumnX = index - 10;
                    xOrRowY = 100;
                } else {
                    yOrColumnX = index;
                    xOrRowY = 40;
                }
                yOrColumnX *= 47;
                keepOffsetXOrTradeable = DAT_GameState.isResourceTypeTradeable(resourceType);
                if (keepOffsetXOrTradeable != FALSE) {
                    ResourceType iconType = resourceType;
                    if (resourceType == OpenSHC::Game::Resources::RT_PITCH) {
                        iconType = OpenSHC::Game::Resources::RT_PARTIALPITCH;
                    }
                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .currentResources[resourceType]
                        <= -100) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                            (int)(iconType * 2 + 42), DAT_MenuHandlerState.x + 66 + yOrColumnX,
                            DAT_MenuHandlerState.y + 447 + xOrRowY, 16);
                    } else {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                            (int)(iconType * 2 + 42), DAT_MenuHandlerState.x + 66 + yOrColumnX,
                            DAT_MenuHandlerState.y + 447 + xOrRowY);
                    }
                    if (index == 10) {
                        yOrColumnX -= 10;
                    } else if (index == 11) {
                        yOrColumnX -= 6;
                    } else if (index == 2) {
                        yOrColumnX += 4;
                    } else if (index == 3) {
                        yOrColumnX -= 2;
                    } else if (index == 4) {
                        yOrColumnX += 2;
                    } else if (index == 12) {
                        yOrColumnX += 4;
                    } else if ((index == 13) || (index == 14)) {
                        yOrColumnX -= 2;
                    }
#ifdef OPENSHC_LOCALIZED
                    // every other good's prices in white, a size larger and a pixel closer together
                    color = 12775659;
                    if (index & 1) {
                        color = 0xffffff;
                    }
#endif
                    blendStrengthOrPriceY = DAT_MenuHandlerState.y + xOrRowY + 485;
                    fontSizeOrPriceX = DAT_MenuHandlerState.x + yOrColumnX + 70;
#ifdef OPENSHC_LOCALIZED
                    int price = DAT_GameState.getBuyPriceForOneUnit(resourceType);
                    DAT_TextManagerObject.renderNumberWithShadow(price, fontSizeOrPriceX, blendStrengthOrPriceY,
                        OpenSHC::Text::TTA_LEFT, color, 0, 19, FALSE, 0);
                    DAT_TextManagerObject.renderInGameTextWithShadow(S_SLASH_FORWARD_005A277C,
                        DAT_MenuHandlerState.x + 69 + yOrColumnX, DAT_MenuHandlerState.y + 485 + xOrRowY,
                        OpenSHC::Text::TTA_LEFT, color, 0, 19, TRUE, 0);
                    blendStrengthOrPriceY = DAT_MenuHandlerState.y + xOrRowY + 485;
                    fontSizeOrPriceX = DAT_MenuHandlerState.x + yOrColumnX + 68;
                    price = DAT_GameState.getSalePriceOfGood(resourceType);
                    DAT_TextManagerObject.renderNumberWithShadow(
                        price, fontSizeOrPriceX, blendStrengthOrPriceY, OpenSHC::Text::TTA_LEFT, color, 0, 19, TRUE, 0);
#else
                    int price = DAT_GameState.getBuyPriceForOneUnit(resourceType);
                    DAT_TextManagerObject.renderNumberWithShadow(price, fontSizeOrPriceX, blendStrengthOrPriceY,
                        OpenSHC::Text::TTA_LEFT, 12775659, 0, 18, FALSE, 0);
                    DAT_TextManagerObject.renderInGameTextWithShadow(S_SLASH_FORWARD_005A277C,
                        DAT_MenuHandlerState.x + 70 + yOrColumnX, DAT_MenuHandlerState.y + 485 + xOrRowY,
                        OpenSHC::Text::TTA_LEFT, 12775659, 0, 18, TRUE, 0);
                    blendStrengthOrPriceY = DAT_MenuHandlerState.y + xOrRowY + 485;
                    fontSizeOrPriceX = DAT_MenuHandlerState.x + yOrColumnX + 70;
                    price = DAT_GameState.getSalePriceOfGood(resourceType);
                    DAT_TextManagerObject.renderNumberWithShadow(price, fontSizeOrPriceX, blendStrengthOrPriceY,
                        OpenSHC::Text::TTA_LEFT, 12775659, 0, 18, TRUE, 0);
#endif
                }
            }
        }
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }

}
}

#include "../Menu.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/COL_GREYISH_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    using namespace OpenSHC::UI::Enums;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F6830
    // FUNCTION: STRONGHOLDCRUSADER 0x004F64A0
    void Menu::renderConstructionMenu()
    {
        DWORD const now = timeGetTime();
        MenuItem* const item = this->hoveredItem;
        // the text's index is the low word of textMessageLookupIndex, read as a dword and masked, as the original does
        int const indexMask = 0xffff;
        if (item != NULL && (*(int*)&item->textMessageLookupIndex & indexMask) != 0) {
            // in the building menus, only these tabs show texts
            if (DAT_GameCore.currentMenuViewType != MVT_BUILDING_AND_STATUS_MENU
                || DAT_GameCore.activeMenuTab.tabType == BASMTT_BARRACKS_OR_MPMENU_MODEM
                || DAT_GameCore.activeMenuTab.tabType == BASMTT_MERCENARYPOST
                || DAT_GameCore.activeMenuTab.tabType == BASMTT_TOWER
                || DAT_GameCore.activeMenuTab.tabType == BASMTT_GATEHOUSE
                || DAT_GameCore.activeMenuTab.tabType == BASMTT_ENGINEERSGUILD
                || DAT_GameCore.activeMenuTab.tabType == BASMTT_TUNNELERSGUILD
                || DAT_GameCore.activeMenuTab.tabType == BASMTT_CATHEDRAL) {
                int const index = *(int*)&item->textMessageLookupIndex & indexMask;
                // each case stores and returns on its own: a shared store after a break loses the match
                switch (DAT_RenderingDefinedData.TextMessageLookupTable[index].messageType) {
                case TMBLLSTE_NONE:
                    return;
                case TMBLLSTE_BUTTON_TEXT:
                    if (DAT_GameCore.settingBubbleHelp) {
                        DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(1,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textGroupIndex,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textIndexInGroup,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].associatedType.buttonText, 50, -1);
                    }
                    this->tooltipState = 0;
                    return;
                case TMBLLSTE_MULTILINE_BUTTON_TEXT:
                    if (DAT_GameCore.settingBubbleHelp) {
                        DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(13,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textGroupIndex,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textIndexInGroup,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].associatedType.buildingType, 50, -1);
                    }
                    this->tooltipState = 0;
                    return;
                case TMBLLSTE_MENU_DESCRIPTION_TEXT:
                    DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(7,
                        DAT_RenderingDefinedData.TextMessageLookupTable[index].textGroupIndex,
                        DAT_RenderingDefinedData.TextMessageLookupTable[index].textIndexInGroup,
                        DAT_RenderingDefinedData.TextMessageLookupTable[index].associatedType.buildingType, 50, -1);
                    this->tooltipState = 0;
                    return;
                case TMBLLSTE_BUILDING_TEXT:
                    if (DAT_GameCore.settingBubbleHelp) {
                        DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(2,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textGroupIndex,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textIndexInGroup,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].associatedType.buildingType, 50, -1);
                    }
                    this->tooltipState = 0;
                    return;
                case TMBLLSTE_WALL_TEXT:
                    if (DAT_GameCore.settingBubbleHelp) {
                        DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(4,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textGroupIndex,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textIndexInGroup,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].associatedType.buildingType, 50, -1);
                    }
                    this->tooltipState = 0;
                    return;
                case TMBLLSTE_UNKNOWN_9:
                    if (DAT_GameCore.settingBubbleHelp) {
                        DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(9,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textGroupIndex,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textIndexInGroup,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].associatedType.buildingType, 50, -1);
                    }
                    this->tooltipState = 0;
                    return;
                case TMBLLSTE_POPULARITY_HELP_TEXT:
                    if (DAT_GameCore.settingBubbleHelp) {
                        DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(3,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textGroupIndex,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textIndexInGroup,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].associatedType.buildingType, 50, -1);
                    }
                    this->tooltipState = 0;
                    return;
                case TMBLLSTE_UNITS_AND_WEAPONS_TEXT:
                    DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(6,
                        DAT_RenderingDefinedData.TextMessageLookupTable[index].textGroupIndex,
                        DAT_RenderingDefinedData.TextMessageLookupTable[index].textIndexInGroup,
                        DAT_RenderingDefinedData.TextMessageLookupTable[index].associatedType.unitsAndWeaponsType, 50,
                        -1);
                    this->tooltipState = 0;
                    return;
                case TMBLLSTE_MERCENARY_UNIT_TEXT:
                    DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(12,
                        DAT_RenderingDefinedData.TextMessageLookupTable[index].textGroupIndex,
                        DAT_RenderingDefinedData.TextMessageLookupTable[index].textIndexInGroup,
                        DAT_RenderingDefinedData.TextMessageLookupTable[index].associatedType.buildingType, 50, -1);
                    this->tooltipState = 0;
                    return;
                case TMBLLSTE_REPAIR_COST_TEXT:
                    if (DAT_GameCore.settingBubbleHelp) {
                        DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(8,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textGroupIndex,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textIndexInGroup,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].associatedType.buildingType, 50, -1);
                    }
                    this->tooltipState = 0;
                    return;
                case TMBLLSTE_SELECTION_SLOT_TEXT:
                    if (DAT_GameCore.settingBubbleHelp) {
                        DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(10,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textGroupIndex,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textIndexInGroup,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].associatedType.buildingType, 50, -1);
                    }
                    this->tooltipState = 0;
                    return;
                case TMBLLSTE_GUILD_AND_MONK_UNIT_TEXT:
                    if (DAT_GameCore.settingBubbleHelp) {
                        DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(11,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textGroupIndex,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].textIndexInGroup,
                            DAT_RenderingDefinedData.TextMessageLookupTable[index].associatedType.buildingType, 50, -1);
                    }
                    this->tooltipState = 0;
                    return;
                default:
                    // the tooltip, once the mouse has rested on the item for 200 ms
                    if (DAT_MouseState.leftClickState || DAT_MouseState.rightClickState || DAT_MouseState.midClickState
                        || !DAT_GameCore.settingBubbleHelp) {
                        break;
                    }
                    if (this->tooltipState == 0) {
                        this->tooltipState = 1;
                        this->tooltipHoverStartTime = now;
                        this->mouseXScreenSpace = DAT_MouseState.screenSpaceX;
                        this->mouseYScreenSpace = DAT_MouseState.screenSpaceY;
                        return;
                    }
                    if (this->tooltipState == 1 && DAT_MouseState.screenSpaceX == this->mouseXScreenSpace
                        && DAT_MouseState.screenSpaceY == this->mouseYScreenSpace) {
                        if ((int)(now - this->tooltipHoverStartTime) <= 200) {
                            return;
                        }
                        this->tooltipState = 2;
                        // masked again here, as the original does (reusing index: quick_diff 0.9559 -> 0.8883)
                        this->textIndexInGroup
                            = DAT_RenderingDefinedData
                                  .TextMessageLookupTable[(*(int*)&item->textMessageLookupIndex & indexMask)]
                                  .textIndexInGroup;
                        this->textGroupIndex
                            = DAT_RenderingDefinedData
                                  .TextMessageLookupTable[(*(int*)&item->textMessageLookupIndex & indexMask)]
                                  .textGroupIndex;
                        // "Resume Game" while the game is paused
                        if (this->textIndexInGroup == 302
                            && this->textGroupIndex == OpenSHC::DE::SHCDE::TEXT_BUBBLE_HELP_TEXT
                            && DAT_GameCore.gameSuspended == 1) {
                            this->textGroupIndex = OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS;
                            this->textIndexInGroup = 10;
                        }
                        this->lastHoveredItem_0x3c = item;
                        return;
                    }
                    if (this->tooltipState == 2 && this->lastHoveredItem_0x3c == item) {
                        TCHAR* const text = DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            (OpenSHC::DE::SHCDE::eTextSections)this->textGroupIndex, this->textIndexInGroup);
                        int const width = DAT_TextManagerObject.computeTextWidth(text, OPENSHC_TOOLTIP_FONT_SIZE);
                        // hoverTextX in both branches (one store before the test: quick_diff 0.9559 -> 0.9046)
                        if (DAT_GameCore.currentMenuViewType != MVT_MISSION_FINISHED_TRANSITION
                            && DAT_GameCore.currentMenuViewType != MVT_GAME_LOST) {
                            this->hoverTextX = DAT_MouseState.screenSpaceX - width / 2 + 8;
                            this->hoverTextY = DAT_MouseState.screenSpaceY - 68;
                        } else {
                            this->hoverTextX = DAT_MouseState.screenSpaceX - width / 2 + 8;
                            this->hoverTextY = DAT_MouseState.screenSpaceY + 16;
                        }
                        if (this->hoverTextY + 23 > DAT_WindowAndDirectDraw.resolutionY) {
                            this->hoverTextY = DAT_MouseState.screenSpaceY - 23;
                        }
                        if (this->hoverTextX + width + 20 > DAT_WindowAndDirectDraw.resolutionX) {
                            this->hoverTextX = DAT_WindowAndDirectDraw.resolutionX - width - 20;
                        }
                        if (this->hoverTextX < 0) {
                            this->hoverTextX = 0;
                        }
                        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                        DAT_PencilRenderCore.dimBox(
                            this->hoverTextX, this->hoverTextY, this->hoverTextX + width + 18, this->hoverTextY + 26);
                        DAT_PencilRenderCore.drawBorderBox(this->hoverTextX - 1, this->hoverTextY - 1,
                            this->hoverTextX + width + 19, this->hoverTextY + 27, COL_GREYISH_YELLOW.shortValue);
                        DAT_TextManagerObject.renderTextToScreen(text, this->hoverTextX + 11, this->hoverTextY + 3,
                            OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, OPENSHC_TOOLTIP_FONT_SIZE,
                            FALSE, 0);
                        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                        return;
                    }
                    break;
                }
            }
        }
        this->tooltipState = 0;
    }

}
}

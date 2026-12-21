// Best raw score kept for SHC_3BB0A8C1_0x004F4290 handleMenuElementsCallbacks: 86.5% (reccmp, build of 58cc5bfcdf),
// source as of 58cc5bfcdf (src/OpenSHC/UI/MenuItem/handleMenuElementsCallbacks.cpp). Replaced in the commit that added
// this file by the volatile y read in the hover test (raw 85.5, kind 0.9885 -> 0.9893, delta 5 -> 2). Not built: see status/best-raw/README.md.

#include "../MenuItem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Rendering/Enums/GmDataIndex.hpp"
#include "OpenSHC/UI/Enums/MenuItemRenderFunctionType.hpp"
#include "OpenSHC/UI/Enums/MenuItemType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/BOOL_CurrentMenuClickState.hpp"
#include "OpenSHC/Globals/DAT_00ed31d0.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_ScrollingHandler.hpp"
#include "OpenSHC/Globals/DAT_StopHandlingMenuItems.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::Audio::SFX::SoundEffectID;
    using OpenSHC::Rendering::Enums::GmDataIndex;
    using OpenSHC::UI::Enums::MenuItemRenderFunctionType;
    using OpenSHC::UI::Enums::MenuItemType;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x004F4290
    int MenuItem::handleMenuElementsCallbacks()
    {
        MenuItemTypeInt const type = this->menuItemType & OpenSHC::UI::Enums::MIT_MENU_ITEM_TYPE_ID_MASK;
        if (this->isDeactivated_0x36 || this->isDisabled) {
            return 0;
        }
        this->hovering = 0;
        if (type == ((MenuItemType)0)) {
            (*this->menuItemActionHandler.simple)(this->callbackParameter.parameter);
            return 0;
        }
        if (type == ((MenuItemType)1) && DAT_ScrollingHandler.isScrolling_0x0) {
            (*this->menuItemActionHandler.simple)(this->callbackParameter.parameter);
            return 0;
        }
        if (this->clicked
            && (int)(timeGetTime() - this->secondItemTypeData.buttonState.clickTimestamp_0x4)
                > this->menuPointer->clickHighlightDuration) {
            this->clicked = 0;
        }
        if (type != OpenSHC::UI::Enums::MIT_SLIDER && type != OpenSHC::UI::Enums::MIT_SCROLLBAR) {
            DAT_StopHandlingMenuItems = 1;
            if (!DAT_MouseState.isMouseInsideBox(this->menuPointer->xPosition + this->position.position.x,
                    this->menuPointer->yPosition + this->position.position.y, this->itemWidth, this->itemHeight)) {
                return 0;
            }
            DAT_MenuHandlerState.isMouseOverMenuItem_0x3c = 1;
            DAT_ButtonX = this->menuPointer->xPosition + this->position.position.x;
            DAT_ButtonY = this->menuPointer->yPosition + this->position.position.y;
            BOOL_CurrentMenuClickState = (BOOLEnum)this->clicked;
            if (this->menuItemRenderFunctionType == OpenSHC::UI::Enums::MIRFT_GM_DATA_IMAGE
                && (this->firstItemTypeData.gmDataIndex & OpenSHC::Rendering::Enums::GDI_USE_PIXEL_MOUSE_HIT_CHECK)
                    != OpenSHC::Rendering::Enums::GDI_NONE_0) {
                DAT_CurrentButtonGmDataIndex = this->firstItemTypeData.gmDataIndex & 0x7fffff;
                DAT_ButtonCurrentlyInteracting = (BOOLEnum)(this->hovering | this->clicked);
                DAT_CurrentButtonPictureInGm = this->secondItemTypeData.buttonState.currentButtonPictureInGm_0xc;
                if (!AlphaAndButtonSurfaceObj.isMouseOnOpaqueButtonPixel()) {
                    return 0;
                }
            }
            if (*(int*)&this->textMessageLookupIndex != -1 && !DAT_MenuModalComposition1.isMouseOverPassThroughModal) {
                this->menuPointer->hoveredItem = this;
            }
            if (this->menuPointer->lastHoveredItem_0x3c != this && !this->menuPointer->hoverSoundPlayed) {
                int const sound = this->textMessageLookupIndex.hoverSound;
                if (sound != 1) {
                    if (sound >= 2 && sound <= 7) {
                        this->menuPointer->lastHoveredItem_0x3c = this;
                        DAT_SFXState.scheduleSFX((SoundEffectID)(this->textMessageLookupIndex.hoverSound + 127));
                        this->menuPointer->hoverSoundPlayed = 1;
                    }
                } else {
                    this->menuPointer->lastHoveredItem_0x3c = this;
                    DAT_SFXState.scheduleSFX(((SoundEffectID)136));
                    this->menuPointer->hoverSoundPlayed = 1;
                }
            }
            this->hovering = 1;
            if (type == OpenSHC::UI::Enums::MIT_RIGHT_CLICK_BUTTON) {
                if (DAT_MouseState.rightClickStart) {
                    DWORD const now = timeGetTime();
                    this->secondItemTypeData.buttonState.clickTimestamp_0x4 = now;
                    this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0 = now;
                    this->clicked = 1;
                    BOOL_CurrentMenuClickState = TRUE;
                    (*this->menuItemActionHandler.simple)(this->callbackParameter.parameter);
                    this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue = 0;
                    this->clicked = (short)BOOL_CurrentMenuClickState;
                    return DAT_StopHandlingMenuItems;
                }
                return 0;
            }
            if (DAT_MouseState.leftClickStart) {
                DWORD const now = timeGetTime();
                this->secondItemTypeData.buttonState.clickTimestamp_0x4 = now;
                this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0 = now;
                this->clicked = 1;
                BOOL_CurrentMenuClickState = TRUE;
                (*this->menuItemActionHandler.simple)(this->callbackParameter.parameter);
                this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue = 0;
                this->clicked = (short)BOOL_CurrentMenuClickState;
                return DAT_StopHandlingMenuItems;
            }
            if (DAT_MouseState.leftClickState && type == ((MenuItemType)2)) {
                DWORD const now = timeGetTime();
                this->secondItemTypeData.buttonState.clickTimestamp_0x4 = now;
                int const elapsed = now - this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0;
                this->clicked = 1;
                BOOL_CurrentMenuClickState = TRUE;
                if (elapsed < 40) {
                    return 0;
                }
                this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0
                    = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
                this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue++;
                if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue >= 100) {
                    this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue = 99;
                }
                DAT_00ed31d0 = this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue;
                if (DAT_UIDragDropDefinedData
                        .UI_DragTicks[this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue]
                    == 0) {
                    return 0;
                }
                (*this->menuItemActionHandler.simple)(this->callbackParameter.parameter);
                this->clicked = (short)BOOL_CurrentMenuClickState;
                this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue = DAT_00ed31d0;
                return DAT_StopHandlingMenuItems;
            }
            if (DAT_MouseState.draggingStopped && type == ((MenuItemType)10)) {
                DWORD const now = timeGetTime();
                this->secondItemTypeData.buttonState.clickTimestamp_0x4 = now;
                this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0 = now;
                this->clicked = 1;
                BOOL_CurrentMenuClickState = TRUE;
                (*this->menuItemActionHandler.simple)(this->callbackParameter.parameter);
                this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue = 0;
                this->clicked = (short)BOOL_CurrentMenuClickState;
                DAT_StopHandlingMenuItems = 0;
                return 0;
            }
            if (this->menuItemRenderFunctionType != ((MenuItemRenderFunctionType)2)) {
                return 0;
            }
            int direction;
            if (DAT_MouseState.scrollEventData == 7) {
                direction = 2;
            } else if (DAT_MouseState.scrollEventData == 8) {
                direction = 1;
            } else {
                return 0;
            }
            DWORD const now = timeGetTime();
            this->secondItemTypeData.buttonState.clickTimestamp_0x4 = now;
            this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0 = now;
            this->clicked = 1;
            BOOL_CurrentMenuClickState = TRUE;
            if (DAT_MouseState.midClickState) {
                for (int i = 100; i != 0; i--) {
                    (*this->menuItemActionHandler.simple)(direction);
                }
            } else {
                for (int i = 10; i != 0; i--) {
                    (*this->menuItemActionHandler.simple)(direction);
                }
            }
            this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue = 0;
            this->clicked = (short)BOOL_CurrentMenuClickState;
            return DAT_StopHandlingMenuItems;
        }
        if (this->menuPointer->one) {
            (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 1,
                &this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0,
                &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
                &this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue);
            int const lowest = this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0;
            this->secondItemTypeData.buttonState.currentButtonPictureInGm_0xc = -1000;
            if (this->secondItemTypeData.buttonState.clickTimestamp_0x4 < lowest) {
                this->secondItemTypeData.buttonState.clickTimestamp_0x4 = lowest;
            }
            if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue < lowest) {
                this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue = lowest;
            }
            int const highest = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
            if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue > highest) {
                this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue = highest;
            }
            return 0;
        }
        if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
            < this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0) {
            this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                = this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0;
        }
        if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
            > this->secondItemTypeData.buttonState.clickTimestamp_0x4) {
            this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
        }
        (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 4,
            &this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0,
            &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
            &this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue);
        if (DAT_MouseState.scrollEventData == 7) {
            (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 6,
                &this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0,
                &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
                &this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue);
        } else if (DAT_MouseState.scrollEventData == 8) {
            (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 5,
                &this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0,
                &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
                &this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue);
        }
        int const lowest = this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0;
        if (this->secondItemTypeData.buttonState.clickTimestamp_0x4 < lowest) {
            this->secondItemTypeData.buttonState.clickTimestamp_0x4 = lowest;
        }
        if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue < lowest) {
            this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue = lowest;
        }
        int const highest = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
        if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue > highest) {
            this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue = highest;
        }
        if (!DAT_MouseState.leftClickStart && !DAT_MouseState.leftClickState) {
            this->secondItemTypeData.buttonState.currentButtonPictureInGm_0xc = -1000;
            return 0;
        }
        int offset = 0;
        int insideThumb = 0;
        int mouse = DAT_MouseState.screenSpaceX;
        int size = this->itemWidth;
        int left = this->menuPointer->xPosition + this->position.position.x;
        int start = left;
        if (type == OpenSHC::UI::Enums::MIT_SCROLLBAR) {
            mouse = DAT_MouseState.screenSpaceY;
            start = this->menuPointer->yPosition + this->position.position.y;
            size = this->itemHeight;
        }
        int thumb = size;
        int const range = highest - lowest;
        if (range > 0) {
            thumb = size / (range + 1);
            if (thumb <= this->firstItemTypeData.itemsToSkip) {
                thumb = this->firstItemTypeData.itemsToSkip;
            }
            offset
                = ((this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue - lowest) * (size - thumb)) / range;
        }
        if (DAT_MouseState.isMouseInsideBox(
                left, this->menuPointer->yPosition + this->position.position.y, this->itemWidth, this->itemHeight)) {
            this->hovering = 1;
        }
        // The volatile reads keep MSVC from hoisting the x/y sums above this branch. The original
        // shares only the menuPointer load and adds the position in each arm.
        if (type == OpenSHC::UI::Enums::MIT_SLIDER) {
            if (DAT_MouseState.isMouseInsideBox(
                    this->menuPointer->xPosition + *(int volatile*)&this->position.position.x + offset,
                    this->menuPointer->yPosition + *(int volatile*)&this->position.position.y, thumb,
                    this->itemHeight)) {
                insideThumb = 1;
            }
        } else {
            if (DAT_MouseState.isMouseInsideBox(this->menuPointer->xPosition + this->position.position.x,
                    this->menuPointer->yPosition + this->position.position.y + offset, this->itemWidth, thumb)) {
                insideThumb = 1;
            }
        }
        if (DAT_MouseState.leftClickStart) {
            if (!this->hovering) {
                return 0;
            }
            if (insideThumb) {
                this->secondItemTypeData.buttonState.currentButtonPictureInGm_0xc = mouse - start - offset;
                if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                    < this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0) {
                    this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                        = this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0;
                }
                if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                    > this->secondItemTypeData.buttonState.clickTimestamp_0x4) {
                    this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                        = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
                }
                (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 3,
                    &this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0,
                    &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
                    &this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue);
            } else if (mouse < start + offset) {
                insideThumb = ((this->secondItemTypeData.buttonState.clickTimestamp_0x4
                                   - this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0)
                                  * thumb)
                    / (size - thumb);
                if (!insideThumb) {
                    insideThumb = 1;
                }
                (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 7,
                    &this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0,
                    &this->secondItemTypeData.buttonState.clickTimestamp_0x4, &insideThumb);
                this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue -= insideThumb;
                if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                    < this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0) {
                    this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                        = this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0;
                }
                (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 2,
                    &this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0,
                    &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
                    &this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue);
            } else {
                insideThumb = ((this->secondItemTypeData.buttonState.clickTimestamp_0x4
                                   - this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0)
                                  * thumb)
                    / (size - thumb);
                if (!insideThumb) {
                    insideThumb = 1;
                }
                (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 7,
                    &this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0,
                    &this->secondItemTypeData.buttonState.clickTimestamp_0x4, &insideThumb);
                this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue += insideThumb;
                if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                    > this->secondItemTypeData.buttonState.clickTimestamp_0x4) {
                    this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                        = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
                }
                (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 2,
                    &this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0,
                    &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
                    &this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue);
            }
            int const lowest2 = this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0;
            if (this->secondItemTypeData.buttonState.clickTimestamp_0x4 < lowest2) {
                this->secondItemTypeData.buttonState.clickTimestamp_0x4 = lowest2;
            }
            if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue < lowest2) {
                this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue = lowest2;
            }
            if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                > this->secondItemTypeData.buttonState.clickTimestamp_0x4) {
                this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                    = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
            }
            return 0;
        }
        if (!DAT_MouseState.leftClickState) {
            return 0;
        }
        if (this->secondItemTypeData.buttonState.currentButtonPictureInGm_0xc <= -1000) {
            return 0;
        }
        int const steps = this->secondItemTypeData.buttonState.clickTimestamp_0x4
            - this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0;
        if (steps <= 0) {
            return 0;
        }
        this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
            = (((size - thumb) / steps / 2 - this->secondItemTypeData.buttonState.currentButtonPictureInGm_0xc - start
                   + mouse)
                  * steps)
                / (size - thumb)
            + this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0;
        if (this->secondItemTypeData.buttonState.clickTimestamp_0x4
            < this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0) {
            this->secondItemTypeData.buttonState.clickTimestamp_0x4
                = this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0;
        }
        if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
            < this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0) {
            this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                = this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0;
        }
        if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
            > this->secondItemTypeData.buttonState.clickTimestamp_0x4) {
            this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
        }
        (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 3,
            &this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0,
            &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
            &this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue);
        if (this->secondItemTypeData.buttonState.clickTimestamp_0x4
            < this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0) {
            this->secondItemTypeData.buttonState.clickTimestamp_0x4
                = this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0;
        }
        if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
            < this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0) {
            this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                = this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0;
        }
        if (this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
            > this->secondItemTypeData.buttonState.clickTimestamp_0x4) {
            this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue
                = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
        }
        return 0;
    }

}
}

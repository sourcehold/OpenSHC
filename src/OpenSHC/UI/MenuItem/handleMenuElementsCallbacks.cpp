#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/MenuItem.func.hpp"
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
        MenuItemTypeInt const type = this->menuItemType & OpenSHC::UI::Enums::MIT_MENU_ITEM_TYPE_ID_PARTUnk;
        if (this->iconDeactivatedUnk_0x36 || this->unknownZero) {
            return 0;
        }
        this->hovering = 0;
        if (type == ((MenuItemType)0)) {
            (*this->menuItemActionHandler.simple)(this->callbackParameter.parameter);
            return 0;
        }
        if (type == ((MenuItemType)1) && DAT_ScrollingHandler::instance.isScrolling_0x0) {
            (*this->menuItemActionHandler.simple)(this->callbackParameter.parameter);
            return 0;
        }
        if (this->clicked
            && (int)(timeGetTime() - this->secondItemTypeData.buttonState.clickTimestamp_0x4)
                > this->menuPointer->thousand) {
            this->clicked = 0;
        }
        if (type != OpenSHC::UI::Enums::MIT_SLIDERUnk && type != OpenSHC::UI::Enums::MIT_SCROLLBARUnk) {
            DAT_StopHandlingMenuItems::instance = 1;
            if (!MACRO_CALL_MEMBER(OpenSHC::Input::MouseState_Func::isMouseInsideBox, DAT_MouseState::ptr)(
                    this->menuPointer->xPosition + this->position.position.x,
                    this->menuPointer->yPosition + this->position.position.y, this->itemWidth, this->itemHeight)) {
                return 0;
            }
            DAT_MenuHandlerState::instance.field_0x3c = 1;
            DAT_ButtonX::instance = this->menuPointer->xPosition + this->position.position.x;
            DAT_ButtonY::instance = this->menuPointer->yPosition + this->position.position.y;
            BOOL_CurrentMenuClickState::instance = (BOOLEnum)this->clicked;
            if (this->menuItemRenderFunctionType == OpenSHC::UI::Enums::MIRFT_GM_DATA_IMAGE
                && (this->firstItemTypeData.gmDataIndex & OpenSHC::Rendering::Enums::GDI_USE_PIXEL_MOUSE_HIT_CHECKUnk)
                    != OpenSHC::Rendering::Enums::GDI_NONE_0) {
                DAT_CurrentButtonGmDataIndex::instance = this->firstItemTypeData.gmDataIndex & 0x7fffff;
                DAT_ButtonCurrentlyInteracting::instance = (BOOLEnum)(this->hovering | this->clicked);
                DAT_CurrentButtonPictureInGm::instance
                    = this->secondItemTypeData.buttonState.currentButtonPictureInGm_0xc;
                if (!MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::AlphaAndButtonSurface_Func::isMouseOnButtonImageUnk,
                        AlphaAndButtonSurfaceObj::ptr)()) {
                    return 0;
                }
            }
            if (*(int*)&this->textMessageLookupIndex != -1 && !DAT_MenuModalComposition1::instance.mbr_0x78) {
                this->menuPointer->hoveredItem = this;
            }
            if (this->menuPointer->someMenuItemPtr_0x3c != this && !this->menuPointer->field_0x40) {
                int const sound = this->textMessageLookupIndex.field_0x2;
                if (sound != 1) {
                    if ((uint)(sound - 2) <= 5) {
                        this->menuPointer->someMenuItemPtr_0x3c = this;
                        MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::setUpSFXToPlayUnk, DAT_SFXState::ptr)(
                            (SoundEffectID)(this->textMessageLookupIndex.field_0x2 + 0x7f));
                        this->menuPointer->field_0x40 = 1;
                    }
                } else {
                    this->menuPointer->someMenuItemPtr_0x3c = this;
                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::setUpSFXToPlayUnk, DAT_SFXState::ptr)(
                        ((SoundEffectID)0x88));
                    this->menuPointer->field_0x40 = 1;
                }
            }
            this->hovering = 1;
            if (type == OpenSHC::UI::Enums::MIT_TEXT_OR_STATE_OR_PLAYER_DEPENDENTUnk) {
                if (DAT_MouseState::instance.rightClickStart) {
                    DWORD const now = timeGetTime();
                    this->secondItemTypeData.buttonState.clickTimestamp_0x4 = now;
                    this->secondItemTypeData.buttonState.someTimestamp_1_0x0 = now;
                    this->clicked = 1;
                    BOOL_CurrentMenuClickState::instance = TRUE;
                    (*this->menuItemActionHandler.simple)(this->callbackParameter.parameter);
                    this->secondItemTypeData.buttonState.countTo100 = 0;
                    this->clicked = (short)BOOL_CurrentMenuClickState::instance;
                    return DAT_StopHandlingMenuItems::instance;
                }
                return 0;
            }
            if (DAT_MouseState::instance.leftClickStart) {
                DWORD const now = timeGetTime();
                this->secondItemTypeData.buttonState.clickTimestamp_0x4 = now;
                this->secondItemTypeData.buttonState.someTimestamp_1_0x0 = now;
                this->clicked = 1;
                BOOL_CurrentMenuClickState::instance = TRUE;
                (*this->menuItemActionHandler.simple)(this->callbackParameter.parameter);
                this->secondItemTypeData.buttonState.countTo100 = 0;
                this->clicked = (short)BOOL_CurrentMenuClickState::instance;
                return DAT_StopHandlingMenuItems::instance;
            }
            if (DAT_MouseState::instance.leftClickState && type == ((MenuItemType)2)) {
                DWORD const now = timeGetTime();
                this->secondItemTypeData.buttonState.clickTimestamp_0x4 = now;
                int const elapsed = now - this->secondItemTypeData.buttonState.someTimestamp_1_0x0;
                this->clicked = 1;
                BOOL_CurrentMenuClickState::instance = TRUE;
                if (elapsed < 0x28) {
                    return 0;
                }
                this->secondItemTypeData.buttonState.someTimestamp_1_0x0
                    = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
                this->secondItemTypeData.buttonState.countTo100++;
                if (this->secondItemTypeData.buttonState.countTo100 >= 100) {
                    this->secondItemTypeData.buttonState.countTo100 = 99;
                }
                DAT_00ed31d0::instance = this->secondItemTypeData.buttonState.countTo100;
                if (DAT_UIDragDropDefinedData::instance.UI_DragTicks[this->secondItemTypeData.buttonState.countTo100]
                    == 0) {
                    return 0;
                }
                (*this->menuItemActionHandler.simple)(this->callbackParameter.parameter);
                this->clicked = (short)BOOL_CurrentMenuClickState::instance;
                this->secondItemTypeData.buttonState.countTo100 = DAT_00ed31d0::instance;
                return DAT_StopHandlingMenuItems::instance;
            }
            if (DAT_MouseState::instance.draggingStopped && type == ((MenuItemType)10)) {
                DWORD const now = timeGetTime();
                this->secondItemTypeData.buttonState.clickTimestamp_0x4 = now;
                this->secondItemTypeData.buttonState.someTimestamp_1_0x0 = now;
                this->clicked = 1;
                BOOL_CurrentMenuClickState::instance = TRUE;
                (*this->menuItemActionHandler.simple)(this->callbackParameter.parameter);
                this->secondItemTypeData.buttonState.countTo100 = 0;
                this->clicked = (short)BOOL_CurrentMenuClickState::instance;
                DAT_StopHandlingMenuItems::instance = 0;
                return 0;
            }
            if (this->menuItemRenderFunctionType != ((MenuItemRenderFunctionType)2)) {
                return 0;
            }
            int direction;
            if (DAT_MouseState::instance.scrollEventData == 7) {
                direction = 2;
            } else if (DAT_MouseState::instance.scrollEventData == 8) {
                direction = 1;
            } else {
                return 0;
            }
            DWORD const now = timeGetTime();
            this->secondItemTypeData.buttonState.clickTimestamp_0x4 = now;
            this->secondItemTypeData.buttonState.someTimestamp_1_0x0 = now;
            this->clicked = 1;
            BOOL_CurrentMenuClickState::instance = TRUE;
            if (DAT_MouseState::instance.midClickState) {
                for (int i = 100; i != 0; i--) {
                    (*this->menuItemActionHandler.simple)(direction);
                }
            } else {
                for (int i = 10; i != 0; i--) {
                    (*this->menuItemActionHandler.simple)(direction);
                }
            }
            this->secondItemTypeData.buttonState.countTo100 = 0;
            this->clicked = (short)BOOL_CurrentMenuClickState::instance;
            return DAT_StopHandlingMenuItems::instance;
        }
        if (this->menuPointer->one) {
            (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 1,
                &this->secondItemTypeData.buttonState.someTimestamp_1_0x0,
                &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
                &this->secondItemTypeData.buttonState.countTo100);
            int const lowest = this->secondItemTypeData.buttonState.someTimestamp_1_0x0;
            this->secondItemTypeData.buttonState.currentButtonPictureInGm_0xc = -1000;
            if (this->secondItemTypeData.buttonState.clickTimestamp_0x4 < lowest) {
                this->secondItemTypeData.buttonState.clickTimestamp_0x4 = lowest;
            }
            if (this->secondItemTypeData.buttonState.countTo100 < lowest) {
                this->secondItemTypeData.buttonState.countTo100 = lowest;
            }
            int const highest = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
            if (this->secondItemTypeData.buttonState.countTo100 > highest) {
                this->secondItemTypeData.buttonState.countTo100 = highest;
            }
            return 0;
        }
        if (this->secondItemTypeData.buttonState.countTo100
            < this->secondItemTypeData.buttonState.someTimestamp_1_0x0) {
            this->secondItemTypeData.buttonState.countTo100 = this->secondItemTypeData.buttonState.someTimestamp_1_0x0;
        }
        if (this->secondItemTypeData.buttonState.countTo100 > this->secondItemTypeData.buttonState.clickTimestamp_0x4) {
            this->secondItemTypeData.buttonState.countTo100 = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
        }
        (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 4,
            &this->secondItemTypeData.buttonState.someTimestamp_1_0x0,
            &this->secondItemTypeData.buttonState.clickTimestamp_0x4, &this->secondItemTypeData.buttonState.countTo100);
        if (DAT_MouseState::instance.scrollEventData == 7) {
            (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 6,
                &this->secondItemTypeData.buttonState.someTimestamp_1_0x0,
                &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
                &this->secondItemTypeData.buttonState.countTo100);
        } else if (DAT_MouseState::instance.scrollEventData == 8) {
            (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 5,
                &this->secondItemTypeData.buttonState.someTimestamp_1_0x0,
                &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
                &this->secondItemTypeData.buttonState.countTo100);
        }
        int const lowest = this->secondItemTypeData.buttonState.someTimestamp_1_0x0;
        if (this->secondItemTypeData.buttonState.clickTimestamp_0x4 < lowest) {
            this->secondItemTypeData.buttonState.clickTimestamp_0x4 = lowest;
        }
        if (this->secondItemTypeData.buttonState.countTo100 < lowest) {
            this->secondItemTypeData.buttonState.countTo100 = lowest;
        }
        int const highest = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
        if (this->secondItemTypeData.buttonState.countTo100 > highest) {
            this->secondItemTypeData.buttonState.countTo100 = highest;
        }
        if (!DAT_MouseState::instance.leftClickStart && !DAT_MouseState::instance.leftClickState) {
            this->secondItemTypeData.buttonState.currentButtonPictureInGm_0xc = -1000;
            return 0;
        }
        int offset = 0;
        int insideThumb = 0;
        int mouse = DAT_MouseState::instance.screenSpaceX;
        int size = this->itemWidth;
        int left = this->menuPointer->xPosition + this->position.position.x;
        int start = left;
        if (type == OpenSHC::UI::Enums::MIT_SCROLLBARUnk) {
            mouse = DAT_MouseState::instance.screenSpaceY;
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
            offset = ((this->secondItemTypeData.buttonState.countTo100 - lowest) * (size - thumb)) / range;
        }
        if (MACRO_CALL_MEMBER(OpenSHC::Input::MouseState_Func::isMouseInsideBox, DAT_MouseState::ptr)(
                left, this->menuPointer->yPosition + this->position.position.y, this->itemWidth, this->itemHeight)) {
            this->hovering = 1;
        }
        if (type == OpenSHC::UI::Enums::MIT_SLIDERUnk) {
            if (MACRO_CALL_MEMBER(OpenSHC::Input::MouseState_Func::isMouseInsideBox, DAT_MouseState::ptr)(
                    this->menuPointer->xPosition + this->position.position.x + offset,
                    this->menuPointer->yPosition + this->position.position.y, thumb, this->itemHeight)) {
                insideThumb = 1;
            }
        } else {
            if (MACRO_CALL_MEMBER(OpenSHC::Input::MouseState_Func::isMouseInsideBox, DAT_MouseState::ptr)(
                    this->menuPointer->xPosition + this->position.position.x,
                    this->menuPointer->yPosition + this->position.position.y + offset, this->itemWidth, thumb)) {
                insideThumb = 1;
            }
        }
        if (DAT_MouseState::instance.leftClickStart) {
            if (!this->hovering) {
                return 0;
            }
            if (insideThumb) {
                this->secondItemTypeData.buttonState.currentButtonPictureInGm_0xc = mouse - start - offset;
                if (this->secondItemTypeData.buttonState.countTo100
                    < this->secondItemTypeData.buttonState.someTimestamp_1_0x0) {
                    this->secondItemTypeData.buttonState.countTo100
                        = this->secondItemTypeData.buttonState.someTimestamp_1_0x0;
                }
                if (this->secondItemTypeData.buttonState.countTo100
                    > this->secondItemTypeData.buttonState.clickTimestamp_0x4) {
                    this->secondItemTypeData.buttonState.countTo100
                        = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
                }
                (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 3,
                    &this->secondItemTypeData.buttonState.someTimestamp_1_0x0,
                    &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
                    &this->secondItemTypeData.buttonState.countTo100);
            } else if (mouse < start + offset) {
                insideThumb = ((this->secondItemTypeData.buttonState.clickTimestamp_0x4
                                   - this->secondItemTypeData.buttonState.someTimestamp_1_0x0)
                                  * thumb)
                    / (size - thumb);
                if (!insideThumb) {
                    insideThumb = 1;
                }
                (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 7,
                    &this->secondItemTypeData.buttonState.someTimestamp_1_0x0,
                    &this->secondItemTypeData.buttonState.clickTimestamp_0x4, &insideThumb);
                this->secondItemTypeData.buttonState.countTo100
                    = this->secondItemTypeData.buttonState.countTo100 - insideThumb;
                if (this->secondItemTypeData.buttonState.countTo100
                    < this->secondItemTypeData.buttonState.someTimestamp_1_0x0) {
                    this->secondItemTypeData.buttonState.countTo100
                        = this->secondItemTypeData.buttonState.someTimestamp_1_0x0;
                }
                (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 2,
                    &this->secondItemTypeData.buttonState.someTimestamp_1_0x0,
                    &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
                    &this->secondItemTypeData.buttonState.countTo100);
            } else {
                insideThumb = ((this->secondItemTypeData.buttonState.clickTimestamp_0x4
                                   - this->secondItemTypeData.buttonState.someTimestamp_1_0x0)
                                  * thumb)
                    / (size - thumb);
                if (!insideThumb) {
                    insideThumb = 1;
                }
                (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 7,
                    &this->secondItemTypeData.buttonState.someTimestamp_1_0x0,
                    &this->secondItemTypeData.buttonState.clickTimestamp_0x4, &insideThumb);
                this->secondItemTypeData.buttonState.countTo100
                    = this->secondItemTypeData.buttonState.countTo100 + insideThumb;
                if (this->secondItemTypeData.buttonState.countTo100
                    > this->secondItemTypeData.buttonState.clickTimestamp_0x4) {
                    this->secondItemTypeData.buttonState.countTo100
                        = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
                }
                (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 2,
                    &this->secondItemTypeData.buttonState.someTimestamp_1_0x0,
                    &this->secondItemTypeData.buttonState.clickTimestamp_0x4,
                    &this->secondItemTypeData.buttonState.countTo100);
            }
            int const lowest2 = this->secondItemTypeData.buttonState.someTimestamp_1_0x0;
            if (this->secondItemTypeData.buttonState.clickTimestamp_0x4 < lowest2) {
                this->secondItemTypeData.buttonState.clickTimestamp_0x4 = lowest2;
            }
            if (this->secondItemTypeData.buttonState.countTo100 < lowest2) {
                this->secondItemTypeData.buttonState.countTo100 = lowest2;
            }
            if (this->secondItemTypeData.buttonState.countTo100
                > this->secondItemTypeData.buttonState.clickTimestamp_0x4) {
                this->secondItemTypeData.buttonState.countTo100
                    = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
            }
            return 0;
        }
        if (!DAT_MouseState::instance.leftClickState) {
            return 0;
        }
        if (this->secondItemTypeData.buttonState.currentButtonPictureInGm_0xc <= -1000) {
            return 0;
        }
        int const steps = this->secondItemTypeData.buttonState.clickTimestamp_0x4
            - this->secondItemTypeData.buttonState.someTimestamp_1_0x0;
        if (steps <= 0) {
            return 0;
        }
        this->secondItemTypeData.buttonState.countTo100
            = (((size - thumb) / steps / 2 - this->secondItemTypeData.buttonState.currentButtonPictureInGm_0xc - start
                   + mouse)
                  * steps)
                / (size - thumb)
            + this->secondItemTypeData.buttonState.someTimestamp_1_0x0;
        if (this->secondItemTypeData.buttonState.clickTimestamp_0x4
            < this->secondItemTypeData.buttonState.someTimestamp_1_0x0) {
            this->secondItemTypeData.buttonState.clickTimestamp_0x4
                = this->secondItemTypeData.buttonState.someTimestamp_1_0x0;
        }
        if (this->secondItemTypeData.buttonState.countTo100
            < this->secondItemTypeData.buttonState.someTimestamp_1_0x0) {
            this->secondItemTypeData.buttonState.countTo100 = this->secondItemTypeData.buttonState.someTimestamp_1_0x0;
        }
        if (this->secondItemTypeData.buttonState.countTo100 > this->secondItemTypeData.buttonState.clickTimestamp_0x4) {
            this->secondItemTypeData.buttonState.countTo100 = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
        }
        (*this->menuItemActionHandler.slider)(this->callbackParameter.parameter, 3,
            &this->secondItemTypeData.buttonState.someTimestamp_1_0x0,
            &this->secondItemTypeData.buttonState.clickTimestamp_0x4, &this->secondItemTypeData.buttonState.countTo100);
        if (this->secondItemTypeData.buttonState.clickTimestamp_0x4
            < this->secondItemTypeData.buttonState.someTimestamp_1_0x0) {
            this->secondItemTypeData.buttonState.clickTimestamp_0x4
                = this->secondItemTypeData.buttonState.someTimestamp_1_0x0;
        }
        if (this->secondItemTypeData.buttonState.countTo100
            < this->secondItemTypeData.buttonState.someTimestamp_1_0x0) {
            this->secondItemTypeData.buttonState.countTo100 = this->secondItemTypeData.buttonState.someTimestamp_1_0x0;
        }
        if (this->secondItemTypeData.buttonState.countTo100 > this->secondItemTypeData.buttonState.clickTimestamp_0x4) {
            this->secondItemTypeData.buttonState.countTo100 = this->secondItemTypeData.buttonState.clickTimestamp_0x4;
        }
        return 0;
    }

}
}

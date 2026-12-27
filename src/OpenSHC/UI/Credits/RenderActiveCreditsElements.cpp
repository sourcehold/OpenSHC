#include "../Credits.func.hpp"

#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/Campaign.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_00eb0e40.hpp"
#include "OpenSHC/Globals/DAT_00eb1234.hpp"
#include "OpenSHC/Globals/DAT_00eb9af4.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_00ec0348.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderRelatedX.hpp"
#include "OpenSHC/Globals/DAT_RenderRelatedY.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/DWORD_00eb9ac4.hpp"
#include "OpenSHC/Globals/FLOAT_00eb0e2c.hpp"
#include "OpenSHC/Globals/FLOAT_Between1And5.hpp"
#include "OpenSHC/Globals/INT_00eb0e30.hpp"
#include "OpenSHC/Globals/INT_00ed27a4.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::UI::Credits::CreditsRelatedStructure;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E1650
    // FUNCTION: STRONGHOLDCRUSADER 0x004E12C0
    void Credits::RenderActiveCreditsElements()
    {
        if (INT_00ed27a4 == 0) {
            OpenSHC::UI::MenuViews::Campaign::ColorEntireScreen(COL_BLACK.shortValue);
        }
        if (INT_00ed27a4 == 1) {
            OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(DAT_00eb9af4, 0, 0);
        }
        if (DAT_00eb0e40 == 5) {
            DAT_PencilRenderCore.drawBlendedBlackBox(0, 0, DAT_WindowAndDirectDraw.resolutionX - 1,
                DAT_WindowAndDirectDraw.resolutionY - 1, (int)FLOAT_00eb0e2c);
            FLOAT_00eb0e2c -= FLOAT_Between1And5 * 0.5;
            if (FLOAT_00eb0e2c < 16.0) {
                FLOAT_00eb0e2c = 16.0;
            }
        }

        for (int layer = 0; layer < 8; ++layer) {
            for (int i = 0; i < 24; ++i) {
                CreditsRelatedStructure& element = DAT_ARRAY_00ec0348[i];
                if (element.type == 0 || element.layer != layer) {
                    continue;
                }

                // Element types: 1 image, 2 text, 3 hover image, 4 bordered box.
                // Images fade at twice the speed of the other types.
                if (element.type == 1) {
                    int gfxIndex = element.xSpace;
                    if (element.hoverGfxIndex != -1
                        && DAT_MouseState.screenSpaceX - DAT_WindowAndDirectDraw.mainMenuBorderWidth >= element.x
                        && DAT_MouseState.screenSpaceX - DAT_WindowAndDirectDraw.mainMenuBorderWidth
                            < element.width + element.x
                        && DAT_MouseState.screenSpaceY - DAT_WindowAndDirectDraw.mainMenuBorderHeight >= element.y
                        && DAT_MouseState.screenSpaceY - DAT_WindowAndDirectDraw.mainMenuBorderHeight
                            < element.height + element.y) {
                        gfxIndex = element.hoverGfxIndex;
                    }
                    if (element.fadeMode == 0) {
                        OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(gfxIndex, element.x, element.y);
                    } else {
                        OpenSHC::UI::MenuViews::Campaign::RenderMenuGfxHelper(
                            gfxIndex, element.x, element.y, (int)element.blendStrength);
                        if (element.fadeMode == 1) {
                            element.blendStrength -= FLOAT_Between1And5 * 0.5 * 2.0;
                            if (element.blendStrength < 1.0) {
                                element.fadeMode = 0;
                            }
                        }
                        if (element.fadeMode == 2) {
                            element.blendStrength += FLOAT_Between1And5 * 0.5 * 2.0;
                            if (element.blendStrength > 31.0) {
                                element.type = 0;
                            }
                        }
                    }
                } else if (element.type == 4) {
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    if (element.fadeMode == 0) {
                        DAT_PencilRenderCore.drawBorderedBoxWithBlendedBackground(
                            element.x + DAT_WindowAndDirectDraw.mainMenuBorderWidth,
                            element.y + DAT_WindowAndDirectDraw.mainMenuBorderHeight, element.width, element.height);
                    } else {
                        DAT_PencilRenderCore.drawBorderedBoxWithCustomBlendedBackground(
                            element.x + DAT_WindowAndDirectDraw.mainMenuBorderWidth,
                            element.y + DAT_WindowAndDirectDraw.mainMenuBorderHeight, element.width, element.height,
                            (int)element.blendStrength);
                    }
                    if (element.fadeMode == 1) {
                        element.blendStrength -= FLOAT_Between1And5 * 0.5;
                        if (element.blendStrength < 1.0) {
                            element.fadeMode = 0;
                        }
                    }
                    if (element.fadeMode == 2) {
                        element.blendStrength += FLOAT_Between1And5 * 0.5;
                        if (element.blendStrength > 31.0) {
                            element.type = 0;
                        }
                    }
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                } else if (element.type == 2) {
                    uint color;
                    switch (element.textColorType) {
                    case 1:
                        color = 0;
                        break;
                    default:
                        color = OpenSHC::Rendering::Colors::COL_CCFAFF;
                        break;
                    }
                    if (element.fadeMode == 0) {
                        OpenSHC::UI::Credits::DrawLoadedMenuStringHelper(element.xSpace, element.x, element.y,
                            element.width, color, element.fontSize, element.isSingleLine);
                    } else {
                        OpenSHC::UI::MenuViews::Campaign::DrawLoadedMenuStringHelperWithBlending(element.xSpace,
                            element.x, element.y, element.width, color, element.fontSize, element.isSingleLine,
                            (int)element.blendStrength);
                        if (element.fadeMode == 1) {
                            element.blendStrength -= FLOAT_Between1And5 * 0.5;
                            if (element.blendStrength < 1.0) {
                                element.fadeMode = 0;
                            }
                        }
                        if (element.fadeMode == 2) {
                            element.blendStrength += FLOAT_Between1And5 * 0.5;
                            if (element.blendStrength > 31.0) {
                                element.type = 0;
                            }
                        }
                    }
                } else if (element.type == 3) {
                    if (DAT_MouseState.screenSpaceX - DAT_WindowAndDirectDraw.mainMenuBorderWidth >= element.x
                        && DAT_MouseState.screenSpaceX - DAT_WindowAndDirectDraw.mainMenuBorderWidth
                            < element.width + element.x
                        && DAT_MouseState.screenSpaceY - DAT_WindowAndDirectDraw.mainMenuBorderHeight >= element.y
                        && DAT_MouseState.screenSpaceY - DAT_WindowAndDirectDraw.mainMenuBorderHeight
                            < element.height + element.y) {
                        OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(
                            element.xSpace + 1, element.x, element.y);
                    } else {
                        OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(
                            element.xSpace, element.x, element.y);
                    }
                }
            }
        }

        if (DWORD_00eb9ac4 != 0) {
            OpenSHC::UI::Credits::RenderTextPageProgressBar();
        }
        if (DAT_00eb0e40 == 0 || DAT_00eb0e40 == 5) {
            return;
        }

        // Two calls (not one with locals): the original pushes the arguments in each branch.
        if (DAT_00eb0e40 >= 3) {
            DAT_PencilRenderCore.drawBlendedBlackBox(DAT_RenderRelatedX + DAT_WindowAndDirectDraw.mainMenuBorderWidth,
                DAT_RenderRelatedY + DAT_WindowAndDirectDraw.mainMenuBorderHeight,
                DAT_RenderRelatedX + DAT_00eb1234 - 1 + DAT_WindowAndDirectDraw.mainMenuBorderWidth,
                INT_00eb0e30 + DAT_RenderRelatedY - 1 + DAT_WindowAndDirectDraw.mainMenuBorderHeight,
                (int)FLOAT_00eb0e2c);
        } else {
            DAT_PencilRenderCore.drawBlendedBlackBox(0, 0, DAT_WindowAndDirectDraw.resolutionX - 1,
                DAT_WindowAndDirectDraw.resolutionY - 1, (int)FLOAT_00eb0e2c);
        }

        if (DAT_00eb0e40 == 1 || DAT_00eb0e40 == 3) {
            FLOAT_00eb0e2c += FLOAT_Between1And5 * 0.5;
            if (DAT_00eb0e40 == 3) {
                FLOAT_00eb0e2c += FLOAT_Between1And5 * 0.5;
            }
            if (FLOAT_00eb0e2c > 31.0) {
                DAT_00eb0e40 = 0;
                return;
            }
        }
        if (DAT_00eb0e40 == 2 || DAT_00eb0e40 == 4) {
            FLOAT_00eb0e2c -= FLOAT_Between1And5 * 0.5;
            if (DAT_00eb0e40 == 4) {
                FLOAT_00eb0e2c -= FLOAT_Between1And5 * 0.5;
            }
            if (FLOAT_00eb0e2c < 0.0) {
                DAT_00eb0e40 = 0;
                OpenSHC::UI::Credits::AppendCreditsSoundEntry(0, 0);
            }
        }
    }

}
}

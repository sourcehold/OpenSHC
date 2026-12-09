#include "../Roundtable.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/Rendering.func.hpp"
#include "OpenSHC/UI/Rendering/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Rendering/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_00df423c.hpp"
#include "OpenSHC/Globals/DAT_00df4288.hpp"
#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::DE::SHCDE::eGM;
        using OpenSHC::DE::SHCDE::eTextSections;
        using OpenSHC::IO::Graphics::GmID;
        using OpenSHC::Rendering::Enums::RenderTarget;
        using OpenSHC::Text::TextAlignment;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004AEF70
        void Roundtable::MenuItemRenderFunction_Roundtable_Main(int param_1, ...)
        {
            int aiType = 0;
            DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            if (param_1 <= 8) {
                int const playerID = DAT_GameSynchronyState::instance.DAT_RoundTableOrderArray[param_1];
                if (playerID <= 0) {
                    DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue
                        = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    return;
                }
                int const group = DAT_GameSynchronyState::instance.DAT_PlayerGroupArray[playerID];
                DAT_ButtonUnknownZero::instance = 1;
                if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] != -1
                    || DAT_GameSynchronyState::instance.currentAIArray[playerID] != 0) {
                    if (DAT_GameSynchronyState::instance.isHost) {
                        DAT_ButtonUnknownZero::instance = 0;
                    }
                    if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] == -1) {
                        aiType = DAT_GameSynchronyState::instance.currentAIArray[playerID];
                    }
                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, playerID + 0x222,
                        DAT_ButtonX::instance, DAT_ButtonY::instance);
                    if (aiType == 0) {
                        if (DAT_GameCore::instance.lordIcons[playerID] == 0) {
                            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x21b,
                                DAT_ButtonX::instance, DAT_ButtonY::instance);
                        } else if (DAT_GameCore::instance.lordIcons[playerID] == 1) {
                            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x21c,
                                DAT_ButtonX::instance, DAT_ButtonY::instance);
                        } else if (DAT_TextureRenderCoreObject::instance.bitmapFaceSizes[playerID + 0x13] > 0) {
                            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x21d,
                                DAT_ButtonX::instance, DAT_ButtonY::instance);
                            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::drawBitmapFace,
                                DAT_TextureRenderCoreObject::ptr)(
                                playerID + 0x13, DAT_ButtonX::instance + 4, DAT_ButtonY::instance + 4);
                        }
                    } else {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, aiType + 0x20a,
                            DAT_ButtonX::instance, DAT_ButtonY::instance);
                    }
                    if (DAT_00df423c::instance == param_1) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::PencilRenderCore_Func::dimBox,
                            DAT_PencilRenderCore::ptr)(DAT_ButtonX::instance, DAT_ButtonY::instance,
                            DAT_ButtonX::instance + 0x47, DAT_ButtonY::instance + 0x47);
                    }
                    if (DAT_ButtonCurrentlyInteracting::instance) {
                        if (DAT_00df423c::instance == 0) {
                            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithAlphaMask,
                                DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 0x202,
                                DAT_ButtonX::instance - 6, DAT_ButtonY::instance - 6,
                                OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 0x201, 0);
                        }
                        if (DAT_ButtonCurrentlyInteracting::instance) {
                            DAT_00df4288::instance = 1;
                        }
                    }
                    if (group != 0) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                            group * 2 + 0x1ed, DAT_ButtonX::instance - 10, DAT_ButtonY::instance - 8);
                    }
                    if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] != -1) {
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderInGameTextWithShadow,
                            DAT_TextManagerObject::ptr)(DAT_GameSynchronyState::instance.DAT_PlayerNames[playerID],
                            DAT_ButtonX::instance + 0x20, DAT_ButtonY::instance + 0x50, OpenSHC::Text::TTA_CENTER,
                            DAT_RenderingDefinedData::instance
                                .ColorTable1[DAT_BlendingDefinedData::instance.PlayerSlotUnitColor[playerID]],
                            0, 0x13, FALSE, 0);
                        DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue
                            = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                        return;
                    }
                    // Structurally closer (kind 0.992 -> 0.995, delta 0 both) but only 96.6% instead of 97.2%
                    // (normalized 85.5% -> 64.9%): the AI variation read into a local just before this call,
                    //
                    //   int const variation = DAT_GameSynchronyState::instance.aiVariationArray[playerID];
                    //   ... currentAIArray[playerID] * 9 + 0xe7 + variation ...
                    //
                    // That moves the currentAIArray/aiVariationArray loads above the pushes as in the original,
                    // but loads them in the order colour, AI type, ButtonY, variation, ButtonX where the original
                    // has colour, ButtonY, AI type, ButtonX, variation, so ButtonY/ButtonX land in ecx/edx instead
                    // of edx/edi and the lea operands swap. Locals for both reads, a local for the whole index or
                    // reordering the sum all score lower.
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextManager_Func::renderInGameTextWithShadow, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM,
                            DAT_GameSynchronyState::instance.currentAIArray[playerID] * 9 + 0xe7
                                + DAT_GameSynchronyState::instance.aiVariationArray[playerID]),
                        DAT_ButtonX::instance + 0x20, DAT_ButtonY::instance + 0x50, OpenSHC::Text::TTA_CENTER,
                        DAT_RenderingDefinedData::instance
                            .ColorTable1[DAT_BlendingDefinedData::instance.PlayerSlotUnitColor[playerID]],
                        0, 0x12, FALSE, 0);
                    DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue
                        = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    return;
                }
            } else {
                if (param_1 <= 0x12) {
                    int const playerID = DAT_GameSynchronyState::instance.DAT_RoundTableOrderArray[param_1 - 10];
                    if (playerID > 0 && DAT_00df423c::instance != 0 && DAT_ButtonCurrentlyInteracting::instance
                        && param_1 - 10 != DAT_00df423c::instance
                        && (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] != -1
                            || MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::isAIPlayer,
                                DAT_GameSynchronyState::ptr)(playerID))) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithAlphaMask,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 0x202,
                            DAT_ButtonX::instance + 0x3e, DAT_ButtonY::instance - 1,
                            OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 0x201, 0);
                    }
                }
                if (param_1 == 0x14) {
                    if (DAT_ButtonCurrentlyInteracting::instance) {
                        DAT_00df4288::instance = 1;
                        if (DAT_00df423c::instance == 0) {
                            DAT_ButtonCurrentlyInteracting::instance = FALSE;
                        }
                    }
                    MACRO_CALL(OpenSHC::UI::Rendering_Func::RenderCurrentButtonToScreenMenuWithBlendingUnk)(
                        (DAT_ButtonBackgroundBlendStrength::instance - 0x20) * 0x20 / 32 + 0x20);
                    DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue
                        = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    return;
                }
                if (param_1 == 100 || param_1 == 0x65) {
                    DAT_ButtonUnknownZero::instance = DAT_00df423c::instance != 0;
                    if (DAT_GameSynchronyState::instance.isHost) {
                        MACRO_CALL(OpenSHC::UI::MenuItems::General_Func::
                                MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface)();
                        if (DAT_ButtonCurrentlyInteracting::instance) {
                            DAT_00df4288::instance = 1;
                        }
                    } else {
                        DAT_ButtonUnknownZero::instance = 1;
                    }
                }
                if (param_1 == 200) {
                    aiType = 0;
                    if (DAT_00df423c::instance != 0 && DAT_GameSynchronyState::instance.isHost) {
                        if (DAT_GameSynchronyState::instance.DAT_RoundTableOrderArray[DAT_00df423c::instance] == 0) {
                            DAT_00df423c::instance = 0;
                            DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue
                                = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                            return;
                        }
                        int const playerID
                            = DAT_GameSynchronyState::instance.DAT_RoundTableOrderArray[DAT_00df423c::instance];
                        if (playerID >= 1) {
                            int x = DAT_MouseState::instance.screenSpaceX
                                - DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth;
                            int y = DAT_MouseState::instance.screenSpaceY
                                - DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight;
                            if (y < 4) {
                                y = 4;
                            } else if (y > 0x16c) {
                                y = 0x16c;
                            }
                            if (x < 4) {
                                x = 4;
                            } else if (x > 0x2d4) {
                                x = 0x2d4;
                            }
                            if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] == -1) {
                                aiType = DAT_GameSynchronyState::instance.currentAIArray[playerID];
                            }
                            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                                playerID + 0x222, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + x,
                                DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + y);
                            if (aiType == 0) {
                                if (DAT_GameCore::instance.lordIcons[playerID] == 0) {
                                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                                        0x21b, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + x,
                                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + y);
                                } else if (DAT_GameCore::instance.lordIcons[playerID] == 1) {
                                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                                        0x21c, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + x,
                                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + y);
                                } else if (DAT_TextureRenderCoreObject::instance.bitmapFaceSizes[playerID + 0x13] > 0) {
                                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                                        0x21d, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + x,
                                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + y);
                                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::drawBitmapFace,
                                        DAT_TextureRenderCoreObject::ptr)(playerID + 0x13,
                                        DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + x + 4,
                                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + y + 4);
                                    DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue
                                        = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                                    return;
                                }
                            } else {
                                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                    DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                                    aiType + 0x20a, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + x,
                                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + y);
                            }
                        }
                    }
                }
            }
            DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    }
}
}

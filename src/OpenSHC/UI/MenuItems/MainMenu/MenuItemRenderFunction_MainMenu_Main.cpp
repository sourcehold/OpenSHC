#include "../MainMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/DirectDrawStatus.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/BOOL_WasInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnknownGFXIndex.hpp"
#include "OpenSHC/Globals/INT_00b95abc.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424F60
        // FUNCTION: STRONGHOLDCRUSADER 0x00424F50
        void MainMenu::MenuItemRenderFunction_MainMenu_Main(int button)
        {
            if (DAT_UnknownGFXIndex == 1) {
                return;
            }
            if (button != 5 && !DAT_ButtonCurrentlyInteracting && button != 6 && button != 7 && button != 8
                && button != 9) {
                // a button that is no longer hovered stops being the last one hovered
                if (button == INT_00b95abc) {
                    INT_00b95abc = -1;
                }
                if (DAT_TextureRenderCoreObject.unknownSfxAndGmRelatedFlag
                    && (button == 1 || button == 2 || button == 3)) {
                    DAT_CurrentButtonGmDataIndex = 353;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
            } else {
                if (button == 5) {
                    if (DAT_ButtonCurrentlyInteracting && !BOOL_WasInteracting) {
                        DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_EXIT_ROLLOVER);
                    }
                    BOOL_WasInteracting = DAT_ButtonCurrentlyInteracting;
                }
                if (DAT_TextureRenderCoreObject.unknownSfxAndGmRelatedFlag
                    && (button == 1 || button == 2 || button == 3 || button == 9)) {
                    DAT_CurrentButtonGmDataIndex = 353;
                }
                if (button < 10) {
                    OpenSHC::UI::MenuItems::ButtonRenderers::
                        MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                } else {
                    OpenSHC::UI::MenuItems::ButtonRenderers::RenderCurrentButtonOnScreenMenu();
                }
                DAT_CurrentButtonPictureInGm
                    = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4;
                // the hover sound plays once, when the pointer moves onto another button
                if ((button < 5 || button == 9) && DAT_ButtonCurrentlyInteracting) {
                    if (INT_00b95abc != button) {
                        DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_SHIELD_ROLLOVER);
                    }
                    INT_00b95abc = button;
                }
            }
#ifdef OPENSHC_EXTREME
            // Crusader Extreme has texts of its own for the second and the fourth button
            if (button < 5) {
                if (button == 4 && DAT_GameCore.directDrawStatus < OpenSHC::Rendering::Enums::DD7_LOADED) {
                    // "Multiplayer", greyed out
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS,
                        29, DAT_ButtonX + 30, DAT_ButtonY + 15, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_7F7F7F, 0, 16, FALSE);
                } else if (button == 2) {
                    // one call per hover state, the two the same, for the match
                    if (!DAT_ButtonCurrentlyInteracting) {
                        DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(
                            OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 31, DAT_ButtonX + 30, DAT_ButtonY + 15,
                            OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE);
                    } else {
                        DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(
                            OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 31, DAT_ButtonX + 30, DAT_ButtonY + 15,
                            OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE);
                    }
                } else if (button == 4) {
                    if (!DAT_ButtonCurrentlyInteracting) {
                        DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(
                            OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 32, DAT_ButtonX + 30, DAT_ButtonY + 15,
                            OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE);
                    } else {
                        DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(
                            OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 32, DAT_ButtonX + 30, DAT_ButtonY + 15,
                            OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE);
                    }
                } else if (!DAT_ButtonCurrentlyInteracting) {
                    // one call per hover state, the two the same, for the match
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS,
                        button + 25, DAT_ButtonX + 30, DAT_ButtonY + 15, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE);
                } else {
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS,
                        button + 25, DAT_ButtonX + 30, DAT_ButtonY + 15, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE);
                }
            }
            if (button == 9) {
                // two calls that are the same, one per hover state: the split is only for the match
                if (!DAT_ButtonCurrentlyInteracting) {
                    int const textY = DAT_ButtonY + 15;
                    int const textX = DAT_ButtonX + 30;
                    // "Custom Scenarios"
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 30),
                        textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE, 0);
                } else {
                    int const textY = DAT_ButtonY + 15;
                    int const textX = DAT_ButtonX + 30;
                    // "Custom Scenarios"
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 30),
                        textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE, 0);
                }
            } else if (button >= 5) {
                return;
            }
#else
            if (button < 5) {
                if (button == 4 && DAT_GameCore.directDrawStatus < OpenSHC::Rendering::Enums::DD7_LOADED) {
                    // "Multiplayer", greyed out
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS,
                        29, DAT_ButtonX + 30, DAT_ButtonY + 15, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_7F7F7F, 0, 16, FALSE);
                } else if (!DAT_ButtonCurrentlyInteracting) {
                    // one call per hover state, the two the same, each reading y before x, for the match
                    int const textY = DAT_ButtonY + 15;
                    int const textX = DAT_ButtonX + 30;
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, button + 25),
                        textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE, 0);
                } else {
                    int const textY = DAT_ButtonY + 15;
                    int const textX = DAT_ButtonX + 30;
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, button + 25),
                        textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE, 0);
                }
            }
            if (button == 9) {
                // two calls that are the same, one per hover state: the split is only for the match
                if (!DAT_ButtonCurrentlyInteracting) {
                    int const textY = DAT_ButtonY + 15;
                    int const textX = DAT_ButtonX + 30;
                    // "Custom Scenarios"
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 30),
                        textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE, 0);
                } else {
                    int const textY = DAT_ButtonY + 15;
                    int const textX = DAT_ButtonX + 30;
                    // "Custom Scenarios"
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 30),
                        textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE, 0);
                }
            } else if (button >= 5) {
                return;
            }
#endif
            if (DAT_ButtonCurrentlyInteracting) {
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_ICONS_FRONT_END, 1,
                    DAT_ButtonX - 85, DAT_ButtonY - 28, OpenSHC::IO::Graphics::GID_ICONS_FRONT_END, 2, 0);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
        }

    }
}
}

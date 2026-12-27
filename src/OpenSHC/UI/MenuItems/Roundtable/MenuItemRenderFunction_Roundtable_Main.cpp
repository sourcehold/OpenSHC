#include "../Roundtable.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/AI/AIType.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AF0E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004AEF70
        void Roundtable::MenuItemRenderFunction_Roundtable_Main(int itemIndex)
        {
            int aiType = OpenSHC::AI::AIT_NULL;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            if (itemIndex <= 8) {
                int const playerID = DAT_GameSynchronyState.DAT_RoundTableOrderArray[itemIndex];
                if (playerID <= 0) {
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    return;
                }
                int const group = DAT_GameSynchronyState.DAT_PlayerGroupArray[playerID];
                DAT_ButtonUnknownZero = TRUE;
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1
                    || DAT_GameSynchronyState.currentAIArray[playerID] != OpenSHC::AI::AIT_NULL) {
                    if (DAT_GameSynchronyState.isHost) {
                        DAT_ButtonUnknownZero = FALSE;
                    }
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1) {
                        aiType = DAT_GameSynchronyState.currentAIArray[playerID];
                    }
                    DAT_TextureRenderCoreObject.renderGM(
                        OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, playerID + 546, DAT_ButtonX, DAT_ButtonY);
                    if (aiType == OpenSHC::AI::AIT_NULL) {
                        if (DAT_GameCore.lordIcons[playerID] == 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 539, DAT_ButtonX, DAT_ButtonY);
                        } else if (DAT_GameCore.lordIcons[playerID] == 1) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 540, DAT_ButtonX, DAT_ButtonY);
                        } else if (DAT_TextureRenderCoreObject.bitmapFaceSizes[playerID + 19] > 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 541, DAT_ButtonX, DAT_ButtonY);
                            DAT_TextureRenderCoreObject.drawBitmapFace(playerID + 19, DAT_ButtonX + 4, DAT_ButtonY + 4);
                        }
                    } else {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, aiType + 522, DAT_ButtonX, DAT_ButtonY);
                    }
                    if (DAT_00df423c == itemIndex) {
                        DAT_PencilRenderCore.dimBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonX + 71, DAT_ButtonY + 71);
                    }
                    if (DAT_ButtonCurrentlyInteracting) {
                        if (DAT_00df423c == 0) {
                            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                                OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 514, DAT_ButtonX - 6, DAT_ButtonY - 6,
                                OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 513, 0);
                        }
                        if (DAT_ButtonCurrentlyInteracting) {
                            DAT_00df4288 = 1;
                        }
                    }
                    if (group != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, group * 2 + 493,
                            DAT_ButtonX - 10, DAT_ButtonY - 8);
                    }
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1) {
                        DAT_TextManagerObject.renderInGameTextWithShadow(
                            DAT_GameSynchronyState.DAT_PlayerNames[playerID], DAT_ButtonX + 32, DAT_ButtonY + 80,
                            OpenSHC::Text::TTA_CENTER,
                            DAT_RenderingDefinedData.ColorTable1[DAT_BlendingDefinedData.PlayerSlotUnitColor[playerID]],
                            0, 19, FALSE, 0);
                        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                        return;
                    }
                    // the lord's name. Its arguments are read into locals first, in this order: the original has
                    // all five loaded before the first push, and written inline they are loaded one at a time
                    // between the pushes. The text index is the first name's index with 231 and the variation added
                    // to it in place: as a separate sum it lands in ecx, not in the first name's eax.
                    int const color
                        = DAT_RenderingDefinedData.ColorTable1[DAT_BlendingDefinedData.PlayerSlotUnitColor[playerID]];
                    int const nameY = DAT_ButtonY + 80;
                    int nameIndex = DAT_GameSynchronyState.currentAIArray[playerID] * 9;
                    int const nameX = DAT_ButtonX + 32;
                    int const variation = DAT_GameSynchronyState.aiVariationArray[playerID];
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, nameIndex += 231 + variation),
                        nameX, nameY, OpenSHC::Text::TTA_CENTER, color, 0, 18, FALSE, 0);
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    return;
                }
            } else {
                if (itemIndex <= 18) {
                    int const playerID = DAT_GameSynchronyState.DAT_RoundTableOrderArray[itemIndex - 10];
                    if (playerID > 0 && DAT_00df423c != 0 && DAT_ButtonCurrentlyInteracting
                        && itemIndex - 10 != DAT_00df423c
                        && (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1
                            || DAT_GameSynchronyState.isAIPlayer(playerID))) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                            514, DAT_ButtonX + 62, DAT_ButtonY - 1, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 513,
                            0);
                    }
                }
                if (itemIndex == 20) {
                    if (DAT_ButtonCurrentlyInteracting) {
                        DAT_00df4288 = 1;
                        if (DAT_00df423c == 0) {
                            DAT_ButtonCurrentlyInteracting = FALSE;
                        }
                    }
                    OpenSHC::UI::MenuItems::ButtonRenderers::RenderCurrentButtonToScreenMenuWithBlending(
                        (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    return;
                }
                if (itemIndex == 100 || itemIndex == 101) {
                    DAT_ButtonUnknownZero = DAT_00df423c != 0;
                    if (DAT_GameSynchronyState.isHost) {
                        OpenSHC::UI::MenuItems::ButtonRenderers::
                            MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                        if (DAT_ButtonCurrentlyInteracting) {
                            DAT_00df4288 = 1;
                        }
                    } else {
                        DAT_ButtonUnknownZero = TRUE;
                    }
                }
                if (itemIndex == 200) {
                    aiType = OpenSHC::AI::AIT_NULL;
                    if (DAT_00df423c != 0 && DAT_GameSynchronyState.isHost) {
                        if (DAT_GameSynchronyState.DAT_RoundTableOrderArray[DAT_00df423c] == 0) {
                            DAT_00df423c = 0;
                            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                            return;
                        }
                        int const playerID = DAT_GameSynchronyState.DAT_RoundTableOrderArray[DAT_00df423c];
                        if (playerID >= 1) {
                            int x = DAT_MouseState.screenSpaceX - DAT_WindowAndDirectDraw.mainMenuBorderWidth;
                            int y = DAT_MouseState.screenSpaceY - DAT_WindowAndDirectDraw.mainMenuBorderHeight;
                            if (y < 4) {
                                y = 4;
                            } else if (y > 364) {
                                y = 364;
                            }
                            if (x < 4) {
                                x = 4;
                            } else if (x > 724) {
                                x = 724;
                            }
                            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1) {
                                aiType = DAT_GameSynchronyState.currentAIArray[playerID];
                            }
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                                playerID + 546, DAT_WindowAndDirectDraw.mainMenuBorderWidth + x,
                                DAT_WindowAndDirectDraw.mainMenuBorderHeight + y);
                            if (aiType == OpenSHC::AI::AIT_NULL) {
                                if (DAT_GameCore.lordIcons[playerID] == 0) {
                                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 539,
                                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + x,
                                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + y);
                                } else if (DAT_GameCore.lordIcons[playerID] == 1) {
                                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 540,
                                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + x,
                                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + y);
                                } else if (DAT_TextureRenderCoreObject.bitmapFaceSizes[playerID + 19] > 0) {
                                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 541,
                                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + x,
                                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + y);
                                    DAT_TextureRenderCoreObject.drawBitmapFace(playerID + 19,
                                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + x + 4,
                                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + y + 4);
                                    DAT_TextureRenderCoreObject.drawBufferChoiceValue
                                        = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                                    return;
                                }
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                                    aiType + 522, DAT_WindowAndDirectDraw.mainMenuBorderWidth + x,
                                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + y);
                            }
                        }
                    }
                }
            }
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC

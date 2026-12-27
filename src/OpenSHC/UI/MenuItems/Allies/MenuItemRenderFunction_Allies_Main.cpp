#include "../Allies.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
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
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_00df42b0.hpp"
#include "OpenSHC/Globals/DAT_00df51f0.hpp"
#include "OpenSHC/Globals/DAT_00df51f4.hpp"
#include "OpenSHC/Globals/DAT_AlliesCount.hpp"
#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LastTeamMemberIndex.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SomeTeamMemberPlayerIDArray.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AC910
        // FUNCTION: STRONGHOLDCRUSADER 0x004AC7A0
        void Allies::MenuItemRenderFunction_Allies_Main(int button)
        {
            if (button == 100) {
                return;
            }
            // without allies every item but -1 is off
            if (DAT_AlliesCount < 1 && button != -1) {
                DAT_ButtonUnknownZero = TRUE;
                DAT_ButtonCurrentlyInteracting = FALSE;
                return;
            }
            if (button == 110 || button == 111) {
                // 110 and 111: the selected ally's button, shown while it needs help or has asked you to attack
                int const player = DAT_SomeTeamMemberPlayerIDArray[DAT_LastTeamMemberIndex];
                if ((DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].allyRequestType == 1
                        && DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_GameState
                                   .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                   .allyRequesterPlayerID]
                            != -1
                        && DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .allyRequesterPlayerID
                            == player)
                    || DAT_GameState.playerDataArray[player].isNotNervousByEnemyTroopValue) {
                    DAT_ButtonUnknownZero = FALSE;
                    OpenSHC::UI::MenuItems::ButtonRenderers::RenderButtonImageWithBlending();
                    return;
                }
                DAT_ButtonUnknownZero = TRUE;
                return;
            }
            // 200: the help line; 20 to 22 choose its text
            if (button == 200) {
                if (DAT_00df51f4 == 0) {
                    return;
                }
                DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(OpenSHC::DE::SHCDE::TEXT_ALLIES,
                    DAT_00df51f0, DAT_ButtonX, DAT_ButtonY, OpenSHC::Text::TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_B8EEFB, 0, 18, FALSE);
                DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                return;
            }
            DAT_ButtonUnknownZero = FALSE;
            if (button >= 0 && button <= 19) {
                // up to 6: the portrait of the ally at button - 1
                if (button <= 6) {
                    if (button == 1) {
                        DAT_00df51f4 = 0;
                    }
                    // button becomes the index, then the ally's player ID (a variable of its own loses the match)
                    button--;
                    if (button >= DAT_AlliesCount) {
                        return;
                    }
                    int const index = button;
                    button = DAT_SomeTeamMemberPlayerIDArray[index];
                    int ai = 0;
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[button] == -1) {
                        ai = DAT_GameSynchronyState.currentAIArray[button];
                    }
                    // the selected ally's portrait is drawn plain, the others blended
                    // a call in each arm (one call with the picture's number in a local loses the match)
                    if (index == DAT_LastTeamMemberIndex) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, button + 546, DAT_ButtonX, DAT_ButtonY);
                        if (ai == 0) {
                            if (DAT_GameCore.lordIcons[button] == 0) {
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 539, DAT_ButtonX, DAT_ButtonY);
                            } else if (DAT_GameCore.lordIcons[button] == 1) {
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 540, DAT_ButtonX, DAT_ButtonY);
                            } else if (DAT_TextureRenderCoreObject.bitmapFaceSizes[button + 19] > 0) {
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 541, DAT_ButtonX, DAT_ButtonY);
                                DAT_TextureRenderCoreObject.drawBitmapFace(
                                    button + 19, DAT_ButtonX + 4, DAT_ButtonY + 4);
                            }
                        } else {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, ai + 522, DAT_ButtonX, DAT_ButtonY);
                        }
                    } else if (ai == 0) {
                        if (DAT_GameCore.lordIcons[button] == 0) {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 539, DAT_ButtonX, DAT_ButtonY, 12);
                        } else if (DAT_GameCore.lordIcons[button] == 1) {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 540, DAT_ButtonX, DAT_ButtonY, 12);
                        } else if (DAT_TextureRenderCoreObject.bitmapFaceSizes[button + 19] > 0) {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 541, DAT_ButtonX, DAT_ButtonY, 12);
                            DAT_TextureRenderCoreObject.drawBitmapFaceWithBlend(
                                button + 19, DAT_ButtonX + 4, DAT_ButtonY + 4, 12);
                        }
                    } else {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, ai + 522, DAT_ButtonX, DAT_ButtonY, 12);
                    }
                    if (index == DAT_LastTeamMemberIndex) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                            514, DAT_ButtonX - 6, DAT_ButtonY - 6, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 513,
                            0);
                    }
                    // the signs: resource, help, orders; the blend by if (a conditional expression loses the match)
                    int blend = 0;
                    if (index != DAT_LastTeamMemberIndex) {
                        blend = 8;
                    }
                    int resource = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                       .goodsRequestTypeByPlayer[button];
                    if (resource == OpenSHC::Game::Resources::RT_PITCH) {
                        resource = OpenSHC::Game::Resources::RT_PARTIALPITCH;
                    }
                    // counted from wood on, in a statement of its own (inside the test the match is lost)
                    resource -= OpenSHC::Game::Resources::RT_WOOD;
                    if (resource >= 0) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                            resource + 580, DAT_ButtonX + 60, DAT_ButtonY - 12,
                            OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 603, blend);
                    }
                    if (DAT_GameState.playerDataArray[button].isNotNervousByEnemyTroopValue) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                            DAT_00df42b0 + 578, DAT_ButtonX + 60, DAT_ButtonY + 60,
                            OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 603, blend);
                    }
                    if (DAT_GameState.playerDataArray[button].allyRequestType == 1) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                            576, DAT_ButtonX - 15, DAT_ButtonY + 57, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 577,
                            blend);
                    }
                    if (DAT_GameState.playerDataArray[button].allyRequestType == 2) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                            604, DAT_ButtonX - 15, DAT_ButtonY + 57, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 605,
                            blend);
                    }
                    return;
                }
                if (button != 10) {
                    return;
                }
                // 10: the panel; its frame tile by tile, then the selected ally's state in it
                int const buttonX = DAT_ButtonX;
                int const buttonY = DAT_ButtonY;
                for (int rowY = 0; rowY < DAT_ButtonH; rowY += 24) {
                    // no first value (7 as its first value loses the match)
                    int row;
                    if (rowY == 0) {
                        row = 1;
                    } else if (rowY == DAT_ButtonH - 24) {
                        row = 13;
                    } else {
                        row = 7;
                    }
                    for (int columnX = 0; columnX < 648; columnX += 24) {
                        int picture = row;
                        if (columnX != 0) {
                            if (columnX == 624) {
                                picture = row + 2;
                            } else if (row == 7) {
                                continue;
                            } else {
                                picture = row + 1;
                            }
                        }
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                            picture, columnX + buttonX, buttonY + rowY, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                            picture + 3, 0);
                    }
                }
                DAT_PencilRenderCore.drawBlendedBlackBox(
                    buttonX + 24, buttonY + 24, buttonX + 623, DAT_ButtonH + buttonY - 25, 20);
                // button takes the ally's player ID here too, as above
                button = DAT_SomeTeamMemberPlayerIDArray[DAT_LastTeamMemberIndex];
                // its full ID read once (read twice, the match is lost)
                int const fullID = DAT_GameSynchronyState.currentPlayerFullIDArray[button];
                if (fullID == -1 && !DAT_GameSynchronyState.isAIPlayer(button)) {
                    return;
                }
                // the player's name, or the AI lord's
                int y = DAT_ButtonY + 24;
                int const x = DAT_ButtonX + 24;
                if (fullID != -1) {
                    DAT_TextManagerObject.renderInGameText(DAT_GameSynchronyState.DAT_PlayerNames[button], x, y,
                        OpenSHC::Text::TTA_LEFT,
                        DAT_RenderingDefinedData.ColorTable1[DAT_BlendingDefinedData.PlayerSlotUnitColor[button]], 0,
                        17, FALSE);
                } else {
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(
                        OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM,
                        DAT_GameSynchronyState.aiVariationArray[button] + 103
                            + DAT_GameSynchronyState.currentAIArray[button] * 8,
                        x, y, OpenSHC::Text::TTA_LEFT,
                        DAT_RenderingDefinedData.ColorTable1[DAT_BlendingDefinedData.PlayerSlotUnitColor[button]], 0,
                        17, FALSE);
                }
                // the resource it asks for: "Requests", the amount, the resource's picture and its name
                int resource = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                   .goodsRequestTypeByPlayer[button];
                if (resource == OpenSHC::Game::Resources::RT_PITCH) {
                    resource = OpenSHC::Game::Resources::RT_PARTIALPITCH;
                }
                resource -= OpenSHC::Game::Resources::RT_WOOD;
                y += 32;
                // tested this way round (the other way, the match is lost)
                if (resource < 0) {
                    // "No Goods Requested"
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_ALLIES, 1, x, y,
                        OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE);
                } else {
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_ALLIES, 12, x, y,
                        OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE);
                    DAT_TextManagerObject.renderLeftAlignedNumberToScreen(
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .goodsRequestAmountByPlayer[button],
                        x + 5, y, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE);
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                        resource + 580, DAT_TextManagerObject.currentXOffset + x + 10, y - 8,
                        OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 603, 0);
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_GOODS,
                        resource + OpenSHC::Game::Resources::RT_WOOD, x + 45, y, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE);
                }
                // its orders: "No Orders", or "Orders:", "Attack" or "Defend", and the target: "You" or a picture
                y += 32;
                if (DAT_GameState.playerDataArray[button].allyRequestType == 0) {
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_ALLIES, 2, x, y,
                        OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE);
                } else {
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_ALLIES, 16, x, y,
                        OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE);
                    if (DAT_GameState.playerDataArray[button].allyRequestType == 1) {
                        DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_ALLIES, 10, x + 5,
                            y, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE);
                    }
                    if (DAT_GameState.playerDataArray[button].allyRequestType == 2) {
                        DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_ALLIES, 17, x + 5,
                            y, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE);
                    } else if (DAT_GameState.playerDataArray[button].allyRequestTargetPlayerID
                        == DAT_GameSynchronyState.currentPlayerSlotID) {
                        DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_ALLIES, 18,
                            x + 10, y, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE);
                    } else {
                        // a face in a frame, or an AI lord's picture; x before y (the other order loses the match)
                        int const iconX = DAT_TextManagerObject.currentXOffset + x + 10;
                        int const iconY = y - 12;
                        // the picture in each arm (called once before the test, the match is lost)
                        if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_GameState.playerDataArray[button]
                                    .allyRequestTargetPlayerID]
                            != -1) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                                DAT_GameState.playerDataArray[button].allyRequestTargetPlayerID + 718, iconX, iconY);
                            DAT_TextureRenderCoreObject.drawBitmapFaceHalfSize(
                                DAT_GameState.playerDataArray[button].allyRequestTargetPlayerID + 19, iconX + 2,
                                iconY + 2);
                            DAT_PencilRenderCore.drawBorderBox(
                                iconX, iconY, iconX + 35, iconY + 35, COL_BLACK.shortValue);
                        } else {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                                DAT_GameState.playerDataArray[button].allyRequestTargetPlayerID + 718, iconX, iconY);
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                                DAT_GameSynchronyState
                                        .currentAIArray[DAT_GameState.playerDataArray[button].allyRequestTargetPlayerID]
                                    + 700,
                                iconX, iconY);
                        }
                    }
                }
                // "Help Needed!"
                y += 32;
                if (DAT_GameState.playerDataArray[button].isNotNervousByEnemyTroopValue) {
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_ALLIES, 4, x, y,
                        OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE);
                }
                // this ally's request that you attack: "Attack" and the target's picture
                int const own = DAT_GameSynchronyState.currentPlayerSlotID;
                if (DAT_GameState.playerDataArray[own].allyRequestType != 1) {
                    return;
                }
                if (DAT_GameSynchronyState
                        .currentPlayerFullIDArray[DAT_GameState.playerDataArray[own].allyRequesterPlayerID]
                    == -1) {
                    return;
                }
                if (DAT_GameState.playerDataArray[own].allyRequesterPlayerID != button) {
                    return;
                }
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_ALLIES, 10, x, y,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE);
                // new variables (changing x and y loses the match)
                int const iconX = DAT_TextManagerObject.currentXOffset + x + 10;
                int const iconY = y - 5;
                // the picture in each arm, as above
                if (DAT_GameSynchronyState
                        .currentPlayerFullIDArray[DAT_GameState.playerDataArray[own].allyRequestTargetPlayerID]
                    != -1) {
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                        DAT_GameState.playerDataArray[own].allyRequestTargetPlayerID + 718, iconX, iconY);
                    DAT_TextureRenderCoreObject.drawBitmapFaceHalfSize(
                        DAT_GameState.playerDataArray[own].allyRequestTargetPlayerID + 19, iconX + 2, iconY + 2);
                    DAT_PencilRenderCore.drawBorderBox(iconX, iconY, iconX + 35, iconY + 35, COL_BLACK.shortValue);
                    return;
                }
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                    DAT_GameState.playerDataArray[own].allyRequestTargetPlayerID + 718, iconX, iconY);
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                    DAT_GameSynchronyState.currentAIArray[DAT_GameState.playerDataArray[own].allyRequestTargetPlayerID]
                        + 700,
                    iconX, iconY);
                return;
            }
            // above 19, and -1: a plain button (moved before the portraits, the match is lost)
            OpenSHC::UI::MenuItems::ButtonRenderers::
                RenderCurrentNotActiveButtonWithPossibleAlphaTexOnCurrentSurfaceUnk();
            if (!DAT_ButtonCurrentlyInteracting) {
                return;
            }
            if (button == 20) {
                DAT_00df51f4 = 1;
                // "Set Orders"
                DAT_00df51f0 = 5;
            } else if (button == 21) {
                DAT_00df51f4 = 1;
                // "Send Goods"
                DAT_00df51f0 = 6;
            } else if (button == 22) {
                DAT_00df51f4 = 1;
                // "Request Goods"
                DAT_00df51f0 = 7;
            }
        }

    }
}
}

#include "../Chat.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

#include <string.h>

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace Chat {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047FF20
            // FUNCTION: STRONGHOLDCRUSADER 0x0047FD50
            void MenuItemRenderFunction_Chat_MostButtons(int buttonID)
            {
                DAT_ButtonUnknownZero = FALSE;
                // a negative button ID is the button of player -buttonID
                if (buttonID < 0) {
                    int const player = -buttonID;
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[player] != -1) {
                        TCHAR name[100];
                        _tcsncpy(name, DAT_GameSynchronyState.DAT_PlayerNames[player], TCHAR_COUNT(sizeof(name)) - 1);
                        name[TCHAR_COUNT(sizeof(name)) - 1] = '\0';
                        int const nameLength = _tcslen(name);
                        int nameWidth = 0;
                        // cut the name where it gets wider than the 170 pixel button label
                        for (int i = 0; i < nameLength; ++i) {
                            nameWidth += DAT_TextManagerObject.getCharWidth(name[i], 18);
                            if (nameWidth > 170) {
                                name[i] = '\0';
                                break;
                            }
                        }
                        DAT_ButtonCurrentlyInteracting
                            = DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[player] != 0;
                        AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                        // both states draw the name in the player's colour
                        if (!DAT_ButtonCurrentlyInteracting) {
                            DAT_TextManagerObject.renderTextToScreen(name, DAT_ButtonX + 5, DAT_ButtonY + 7, 170,
                                DAT_RenderingDefinedData
                                    .ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[player]],
                                18, FALSE, 0);
                        } else {
                            DAT_TextManagerObject.renderTextToScreen(name, DAT_ButtonX + 5, DAT_ButtonY + 7, 170,
                                DAT_RenderingDefinedData
                                    .ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[player]],
                                18, FALSE, 0);
                        }
                        if (DAT_GameSynchronyState.countPlayersInSameTeam(player) > 1) {
                            // a small bar in the colour of every player of the team, 7 pixels apart
                            int barCount = 0;
                            for (int teammate = 1; teammate < countof(DAT_GameState.mapAndTime.playerTeams);
                                ++teammate) {
                                if (DAT_GameState.mapAndTime.playerTeams[teammate]
                                    == DAT_GameState.mapAndTime.playerTeams[player]) {
                                    int const left = DAT_ButtonX + barCount * 7;
                                    DAT_PencilRenderCore.drawColorBox(left + 4, DAT_ButtonY + 4, left + 12,
                                        DAT_ButtonY + 6,
                                        DAT_TextureRenderCoreObject.transformBGR24ToScreenColor(DAT_RenderingDefinedData
                                                .ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[teammate]]));
                                    ++barCount;
                                }
                            }
                        }
                    } else {
                        DAT_ButtonCurrentlyInteracting = FALSE;
                        DAT_ButtonUnknownZero = TRUE;
                    }
                } else {
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    // each state works out the label's position itself and differs only in the colour
                    if (!DAT_ButtonCurrentlyInteracting) {
                        int const textX = DAT_ButtonX + DAT_ButtonW / 2;
                        int const textY = DAT_ButtonY + 7;
                        DAT_TextManagerObject.renderTextToScreen(
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, buttonID),
                            textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE,
                            0);
                    } else {
                        int const textX = DAT_ButtonX + DAT_ButtonW / 2;
                        int const textY = DAT_ButtonY + 7;
                        DAT_TextManagerObject.renderTextToScreen(
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, buttonID),
                            textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE,
                            0);
                    }
                }
            }

        }
    }
}
}

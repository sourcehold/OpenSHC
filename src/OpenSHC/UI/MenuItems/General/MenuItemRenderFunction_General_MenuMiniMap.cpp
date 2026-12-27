#include "../General.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/INT_00b95950.hpp"
#include "OpenSHC/Globals/INT_00b95960.hpp"
#include "OpenSHC/Globals/INT_00b95f6c.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00428180
        // FUNCTION: STRONGHOLDCRUSADER 0x00428150
        void General::MenuItemRenderFunction_General_MenuMiniMap(int unused)
        {
            if (OpenSHC::UI::MenuItems::LobbyMenu::AModalDialogIsActiveButIsNotQuitting()) {
                return;
            }
            int const buttonX = DAT_ButtonX;
            int const buttonY = DAT_ButtonY;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_PencilRenderCore.drawBorderedBoxWithCustomBlendedBackground(
                buttonX - 108, buttonY - 108, 216, 216, DAT_ButtonBackgroundBlendStrength);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            if (DAT_GameSynchronyState.DAT_MapSelectionTotalNumber == 0
                || DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected == -1) {
                return;
            }
            if (DAT_ButtonBackgroundBlendStrength == 0) {
                DAT_MinimapViewState.renderMinimapPreview(buttonX - 100, buttonY - 100);
                for (int position = 0; position < countof(DAT_GameCore.keepPositions); ++position) {
                    int const keepX = DAT_GameCore.keepPositions[position].x;
                    if (keepX < 0) {
                        continue;
                    }
                    char const player = DAT_GameSynchronyState.playerPositionsArray[position];
                    if (player == INT_00b95960) {
                        continue;
                    }
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    // -10 marks a free position
                    if (player == -10) {
                        if (INT_00b95950 == position) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3, 211,
                                keepX - 103 + buttonX, DAT_GameCore.keepPositions[position].y - 107 + buttonY);
                        } else {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3, 220,
                                keepX - 103 + buttonX, DAT_GameCore.keepPositions[position].y - 107 + buttonY);
                        }
                    } else {
                        if (DAT_GameSynchronyState.DAT_PlayerGroupArray[player + 1] > 0) {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                                DAT_GameSynchronyState.DAT_PlayerGroupArray[player + 1] * 2 + 492, keepX - 96 + buttonX,
                                DAT_GameCore.keepPositions[position].y - 100 + buttonY, 12);
                        }
                        // the keep x and the player are read again below: the locals instead lose the match
                        if (INT_00b95f6c != 0) {
                            int const drawX = DAT_GameCore.keepPositions[position].x - 113 + buttonX;
                            int const playerIndex = DAT_GameSynchronyState.playerPositionsArray[position];
                            int const drawY = DAT_GameCore.keepPositions[position].y - 116 + buttonY;
                            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerIndex + 1] != -1) {
                                // Render Player portrait
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, playerIndex + 719, drawX, drawY);
                                DAT_TextureRenderCoreObject.drawBitmapFaceHalfSize(
                                    DAT_GameSynchronyState.playerPositionsArray[position] + 20, drawX + 2, drawY + 2);
                                DAT_PencilRenderCore.drawBorderBox(
                                    drawX, drawY, drawX + 35, drawY + 35, COL_BLACK.shortValue);
                            } else if (DAT_GameSynchronyState.currentAIArray[playerIndex + 1] != 0) {
                                // Render AI portrait
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, playerIndex + 719, drawX, drawY);
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                                    DAT_GameSynchronyState
                                            .currentAIArray[DAT_GameSynchronyState.playerPositionsArray[position] + 1]
                                        + 700,
                                    drawX, drawY);
                            }
                        } else if (INT_00b95950 == position) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3,
                                DAT_GameSynchronyState.playerPositionsArray[position] + 212,
                                DAT_GameCore.keepPositions[position].x - 103 + buttonX,
                                DAT_GameCore.keepPositions[position].y - 107 + buttonY);
                        } else {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                                DAT_GameSynchronyState.playerPositionsArray[position] + 470,
                                DAT_GameCore.keepPositions[position].x - 103 + buttonX,
                                DAT_GameCore.keepPositions[position].y - 107 + buttonY);
                        }
                    }
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                }
                if (INT_00b95960 >= 0) {
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, INT_00b95960 + 470,
                        DAT_MouseState.screenSpaceX - 5, DAT_MouseState.screenSpaceY - 7);
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    if (!DAT_MouseState.leftClickState && !DAT_MouseState.draggingStopped) {
                        INT_00b95960 = -1;
                    }
                }
            }
            INT_00b95950 = -1;
        }

    }
}
}

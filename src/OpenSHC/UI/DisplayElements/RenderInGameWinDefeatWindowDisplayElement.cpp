#include "../DisplayElements.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/GameLanguage.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AFCA0
    // FUNCTION: STRONGHOLDCRUSADER 0x004AFB30
    void DisplayElements::RenderInGameWinDefeatWindowDisplayElement(int posX, int posY, DWORD elementState)
    {
        // the original has a security cookie, so its source had a buffer here whose address was taken; nothing
        // reads it, so its type and length are a guess
        char unused[8];
        char* unusedPointer = unused;
        // eight seconds after the game is over, on to the next screen
        if (8000 < timeGetTime() - DAT_GameState.mapAndTime.gameOverTime) {
            if (DAT_GameState.mapAndTime.playerIsAlive[DAT_GameSynchronyState.currentPlayerSlotID] != 0) {
                DAT_GameCore.isVictoryPending = 0;
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MISSION_FINISHED_TRANSITION, 0);
            } else {
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_GAME_LOST, 0);
            }
        }
        // the window is as high as the list of the players still alive, in whole steps of 30
        int players = 0;
        for (int player = 1; player < countof(DAT_GameState.mapAndTime.playerIsAlive); ++player) {
            if (DAT_GameState.mapAndTime.playerIsAlive[player] != 0) {
                ++players;
            }
        }
        DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        int height = players * 30 - 6;
        height += 29 - (height + 29) % 30;
        posY += -28 - height / 2;
        DAT_PencilRenderCore.drawBorderedBoxWithBlendedBackground(posX - 264, posY - 19, 528, height + 96);
        DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        if (DAT_GameState.mapAndTime.playerIsAlive[DAT_GameSynchronyState.currentPlayerSlotID] != 0) {
            // "Victory"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 16), posX,
                posY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 15, FALSE, 0);
        } else {
            // "Defeat"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 17), posX,
                posY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 15, FALSE, 0);
        }
        // each player still alive: the name in the player's colour and "Wins" behind it
        posY += 57;
        for (int player = 1; player < countof(DAT_GameState.mapAndTime.playerIsAlive); ++player) {
            if (DAT_GameState.mapAndTime.playerIsAlive[player] != 0) {
                if (DAT_TextManagerObject.gameLanguage == OpenSHC::Text::GL_ENGLISH
                    || DAT_TextManagerObject.gameLanguage == OpenSHC::Text::GL_AMERICAN) {
                    DAT_TextManagerObject.renderInGameTextWithShadow(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        posX - 28, posY, OpenSHC::Text::TTA_CENTER,
                        DAT_RenderingDefinedData.ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[player]], 0, 17,
                        FALSE, 0);
                    // the colour, then x, in locals in front of the call (in the call, or x first, loses the match)
                    uint const winsColor
                        = DAT_RenderingDefinedData.ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[player]];
                    int const winsX = DAT_TextManagerObject.currentXOffset / 2 - 22 + posX;
                    // "Wins"
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 64),
                        winsX, posY, OpenSHC::Text::TTA_LEFT, winsColor, 0, 17, FALSE, 0);
                } else {
                    DAT_TextManagerObject.renderInGameTextWithShadow(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        posX - 78, posY, OpenSHC::Text::TTA_CENTER,
                        DAT_RenderingDefinedData.ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[player]], 0, 18,
                        FALSE, 0);
                    uint const winsColor
                        = DAT_RenderingDefinedData.ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[player]];
                    int const winsX = DAT_TextManagerObject.currentXOffset / 2 - 72 + posX;
                    // "Wins"
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 64),
                        winsX, posY, OpenSHC::Text::TTA_LEFT, winsColor, 0, 18, FALSE, 0);
                }
                posY += 30;
            }
        }
    }

}
}

#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042A910
        // FUNCTION: STRONGHOLDCRUSADER 0x0042A8E0
        void LobbyMenu::SetAIPlayerNickNames()
        {
            for (int player = 1; player < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++player) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[player] != -1
                    || DAT_GameSynchronyState.currentAIArray[player] == AI::AITA_NULL) {
                    continue;
                }
                switch (DAT_GameSynchronyState.currentAIArray[player]) {
                case AI::AITA_RAT:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 111));
                    break;
                case AI::AITA_SNAKE:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 119));
                    break;
                case AI::AITA_PIG:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 127));
                    break;
                case AI::AITA_WOLF:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 135));
                    break;
                case AI::AITA_SALADIN:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 143));
                    break;
                case AI::AITA_CALIPH:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 151));
                    break;
                case AI::AITA_SULTAN:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 159));
                    break;
                case AI::AITA_RICHARD:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 167));
                    break;
                case AI::AITA_FREDERICK:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 175));
                    break;
                case AI::AITA_PHILIPP:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 183));
                    break;
                case AI::AITA_WAZIR:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 191));
                    break;
                case AI::AITA_EMIR:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 199));
                    break;
                case AI::AITA_NIZAR:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 207));
                    break;
                case AI::AITA_SHERIFF:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 215));
                    break;
                case AI::AITA_MARSHAL:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 223));
                    break;
                case AI::AITA_ABBOT:
                    _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[player],
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_GameSynchronyState.aiVariationArray[player] + 231));
                    break;
                }
            }
        }

    }
}
}

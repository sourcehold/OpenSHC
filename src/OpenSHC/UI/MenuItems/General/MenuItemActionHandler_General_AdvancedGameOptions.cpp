#pragma warning(disable : 4996)

#include "../General.func.hpp"

#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/Synchrony/Commands.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/INT_00b960cc.hpp"

#include <stdio.h>

#ifdef UNICODE
#include "OpenSHC/Global.func.hpp"
#endif

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00429A70
        // FUNCTION: STRONGHOLDCRUSADER 0x00429a40
        void __cdecl General::MenuItemActionHandler_General_AdvancedGameOptions(int param_1)
        {
            if (DAT_GameSynchronyState.isHost == 0) {
                return;
            }
            int activeDialog = DAT_MenuModalComposition1.activeModalDialogID;
            if (activeDialog == 42 || activeDialog == 43) {
                return;
            }
            if (activeDialog == 37 && param_1 != -1000 && param_1 != -10 && param_1 != -11 && param_1 != -12
                && param_1 != -13 && param_1 != -14 && param_1 != 99 && param_1 != 100 && param_1 != 83
                && param_1 != 109 && param_1 != 82 && param_1 != 94) {
                return;
            }
            if (DAT_GameSynchronyState.currentGameMode == 99 && (param_1 == 93 || param_1 == 31)) {
                return;
            }
            if (activeDialog == 120 || activeDialog == 118 || activeDialog == 119) {
                return;
            }
            if (param_1 == 14) {
                if (DAT_MenuModalComposition2.activeModalDialogID == -1 || INT_00b960cc != 1) {
                    INT_00b960cc = 1;
                    DAT_MenuModalComposition2.setSliderParameters(0, 10000, DAT_GameSynchronyState.skirmishStartGold,
                        (undefined*)&DAT_GameSynchronyState.skirmishStartGold,
                        (Util::FunctionTypes::NoArgCallback*)
                            OpenSHC::UI::MenuItems::LobbyMenu::QueueChangeGameIntensityOrBalance);
                    DAT_MenuModalComposition2.setExtraActiveModalDialog(
                        (UI::Enums::MenuModalType)23, DAT_ButtonX + 72, DAT_ButtonY + 4);
                }
            } else if (param_1 == 15) {
                DAT_MenuModalComposition2.setSliderParameters(0, 100, DAT_GameSynchronyState.skirmishDefaultPopularity,
                    (undefined*)&DAT_GameSynchronyState.skirmishDefaultPopularity,
                    (Util::FunctionTypes::NoArgCallback*)
                        OpenSHC::UI::MenuItems::LobbyMenu::QueueChangeGameIntensityOrBalance);
                DAT_MenuModalComposition2.setExtraActiveModalDialog(
                    (UI::Enums::MenuModalType)23, DAT_ButtonX + 23, DAT_ButtonY + 35);
            } else if (param_1 == 82) {
                if (DAT_MenuModalComposition2.activeModalDialogID == -1 || INT_00b960cc != 2) {
                    INT_00b960cc = 2;
                    DAT_MenuModalComposition2.setSliderParameters(20, 90, DAT_GameSynchronyState.skirmishGameSpeedLevel,
                        (undefined*)&DAT_GameSynchronyState.skirmishGameSpeedLevel,
                        (Util::FunctionTypes::NoArgCallback*)
                            OpenSHC::UI::MenuItems::LobbyMenu::CallbackSetMultiplayerSpeedLevel);
                    DAT_MenuModalComposition2.setExtraActiveModalDialog(
                        (UI::Enums::MenuModalType)23, DAT_ButtonX + 72, DAT_ButtonY + 4);
                }
            } else if (param_1 == 31) {
                DAT_GameSynchronyState.skirmishTechLevel += 2;
                if (DAT_GameSynchronyState.skirmishTechLevel > 5) {
                    DAT_GameSynchronyState.skirmishTechLevel = 0;
                }
                OpenSHC::UI::MenuItems::LobbyMenu::SetupSkirmishBalanceAndOrIntensity();
            } else if (param_1 == 36) {
                DAT_MenuModalComposition1.setModalSliderParameters(79, 51, 2,
                    DAT_GameSynchronyState.skirmishWinCondition, (int*)&DAT_GameSynchronyState.skirmishWinCondition,
                    (Util::FunctionTypes::NoArgCallback*)
                        OpenSHC::UI::MenuItems::LobbyMenu::QueueChangeGameIntensityOrBalance);
                DAT_MenuModalComposition1.setExtraActiveModalDialog(
                    (UI::Enums::MenuModalType)24, DAT_ButtonX + 5, DAT_ButtonY + 35);
            } else if (param_1 == 83) {
                DAT_GameSynchronyState.skirmishTroopsCostGold ^= 1;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)52);
            } else if (param_1 == 109) {
                DAT_GameState.mapAndTime.skirmishFogOfWar += 1;
                if (DAT_GameState.mapAndTime.skirmishFogOfWar == 3) {
                    DAT_GameState.mapAndTime.skirmishFogOfWar = 0;
                }
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)52);
            } else if (param_1 == 93) {
                DAT_MenuModalComposition1.activateModalDialog((UI::Enums::MenuModalType)32, FALSE);
            } else if (param_1 == 103) {
                DAT_MenuModalComposition1.activateModalDialog((UI::Enums::MenuModalType)37, FALSE);
            } else if (param_1 == 94) {
                if (DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes == 0) {
                    DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes = 5;
                } else if (DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes == 5) {
                    DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes = 10;
                } else if (DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes == 10) {
                    DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes = 20;
                } else if (DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes == 20) {
                    DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes = 0;
                }
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)52);
                if (DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes == 0) {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 94),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 94),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#endif
                }
                if (DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes == 5) {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 94),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 96));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 94),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 96));
#endif
                }
                if (DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes == 10) {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 94),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 97));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 94),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 97));
#endif
                }
                if (DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes == 20) {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 94),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 98));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 94),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 98));
#endif
                }
                DAT_UserTextHandlerState.copyIntoTextArray(DAT_GameSynchronyState.receivedChatMessage);
                for (int i = 0; i < countof(DAT_GameSynchronyState.DAT_ChatMessageReceiverArray); ++i) {
                    DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[i] = 1;
                }
                DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[DAT_GameSynchronyState.currentPlayerSlotID] = 0;
                DAT_GameSynchronyState.DAT_ChatTauntOrMessage = 10000;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)14);
                DAT_UserTextHandlerState.clearEntry(DAT_UserTextHandlerState.textArrayIndex);
            } else if (param_1 == 99) {
                DAT_GameSynchronyState.skirmishStrongWalls ^= 1;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)52);
#ifdef UNICODE
                OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage, TEXT(S__S__S_005A228C),
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 99),
                    DAT_GameSynchronyState.skirmishStrongWalls != 0
                        ? DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GAME_OPTIONS, 13)
                        : DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#else
                sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 99),
                    DAT_GameSynchronyState.skirmishStrongWalls != 0
                        ? DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GAME_OPTIONS, 13)
                        : DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#endif
                DAT_UserTextHandlerState.copyIntoTextArray(DAT_GameSynchronyState.receivedChatMessage);
                for (int i = 0; i < countof(DAT_GameSynchronyState.DAT_ChatMessageReceiverArray); ++i) {
                    DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[i] = 1;
                }
                DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[DAT_GameSynchronyState.currentPlayerSlotID] = 0;
                DAT_GameSynchronyState.DAT_ChatTauntOrMessage = 10000;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)14);
                DAT_UserTextHandlerState.clearEntry(DAT_UserTextHandlerState.textArrayIndex);
            } else if (param_1 == 100) {
                DAT_GameSynchronyState.skirmishAlliances ^= 1;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)52);
            } else if (param_1 == -1000) {
                DAT_MenuModalComposition1.activateModalDialog((UI::Enums::MenuModalType)-1, FALSE);
            } else if (param_1 == -1) {
                DAT_MenuModalComposition2.setSliderParameters(2000, 150000, DAT_GameSynchronyState.skirmishPoints,
                    (undefined*)&DAT_GameSynchronyState.skirmishPoints,
                    (Util::FunctionTypes::NoArgCallback*)
                        OpenSHC::UI::MenuItems::LobbyMenu::QueueChangeGameIntensityOrBalance);
                DAT_MenuModalComposition2.textGroup = DE::SHCDE::TEXT_XPLAY_WAITING_ROOM;
                DAT_MenuModalComposition2.textIndex = 88;
                DAT_MenuModalComposition2.setExtraActiveModalDialog(
                    (UI::Enums::MenuModalType)23, DAT_ButtonX - 23, DAT_ButtonY + 63);
            } else if (param_1 == -10) {
                DAT_GameSynchronyState.skirmishNoCowThrowing ^= 1;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)52);
#ifdef UNICODE
                OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage, TEXT(S__S__S_005A228C),
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 5),
                    DAT_GameSynchronyState.skirmishNoCowThrowing != 0
                        ? DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GAME_OPTIONS, 13)
                        : DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#else
                sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 5),
                    DAT_GameSynchronyState.skirmishNoCowThrowing != 0
                        ? DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GAME_OPTIONS, 13)
                        : DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#endif
                DAT_UserTextHandlerState.copyIntoTextArray(DAT_GameSynchronyState.receivedChatMessage);
                for (int i = 0; i < countof(DAT_GameSynchronyState.DAT_ChatMessageReceiverArray); ++i) {
                    DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[i] = 1;
                }
                DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[DAT_GameSynchronyState.currentPlayerSlotID] = 0;
                DAT_GameSynchronyState.DAT_ChatTauntOrMessage = 10000;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)14);
                DAT_UserTextHandlerState.clearEntry(DAT_UserTextHandlerState.textArrayIndex);
            } else if (param_1 == -11) {
                DAT_GameSynchronyState.skirmishNoDogs ^= 1;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)52);
                if (DAT_GameSynchronyState.skirmishNoDogs != 0) {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 6),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GAME_OPTIONS, 13));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 6),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GAME_OPTIONS, 13));
#endif
                } else {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 6),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 6),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#endif
                }
                DAT_UserTextHandlerState.copyIntoTextArray(DAT_GameSynchronyState.receivedChatMessage);
                for (int i = 0; i < countof(DAT_GameSynchronyState.DAT_ChatMessageReceiverArray); ++i) {
                    DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[i] = 1;
                }
                DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[DAT_GameSynchronyState.currentPlayerSlotID] = 0;
                DAT_GameSynchronyState.DAT_ChatTauntOrMessage = 10000;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)14);
                DAT_UserTextHandlerState.clearEntry(DAT_UserTextHandlerState.textArrayIndex);
            } else if (param_1 == -13) {
                DAT_GameSynchronyState.skirmishExtremeMode ^= 1;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)52);
                if (DAT_GameSynchronyState.skirmishExtremeMode != 0) {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 13),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GAME_OPTIONS, 13));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 13),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GAME_OPTIONS, 13));
#endif
                } else {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 13),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 13),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#endif
                }
                DAT_UserTextHandlerState.copyIntoTextArray(DAT_GameSynchronyState.receivedChatMessage);
                for (int i = 0; i < countof(DAT_GameSynchronyState.DAT_ChatMessageReceiverArray); ++i) {
                    DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[i] = 1;
                }
                DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[DAT_GameSynchronyState.currentPlayerSlotID] = 0;
                DAT_GameSynchronyState.DAT_ChatTauntOrMessage = 10000;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)14);
                DAT_UserTextHandlerState.clearEntry(DAT_UserTextHandlerState.textArrayIndex);
            } else if (param_1 == -14) {
                DAT_GameSynchronyState.skirmishExtremeMode2 ^= 1;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)52);
                if (DAT_GameSynchronyState.skirmishExtremeMode != 0) {
                    // the language versions have this option's name one line earlier in their text file
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 13),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GAME_OPTIONS, 13));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 14),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_GAME_OPTIONS, 13));
#endif
                } else {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 13),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 14),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#endif
                }
                DAT_UserTextHandlerState.copyIntoTextArray(DAT_GameSynchronyState.receivedChatMessage);
                for (int i = 0; i < countof(DAT_GameSynchronyState.DAT_ChatMessageReceiverArray); ++i) {
                    DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[i] = 1;
                }
                DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[DAT_GameSynchronyState.currentPlayerSlotID] = 0;
                DAT_GameSynchronyState.DAT_ChatTauntOrMessage = 10000;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)14);
                DAT_UserTextHandlerState.clearEntry(DAT_UserTextHandlerState.textArrayIndex);
            } else if (param_1 == -12) {
                DAT_GameSynchronyState.skirmishNoRushSetting += 1;
                if ((int)DAT_GameSynchronyState.skirmishNoRushSetting >= 6) {
                    DAT_GameSynchronyState.skirmishNoRushSetting = 0;
                }
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)52);
                if (DAT_GameSynchronyState.skirmishNoRushSetting == 0) {
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadow(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95,
                        DAT_ButtonX + DAT_ButtonW - 20, DAT_ButtonY + 7, Text::TTA_RIGHT,
                        OpenSHC::Rendering::Colors::COL_B8E6F5, 0, 18, FALSE,
                        (((int)DAT_ButtonBackgroundBlendStrength - 32) * 32) / 32 + 32);
                }
                if (DAT_GameSynchronyState.skirmishNoRushSetting == 1) {
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadow(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 96,
                        DAT_ButtonX + DAT_ButtonW - 20, DAT_ButtonY + 7, Text::TTA_RIGHT,
                        OpenSHC::Rendering::Colors::COL_B8E6F5, 0, 18, FALSE,
                        (((int)DAT_ButtonBackgroundBlendStrength - 32) * 32) / 32 + 32);
                }
                if (DAT_GameSynchronyState.skirmishNoRushSetting == 2) {
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadow(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 97,
                        DAT_ButtonX + DAT_ButtonW - 20, DAT_ButtonY + 7, Text::TTA_RIGHT,
                        OpenSHC::Rendering::Colors::COL_B8E6F5, 0, 18, FALSE,
                        (((int)DAT_ButtonBackgroundBlendStrength - 32) * 32) / 32 + 32);
                }
                if (DAT_GameSynchronyState.skirmishNoRushSetting == 3) {
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadow(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 98,
                        DAT_ButtonX + DAT_ButtonW - 20, DAT_ButtonY + 7, Text::TTA_RIGHT,
                        OpenSHC::Rendering::Colors::COL_B8E6F5, 0, 18, FALSE,
                        (((int)DAT_ButtonBackgroundBlendStrength - 32) * 32) / 32 + 32);
                }
                if (DAT_GameSynchronyState.skirmishNoRushSetting == 4) {
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadow(DE::SHCDE::TEXT_SKIRMISH_MISC, 8,
                        DAT_ButtonX + DAT_ButtonW - 20, DAT_ButtonY + 7, Text::TTA_RIGHT,
                        OpenSHC::Rendering::Colors::COL_B8E6F5, 0, 18, FALSE,
                        (((int)DAT_ButtonBackgroundBlendStrength - 32) * 32) / 32 + 32);
                }
                if (DAT_GameSynchronyState.skirmishNoRushSetting == 5) {
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadow(DE::SHCDE::TEXT_SKIRMISH_MISC, 9,
                        DAT_ButtonX + DAT_ButtonW - 20, DAT_ButtonY + 7, Text::TTA_RIGHT,
                        OpenSHC::Rendering::Colors::COL_B8E6F5, 0, 18, FALSE,
                        (((int)DAT_ButtonBackgroundBlendStrength - 32) * 32) / 32 + 32);
                }
                switch (DAT_GameSynchronyState.skirmishNoRushSetting) {
                case 0: {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 7),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 7),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 95));
#endif
                    break;
                }
                case 1: {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 7),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 96));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 7),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 96));
#endif
                    break;
                }
                case 2: {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 7),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 97));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 7),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 97));
#endif
                    break;
                }
                case 3: {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 7),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 98));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 7),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 98));
#endif
                    break;
                }
                case 4: {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 7),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 8));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 7),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 8));
#endif
                    break;
                }
                case 5: {
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                        TEXT(S__S__S_005A228C),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 7),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 9));
#else
                    sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__s_005a228c,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 7),
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SKIRMISH_MISC, 9));
#endif
                    break;
                }
                }
                DAT_UserTextHandlerState.copyIntoTextArray(DAT_GameSynchronyState.receivedChatMessage);
                for (int i = 0; i < countof(DAT_GameSynchronyState.DAT_ChatMessageReceiverArray); ++i) {
                    DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[i] = 1;
                }
                DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[DAT_GameSynchronyState.currentPlayerSlotID] = 0;
                DAT_GameSynchronyState.DAT_ChatTauntOrMessage = 10000;
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)14);
                DAT_UserTextHandlerState.clearEntry(DAT_UserTextHandlerState.textArrayIndex);
            }
            for (int i = 0; i < countof(DAT_GameSynchronyState.DAT_ChatMessageReceiverArray); ++i) {
                DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[i] = 1;
            }
        }

    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC

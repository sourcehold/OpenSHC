#include "../Roundtable.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00df423c.hpp"
#include "OpenSHC/Globals/DAT_00df4240.hpp"
#include "OpenSHC/Globals/DAT_00df4298.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/INT_00df4244.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AEBC0
        // FUNCTION: STRONGHOLDCRUSADER 0x004AEA50
        void Roundtable::MenuItemActionHandler_Roundtable_Main(int button)
        {
            if (!DAT_GameSynchronyState.isHost) {
                return;
            }
            // a lord's seat picks the lord; with one picked, the seats count as targets 11..18
            if (button <= 8) {
                if (DAT_00df423c != 0) {
                    button += 10;
                }
                if (button <= 8) {
                    DAT_00df423c = button;
                    INT_00df4244 = 0;
                }
            }
            if (button >= 11 && button <= 18 && DAT_00df423c != 0) {
                int const chosen = DAT_GameSynchronyState.DAT_RoundTableOrderArray[DAT_00df423c];
                int const target = DAT_GameSynchronyState.DAT_RoundTableOrderArray[button - 10];
                if (chosen > 0 && target > 0 && target != chosen
                    && (DAT_GameSynchronyState.currentPlayerFullIDArray[chosen] != -1
                        || DAT_GameSynchronyState.isAIPlayer(chosen))
                    && (DAT_GameSynchronyState.currentPlayerFullIDArray[target] != -1
                        || DAT_GameSynchronyState.isAIPlayer(target))) {
                    int players = 0;
                    for (int playerID = 1; playerID < countof(DAT_GameSynchronyState.currentPlayerFullIDArray);
                        ++playerID) {
                        if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1
                            || DAT_GameSynchronyState.isAIPlayer(playerID)) {
                            ++players;
                        }
                    }
                    if (players > 2) {
                        if (DAT_GameSynchronyState.currentAIArray[chosen] == OpenSHC::AI::AITA_RAT
                            && DAT_00df4240 == 0) {
                            if (DAT_GameCore.genieVoiceActive) {
                                // "Genie_13.wav": "Not the rodent"
                                DAT_SFXState.playWAVSFX(s_Genie_13_wav_005a7710);
                            }
                            DAT_00df4240 = 1;
                        }
                        if (DAT_GameSynchronyState.currentAIArray[chosen] == OpenSHC::AI::AITA_SULTAN
                            && DAT_00df4298 == 0) {
                            if (DAT_GameCore.genieVoiceActive) {
                                // "Genie_14.wav": "Oh no"
                                DAT_SFXState.playWAVSFX(s_Genie_14_wav_005a7700);
                            }
                            DAT_00df4298 = 1;
                        }
                    }
                    int const chosenGroup = DAT_GameSynchronyState.DAT_PlayerGroupArray[chosen];
                    int const targetGroup = DAT_GameSynchronyState.DAT_PlayerGroupArray[target];
                    if (chosenGroup != targetGroup || chosenGroup == 0) {
                        if (targetGroup == 0) {
                            // both get a new group, one above the highest in use
                            int highest = 0;
                            for (int playerID = 1; playerID < countof(DAT_GameSynchronyState.DAT_PlayerGroupArray);
                                ++playerID) {
                                if (DAT_GameSynchronyState.DAT_PlayerGroupArray[playerID] > 0
                                    && DAT_GameSynchronyState.DAT_PlayerGroupArray[playerID] > highest) {
                                    highest = DAT_GameSynchronyState.DAT_PlayerGroupArray[playerID];
                                }
                            }
                            int const newGroup = highest + 1;
                            DAT_GameSynchronyState
                                .DAT_PlayerGroupArray[DAT_GameSynchronyState.DAT_RoundTableOrderArray[DAT_00df423c]]
                                = newGroup;
                            DAT_GameSynchronyState
                                .DAT_PlayerGroupArray[DAT_GameSynchronyState.DAT_RoundTableOrderArray[button - 10]]
                                = newGroup;
                            DAT_SFXState.scheduleSFXVariation(7, 1);
                            if (!DAT_SoundSystemState.shouldSoundXNotBePlaying() && players > 2
                                && DAT_GameCore.genieVoiceActive) {
                                SEC_RNG.nextRandomNumber1();
                                switch (SEC_RNG.currentNumber1 % 7) {
                                case 0:
                                    // "genie_05.wav": "We will be invincible"
                                    DAT_SFXState.playWAVSFX(s_genie_05_wav_005a76f0);
                                    break;
                                case 1:
                                    // "genie_06.wav": "A worthy ally"
                                    DAT_SFXState.playWAVSFX(s_genie_06_wav_005a76e0);
                                    break;
                                case 2:
                                    // "genie_07.wav": "Watch my back"
                                    DAT_SFXState.playWAVSFX(s_genie_07_wav_005a76d0);
                                    break;
                                case 3:
                                    // "genie_08.wav": "Yeeees"
                                    DAT_SFXState.playWAVSFX(s_genie_08_wav_005a76c0);
                                    break;
                                case 4:
                                    // "genie_09.wav": "On my honour"
                                    DAT_SFXState.playWAVSFX(s_genie_09_wav_005a76b0);
                                    break;
                                case 5:
                                    // "genie_10.wav": "We rule"
                                    DAT_SFXState.playWAVSFX(s_genie_10_wav_005a76a0);
                                    break;
                                case 6:
                                    // "genie_04.wav": "I pledge allegiance"
                                    DAT_SFXState.playWAVSFX(s_genie_04_wav_005a7690);
                                    break;
                                }
                            }
                        } else {
                            // the chosen lord joins the target's group
                            DAT_GameSynchronyState.DAT_PlayerGroupArray[chosen] = targetGroup;
                            DAT_SFXState.scheduleSFXVariation(7, 1);
                        }
                    }
                }
                if (button - 10 == DAT_00df423c && INT_00df4244 == 0) {
                    INT_00df4244 = 1;
                } else {
                    DAT_GameSynchronyState.reorderTeamsAndPositions();
                    DAT_00df423c = 0;
                }
            }
            if (button == 21) {
                // the chosen lord leaves its group
                if (DAT_00df423c != 0 && DAT_GameSynchronyState.DAT_RoundTableOrderArray[DAT_00df423c] != 0) {
                    DAT_GameSynchronyState
                        .DAT_PlayerGroupArray[DAT_GameSynchronyState.DAT_RoundTableOrderArray[DAT_00df423c]] = 0;
                    DAT_GameSynchronyState.reorderTeamsAndPositions();
                    DAT_00df423c = 0;
                    DAT_SFXState.scheduleSFXVariation(7, 0);
                }
                return;
            }
            if (button == 100) {
                DAT_MenuModalComposition1.activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
                DAT_MouseState.resetMouseButtonStates();
                DAT_GameSynchronyState.reorderTeamsAndPositions();
                int grouped = 0;
                for (int playerID = 1; playerID < countof(DAT_GameSynchronyState.DAT_PlayerGroupArray); ++playerID) {
                    if (DAT_GameSynchronyState.DAT_PlayerGroupArray[playerID] > 0) {
                        ++grouped;
                    }
                }
                if (grouped != 0) {
                    // "Genie_02.wav": "The sides are drawn"
                    DAT_SFXState.playWAVSFX(s_Genie_02_wav_005a7680);
                }
                return;
            }
            if (button == 101) {
                memcpy(DAT_GameSynchronyState.DAT_PlayerGroupArray, DAT_GameSynchronyState.savedPlayerGroupArray,
                    sizeof(DAT_GameSynchronyState.DAT_PlayerGroupArray));
                DAT_GameSynchronyState.reorderTeamsAndPositions();
                DAT_MenuModalComposition1.activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
                DAT_MouseState.resetMouseButtonStates();
                DAT_GameSynchronyState.reorderTeamsAndPositions();
                return;
            }
            if (button == 200) {
                if (DAT_00df423c != 0) {
                    DAT_00df423c = 0;
                }
                return;
            }
            if ((button == 201 || button == 202) && DAT_00df423c != 0 && (INT_00df4244 != 1 || button == 201)) {
                DAT_00df423c = 0;
            }
        }

    }
}
}

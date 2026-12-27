#include "../Tutorial.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/IO.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/UI/MenuItems/TutorialBox.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Audio/MSS/enums/SHC_SoundStream.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00df5540.hpp"
#include "OpenSHC/Globals/DAT_00df5544.hpp"
#include "OpenSHC/Globals/DAT_00df5558.hpp"
#include "OpenSHC/Globals/DAT_00df555c.hpp"
#include "OpenSHC/Globals/DAT_00df5560.hpp"
#include "OpenSHC/Globals/DAT_00df556c.hpp"
#include "OpenSHC/Globals/DAT_00df5588.hpp"
#include "OpenSHC/Globals/DAT_00df558c.hpp"
#include "OpenSHC/Globals/DAT_DisableTutorialRestrictions.hpp"
#include "OpenSHC/Globals/DAT_FileDoesntExist.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TutorialCurrentStep.hpp"
#include "OpenSHC/Globals/DWORD_00df5548.hpp"
#include "OpenSHC/Globals/DWORD_00df5568.hpp"
#include "OpenSHC/Globals/DWORD_00df564c.hpp"
#include "OpenSHC/Globals/INT_00df5564.hpp"
#include "OpenSHC/Globals/INT_00df5574.hpp"
#include "OpenSHC/Globals/INT_00df557c.hpp"
#include "OpenSHC/Globals/INT_00df5580.hpp"
#include "OpenSHC/Globals/INT_00df5584.hpp"
#include "OpenSHC/Globals/INT_00df5590.hpp"
#include "OpenSHC/Globals/INT_00df5650.hpp"
#include "OpenSHC/Globals/INT_00df5654.hpp"
#include "OpenSHC/Globals/TUT_RotateMapHappened.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BD320
    // FUNCTION: STRONGHOLDCRUSADER 0x004BD1B0
    void Tutorial::UpdateTutorialStepAndProgress()
    {
        int const wasComplete = DAT_00df5560;
        if (DAT_DisableTutorialRestrictions
            && DAT_MenuModalComposition1.activeModalDialogID != UI::Enums::MMT_TUTORIAL_BOX
            && DAT_MenuModalComposition1.activeModalDialogID != UI::Enums::MMT_TUTORIAL_BOX_WITH_LEAVE) {
            return;
        }
        DWORD const now = timeGetTime();
        if (DAT_MenuModalComposition1.activeModalDialogID == UI::Enums::MMT_NONE) {
            if (DAT_TutorialCurrentStep == 31) {
                DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_TUTORIAL_BOX_WITH_LEAVE, FALSE);
            } else {
                DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_TUTORIAL_BOX, FALSE);
            }
        }

        // A new action of the step restarts the one-second delay before its speech.
        int const actionKey = DAT_00df5558 + DAT_TutorialCurrentStep * 4;
        if (actionKey != INT_00df5654) {
            INT_00df5654 = actionKey;
            INT_00df5650 = 0;
            DWORD_00df564c = timeGetTime();
        }
        char speechPath[32];
        if (!INT_00df5650 && DAT_00df5558 > 0 && DAT_00df5558 < DAT_00df555c && timeGetTime() - DWORD_00df564c > 1000) {
            INT_00df5650 = 1;
            // "%s%s", "fx\\speech\\"
            OS::_sprintf(speechPath, s__s_s_005aa800, s_fx_speech__005a64cc,
                DAT_MissionAestheticsDefinedData.tutorialSpeechFileNames[DAT_TutorialCurrentStep][DAT_00df5558]);
            if (OpenSHC::UI::Tutorial::FileExists(speechPath)) {
                DAT_SoundSystemState.playAmbientStreamWithLoop(speechPath);
            }
        }
        if (INT_00df5564 && now - DWORD_00df5568 > 1000) {
            INT_00df5564 = 0;
        }
        if (!DAT_FileDoesntExist && (DAT_00df5558 == 0 || INT_00df5650) && DAT_00df5540 == 0
            && DAT_00df5558 < DAT_00df555c - 1) {
            if (!DAT_SoundSystemState.isSampleOrStreamPlaying(Audio::MSS::enums::SND_STR_SPEECH_1)
                && !DAT_SoundSystemState.isSampleOrStreamPlaying(Audio::MSS::enums::SND_STR_SPEECH_2)
                && DAT_SoundSystemState.isWaveOutOpen && DAT_SoundSystemState.isSoundEnabled) {
                UI::MenuItems::TutorialBox::MenuItemActionHandler_TutorialBox_Main(1);
            }
        }

        // The step transition: 1 fades the box in and then plays the step's speech, 2 fades it out and then moves
        // on to the next step.
        if (DAT_00df5540 == 1) {
            DWORD const fade = (now - DWORD_00df5548) / 32;
            if (fade >= 32) {
                // "%s%s", "fx\\speech\\"
                OS::_sprintf(speechPath, s__s_s_005aa800, s_fx_speech__005a64cc,
                    DAT_MissionAestheticsDefinedData.tutorialSpeechFileNames[DAT_TutorialCurrentStep][0]);
                if (OpenSHC::UI::Tutorial::FileExists(speechPath)) {
                    DAT_SoundSystemState.playAmbientStreamWithLoop(speechPath);
                }
                DAT_00df5540 = 0;
            } else {
                DAT_00df5544 = 31 - fade;
            }
        } else if (DAT_00df5540 == 2) {
            DWORD fade = (now - DWORD_00df5548) / 32;
            if (fade < 1) {
                fade = 1;
            }
            if (fade >= 32) {
                ++DAT_TutorialCurrentStep;
                if (DAT_DisableTutorialRestrictions) {
                    DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                } else {
                    if (DAT_TutorialCurrentStep == 31) {
                        DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                        DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_TUTORIAL_BOX_WITH_LEAVE, FALSE);
                    }
                    OpenSHC::UI::Tutorial::InitTutorialStepTransition(1);
                    OpenSHC::UI::Tutorial::ResetTutorialActionTrackers();
                    DAT_00df5560 = 0;
                    DAT_00df5558 = 0;
                    DAT_00df555c = DAT_MissionAestheticsDefinedData.TutorialStepActionCount[DAT_TutorialCurrentStep];
                }
            } else {
                DAT_00df5544 = fade;
            }
        }
        if (DAT_00df5560) {
            return;
        }
        if (DAT_DisableTutorialRestrictions || DAT_00df5540 == 2) {
            return;
        }

        // The step is done once the player has done what it asks for.
        switch (DAT_TutorialCurrentStep) {
        case 1:
            if (INT_00df5574) {
                DAT_00df5560 = 1;
            }
            break;
        case 2:
            if (DAT_00df5558 == 0) {
                if (DAT_00df5588 == 6 && DAT_00df558c == 40) {
                    DAT_00df5560 = 1;
                }
            } else if (DAT_00df5558 == 1) {
                if (DAT_00df5588 == 7 && DAT_00df558c == 40) {
                    DAT_00df5560 = 1;
                }
            } else if (DAT_00df5558 > 1) {
                DAT_00df5560 = 1;
            }
            break;
        case 5:
            if (DAT_00df5558 == 0) {
                if (DAT_00df5588 == 6) {
                    if (DAT_00df558c == 19) {
                        INT_00df5590 = 1;
                    }
                } else if (DAT_00df5588 == 7 && DAT_00df558c == 19) {
                    DAT_00df5560 = 1;
                }
            } else if (DAT_00df5558 > 0) {
                DAT_00df5560 = 1;
            }
            break;
        case 6:
        case 19:
            if (DAT_00df5588 == 8 && DAT_00df558c == 19) {
                DAT_00df5560 = 1;
            }
            break;
        case 8:
            if (DAT_00df5558 == 0) {
                if (DAT_00df5588 == 12 && DAT_00df558c == 4) {
                    DAT_00df5560 = 1;
                }
            } else if (DAT_00df5558 > 0) {
                DAT_00df5560 = 1;
            }
            break;
        case 9:
            if (DAT_00df5558 == 0) {
                if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_BUILDING_AND_STATUS_MENU
                    && DAT_GameCore.activeMenuTab.tabType == UI::Enums::BASMTT_KEEP_OR_MPMENU_IPX) {
                    DAT_00df5560 = 1;
                }
            } else if (DAT_00df5558 > 0) {
                DAT_00df5560 = 1;
            }
            break;
        case 10:
            if (DAT_00df5588 == 13 && DAT_00df558c == 7) {
                DAT_00df5560 = 1;
            }
            break;
        case 11:
            if (DAT_00df5558 != 1) {
                DAT_00df5560 = 1;
                break;
            }
            // Two ifs with the same body, as in the original.
            if (DAT_00df5588 == 14) {
                DAT_00df5560 = 1;
            }
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_BUILDING_AND_STATUS_MENU
                && DAT_GameCore.activeMenuTab.tabType == UI::Enums::BASMTT_STATUS_OVERVIEW) {
                DAT_00df5560 = 1;
            }
            break;
        case 12:
            // Two ifs with the same body, as in the original.
            if (DAT_00df5588 == 15 && DAT_00df558c == 72) {
                DAT_00df5560 = 1;
            }
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_BUILDING_AND_STATUS_MENU
                && DAT_GameCore.activeMenuTab.tabType == UI::Enums::BASMTT_STATUS_POPULARITY) {
                DAT_00df5560 = 1;
            }
            break;
        case 14:
        case 20:
            // Two ifs with the same body, as in the original.
            if (DAT_GameCore.currentMenuViewType != UI::Enums::MVT_BUILDING_AND_STATUS_MENU) {
                DAT_00df5560 = 1;
            }
            if (DAT_00df5588 == 11) {
                DAT_00df5560 = 1;
            }
            break;
        case 17:
            if (DAT_00df5588 == 7 && DAT_00df558c == 3) {
                ++INT_00df5590;
                DAT_00df5588 = 0;
            }
            if (DAT_TileMapState.currentMapperCommand == Map::M_MAPPER_NULL && INT_00df5590 == 4) {
                DAT_00df5560 = 1;
            }
            break;
        case 21:
            if (DAT_00df5588 == 7 && DAT_00df558c == 7) {
                DAT_00df5588 = 0;
                ++INT_00df5590;
                if (INT_00df5590 == 4) {
                    DAT_00df5560 = 1;
                }
            }
            break;
        case 24:
            if (DAT_00df5588 == 7 && DAT_00df558c == 1) {
                DAT_00df5560 = 1;
            }
            break;
        case 27:
            if (TUT_RotateMapHappened != 0) {
                DAT_00df5560 = 1;
            }
            break;
        case 28:
            if (INT_00df557c > 1) {
                DAT_00df5560 = 1;
            }
            break;
        case 29:
            if (INT_00df5584 > 1) {
                DAT_00df5560 = 1;
            }
            break;
        case 30:
            if (DAT_00df5558 != 1 || INT_00df5580 == 2) {
                DAT_00df5560 = 1;
            }
            break;
        // Separate bodies, as in the original: stacked labels give a two-level jump table.
        case 0:
            DAT_00df5560 = 1;
            break;
        case 3:
            DAT_00df5560 = 1;
            break;
        case 4:
            DAT_00df5560 = 1;
            break;
        case 7:
            DAT_00df5560 = 1;
            break;
        case 13:
            DAT_00df5560 = 1;
            break;
        case 15:
            DAT_00df5560 = 1;
            break;
        case 16:
            DAT_00df5560 = 1;
            break;
        case 18:
            DAT_00df5560 = 1;
            break;
        case 22:
            DAT_00df5560 = 1;
            break;
        case 23:
            DAT_00df5560 = 1;
            break;
        case 25:
            DAT_00df5560 = 1;
            break;
        case 26:
            DAT_00df5560 = 1;
            break;
        case 31:
            DAT_00df5560 = 1;
            break;
        case 32:
            DAT_00df5560 = 1;
            break;
        }

        if (!wasComplete) {
            if (!DAT_00df5560) {
                return;
            }
            // A step that has just been completed may praise the player, cycling through speeches 36 to 39.
            if (DAT_MissionAestheticsDefinedData.TutorialStepSpeechTrigger[DAT_TutorialCurrentStep] == 2) {
                char praisePath[32];
                // "%s%s", "fx\\speech\\"
                OS::_sprintf(praisePath, s__s_s_005aa800, s_fx_speech__005a64cc,
                    DAT_MissionAestheticsDefinedData.tutorialSpeechFileNames[DAT_00df556c++][0]);
                DAT_SoundSystemState.playAmbientStreamWithLoop(praisePath);
                if (DAT_00df556c > 39) {
                    DAT_00df556c = 36;
                }
            }
        }
        // Show the continue button on the last action of a completed step.
        if (DAT_00df5560 && DAT_MissionAestheticsDefinedData.TutorialStepShowsContinueButton[DAT_TutorialCurrentStep]
            && DAT_00df5558 >= DAT_00df555c - 1) {
            UI::MenuItems::TutorialBox::MenuItemActionHandler_TutorialBox_Main(1);
        }
    }

}
}

#include "../CrusadeMap.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishTrailRelated1.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DWORD_00ed27a8.hpp"
#include "OpenSHC/Globals/DWORD_00ed311c.hpp"
#include "OpenSHC/Globals/INT_00eb9b48.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D9250
        // FUNCTION: STRONGHOLDCRUSADER 0x004D8EC0
        void CrusadeMap::MenuItemActionHandler_CrusadeMap_Main(int button)
        {
            // Skip Current Mission: the trail's next mission is marked skipped with the chicken (-1200 months)
            if (button == 1000) {
                if (DAT_SkirmishTrailRelated1 <= 0) {
                    return;
                }
                // the trails have 50, 30 and 20 missions
                if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_FIRST_EDITION) {
                    int const mission = DAT_GameCore.furthestSkirmishTrailMission;
                    if (mission >= countof(DAT_MissionDefinedData.SkirmishTrailMissionPositions) - 1) {
                        return;
                    }
                    DAT_GameCore.skirmishTrailProgress = mission;
                    if (DAT_GameCore.skirmishTrailMonthsTakenOrChicken[mission] != -1) {
                        return;
                    }
                    DAT_GameCore.skirmishTrailMonthsTakenOrChicken[mission] = -1200;
                    if (DAT_GameCore.skirmishTrailProgress
                        == countof(DAT_MissionDefinedData.SkirmishTrailMissionPositions) - 1) {
                        return;
                    }
                    ++DAT_GameCore.skirmishTrailProgress;
                    ++DAT_GameCore.furthestSkirmishTrailMission;
                    // this call and the code after it are repeated in each trail's branch, for the match
                    DAT_GameCore.recomputeTrailMissionStartDates(1);
                    --DAT_SkirmishTrailRelated1;
                    DWORD_00ed311c = timeGetTime();
                    DAT_SFXState.setSoundWithVariation(258, 100);
                    return;
                }
                if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                    int const mission = DAT_GameCore.furthestWarchestTrailMission;
                    if (mission >= countof(DAT_MissionDefinedData.WarchestTrailMissionPositions) - 1) {
                        return;
                    }
                    DAT_GameCore.warchestTrailProgress = mission;
                    if (DAT_GameCore.warchestTrailMonthsTakenOrChicken[mission] != -1) {
                        return;
                    }
                    DAT_GameCore.warchestTrailMonthsTakenOrChicken[mission] = -1200;
                    if (DAT_GameCore.warchestTrailProgress
                        == countof(DAT_MissionDefinedData.WarchestTrailMissionPositions) - 1) {
                        return;
                    }
                    ++DAT_GameCore.warchestTrailProgress;
                    ++DAT_GameCore.furthestWarchestTrailMission;
                    DAT_GameCore.recomputeTrailMissionStartDates(2);
                    --DAT_SkirmishTrailRelated1;
                    DWORD_00ed311c = timeGetTime();
                    DAT_SFXState.setSoundWithVariation(258, 100);
                    return;
                }
                if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                    int const mission = DAT_GameCore.furthestExtremeTrailMission;
                    if (mission >= 19) {
                        return;
                    }
                    DAT_GameCore.extremeTrailProgress = mission;
                    if (DAT_GameCore.extremeTrailMonthsTakenOrChicken[mission] != -1) {
                        return;
                    }
                    DAT_GameCore.extremeTrailMonthsTakenOrChicken[mission] = -1200;
                    if (DAT_GameCore.extremeTrailProgress == 19) {
                        return;
                    }
                    ++DAT_GameCore.extremeTrailProgress;
                    ++DAT_GameCore.furthestExtremeTrailMission;
                    DAT_GameCore.recomputeTrailMissionStartDates(3);
                    --DAT_SkirmishTrailRelated1;
                    DWORD_00ed311c = timeGetTime();
                    DAT_SFXState.setSoundWithVariation(258, 100);
                }
                return;
            }
            // the lord picked: his face goes into the player's face slot, then the mission briefing
            if (button == 10) {
                OpenSHC::OS::_memcpy(DAT_TextureRenderCoreObject.bitmapsFaces_0x94
                        + (DAT_GameSynchronyState.currentPlayerSlotID + 19) * 66 * 64,
                    DAT_TextureRenderCoreObject.bitmapsFaces_0x94 + (DAT_GameCore.lordIcon - 2) * 66 * 64,
                    66 * 64 * sizeof(ushort));
                DAT_TextureRenderCoreObject.bitmapFaceSizes[DAT_GameSynchronyState.currentPlayerSlotID + 19]
                    = 66 * 64 * sizeof(ushort);
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CRUSADE_MISSION_INTRO, 0);
                return;
            }
            // back to the choice of crusade
            if (button == 11) {
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_SELECT_CRUSADE, 0);
                return;
            }
            // a click on the map picks the mission under the mouse, up to the furthest one reached
            if (button == 1) {
                int const clickX = DAT_MouseState.screenSpaceX - DAT_ButtonX;
                int const clickY = DAT_MouseState.screenSpaceY - DAT_ButtonY;
                if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_FIRST_EDITION) {
                    for (int mission = 0; mission < countof(DAT_MissionDefinedData.SkirmishTrailMissionPositions);
                        ++mission) {
                        if (mission > DAT_GameCore.furthestSkirmishTrailMission) {
                            return;
                        }
                        int const left = DAT_MissionDefinedData.SkirmishTrailMissionPositions[mission][0] - 10;
                        int const top = DAT_MissionDefinedData.SkirmishTrailMissionPositions[mission][1] - 10;
                        if (clickX >= left && clickX <= left + 20 && clickY >= top && clickY <= top + 20) {
                            DAT_GameCore.skirmishTrailProgress = mission;
                            INT_00eb9b48 = 1;
                            DWORD_00ed27a8 = timeGetTime();
                            return;
                        }
                    }
                } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                    for (int mission = 0; mission < countof(DAT_MissionDefinedData.WarchestTrailMissionPositions);
                        ++mission) {
                        if (mission > DAT_GameCore.furthestWarchestTrailMission) {
                            return;
                        }
                        int const left = DAT_MissionDefinedData.WarchestTrailMissionPositions[mission][0] - 10;
                        int const top = DAT_MissionDefinedData.WarchestTrailMissionPositions[mission][1] - 10;
                        if (clickX >= left && clickX <= left + 20 && clickY >= top && clickY <= top + 20) {
                            DAT_GameCore.warchestTrailProgress = mission;
                            INT_00eb9b48 = 1;
                            DWORD_00ed27a8 = timeGetTime();
                            return;
                        }
                    }
                } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                    // only the first 20 of the 30 positions are missions
                    for (int mission = 0; mission < 20; ++mission) {
                        if (mission > DAT_GameCore.furthestExtremeTrailMission) {
                            return;
                        }
                        int const left = DAT_MissionDefinedData.ExtremeTrailMissionPositions[mission][0] - 10;
                        int const top = DAT_MissionDefinedData.ExtremeTrailMissionPositions[mission][1] - 10;
                        if (clickX >= left && clickX <= left + 20 && clickY >= top && clickY <= top + 20) {
                            DAT_GameCore.extremeTrailProgress = mission;
                            INT_00eb9b48 = 1;
                            DWORD_00ed27a8 = timeGetTime();
                            return;
                        }
                    }
                }
                return;
            }
            // the rankings
            if (button == 99) {
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_RANKING_GAMES, 0);
                DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_SKIRMISH_MASTER);
            }
        }

    }
}
}

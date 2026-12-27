#include "../CrusadeMap.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SkirmishTrailRelated1.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DWORD_00ed27a8.hpp"
#include "OpenSHC/Globals/DWORD_00ed311c.hpp"
#include "OpenSHC/Globals/INT_00eb9b48.hpp"
#include "OpenSHC/Globals/INT_00ed2bdc.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace CrusadeMap {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D9040
            // FUNCTION: STRONGHOLDCRUSADER 0x004D8CB0
            void MenuView_CrusadeMap_Prepare()
            {
                DWORD_00ed311c = 0;
                // the trail's map (one totalLoadedGfx store after picking the name: quick_diff 0.9708 -> 0.9123)
                if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                    DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                    // "shcx_map.tgx"
                    DAT_TextureRenderCoreObject.loadGfxFile(s_shcx_map_tgx_005aafcc);
                } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                    DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                    // "skirmish_trail2.tgx"
                    DAT_TextureRenderCoreObject.loadGfxFile(s_skirmish_trail2_tgx_005aafb8);
                } else {
                    DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                    // "skirmish_trail.tgx"
                    DAT_TextureRenderCoreObject.loadGfxFile(s_skirmish_trail_tgx_005aafa4);
                }
                OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
                // each trail's progress stays within its 50, 30 and 20 missions
                if (DAT_GameCore.skirmishTrailProgress > 49) {
                    DAT_GameCore.skirmishTrailProgress = 49;
                }
                if (DAT_GameCore.warchestTrailProgress > 29) {
                    DAT_GameCore.warchestTrailProgress = 29;
                }
                // fixme: the original clamps the warchest progress here, not the extreme one
                if (DAT_GameCore.extremeTrailProgress > 19) {
                    DAT_GameCore.warchestTrailProgress = 19;
                }
                INT_00eb9b48 = 1;
                DWORD_00ed27a8 = timeGetTime();
                // three, less one for each mission of the trail skipped with the chicken (-1200), but not below 0
                DAT_SkirmishTrailRelated1 = 3;
                if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_FIRST_EDITION) {
                    int const furthestMission = DAT_GameCore.furthestSkirmishTrailMission;
                    // the counter outside the for (in it: quick_diff 0.9708 -> 0.9379)
                    int mission = 0;
                    if (furthestMission > 0) {
                        for (; mission < furthestMission; ++mission) {
                            if (DAT_GameCore.skirmishTrailMonthsTakenOrChicken[mission] == -1200) {
                                --DAT_SkirmishTrailRelated1;
                            }
                        }
                        if (DAT_SkirmishTrailRelated1 < 0) {
                            DAT_SkirmishTrailRelated1 = 0;
                        }
                    }
                } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                    int const furthestMission = DAT_GameCore.furthestWarchestTrailMission;
                    int mission = 0;
                    if (furthestMission > 0) {
                        for (; mission < furthestMission; ++mission) {
                            if (DAT_GameCore.warchestTrailMonthsTakenOrChicken[mission] == -1200) {
                                --DAT_SkirmishTrailRelated1;
                            }
                        }
                        if (DAT_SkirmishTrailRelated1 < 0) {
                            DAT_SkirmishTrailRelated1 = 0;
                        }
                    }
                } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                    int const furthestMission = DAT_GameCore.furthestExtremeTrailMission;
                    int mission = 0;
                    if (furthestMission > 0) {
                        for (; mission < furthestMission; ++mission) {
                            if (DAT_GameCore.extremeTrailMonthsTakenOrChicken[mission] == -1200) {
                                --DAT_SkirmishTrailRelated1;
                            }
                        }
                        if (DAT_SkirmishTrailRelated1 < 0) {
                            DAT_SkirmishTrailRelated1 = 0;
                        }
                    }
                }
                INT_00ed2bdc = FALSE;
            }

        }
    }
}
}

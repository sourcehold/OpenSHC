#include "../HistoricMissionPicture.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Audio/mss/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/MenuViews/Campaign.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_00eb0b20.hpp"
#include "OpenSHC/Globals/DAT_00ed2780.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/FLOAT_00ec0834.hpp"
#include "OpenSHC/Globals/FLOAT_Between1And5.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace HistoricMissionPicture {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DB950
            // FUNCTION: STRONGHOLDCRUSADER 0x004DB600
            void MenuView_HistoricMissionPicture_DoEveryFrame()
            {
                if (!DAT_SoundSystemState.isSampleOrStreamPlaying(Audio::MSS::enums::SND_STR_SFX_1)) {
                    DAT_SFXState.playNextAmbientSoundOnSfxStream1(Audio::SFX::ASFXT_WIND_0);
                }
                if (DAT_MouseState.leftClickStart != 0) {
                    if (DAT_00ed2780 == 0) {
                        FLOAT_00ec0834 = 0.0f;
                        DAT_00ed2780 = 2;
                    } else if (DAT_00ed2780 == 1) {
                        FLOAT_00ec0834 = 31.0 - FLOAT_00ec0834;
                        DAT_00ed2780 = 2;
                    }
                }
                if (OpenSHC::Util::Timing::TicksSinceCounterStart() == 0) {
                    return;
                }
                OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(0, 0, 0);
                OpenSHC::UI::MenuViews::Campaign::RenderAnimatedHistoryBookEdge();
                if (DAT_00ed2780 == 0) {
                    OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(DAT_00eb0b20, 62, 103);
                }
                if (DAT_00ed2780 == 1) {
                    OpenSHC::UI::MenuViews::Campaign::RenderMenuGfxHelper(
                        DAT_00eb0b20, 62, 103, 31 - (int)FLOAT_00ec0834);
                }
                if (DAT_00ed2780 == 2) {
                    OpenSHC::UI::MenuViews::Campaign::RenderMenuGfxHelper(DAT_00eb0b20, 62, 103, (int)FLOAT_00ec0834);
                }
                int blendStrength = 0;
                if (DAT_00ed2780 == 1) {
                    blendStrength = 31 - (int)FLOAT_00ec0834;
                } else if (DAT_00ed2780 == 2) {
                    blendStrength = (int)FLOAT_00ec0834;
                }
                OpenSHC::UI::MenuViews::Campaign::DrawLoadedMenuStringHelperWithBlending(
                    0, 400, 70, 0, 0, 16, TRUE, blendStrength);
                OpenSHC::UI::MenuViews::Campaign::DrawLoadedMenuStringHelperWithBlending(
                    1, 400, 110, 0, 0, 16, TRUE, blendStrength);
                if (DAT_00ed2780 == 0) {
                    return;
                }
                FLOAT_00ec0834 += FLOAT_Between1And5;
                if (FLOAT_00ec0834 >= 32.0f) {
                    if (DAT_00ed2780 == 2) {
                        DAT_GameCore.switchToMenuView(UI::Enums::MVT_HISTORIC_MISSION_INTRO, 0);
                        FLOAT_00ec0834 = 31.0f;
                        return;
                    }
                    DAT_00ed2780 = 0;
                }
            }

        }
    }
}
}

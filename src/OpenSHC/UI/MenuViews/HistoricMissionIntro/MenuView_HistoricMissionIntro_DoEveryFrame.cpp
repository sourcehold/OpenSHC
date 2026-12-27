#include "../HistoricMissionIntro.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Credits.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/MenuViews/Campaign.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/Audio/MSS/enums/SHC_SoundStream.hpp"
#include "OpenSHC/Audio/SFX/AmbientSFXType.hpp"
#include "OpenSHC/UI/Enums/MenuFadePhase.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_00eb0b20.hpp"
#include "OpenSHC/Globals/DAT_00eb9b28.hpp"
#include "OpenSHC/Globals/DAT_00eb9b2c.hpp"
#include "OpenSHC/Globals/DAT_00eb9b30.hpp"
#include "OpenSHC/Globals/DAT_00eb9b34.hpp"
#include "OpenSHC/Globals/DAT_00eb9b38.hpp"
#include "OpenSHC/Globals/DAT_00eb9b3c.hpp"
#include "OpenSHC/Globals/DAT_00eb9b40.hpp"
#include "OpenSHC/Globals/DAT_00ed2780.hpp"
#include "OpenSHC/Globals/DAT_ArrayOfStoredMenuStrings.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/FLOAT_00ec0834.hpp"
#include "OpenSHC/Globals/FLOAT_Between1And5.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DBC00
        // FUNCTION: STRONGHOLDCRUSADER 0x004DB8B0
        void HistoricMissionIntro::MenuView_HistoricMissionIntro_DoEveryFrame()
        {
            if (!DAT_SoundSystemState.isSampleOrStreamPlaying(Audio::MSS::enums::SND_STR_SFX_1)) {
                DAT_SFXState.playNextAmbientSoundOnSfxStream1(Audio::SFX::ASFXT_WIND_0);
            }
            // DAT_00ed2780 is the intro's MenuFadePhase: fading in, showing the scrolling text, fading out
            if (DAT_MouseState.leftClickStart) {
                if (!DAT_00eb9b28) {
                    DAT_00eb9b28 = 1;
                } else if (DAT_00ed2780 == UI::Enums::MFP_SHOWING) {
                    FLOAT_00ec0834 = 0.0f;
                    DAT_00ed2780 = UI::Enums::MFP_FADING_OUT;
                } else if (DAT_00ed2780 == UI::Enums::MFP_FADING_IN) {
                    FLOAT_00ec0834 = 31.0 - FLOAT_00ec0834;
                    DAT_00ed2780 = UI::Enums::MFP_FADING_OUT;
                }
            }
            if (!OpenSHC::Util::Timing::TicksSinceCounterStart()) {
                return;
            }
            OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(0, 0, 0);
            OpenSHC::UI::MenuViews::Campaign::RenderAnimatedHistoryBookEdge();
            int blendStrength = 0;
            if (DAT_00ed2780 == UI::Enums::MFP_FADING_IN) {
                blendStrength = 31 - (long)FLOAT_00ec0834;
            } else if (DAT_00ed2780 == UI::Enums::MFP_FADING_OUT) {
                blendStrength = (long)FLOAT_00ec0834;
            } else if (DAT_00ed2780 == UI::Enums::MFP_SHOWING) {
                OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(DAT_00eb0b20, 36, 86);
            }
            if (DAT_00ed2780 != UI::Enums::MFP_SHOWING) {
                OpenSHC::UI::MenuViews::Campaign::RenderMenuGfxHelper(DAT_00eb0b20, 36, 86, blendStrength);
            }
            if (DAT_00ed2780 == UI::Enums::MFP_FADING_OUT) {
                int const textY = DAT_00eb9b34;
                int const textX = DAT_00eb9b30;
                int const borderW = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
                int const borderH = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
                DAT_TextManagerObject.renderMultilineText(DAT_ArrayOfStoredMenuStrings[DAT_00eb9b2c], textX + borderW,
                    textY + borderH, DAT_00eb9b38, DAT_00eb9b3c, DAT_00eb9b40, blendStrength);
            } else if (DAT_00ed2780 == UI::Enums::MFP_SHOWING) {
                UI::Credits::RenderScrollingCreditsTextFrame(30.0f);
            }
            OpenSHC::UI::MenuViews::Campaign::DrawLoadedMenuStringHelperWithBlending(
                0, 350, 170, 400, 0, 17, FALSE, blendStrength);
            DAT_TextManagerObject.renderMultilineText(DAT_ArrayOfStoredMenuStrings[1],
                DAT_WindowAndDirectDraw.mainMenuBorderWidth + 350, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 210,
                400, 0, 17, blendStrength);
            if (DAT_00ed2780 == UI::Enums::MFP_SHOWING) {
                return;
            }
            FLOAT_00ec0834 += FLOAT_Between1And5;
            if (FLOAT_00ec0834 >= 32.0f) {
                if (DAT_00ed2780 == UI::Enums::MFP_FADING_OUT) {
                    DAT_GameCore.switchToMenuView(UI::Enums::MVT_SCENARIO_DESCRIPTION, 0);
                    FLOAT_00ec0834 = 31.0f;
                    DAT_SoundSystemState.endSoundStream(Audio::MSS::enums::SND_STR_SFX_1);
                    return;
                }
                DAT_00ed2780 = UI::Enums::MFP_SHOWING;
                int const missionIndex = DAT_GameCore.missionNumber1to20 - 1;
                if (missionIndex < countof(DAT_MissionDefinedData.HistoricMissionIntroSoundNames)) {
                    DAT_SoundSystemState.playSoundOnSpeechStream1(
                        DAT_MissionDefinedData.HistoricMissionIntroSoundNames[missionIndex], 1);
                }
            }
        }

    } // namespace MenuViews
} // namespace UI
} // namespace OpenSHC

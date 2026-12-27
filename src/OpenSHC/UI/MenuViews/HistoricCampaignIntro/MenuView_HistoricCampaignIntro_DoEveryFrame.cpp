#include "../HistoricCampaignIntro.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Audio/mss/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/MenuViews/Campaign.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00eb0b20.hpp"
#include "OpenSHC/Globals/DAT_00ed2780.hpp"
#include "OpenSHC/Globals/DAT_ArrayOfStoredMenuStrings.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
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
        namespace HistoricCampaignIntro {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DBF50
            // FUNCTION: STRONGHOLDCRUSADER 0x004DBBC0
            void MenuView_HistoricCampaignIntro_DoEveryFrame()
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
                int blendStrength = 0;
                if (DAT_00ed2780 == 1) {
                    blendStrength = 31 - (int)FLOAT_00ec0834;
                } else if (DAT_00ed2780 == 2) {
                    blendStrength = (int)FLOAT_00ec0834;
                }
                OpenSHC::UI::MenuViews::Campaign::DrawLoadedMenuStringHelperWithBlending(
                    0, 280, 150, 600, 0, 17, FALSE, blendStrength);
                DAT_TextManagerObject.renderMultilineText(DAT_ArrayOfStoredMenuStrings[1],
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 30,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 280, 740, 0, 17, blendStrength);
                if (DAT_00ed2780 == 0) {
                    OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(DAT_00eb0b20, 43, 63);
                }
                if (DAT_00ed2780 != 0) {
                    OpenSHC::UI::MenuViews::Campaign::RenderMenuGfxHelper(DAT_00eb0b20, 43, 63, blendStrength);
                }
                if (DAT_00ed2780 == 0 && FLOAT_00ec0834 > 0.0f) {
                    FLOAT_00ec0834 -= FLOAT_Between1And5;
                    if (FLOAT_00ec0834 <= 0.0f) {
                        switch (DAT_GameCore.historicCampaignNumber) {
                        case 1:
                            DAT_SoundSystemState.playSoundOnSpeechStream1(S_FX_SPEECH_INTRO_01_WAV_005AB144, 1);
                            break;
                        case 2:
                            DAT_SoundSystemState.playSoundOnSpeechStream1(S_FX_SPEECH_INTRO_02_WAV_005AB12C, 1);
                            break;
                        case 3:
                            DAT_SoundSystemState.playSoundOnSpeechStream1(S_FX_SPEECH_INTRO_03_WAV_005AB114, 1);
                            break;
                        case 4:
                            DAT_SoundSystemState.playSoundOnSpeechStream1(S_FX_SPEECH_INTRO_04_WAV_005AB0FC, 1);
                            break;
                        }
                    }
                }
                if (DAT_00ed2780 == 0) {
                    return;
                }
                FLOAT_00ec0834 += FLOAT_Between1And5;
                if (FLOAT_00ec0834 >= 32.0f) {
                    if (DAT_00ed2780 == 2) {
                        DAT_GameCore.switchToMenuView(UI::Enums::MVT_HISTORIC_MISSION_PICTURE, 0);
                        FLOAT_00ec0834 = 31.0f;
                        DAT_SoundSystemState.streamFlagsAndLoopCount[Audio::MSS::enums::SND_STR_SPEECH_2] = 0;
                        DAT_SoundSystemState.streamFlagsAndLoopCount[Audio::MSS::enums::SND_STR_SPEECH_1] = 0;
                        DAT_SoundSystemState.endSoundStream(Audio::MSS::enums::SND_STR_SPEECH_1);
                        DAT_SoundSystemState.endSoundStream(Audio::MSS::enums::SND_STR_SPEECH_2);
                        return;
                    }
                    DAT_00ed2780 = 0;
                    FLOAT_00ec0834 = 60.0f;
                }
            }

        }
    }
}
}

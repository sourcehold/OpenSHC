#include "../CrusadeEndscreen.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/UI/Credits.func.hpp"
#include "OpenSHC/UI/Helpers.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/DE/SHCDE/eMusicIDs.hpp"

#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkIndex.hpp"
#include "OpenSHC/Globals/INT_00ed27b8.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADER 0x004E1F50
        void CrusadeEndscreen::MenuView_CrusadeEndscreen_DoEveryFrame()
        {
            if (MACRO_CALL(OpenSHC::Util::Timing_Func::TicksSinceCounterStart)()) {
                MACRO_CALL(OpenSHC::UI::Credits_Func::ProcessCreditsScriptCommands)();
                if (DAT_UnknownBinkIndex::instance >= 59 && !INT_00ed27b8::instance) {
                    MACRO_CALL_MEMBER(Audio::MSS::SoundSystem_Func::setSomeSoundTime, DAT_SoundSystemState::ptr)();
                    MACRO_CALL_MEMBER(Audio::MSS::SoundSystem_Func::setupVolumeAndSoundID, DAT_SoundSystemState::ptr)(
                        DE::SHCDE::MUSIC_GERMAN_EGG);
                    INT_00ed27b8::instance = TRUE;
                }
                MACRO_CALL(OpenSHC::UI::Credits_Func::RenderActiveCreditsElements)();
            }
        }

    }
}
}

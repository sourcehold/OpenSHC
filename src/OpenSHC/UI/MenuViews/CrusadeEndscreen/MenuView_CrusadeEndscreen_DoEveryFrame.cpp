#include "../CrusadeEndscreen.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/UI/Credits.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/DE/SHCDE/eMusicIDs.hpp"

#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkIndex.hpp"
#include "OpenSHC/Globals/INT_00ed27b8.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E22E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004E1F50
        void CrusadeEndscreen::MenuView_CrusadeEndscreen_DoEveryFrame()
        {
            if (OpenSHC::Util::Timing::TicksSinceCounterStart()) {
                OpenSHC::UI::Credits::ProcessCreditsScriptCommands();
                if (DAT_UnknownBinkIndex >= 59 && !INT_00ed27b8) {
                    DAT_SoundSystemState.fadeOutMusic();
                    DAT_SoundSystemState.setupVolumeAndSoundID(DE::SHCDE::MUSIC_GERMAN_EGG);
                    INT_00ed27b8 = TRUE;
                }
                OpenSHC::UI::Credits::RenderActiveCreditsElements();
            }
        }

    }
}
}

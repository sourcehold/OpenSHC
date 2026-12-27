#include "../Credits.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/Audio/MSS/enums/SHC_SoundStream.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkIndex.hpp"
#include "OpenSHC/Globals/INT_00ed27a4.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::Audio::MSS::enums::SND_STR_SFX_1;
    using OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_1;
    using OpenSHC::Audio::MSS::enums::SND_STR_SPEECH_2;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DA510
    // FUNCTION: STRONGHOLDCRUSADER 0x004DA180
    void Credits::StopCreditsPlaybackAndSounds()
    {
        DAT_SoundSystemState.endSoundStream(SND_STR_SFX_1);
        DAT_SoundSystemState.streamFlagsAndLoopCount[SND_STR_SPEECH_2] = 0;
        DAT_SoundSystemState.streamFlagsAndLoopCount[SND_STR_SPEECH_1] = 0;
        DAT_SoundSystemState.endSoundStream(SND_STR_SPEECH_1);
        DAT_SoundSystemState.endSoundStream(SND_STR_SPEECH_2);
        if (INT_00ed27a4 != 2) {
            DAT_BinkControlState.stopBinkPlayback(0);
            DAT_BinkControlState.stopBinkPlayback(1);
        }
        DAT_UnknownBinkIndex = DAT_UnknownBinkCount;
    }

}
}

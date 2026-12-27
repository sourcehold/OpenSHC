#include "../mss.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"

#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047B6E0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047B510
        void __stdcall SndSystemTimeCallback(UINT uTimerID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2)
        {
            if (DAT_SoundEffectsHelperData1.isMusicFileLocked || DAT_SoundEffectsHelperData1.isTimerCallbackRunning
                || !DAT_SoundSystemState.isWaveOutOpen) {
                return;
            }
            DAT_SoundEffectsHelperData1.isTimerCallbackRunning = TRUE;
            if (!DAT_SoundSystemState.isStreamPaused[0] && DAT_SoundSystemState.isStreamActive[0]) {
                if (AIL_sample_status(DAT_SoundSystemState.musicSample) != SMP_PLAYING) {
                    DAT_SoundSystemState.stopMusicPlayback();
                } else {
                    DAT_SoundSystemState.refillMusicBuffer();
                }
            }
            DAT_SoundEffectsHelperData1.isTimerCallbackRunning = FALSE;
        }

    }
}
}

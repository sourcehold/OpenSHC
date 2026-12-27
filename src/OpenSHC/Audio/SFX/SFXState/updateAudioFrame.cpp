#include "../SFXState.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"

#include "OpenSHC/Globals/BOOLEnum_00b9870c.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044C970
        // FUNCTION: STRONGHOLDCRUSADER 0x0044C740
        void SFXState::updateAudioFrame()
        {
            if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                this->playSFXVoices();
            }
            DAT_SoundSystemState.restoreMusicVolumeAfterSpeechEnds();
            this->updateAmbientSoundStream();
            BOOLEnum_00b9870c ^= TRUE;
            if (BOOLEnum_00b9870c) {
                return;
            }

            for (int _loadedSoundIndex = 0; _loadedSoundIndex < DAT_SoundSystemState.nextSoundIndex + 1;
                ++_loadedSoundIndex) {
                if (DAT_SoundSystemState.getAndUpdateSampleStatus(_loadedSoundIndex)
                    || this->DAT_SoundStructures[_loadedSoundIndex].scheduledPlayCounter <= 0) {
                    continue;
                }
                DAT_SoundSystemState.assignFreeSampleSlotToSound(_loadedSoundIndex);
                DAT_SoundSystemState.setupSampleForNextSound(_loadedSoundIndex,
                    this->DAT_SoundStructures[_loadedSoundIndex].volumePercentage,
                    this->DAT_SoundStructures[_loadedSoundIndex].samplePan);
                DAT_SoundSystemState.playSound(_loadedSoundIndex);
            }
            this->resetScheduledSoundRequests();
        }

    }
}
}

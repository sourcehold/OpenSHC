#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Audio/MSS/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SFXDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047B840
        // FUNCTION: STRONGHOLDCRUSADER 0x0047B670
        void SoundSystem::playSpeechSfx(char* soundFileName)
        {
            if (!this->isWaveOutOpen) {
                return;
            }
            if ((this->streamFlagsAndLoopCount[enums::SND_STR_SPEECH_1] & FLAG_SOUND_UNINTERRUPTABLE)
                && this->isSampleOrStreamPlaying(enums::SND_STR_SPEECH_1)) {
                return;
            }
            if (DAT_GameCore.gameMode_2 == Game::GM_CRUSADER_TUTORIAL) {
                return;
            }
            ++DAT_SFXDefinedData.speechStreamCursor;
            if (DAT_SFXDefinedData.speechStreamCursor > 4) {
                DAT_SFXDefinedData.speechStreamCursor = 3;
            }
            if (this->isStreamActive[DAT_SFXDefinedData.speechStreamCursor]) {
                this->endSoundStream((SHC_SoundStream)DAT_SFXDefinedData.speechStreamCursor);
            }
            int const nextVolume = DAT_SFXState.getSoundVolumeForFilename(soundFileName);
            this->streamTargetVolume[3] = nextVolume;
            this->streamTargetVolume[4] = nextVolume;
            this->playSoundStream((SHC_SoundStream)DAT_SFXDefinedData.speechStreamCursor, soundFileName, 1);
            DAT_SoundSystemState.lastUsedSpeechStream = DAT_SFXDefinedData.speechStreamCursor;
        }
    }

}
}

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

        // FUNCTION: STRONGHOLDCRUSADER 0x0047B670
        void SoundSystem::playSpeechSfx(char* soundFileName)
        {
            if (!this->waveOutOpenUnk_0x8) {
                return;
            }
            if ((this->streamFlagsUnkAndLoopCount_0x34[enums::SND_STR_SPEECH_1] & FLAG_SOUND_UNINTERRUPTABLE)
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
            if (this->streamActiveUnk_0x20[DAT_SFXDefinedData.speechStreamCursor]) {
                this->endSoundStream((SHC_SoundStream)DAT_SFXDefinedData.speechStreamCursor);
            }
            int const nextVolume = DAT_SFXState.getSoundVolumeForFilename(soundFileName);
            this->streamFileVolumeNextUnk_0x48[3] = nextVolume;
            this->streamFileVolumeNextUnk_0x48[4] = nextVolume;
            this->playSoundStreamUnk((SHC_SoundStream)DAT_SFXDefinedData.speechStreamCursor, soundFileName, 1);
            DAT_SoundSystemState.lastUsedSpeechStreamUnk_0x3284 = DAT_SFXDefinedData.speechStreamCursor;
        }
    }

}
}

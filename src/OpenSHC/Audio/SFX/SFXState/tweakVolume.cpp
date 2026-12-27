#include "../SFXState.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"

#include "OpenSHC/Globals/DAT_00b986f0.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_SpeechDefinedData.hpp"
#include "OpenSHC/Globals/FLOAT_00b986e8.hpp"
#include "OpenSHC/Globals/FLOAT_00b986ec.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044ADE0
        // FUNCTION: STRONGHOLDCRUSADER 0x0044ABB0
        void SFXState::tweakVolume(int param_1, float param_2, int currentStreamID)
        {
            if (!DAT_GameCore.getAreWeInAInGameMenu()) {
                DAT_SoundSystemState.endSoundStream(MSS::enums::SND_STR_SFX_2);
                DAT_00b986f0 = 0;
                DAT_SpeechDefinedData.currentStream2ID = -1;
                return;
            }
            if (DAT_SpeechDefinedData.currentStream2ID == -1) {
                FLOAT_00b986ec += param_2;
            } else {
                FLOAT_00b986ec = 0.0f;
            }
            if (DAT_00b986f0 != 0 && DAT_SpeechDefinedData.currentStream2ID == -1) {
                DAT_00b986f0 = 0;
            } else {
                if (DAT_00b986f0 == 1) {
                    FLOAT_00b986e8 += param_2 + param_2;
                    if (100.0 < FLOAT_00b986e8) {
                        DAT_00b986f0 = 100;
                    }
                    if (DAT_SpeechDefinedData.currentStream2ID == 7) {
                        DAT_SoundSystemState.setStreamPlaybackVolume(MSS::enums::SND_STR_SFX_2,
                            (int)((DAT_SpeechDefinedData.AmbientSounds[5]
                                          .wavVolumes[DAT_SpeechDefinedData.AmbientSounds[5].variationIndex]
                                      * FLOAT_00b986e8)
                                / 100.0));
                    }
                    if (DAT_SpeechDefinedData.currentStream2ID == 8) {
                        DAT_SoundSystemState.setStreamPlaybackVolume(MSS::enums::SND_STR_SFX_2,
                            (int)((DAT_SpeechDefinedData.AmbientSounds[6]
                                          .wavVolumes[DAT_SpeechDefinedData.AmbientSounds[6].variationIndex]
                                      * FLOAT_00b986e8)
                                / 100.0));
                    }
                    if (!(FLOAT_00b986e8 >= 100.0f)) {
                        return;
                    }
                    DAT_00b986f0 = 0;
                    return;
                }
                if (DAT_00b986f0 == 2) {
                    FLOAT_00b986e8 -= 2 * param_2;
                    if (FLOAT_00b986e8 < 1.0) {
                        FLOAT_00b986e8 = 1.0;
                    }
                    if (DAT_SpeechDefinedData.currentStream2ID == 7) {
                        DAT_SoundSystemState.setStreamPlaybackVolume(MSS::enums::SND_STR_SFX_2,
                            (int)((DAT_SpeechDefinedData.AmbientSounds[5]
                                          .wavVolumes[DAT_SpeechDefinedData.AmbientSounds[5].variationIndex]
                                      * FLOAT_00b986e8)
                                / 100.0));
                    }
                    if (DAT_SpeechDefinedData.currentStream2ID == 8) {
                        DAT_SoundSystemState.setStreamPlaybackVolume(MSS::enums::SND_STR_SFX_2,
                            (int)((DAT_SpeechDefinedData.AmbientSounds[6]
                                          .wavVolumes[DAT_SpeechDefinedData.AmbientSounds[6].variationIndex]
                                      * FLOAT_00b986e8)
                                / 100.0));
                    }
                    if (FLOAT_00b986e8 <= 1.0) {
                        DAT_00b986f0 = 0;
                        DAT_SoundSystemState.endSoundStream(MSS::enums::SND_STR_SFX_2);
                        DAT_SpeechDefinedData.currentStream2ID = -1;
                    }
                }
                if (DAT_SpeechDefinedData.currentStream2ID == -1
                    || DAT_SoundSystemState.isSampleOrStreamPlaying(MSS::enums::SND_STR_SFX_2)) {
                    if (0 < DAT_SpeechDefinedData.currentStream2ID
                        && DAT_SpeechDefinedData.currentStream2ID != param_1) {
                        if (DAT_00b986f0 == 2) {
                            return;
                        }
                        FLOAT_00b986e8 = 100.0;
                        DAT_00b986f0 = 2;
                        return;
                    }
                } else {
                    DAT_SpeechDefinedData.currentStream2ID = -1;
                }
            }
            if (param_1 <= 0 || DAT_SpeechDefinedData.currentStream2ID == param_1
                || (FLOAT_00b986ec < 900.0 && param_1 == 8)) {
                return;
            }
            switch (param_1) {
            case 7:
                this->playNextAmbientSoundOnSfxStream2(5);
                FLOAT_00b986e8 = 1.0;
                DAT_SpeechDefinedData.currentStream2ID = 7;
                DAT_00b986f0 = 1;
                DAT_SoundSystemState.streamTargetVolume[2] = 1;
                break;
            case 8:
                this->playNextAmbientSoundOnSfxStream2(6);
                DAT_SpeechDefinedData.currentStream2ID = 8;
                break;
            }
        }

    }
}
}

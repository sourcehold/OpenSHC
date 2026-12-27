#include "../BinkControlClass.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/Audio/MSS/enums/SHC_SoundStream.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Rendering {
    namespace Bink {

        using OpenSHC::Audio::MSS::enums::SHC_SoundStream;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00409210
        // FUNCTION: STRONGHOLDCRUSADER 0x00409200
        void BinkControlClass::processBinkFrames()
        {
            for (int binkObjIndex = 0; binkObjIndex < 2; binkObjIndex++) {
                if (this->soundStreamIndex[binkObjIndex] != OpenSHC::Audio::MSS::enums::SND_STR_MUSIC) {
                    if (DAT_SoundSystemState.isSampleOrStreamPlaying(
                            (SHC_SoundStream)this->soundStreamIndex[binkObjIndex])
                            == FALSE
                        || timeGetTime() - this->startTime[binkObjIndex] > 20000) {
                        this->soundStreamIndex[binkObjIndex] = OpenSHC::Audio::MSS::enums::SND_STR_MUSIC;
                    }
                }

                this->playbackFinished[binkObjIndex] = 0;
                this->holdingLastFrame[binkObjIndex] = 0;

                if (this->binkObjPtrArray[binkObjIndex] == (HBINK)0)
                    continue;
                if (BinkWait(this->binkObjPtrArray[binkObjIndex]) != 0)
                    continue;

                BinkDoFrame(this->binkObjPtrArray[binkObjIndex]);

                if ((this->binkObjPtrArray[binkObjIndex]->FrameNum == this->binkObjPtrArray[binkObjIndex]->Frames)
                    && (this->isLooping[binkObjIndex] == 0)) {
                    if (this->soundStreamIndex[binkObjIndex] == OpenSHC::Audio::MSS::enums::SND_STR_MUSIC) {
                        if (this->unknownParam07[binkObjIndex] != 2) {
                            this->playbackFinished[binkObjIndex] = 1;
                            this->stopBinkPlayback(binkObjIndex);
                            continue;
                        }
                        this->holdingLastFrame[binkObjIndex] = 1;
                    } else if (this->unknownParam07[binkObjIndex] == 2) {
                        this->holdingLastFrame[binkObjIndex] = 1;
                    }
                } else {
                    BinkNextFrame(this->binkObjPtrArray[binkObjIndex]);
                }

                this->frameReadyToDisplay[binkObjIndex] = TRUE;
            }
        }

    }
}
}

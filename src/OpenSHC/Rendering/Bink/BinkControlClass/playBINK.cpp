#include "../BinkControlClass.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/Audio/MSS/enums/SHC_SoundStream.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Rendering/Bink/UnsortedBinkFlag.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Rendering {
    namespace Bink {

        using OpenSHC::Audio::MSS::enums::SHC_SoundStream;
        using OpenSHC::IO::FileResourceType;
        using OpenSHC::Rendering::Bink::UnsortedBinkFlag;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00408EE0
        // FUNCTION: STRONGHOLDCRUSADER 0x00408ED0
        void BinkControlClass::playBINK(
            int binkObjIndex, char const* binkFileName, DWORD param_3, DWORD param_4, int xPos, int yPos, DWORD param_7)
        {
            char* _videoFileName;
            HBINK _binkObjPtr;
            DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_BINKS, (char const*)((int)(binkFileName)));
            if (this->binkObjPtrArray[binkObjIndex] != (HBINK)0) {
                this->stopBinkPlayback(binkObjIndex);
            }
            if ((DAT_SoundSystemState.isWaveOutOpen == FALSE) || (DAT_SoundSystemState.isSoundEnabled == 0)) {
#ifdef UNICODE
                _binkObjPtr = BinkOpen(
                    DAT_ResourceManager.getFileNameOfCurrentActiveResource(), OpenSHC::Rendering::Bink::UBF_BINKNOSKIP);
#else
                _videoFileName = DAT_ResourceManager.getFileNameOfCurrentActiveResource();
                _binkObjPtr = BinkOpen(_videoFileName, OpenSHC::Rendering::Bink::UBF_BINKNOSKIP);
#endif
                this->binkObjPtrArray[binkObjIndex] = _binkObjPtr;
                BinkSetVolume(_binkObjPtr, 0, 0);
            } else {
#ifdef UNICODE
                _binkObjPtr = BinkOpen(
                    DAT_ResourceManager.getFileNameOfCurrentActiveResource(), OpenSHC::Rendering::Bink::UBF_BINKNOSKIP);
#else
                _videoFileName = DAT_ResourceManager.getFileNameOfCurrentActiveResource();
                _binkObjPtr = BinkOpen(_videoFileName, OpenSHC::Rendering::Bink::UBF_BINKNOSKIP);
#endif
                this->binkObjPtrArray[binkObjIndex] = _binkObjPtr;
            }
            if ((DAT_SoundSystemState.isWaveOutOpen != FALSE) && (DAT_SoundSystemState.isSoundEnabled != 0)) {
                int const fileSoundVolume = DAT_SFXState.getSoundVolumeForFilename(binkFileName);
                BinkSetVolume(this->binkObjPtrArray[binkObjIndex], 0, (long)((int)(fileSoundVolume * 250)));
            }
            this->xPos[binkObjIndex] = xPos;
            this->yPos[binkObjIndex] = yPos;
            this->frameReadyToDisplay[binkObjIndex] = FALSE;
            this->playbackFinished[binkObjIndex] = 0;
            this->holdingLastFrame[binkObjIndex] = 0;
            this->soundStreamIndex[binkObjIndex] = OpenSHC::Audio::MSS::enums::SND_STR_MUSIC;
            this->startTime[binkObjIndex] = 0;
            this->drawToMapSurface[binkObjIndex] = param_4;
            this->isLooping[binkObjIndex] = param_3;
            this->unknownParam07[binkObjIndex] = param_7;
        }

    }
}
}

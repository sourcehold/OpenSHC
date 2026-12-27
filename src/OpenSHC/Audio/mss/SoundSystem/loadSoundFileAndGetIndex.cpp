#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00479DF0
        // FUNCTION: STRONGHOLDCRUSADER 0x00479c20
        int SoundSystem::loadSoundFileAndGetIndex(char* fileName)
        {
            if (!this->isWaveOutOpen) {
                return -1;
            }
            this->soundFileData[this->nextSoundIndex] = AIL_file_read(fileName, 0);
            this->soundFileSizes[this->nextSoundIndex] = AIL_file_size(fileName);
            if (!this->soundFileData[this->nextSoundIndex]) {
                return -1;
            }
            ++this->nextSoundIndex;
            return this->nextSoundIndex - 1;
        }

    }
}
}

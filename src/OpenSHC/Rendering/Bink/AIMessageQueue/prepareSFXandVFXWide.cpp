// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../AIMessageQueue.func.hpp"

namespace OpenSHC {
namespace Rendering {
    namespace Bink {

#ifdef UNICODE
        // the wide text of the language versions
        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x004BF090
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x004BF090
        void AIMessageQueue::prepareSFXandVFX(
            WCHAR* messageText, char* messageVfxFile, char* messageSfxFile, int unknownValue2)
        {
            if (messageText == NULL) {
                return;
            }
            if (this->messagePlaying_0x0) {
                if (this->storedMessages_0x924 == 10) {
                    return;
                }
                this->savedIsNarrowText_0x104[this->storedMessages_0x924] = 0;
                this->savedMessageTextPtr_0xdc[this->storedMessages_0x924] = (char*)messageText;
                strcpy(this->savedMessageVfxFile_0x12c[this->storedMessages_0x924], messageVfxFile);
                strcpy(this->savedMessageSfxFile_0x514[this->storedMessages_0x924], messageSfxFile);
                this->savedSenderPlayerID_0x8fc[this->storedMessages_0x924] = unknownValue2;
                ++this->storedMessages_0x924;
            } else {
                this->currentMessageText_0x8 = (char*)messageText;
                this->senderPlayerID_0xd4 = unknownValue2;
                this->isNarrowText_0x4 = 0;
                this->playVideoOverMap(messageVfxFile, messageSfxFile);
            }
        }
#endif

    }
}
}

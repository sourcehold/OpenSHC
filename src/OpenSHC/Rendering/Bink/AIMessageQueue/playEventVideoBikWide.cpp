// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../AIMessageQueue.func.hpp"

namespace OpenSHC {
namespace Rendering {
    namespace Bink {

#ifdef UNICODE
        // the wide text of the language versions
        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x004BEF10
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x004BEF10
        void AIMessageQueue::playEventVideoBik(WCHAR* eventText, char* eventVideoBik, char* eventWavFile)
        {
            if (eventText == NULL) {
                return;
            }
            if (this->messagePlaying_0x0) {
                if (this->storedMessages_0x924 == 10) {
                    return;
                }
                this->savedIsNarrowText_0x104[this->storedMessages_0x924] = 0;
                this->savedMessageTextPtr_0xdc[this->storedMessages_0x924] = (char*)eventText;
                strcpy(this->savedMessageVfxFile_0x12c[this->storedMessages_0x924], eventVideoBik);
                strcpy(this->savedMessageSfxFile_0x514[this->storedMessages_0x924], eventWavFile);
                this->savedSenderPlayerID_0x8fc[this->storedMessages_0x924] = 0;
                ++this->storedMessages_0x924;
            } else {
                this->currentMessageText_0x8 = (char*)eventText;
                this->isNarrowText_0x4 = 0;
                this->senderPlayerID_0xd4 = 0;
                this->playVideoOverMap(eventVideoBik, eventWavFile);
            }
        }
#endif

    }
}
}

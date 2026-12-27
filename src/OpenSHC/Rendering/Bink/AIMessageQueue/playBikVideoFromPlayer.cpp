#include "../AIMessageQueue.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Rendering {
    namespace Bink {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BEC00
        // FUNCTION: STRONGHOLDCRUSADER 0x004BEA90
        void AIMessageQueue::playBikVideoFromPlayer(int playerIndex, int aiType, int messageType)
        {
            if (aiType < AI::AITA_RAT || aiType > AI::AITA_ABBOT || messageType < 1 || messageType > 33) {
                return;
            }
            // zero-based from here on (the original decrements the parameter itself)
            --messageType;
            // "" (both text arguments)
            this->prepareSFXandVFX((char*)S__005A5339, (char*)S__005A5339,
                DAT_MissionAestheticsDefinedData.aiMessageAnnouncementSounds[aiType], playerIndex);
            this->prepareSFXandVFX(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                       DE::SHCDE::TEXT_HOT_KEYS, aiType * 34 + messageType - 33),
                DAT_MissionAestheticsDefinedData.aiMessageVideos[messageType][aiType],
                DAT_MissionAestheticsDefinedData.aiMessageSpeechSounds[messageType][aiType], -playerIndex);
        }

    }
}
}

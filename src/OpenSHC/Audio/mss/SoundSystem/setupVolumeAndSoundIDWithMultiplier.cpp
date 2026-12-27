#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/DE/SHCDE/eMusicIDs.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SFXDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047A3F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047A220
        void SoundSystem::setupVolumeAndSoundIDWithMultiplier(eMusicIDs soundID, int soundMultiplier)
        {
            int soundIDInt = (int)soundID;

            // Indicator to handle as mission sound (?)
            if (soundIDInt == DE::SHCDE::MUSIC_TUNE_NARR1) {
                // missionNumber1to20 might be unsigned, but found signs inconclusive
                if (1 <= DAT_GameCore.missionNumber1to20 && DAT_GameCore.missionNumber1to20 <= 20) {
                    // This makes the soundID "missionNumber1to20 + 46", which would use the enums 47 to 66.
                    // These are only filled by 4 enums for 4 mission intros, so this space could be made for 20.
                    soundIDInt = DAT_GameCore.missionNumber1to20 + 46;
                } else {
                    soundIDInt = DE::SHCDE::MUSIC_TUNE_OFF;
                }
            }

            if (soundIDInt == this->pendingMusicID) {
                return;
            }
            this->pendingMusicID = soundIDInt;
            int const fileVolume
                = DAT_SFXState.getSoundVolumeForFilename(DAT_SFXDefinedData.Pointers[soundIDInt].musicFile);
            // 0x7f is the maximum volume of the MSS32 volume API.
            this->pendingMusicVolume = (fileVolume * soundMultiplier) / 127;
            this->fadeInPendingMusic = 0;
        }

    }
}
}

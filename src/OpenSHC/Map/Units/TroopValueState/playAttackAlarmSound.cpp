#include "../TroopValueState.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051BA40
        // FUNCTION: STRONGHOLDCRUSADER 0x0051B6C0
        void TroopValueState::playAttackAlarmSound()
        {
            DAT_SoundSystemState.playBattleGloryMusicIfConditionsMet();
            switch (DAT_TroopValueState.attackInfo.attacker) {
            case 5:
                DAT_SFXState.playOnSpeechSfxStream(S_DRUMHORN_WAV_005ABB58);
                break;
            case 2:
                DAT_SFXState.playOnSpeechSfxStream(S_BATTLEHORN_WAV_005A77D8);
                break;
            case 3:
                DAT_SFXState.playOnSpeechSfxStream(S_BATTLEHORN_WAV_005A77D8);
                break;
            case 4:
                DAT_SFXState.playOnSpeechSfxStream(S_BATTLEHORN_WAV_005A77D8);
                break;
            }
            DAT_TroopValueState.attackInfo.attackAlarmPlayed = TRUE;
        }

    }
}
}

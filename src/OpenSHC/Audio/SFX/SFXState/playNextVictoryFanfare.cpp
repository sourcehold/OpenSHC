#include "../SFXState.func.hpp"

#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_VictoryMusicVariation.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044A850
        // FUNCTION: STRONGHOLDCRUSADER 0x0044A620
        void SFXState::playNextVictoryFanfare()
        {
            if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                return;
            }
            if (DAT_GameCore.gameMode_2 == Game::GM_EDITOR) {
                return;
            }
            if (DAT_GameCore.gameMode_2 == Game::GM_SIEGE_THAT) {
                return;
            }
            if ((DAT_VictoryMusicVariation == 0 || DAT_VictoryMusicVariation == 2)
                && (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .id
                        <= 0
                    || DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordID <= 0)) {
                DAT_VictoryMusicVariation = 1;
            }
            if (DAT_VictoryMusicVariation == 0) {
                this->playWAVSFX(s_general_victory6_wav_005a4dc0);
            }
            if (DAT_VictoryMusicVariation == 1) {
                this->playWAVSFX(s_general_victory7_wav_005a4da8);
            }
            if (DAT_VictoryMusicVariation == 2) {
                this->playWAVSFX(s_general_victory8_wav_005a4d90);
            }
            ++DAT_VictoryMusicVariation;
            if (2 < DAT_VictoryMusicVariation) {
                DAT_VictoryMusicVariation = 0;
            }
        }

    }
}
}

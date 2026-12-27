#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047B120
        // FUNCTION: STRONGHOLDCRUSADER 0x0047AF50
        void SoundSystem::handleBattleEndMusicTransition()
        {
            if (DAT_GameCore.gameMode_2 == Game::GM_EDITOR || DAT_GameCore.gameMode_2 == Game::GM_SIEGE_THAT) {
                return;
            }
            if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState != 5
                || DAT_SoundEffectsHelperData1.SEC_Section1079.battleEndHandled != 0) {
                return;
            }
            DAT_SoundEffectsHelperData1.SEC_Section1079.battleEndHandled = 1;
            if (DAT_SoundEffectsHelperData1.SEC_Section1079.troopValueLevel == 0) {
                int const volumeLevel = DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel;
                if (volumeLevel < 1 || volumeLevel > 5) {
                    return;
                }

                this->fadeOutMusic();
                DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
                if (DAT_SoundEffectsHelperData1.SEC_Section1079.troopValueLevel == 0) {
                    return;
                }
            }

            switch (DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel) {
            case 1:
                if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                    this->fadeOutMusic();
                    DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
                } else {
                    this->stopMusicPlayback();
                    this->setupVolumeAndSoundIDWithMultiplier(DE::SHCDE::MUSIC_TUNE_BATTLE_L1D, 100);
                    DAT_SFXState.playNextVictoryFanfare();
                }
                break;
            case 2:
                this->fadeOutMusic();
                if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY) {
                    this->setupVolumeAndSoundIDWithMultiplier(
                        (eMusicIDs)(DAT_SoundEffectsHelperData1.DAT_WinMusicVariation + DE::SHCDE::MUSIC_TUNE_WIN1),
                        100);
                    ++DAT_SoundEffectsHelperData1.DAT_WinMusicVariation;
                    if (DAT_SoundEffectsHelperData1.DAT_WinMusicVariation > 2) {
                        DAT_SoundEffectsHelperData1.DAT_WinMusicVariation = 0;
                    }
                } else {
                    DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
                }
                DAT_SFXState.playNextVictoryFanfare();
                break;
            }
        }

    }
}
}

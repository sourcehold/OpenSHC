#include "../TroopValueState.func.hpp"

#include "OpenSHC/Audio/mss/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Enums/AttackWaveStateInt.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005212F0
        // FUNCTION: STRONGHOLDCRUSADER 0x00520F70
        void TroopValueState::aiControlNonSkirmishUnitMovement()
        {
            this->decayTileMap1104Slice();
            if (DAT_GameCore.gameMode_2 == Game::GM_EDITOR
                || DAT_GameCore.gameMode_2 == Game::GM_SKIRMISH_AND_MULTIPLAYER
                || DAT_GameCore.gameMode_2 == Game::GM_SIEGE_THAT) {
                return;
            }
            if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                    .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                    .id
                <= 0) {
                this->updateAttackInfoTick();
                return;
            }
            this->recountAttackTroopValue(FALSE);
            this->computeAttackWaveTroopComposition();
            if (DAT_TroopValueState.attackInfo.aiTroops == 0) {
                DAT_TroopValueState.attackInfo.attackVectorRecomputeThrottle = 0;
            }
            int const holdBackTimer
                = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].aiHoldBackTicks;
            if (holdBackTimer != -1000) {
                if (holdBackTimer == 0) {
                    BOOLEnum waveComplete = TRUE;
                    for (int wave = 0; wave < countof(DAT_TroopValueState.attackInfo.nof_tribes); ++wave) {
                        if (DAT_TroopValueState.attackInfo.nof_tribes[wave] != 0
                            && DAT_TroopValueState.attackInfo.attackWaveStates[wave] != Map::Enums::AWS_ENDED) {
                            waveComplete = FALSE;
                            break;
                        }
                    }
                    if (waveComplete) {
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].aiHoldBackTicks
                            = AWTM_HOLD_BACK_TICKS;
                    }
                } else if (holdBackTimer > 0) {
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].aiHoldBackTicks
                        = holdBackTimer - 1;
                    if (holdBackTimer - 1 == 0) {
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].aiHoldBackTicks
                            = -1000;
                    }
                } else if (holdBackTimer < 0) {
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].aiHoldBackTicks
                        = holdBackTimer + 1;
                }
            }
            DAT_TroopValueState.attackInfo.attackWaveStates[0] = Map::Enums::AWS_GATHERING;
            DAT_TroopValueState.attackInfo.attackWaveTicker[0] = 0;
            for (int wave = 1; wave < countof(DAT_TroopValueState.attackInfo.nof_tribes); ++wave) {
                DAT_TroopValueState.attackInfo.attacker = DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[wave];
                if (DAT_TroopValueState.attackInfo.attacker == 1) {
                    continue;
                }
                if (DAT_TroopValueState.attackInfo.attacker <= 0 && !this->searchTribeWithProperties(wave)) {
                    continue;
                }
                DAT_GameState.playerDataArray[DAT_TroopValueState.attackInfo.attacker].attackedPlayerID = 1;
                if (DAT_TroopValueState.attackInfo.nof_tribes[wave] != 0) {
                    DAT_TroopValueState.attackInfo.currentAttackWave = wave;
                    int const waveAge = ++DAT_TroopValueState.attackInfo.attackWaveAges[wave - 1];
                    if (DAT_TroopValueState.attackInfo.attackForceTooWeak && waveAge > AWTM_WEAK_WAVE_MAX_AGE
                        && DAT_TroopValueState.attackInfo.attackWaveStates[wave] != Map::Enums::AWS_ENDED) {
                        DAT_TroopValueState.attackInfo.attackWaveTicker[wave] = 0;
                        DAT_TroopValueState.attackInfo.attackWaveStates[wave] = Map::Enums::AWS_ENDED;
                        DAT_SoundSystemState.handleBattleEndMusicTransition();
                    }
                    Map::Enums::AttackWaveStateInt const waveState
                        = DAT_TroopValueState.attackInfo.attackWaveStates[wave];
                    if (waveState == Map::Enums::AWS_GATHERING) {
                        this->initializeOrAdvanceAttackWave(wave);
                    } else if (waveState == Map::Enums::AWS_ADVANCING) {
                        this->advanceAttackWaveStaging(wave);
                    } else if (waveState == Map::Enums::AWS_PREPARING_SIEGE) {
                        this->updateInProgressAttackWave(wave);
                    } else if (waveState == Map::Enums::AWS_ASSIGNING_TARGETS) {
                        this->executeAttackWaveTargetAssignment(wave);
                    } else if (waveState == Map::Enums::AWS_DELAYED_TARGET_ASSIGNMENT) {
                        this->executeDelayedAttackWaveTargetAssignment(wave);
                    } else if (waveState == Map::Enums::AWS_5Unk) {
                    } else if (waveState == Map::Enums::AWS_ENDED) {
                        this->updateActiveAttackWaveState(wave);
                    }
                } else {
                    DAT_TroopValueState.attackInfo.attackWaveStates[wave] = Map::Enums::AWS_GATHERING;
                }
                DAT_TroopValueState.attackInfo.nof_tribes[wave] = 0;
                DAT_TroopValueState.attackInfo.idleTribeCounts[wave] = 0;
            }
            DAT_TroopValueState.attackInfo.attackWaveSweepActive = 0;
        }

    }
}
}

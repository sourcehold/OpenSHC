#include "../SFXState.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio.func.hpp"
#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/UI/GreatestLord.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00b9869c.hpp"
#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_CurrentPlayerRanking.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_IsKeepEnclosed.hpp"
#include "OpenSHC/Globals/DAT_KeepEnclosementCooldown.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DWORD_LatestPLayerStatusMessageTime.hpp"
#include "OpenSHC/Globals/INT_00b98664.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044C640
        // FUNCTION: STRONGHOLDCRUSADER 0x0044C410
        void SFXState::playSFXVoices()
        {
            if (DAT_GameCore.currentMenuViewType != UI::Enums::MVT_BUILD_MENU
                || DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState
                || DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordKilledByPlayerID
                || DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION) {

                if (DAT_GameCore.currentMenuViewType != UI::Enums::MVT_BUILD_MENU
                    && DAT_GameCore.currentMenuViewType == UI::Enums::MVT_BUILDING_AND_STATUS_MENU) {
                    return;
                }
                DAT_00b9869c = 0;
                return;
            }

            if (!DAT_00b9869c) {
                DAT_00b9869c = 1;
                Audio::ResetGreatestLordGenieSpeechState();
            }

            if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY) {
                return;
            }

            DWORD _currentTime = timeGetTime();
            if (DAT_SoundSystemState.shouldSoundXNotBePlaying()) {
                return;
            }

            if (1000 < _currentTime - DAT_KeepEnclosementCooldown) {
                if (DAT_GameState.checkKeepEnclosed(DAT_GameSynchronyState.currentPlayerSlotID)) {
                    if (!DAT_IsKeepEnclosed) {
                        if (DAT_GameCore.genieVoiceActive) {
                            DAT_SFXState.playWAVSFX(s_Genie_45_wav_005a4f94);
                        }
                        DAT_IsKeepEnclosed = 1;
                        DAT_KeepEnclosementCooldown = _currentTime;
                        return;
                    }
                } else if (DAT_IsKeepEnclosed) {
                    DAT_IsKeepEnclosed = 0;
                }
                DAT_KeepEnclosementCooldown = _currentTime;
            }

            if (_currentTime - DWORD_LatestPLayerStatusMessageTime < 300000) {
                return;
            }

            if (DAT_GameCore.gamePausedLogical) {
                return;
            }

            int _ranking = SFX::ComputeCurrentPlayerRanking();

            // NOTE: Structure produced fitting bytecode, unlike early returns. Variable name is guessed.
            bool detailedRanking = false;
            if (DAT_CurrentPlayerRanking == -1) {
                DAT_CurrentPlayerRanking = _ranking;
                detailedRanking = true;
            } else if (_ranking == DAT_CurrentPlayerRanking && _ranking == 1) {
                if (DAT_GameCore.genieVoiceActive) {
                    DAT_SFXState.playWAVSFX(SFX_FeelThePower);
                }
                detailedRanking = true;
            } else if (_ranking <= 0) {
                detailedRanking = true;
            } else if (_ranking < DAT_CurrentPlayerRanking - 2) {
                if (DAT_GameCore.genieVoiceActive) {
                    DAT_SFXState.playWAVSFX(s_Genie_25_wav_005a4f74);
                }
                detailedRanking = true;
            }

            if (!detailedRanking) {
                if (DAT_GameCore.genieVoiceActive) {
                    if (_ranking == 1) {
                        DAT_SFXState.playWAVSFX(SFX_YouAreTheGreatestLord);
                    } else if (_ranking == 2) {
                        DAT_SFXState.playWAVSFX(s_Genie_16_wav_005a4f54);
                    } else if (_ranking == 3) {
                        DAT_SFXState.playWAVSFX(s_Genie_17_wav_005a4f44);
                    } else if (_ranking == 4) {
                        DAT_SFXState.playWAVSFX(s_Genie_18_wav_005a4f34);
                    } else if (_ranking == 5) {
                        DAT_SFXState.playWAVSFX(s_Genie_19_wav_005a4f24);
                    } else if (_ranking == 6) {
                        DAT_SFXState.playWAVSFX(s_Genie_20_wav_005a4f14);
                    } else if (_ranking == 7) {
                        DAT_SFXState.playWAVSFX(s_Genie_21_wav_005a4f04);
                    } else if (_ranking == 8) {
                        DAT_SFXState.playWAVSFX(s_Genie_22_wav_005a4ef4);
                    }
                }
                DAT_CurrentPlayerRanking = _ranking;

                int nextTeamStatusStateUnk = 1;

                int currentPlayer;
                int playerAtRankOne;
                int lowestRankedAlivePlayer;

                currentPlayer = DAT_GameSynchronyState.currentPlayerSlotID;
                playerAtRankOne = UI::GreatestLord::GetPlayerAtRank(1);
                if (DAT_GameState.mapAndTime.playerTeams[playerAtRankOne]
                    == DAT_GameState.mapAndTime.playerTeams[currentPlayer]) {

                    currentPlayer = DAT_GameSynchronyState.currentPlayerSlotID;
                    lowestRankedAlivePlayer = UI::GreatestLord::GetLowestRankedAlivePlayer();
                    if (DAT_GameState.mapAndTime.playerTeams[lowestRankedAlivePlayer]
                        != DAT_GameState.mapAndTime.playerTeams[currentPlayer]) {

                        int const _teamMate = DAT_GameState.findAITeamMate(DAT_GameSynchronyState.currentPlayerSlotID);
                        if (_teamMate && DAT_UnitsState.getAliveLordForPlayer(_teamMate)) {
                            if (INT_00b98664) {
                                DAT_AICState.playTeamWinningBikFromPlayer(_teamMate);
                            }
                            nextTeamStatusStateUnk = 0;
                        }
                    }
                }

                currentPlayer = DAT_GameSynchronyState.currentPlayerSlotID;
                lowestRankedAlivePlayer = UI::GreatestLord::GetLowestRankedAlivePlayer();
                if (DAT_GameState.mapAndTime.playerTeams[lowestRankedAlivePlayer]
                    == DAT_GameState.mapAndTime.playerTeams[currentPlayer]) {

                    currentPlayer = DAT_GameSynchronyState.currentPlayerSlotID;
                    playerAtRankOne = UI::GreatestLord::GetPlayerAtRank(1);
                    if (DAT_GameState.mapAndTime.playerTeams[playerAtRankOne]
                        == DAT_GameState.mapAndTime.playerTeams[currentPlayer]) {

                        int const _teamMate = DAT_GameState.findAITeamMate(DAT_GameSynchronyState.currentPlayerSlotID);
                        if (_teamMate && DAT_UnitsState.getAliveLordForPlayer(_teamMate)) {
                            nextTeamStatusStateUnk = 2;
                            if (INT_00b98664 != 2) {
                                DAT_AICState.playNoHelpBikFromPlayer(_teamMate);
                            }
                        }
                    }
                }

                INT_00b98664 = nextTeamStatusStateUnk;
            }
            DWORD_LatestPLayerStatusMessageTime = _currentTime;
        }

    }
}
}

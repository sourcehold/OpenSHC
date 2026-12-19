#include "../SFX.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_CurrentPlayerUnitLosses.hpp"
#include "OpenSHC/Globals/DAT_CurrentPlayerUnitLossesHistory.hpp"
#include "OpenSHC/Globals/DAT_DestroyedBuildingsCountHistory.hpp"
#include "OpenSHC/Globals/DAT_GL_Counter.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TotalUnitValueLossesEnemyHistory.hpp"
#include "OpenSHC/Globals/DAT_UnitValueLossesPerEnemyPlayer.hpp"
#include "OpenSHC/Globals/Dat_UnitValueLossesHistoryPerEnemyPlayer.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADER 0x0044B840
        void UpdateUnitLossSpeechFeedback()
        {
            if (DAT_GameCore.currentMenuViewType != UI::Enums::MVT_BUILD_MENU) {
                return;
            }
            if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].playerDeathRelated) {
                return;
            }
            if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordKilledByPlayerID) {
                return;
            }
            if (DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION) {
                return;
            }
            ++DAT_GL_Counter;
            for (int _offset = 8; _offset >= 0; --_offset) {
                DAT_CurrentPlayerUnitLossesHistory[_offset + 1] = DAT_CurrentPlayerUnitLossesHistory[_offset];
                DAT_TotalUnitValueLossesEnemyHistory[_offset + 1] = DAT_TotalUnitValueLossesEnemyHistory[_offset];
                for (int i = 0; i < 9; ++i) {
                    Dat_UnitValueLossesHistoryPerEnemyPlayer[i][_offset + 1]
                        = Dat_UnitValueLossesHistoryPerEnemyPlayer[i][_offset];
                }
            }
            DAT_CurrentPlayerUnitLossesHistory[0] = DAT_CurrentPlayerUnitLosses;
            DAT_TotalUnitValueLossesEnemyHistory[0] = 0;
            for (int i = 1; i < 9; ++i) {
                DAT_TotalUnitValueLossesEnemyHistory[0] += DAT_UnitValueLossesPerEnemyPlayer[i];
                Dat_UnitValueLossesHistoryPerEnemyPlayer[i][0] = DAT_UnitValueLossesPerEnemyPlayer[i];
            }
            int currentRoundLossesSum = DAT_CurrentPlayerUnitLossesHistory[0] + DAT_TotalUnitValueLossesEnemyHistory[0];
            int previousRoundsLossesSum = DAT_CurrentPlayerUnitLossesHistory[1]
                + DAT_TotalUnitValueLossesEnemyHistory[1] + DAT_CurrentPlayerUnitLossesHistory[2]
                + DAT_TotalUnitValueLossesEnemyHistory[2];
            if (DAT_GL_Counter >= 2 && 50 > currentRoundLossesSum && previousRoundsLossesSum > 150) {

                int smallPlayerUnitLossesSum
                    = DAT_CurrentPlayerUnitLossesHistory[1] + DAT_CurrentPlayerUnitLossesHistory[2];
                int smallTotalEnemyUnitLossesSum
                    = DAT_TotalUnitValueLossesEnemyHistory[1] + DAT_TotalUnitValueLossesEnemyHistory[2];
                int _relative1 = SFX::UpdateUnitLossSpeechFeedback_RelativeValueForGenie(
                    smallPlayerUnitLossesSum, smallTotalEnemyUnitLossesSum);

                int playerUnitLossesSum = 0;
                for (int i = 1; i < 10; ++i) {
                    playerUnitLossesSum += DAT_CurrentPlayerUnitLossesHistory[i];
                }
                // grouped so the additions run in the original's order, [4] + [5], [6] .. [9], [3], [2], [1];
                // as a loop like the player's sum above, they start with [3] + [4]
                int totalEnemyUnitLossesSum
                    = (DAT_TotalUnitValueLossesEnemyHistory[1] + DAT_TotalUnitValueLossesEnemyHistory[2]
                          + DAT_TotalUnitValueLossesEnemyHistory[3])
                    + (DAT_TotalUnitValueLossesEnemyHistory[9] + DAT_TotalUnitValueLossesEnemyHistory[8])
                    + (DAT_TotalUnitValueLossesEnemyHistory[7] + DAT_TotalUnitValueLossesEnemyHistory[6])
                    + (DAT_TotalUnitValueLossesEnemyHistory[4] + DAT_TotalUnitValueLossesEnemyHistory[5]);
                int _relative2 = SFX::UpdateUnitLossSpeechFeedback_RelativeValueForGenie(
                    playerUnitLossesSum, totalEnemyUnitLossesSum);

                if (_relative1 == 0 && _relative2 == 0) {
                    if (DAT_GameCore.genieVoiceActive) {
                        // "A Valliant Effort"
                        DAT_SFXState.playWAVSFX(s_Genie_29_wav_005a4ecc);
                    }
                    DAT_GL_Counter = 0;
                }
                if (_relative1 > 0 && _relative2 > 0) {
                    _relative1 = (_relative2 + _relative1) / 2;
                    if (DAT_GameCore.genieVoiceActive) {
                        if (_relative1 == 1) {
                            // "Majestic"
                            DAT_SFXState.playWAVSFX(s_Genie_30_wav_005a4ebc);
                        } else if (_relative1 == 2) {
                            // "Excellent"
                            DAT_SFXState.playWAVSFX(s_Genie_31_wav_005a4eac);
                        } else if (_relative1 == 3) {
                            // "Impressive"
                            DAT_SFXState.playWAVSFX(s_Genie_32_wav_005a4e9c);
                        } else if (_relative1 == 4) {
                            // "Glorious"
                            DAT_SFXState.playWAVSFX(s_Genie_34_wav_005a4e8c);
                        } else if (_relative1 == 5) {
                            // "For the crown"
                            DAT_SFXState.playWAVSFX(s_Genie_37_wav_005a4e7c);
                        } else if (_relative1 == 6) {
                            // "Heroic"
                            DAT_SFXState.playWAVSFX(s_Genie_38_wav_005a4e6c);
                        } else if (_relative1 >= 7) {
                            // "It's a Rout"
                            DAT_SFXState.playWAVSFX(s_Genie_39_wav_005a4e5c);
                        }
                    }
                    DAT_GL_Counter = 0;
                }
                if (_relative1 < 0 && _relative2 < 0) {
                    int averageRelativeValue = (_relative2 + _relative1) / 2;
                    if (DAT_GameCore.genieVoiceActive) {
                        if (averageRelativeValue == -1) {
                            // "Vanquished"
                            DAT_SFXState.playWAVSFX(s_Genie_42_wav_005a4e4c);
                        } else if (averageRelativeValue == -2) {
                            // "Crest falling"
                            DAT_SFXState.playWAVSFX(s_Genie_43_wav_005a4e3c);
                        }
                    }
                    if (averageRelativeValue <= -3) {
                        if (DAT_GameCore.genieVoiceActive) {
                            // "Humiliated"
                            DAT_SFXState.playWAVSFX(s_Genie_44_wav_005a4e2c);
                        }
                        int playerId = -1;
                        int maxLossesOfEnemy = 0;
                        for (int i = 1; i < 9; ++i) {
                            int summaryEnemyUnitLosses = 0;
                            for (int j = 1; j < 10; ++j) {
                                summaryEnemyUnitLosses += Dat_UnitValueLossesHistoryPerEnemyPlayer[i][j];
                            }
                            if (summaryEnemyUnitLosses > maxLossesOfEnemy) {
                                maxLossesOfEnemy = summaryEnemyUnitLosses;
                                playerId = i;
                            }
                        }
                        if (playerId != -1
                            && DAT_GameState.mapAndTime.playerTeams[playerId]
                                != DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]) {
                            DAT_AICState.playFriendlyVictoryBikFromPlayer(playerId);
                        }
                    }
                    DAT_GL_Counter = 0;
                }
            }
            DAT_CurrentPlayerUnitLosses = 0;
            for (int i = 0; i < 9; ++i) {
                DAT_UnitValueLossesPerEnemyPlayer[i] = 0;
            }
            // the sum, the reset and the shift as loops: written out, the compiler gives them other registers
            if (DAT_DestroyedBuildingsCountHistory[0] > 1) {
                int destroyedSum = 0;
                for (int i = 0; i < countof(DAT_DestroyedBuildingsCountHistory); ++i) {
                    destroyedSum += DAT_DestroyedBuildingsCountHistory[i];
                }
                if (destroyedSum > 5) {
                    if (DAT_GameCore.genieVoiceActive) {
                        // "Where is your Castle"
                        DAT_SFXState.playWAVSFX(s_Genie_41_wav_005a4e1c);
                    }
                    // all but the last entry: the shift below gives [4] the zero from [3]
                    for (int i = 0; i < 4; ++i) {
                        DAT_DestroyedBuildingsCountHistory[i] = 0;
                    }
                }
            }
            for (int i = 4; i > 0; --i) {
                DAT_DestroyedBuildingsCountHistory[i] = DAT_DestroyedBuildingsCountHistory[i - 1];
            }
            DAT_DestroyedBuildingsCountHistory[0] = 0;
        }

        // FUNCTION: STRONGHOLDCRUSADER 0x0044AAB0
        int UpdateUnitLossSpeechFeedback_RelativeValueForGenie(int larger, int smaller)
        {
            if (larger < 1) {
                larger = 1;
            }
            if (smaller < 1) {
                smaller = 1;
            }
            if (larger > smaller) {
                int ratioPercent = (larger * 100) / smaller;
                if (ratioPercent < 150) {
                    return 0;
                }
                if (ratioPercent < 170) {
                    return 1;
                }
                if (ratioPercent < 190) {
                    return 2;
                }
                if (ratioPercent < 210) {
                    return 3;
                }
                if (ratioPercent < 230) {
                    return 4;
                }
                if (ratioPercent < 250) {
                    return 5;
                }
                if (ratioPercent < 270) {
                    return 6;
                }
                return 7;
            } else {
                int ratioPercent = (smaller * 100) / larger;
                if (ratioPercent < 150) {
                    return 0;
                }
                if (ratioPercent < 190) {
                    return -1;
                }
                if (ratioPercent < 240) {
                    return -2;
                }
                return -3;
            }
        }

    }
}
}

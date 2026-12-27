#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D0B00
    // FUNCTION: STRONGHOLDCRUSADER 0x004D08B0
    void AICState::playPlayerKilledBiksFromKilledAndKillerPlayer(int killerPlayerID, int killedPlayerID)
    {
        if (DAT_UnitsState.getAliveLordForPlayer(killerPlayerID) == 0) {
            return;
        }

        if (killedPlayerID == DAT_GameSynchronyState.currentPlayerSlotID) {
            DAT_VideoBikQueue.playBikVideoFromPlayer(
                killerPlayerID, DAT_GameState.playerDataArray[killerPlayerID].aiType - 1, 12);
            return;
        }

        if (killerPlayerID == DAT_GameSynchronyState.currentPlayerSlotID) {
            DAT_VideoBikQueue.playBikVideoFromPlayer(
                killedPlayerID, DAT_GameState.playerDataArray[killedPlayerID].aiType - 1, 7);

            for (int i = 1; i < 9; i++) {
                if (DAT_GameState.playerDataArray[i].aiType == AITA_NULL) {
                    continue;
                }
                if (DAT_GameState.mapAndTime.playerTeams[i]
                    != DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]) {
                    continue;
                }
                if (DAT_UnitsState.getAliveLordForPlayer(i) == 0) {
                    continue;
                }
                DAT_VideoBikQueue.playBikVideoFromPlayer(i, DAT_GameState.playerDataArray[i].aiType - 1, 17);
            }
            return;
        }

        if (DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]
            == DAT_GameState.mapAndTime.playerTeams[killedPlayerID]) {
            DAT_VideoBikQueue.playBikVideoFromPlayer(
                killedPlayerID, DAT_GameState.playerDataArray[killedPlayerID].aiType - 1, 16);
            return;
        }

        if (DAT_GameState.mapAndTime.playerTeams[killerPlayerID]
            == DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]) {
            DAT_VideoBikQueue.playBikVideoFromPlayer(
                killedPlayerID, DAT_GameState.playerDataArray[killedPlayerID].aiType - 1, 7);
            DAT_VideoBikQueue.playBikVideoFromPlayer(
                killerPlayerID, DAT_GameState.playerDataArray[killerPlayerID].aiType - 1, 18);
            return;
        }

        DAT_VideoBikQueue.playBikVideoFromPlayer(
            killedPlayerID, DAT_GameState.playerDataArray[killedPlayerID].aiType - 1, 7);
        DAT_VideoBikQueue.playBikVideoFromPlayer(
            killerPlayerID, DAT_GameState.playerDataArray[killerPlayerID].aiType - 1, 13);
    }
}
}

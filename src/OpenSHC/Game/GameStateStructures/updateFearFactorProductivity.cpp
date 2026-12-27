#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004590F0
    // FUNCTION: STRONGHOLDCRUSADER 0x00458EC0
    void GameStateStructures::updateFearFactorProductivity()
    {
        for (int playerID = 1; playerID < 9; ++playerID) {
            if (DAT_GameState.playerDataArray[playerID].fearFactorLevel <= -5) {
                DAT_GameState.playerDataArray[playerID].fearFactorProductivity = FFPR_BAD_THINGS_5;
            } else if (DAT_GameState.playerDataArray[playerID].fearFactorLevel <= -4) {
                DAT_GameState.playerDataArray[playerID].fearFactorProductivity = FFPR_BAD_THINGS_4;
            } else if (DAT_GameState.playerDataArray[playerID].fearFactorLevel <= -3) {
                DAT_GameState.playerDataArray[playerID].fearFactorProductivity = FFPR_BAD_THINGS_3;
            } else if (DAT_GameState.playerDataArray[playerID].fearFactorLevel <= -2) {
                DAT_GameState.playerDataArray[playerID].fearFactorProductivity = FFPR_BAD_THINGS_2;
            } else if (DAT_GameState.playerDataArray[playerID].fearFactorLevel <= -1) {
                DAT_GameState.playerDataArray[playerID].fearFactorProductivity = FFPR_BAD_THINGS_1;
            } else if (DAT_GameState.playerDataArray[playerID].fearFactorLevel == 0) {
                DAT_GameState.playerDataArray[playerID].fearFactorProductivity = FFPR_NEUTRAL;
            } else if (DAT_GameState.playerDataArray[playerID].fearFactorLevel <= 1) {
                DAT_GameState.playerDataArray[playerID].fearFactorProductivity = FFPR_GOOD_THINGS_1;
            } else if (DAT_GameState.playerDataArray[playerID].fearFactorLevel <= 2) {
                DAT_GameState.playerDataArray[playerID].fearFactorProductivity = FFPR_GOOD_THINGS_2;
            } else if (DAT_GameState.playerDataArray[playerID].fearFactorLevel <= 3) {
                DAT_GameState.playerDataArray[playerID].fearFactorProductivity = FFPR_GOOD_THINGS_3;
            } else if (DAT_GameState.playerDataArray[playerID].fearFactorLevel <= 4) {
                DAT_GameState.playerDataArray[playerID].fearFactorProductivity = FFPR_GOOD_THINGS_4;
            } else {
                DAT_GameState.playerDataArray[playerID].fearFactorProductivity = FFPR_GOOD_THINGS_5;
            }
        }
    }

}
}

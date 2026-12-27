#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_ProtocolDefinedData.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047E780
    // FUNCTION: STRONGHOLDCRUSADER 0x0047E5B0
    void GameSynchronyState::computeLatencyAdjustmentFromMatchTimes(int playerSlot)
    {
        this->minPlayerMapTime = -1;
        this->maxPlayerMapTime = -1;
        for (int player = 1; player < 9; player++) {
            if (this->currentPlayerFullIDArray[player] == -1) {
                continue;
            }
            if (this->matchTimes[player] == -1) {
                this->matchTimes[player] = DAT_GameCore.mapTimeInTicks;
            }
            int matchTime;
            if ((int)this->minPlayerMapTime == -1) {
                matchTime = this->matchTimes[player];
                this->minPlayerMapTime = matchTime;
            } else {
                if (this->matchTimes[player] < (int)this->minPlayerMapTime) {
                    this->minPlayerMapTime = this->matchTimes[player];
                }
                matchTime = this->matchTimes[player];
                if (matchTime <= this->maxPlayerMapTime) {
                    continue;
                }
            }
            this->maxPlayerMapTime = matchTime;
        }
        this->playerMapTimeSpread = this->maxPlayerMapTime - this->minPlayerMapTime;
        this->localPlayerMapTime = this->matchTimes[playerSlot];
        this->ticksAheadOfSlowestPlayer = 0;
        this->ticksBehindFastestPlayer = 0;
        if (this->localPlayerMapTime == this->minPlayerMapTime) {
            int const& fastestPlayerMapTime = this->maxPlayerMapTime;
            this->ticksBehindFastestPlayer = this->localPlayerMapTime - fastestPlayerMapTime;
        } else {
            this->ticksAheadOfSlowestPlayer = this->localPlayerMapTime - this->minPlayerMapTime;
        }
        if ((int)this->ticksBehindFastestPlayer < 0) {
            this->field_0x109eb8 = 1;
            for (int i = 0; i < 12; i++) {
                if ((int)this->ticksBehindFastestPlayer > DAT_ProtocolDefinedData.ticksBehindAdjustmentTable[i][0]) {
                    this->field_0x109eb8 = DAT_ProtocolDefinedData.ticksBehindAdjustmentTable[i][1];
                    return;
                }
            }
            return;
        }
        for (int i = 0; i < 40; i++) {
            if ((int)this->ticksAheadOfSlowestPlayer <= DAT_ProtocolDefinedData.ticksAheadAdjustmentTable[i][0]) {
                this->field_0x109eb0 = DAT_ProtocolDefinedData.ticksAheadAdjustmentTable[i][1];
                this->field_0x109eb4 = DAT_ProtocolDefinedData.ticksAheadAdjustmentTable[i][2];
                return;
            }
        }
    }

}
}

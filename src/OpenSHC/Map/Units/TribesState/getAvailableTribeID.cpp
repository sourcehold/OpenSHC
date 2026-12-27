#include "../TribesState.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Enums/TribeState.hpp"

#include "OpenSHC/Globals/DAT_CurrentTribeID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00522AA0
        // FUNCTION: STRONGHOLDCRUSADER 0x00522720
        int TribesState::getAvailableTribeID(int playerID)
        {
            int tribeID;
            if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY) {
                tribeID = 0;
                for (OpenSHC::DAT_CurrentTribeID = countof(this->tribes) - 1; OpenSHC::DAT_CurrentTribeID > 0;
                    --OpenSHC::DAT_CurrentTribeID) {
                    if (this->tribes[OpenSHC::DAT_CurrentTribeID].tribeState == Map::Enums::TS_UNUSED
                        && this->tribes[OpenSHC::DAT_CurrentTribeID].reservedUntilTick == 0) {
                        tribeID = OpenSHC::DAT_CurrentTribeID;
                        break;
                    }
                }
                if (tribeID <= 0) {
                    return 0;
                }
                this->tribes[tribeID].reservedUntilTick = 1;
                return tribeID;
            }
            for (tribeID = countof(this->tribes) - playerID, OpenSHC::DAT_CurrentTribeID = tribeID; tribeID > 0;
                tribeID -= 8, OpenSHC::DAT_CurrentTribeID = tribeID) {
                if (this->tribes[OpenSHC::DAT_CurrentTribeID].tribeState == Map::Enums::TS_UNUSED
                    && this->tribes[OpenSHC::DAT_CurrentTribeID].reservedUntilTick == 0) {
                    break;
                }
            }
            if (tribeID <= 0) {
                return 0;
            }
            this->tribes[tribeID].reservedUntilTick = DAT_GameCore.mapTimeInTicks + 400;
            return tribeID;
        }

    }
}
}

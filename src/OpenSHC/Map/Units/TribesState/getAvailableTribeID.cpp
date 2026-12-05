#include "../../../Map.func.hpp"
#include "../TribesState.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"

#include "OpenSHC/Globals/DAT_CurrentTribeID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Game::GameMode;

        /*
          Both searches break out of their loop and test the slot ID again afterwards; the
          original jump-threads that test into each loop's exhausted exit but keeps it on
          the found path. The solitary search runs on DAT_CurrentTribeID itself and takes
          the ID only when it finds a slot, as createTribe does; counting a local down
          beside the global stores the global from a copy of the register.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x00522720
        int TribesState::getAvailableTribeID(int playerID)
        {
            int tribeID;
            if (DAT_GameSynchronyState::instance.currentGameMode == Game::GM_SOLITARY) {
                tribeID = 0;
                for (DAT_CurrentTribeID::instance = 1249; (int)DAT_CurrentTribeID::instance > 0;
                    DAT_CurrentTribeID::instance = DAT_CurrentTribeID::instance - 1) {
                    if (this->tribes[DAT_CurrentTribeID::instance].tribeState == 0
                        && this->tribes[DAT_CurrentTribeID::instance].time == 0) {
                        tribeID = DAT_CurrentTribeID::instance;
                        break;
                    }
                }
                if (tribeID <= 0) {
                    return 0;
                }
                this->tribes[tribeID].time = 1;
                return tribeID;
            }
            for (tribeID = 1250 - playerID, DAT_CurrentTribeID::instance = tribeID; tribeID > 0;
                tribeID = tribeID - 8, DAT_CurrentTribeID::instance = tribeID) {
                if (this->tribes[DAT_CurrentTribeID::instance].tribeState == 0
                    && this->tribes[DAT_CurrentTribeID::instance].time == 0) {
                    break;
                }
            }
            if (tribeID <= 0) {
                return 0;
            }
            /*
              The 400 is added to the full tick count and only then truncated
              (`mov edx, [..]`, `add edx, 0x190`, `mov word ptr [..], dx`), not to a value
              already cut down to a short.
             */
            this->tribes[tribeID].time = (short)(DAT_GameCore::instance.mapTimeInTicks + 400);
            return tribeID;
        }

    }
}
}

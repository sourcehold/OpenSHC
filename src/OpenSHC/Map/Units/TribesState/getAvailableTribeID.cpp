#include "../TribesState.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Units/Enums/TribeState.hpp"

#include "OpenSHC/Globals/DAT_CurrentTribeID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00522720
        int TribesState::getAvailableTribeID(int playerID)
        {
            int tribeID;
            if (DAT_GameSynchronyState::instance.currentGameMode == Game::GM_SOLITARY) {
                tribeID = 0;
                for (DAT_CurrentTribeID::instance = countof(this->tribes) - 1; DAT_CurrentTribeID::instance > 0;
                    --DAT_CurrentTribeID::instance) {
                    if (this->tribes[DAT_CurrentTribeID::instance].tribeState == Map::Units::Enums::TRS_FREE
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
            for (tribeID = countof(this->tribes) - playerID, DAT_CurrentTribeID::instance = tribeID; tribeID > 0;
                tribeID -= 8, DAT_CurrentTribeID::instance = tribeID) {
                if (this->tribes[DAT_CurrentTribeID::instance].tribeState == Map::Units::Enums::TRS_FREE
                    && this->tribes[DAT_CurrentTribeID::instance].time == 0) {
                    break;
                }
            }
            if (tribeID <= 0) {
                return 0;
            }
            this->tribes[tribeID].time = (short)(DAT_GameCore::instance.mapTimeInTicks + 400);
            return tribeID;
        }

    }
}
}

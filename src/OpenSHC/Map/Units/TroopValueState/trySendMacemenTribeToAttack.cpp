#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051D310
        // FUNCTION: STRONGHOLDCRUSADER 0x0051CF90
        void TroopValueState::trySendMacemenTribeToAttack()
        {
            int const playerID = DAT_TroopValueState.attackInfo.attackingPlayerID;
            if (DAT_TroopValueState.attackInfo.macemenTribeCount <= 0
                || DAT_TroopValueState.attackInfo.attackInfoTickWrapCount < ETAD_MACEMEN
                || (SEC_RNG.currentNumber2 & 7)) {
                return;
            }
            BOOLEnum const isNotCampaignMission = DAT_GameCore.gameMode_2 != Game::GM_CAMPAIGN_MISSION;
            --DAT_TroopValueState.attackInfo.macemenTribeCount;
            int const macemenTribeID
                = DAT_TroopValueState.attackInfo.macemenTribeArray[DAT_TroopValueState.attackInfo.macemenTribeCount];
            DAT_TribesState.tribes[macemenTribeID].unitStance = Map::Units::Behavior::USE_AGGRESSIVE;
            if (isNotCampaignMission || 15 <= DAT_GameCore.missionNumber1to20) {
                int const unitID = DAT_UnitsState.getLivingSelectableUnit(playerID);
                DAT_TribesState.giveTribeMoveInstruction(macemenTribeID, DAT_UnitsState.units[unitID].x,
                    DAT_UnitsState.units[unitID].y, 0, 0, Map::Units::Instructions::UMSE_0);
            }
        }

    }
}
}

#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CD360
    // FUNCTION: STRONGHOLDCRUSADER 0x004CD110
    void AICState::sendUnitsToCampfire(int tribeID, int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND].id
            <= 0) {
            return;
        }

        DAT_TribesState.commandUnitsToLocation(tribeID,
            DAT_GameState.playerDataArray[playerID]
                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                .xEntry,
            DAT_GameState.playerDataArray[playerID]
                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                .yEntry,
            0);
        DAT_TribesState.tribes[tribeID].unitStance = Map::Units::Behavior::USE_AGGRESSIVE;
    }
}
}

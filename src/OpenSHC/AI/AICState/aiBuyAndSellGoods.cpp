#include "../AICState.func.hpp"

#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D4CA0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D48F0
    void AICState::aiBuyAndSellGoods(int playerID)
    {
        int marketID = DAT_GameState.playerDataArray[playerID]
                           .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                           .id;
        DAT_GameState.playerDataArray[playerID].hasMarketplace = 0;
        if (marketID != 0)
            DAT_GameState.playerDataArray[playerID].hasMarketplace = 1;
        if (DAT_GameState.playerDataArray[playerID].hasMarketplace == 0)
            return;

        DAT_GameState.playerDataArray[playerID].willBuy ^= TRUE;
        if (!DAT_GameState.playerDataArray[playerID].willBuy) {
            this->sellExcessGoods(playerID);
            return;
        }
        this->buyRequiredGoods(playerID);
    }

}
}

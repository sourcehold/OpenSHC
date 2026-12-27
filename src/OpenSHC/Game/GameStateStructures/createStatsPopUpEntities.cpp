#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00458200
    // FUNCTION: STRONGHOLDCRUSADER 0x00457FD0
    void GameStateStructures::createStatsPopUpEntities()
    {
        if (DAT_GameSynchronyState.currentGameMode == GM_SOLITARY) {
            return;
        }
        for (int playerID = 1; playerID < 9; ++playerID) {
            if (this->playerDataArray[playerID].lordKilledByPlayerID != 0) {
                continue;
            }
            if (this->playerDataArray[playerID].gameEndState != 0) {
                continue;
            }
            // currentPlayerFullIDArray and currentAIArray are two of four parallel int[9] arrays laid out
            // back to back, so the AI flag for this player sits a constant number of ints past its slot. The
            // original walks one pointer over currentPlayerFullIDArray and reaches the AI flag off it: MSVC
            // anchors the loop pointer on whichever array is compared last, so naming currentAIArray in the
            // comparison moves the anchor onto it and costs the match (measured: quick_diff 0.9737 -> 0.9211).
            // The distance between the two arrays is constant-folded, so spelling it out this way is free and
            // cannot go stale if the layout changes.
            int const* const playerSlot = &DAT_GameSynchronyState.currentPlayerFullIDArray[playerID];
            int const* const playerIsAISlot = playerSlot
                + (DAT_GameSynchronyState.currentAIArray - DAT_GameSynchronyState.currentPlayerFullIDArray);
            if (*playerSlot == -1 && *playerIsAISlot == 0) {
                continue;
            }
            if (this->playerDataArray[playerID].currentResources[Resources::RT_GOLD]
                == this->playerDataArray[playerID].currentGoldDelayed) {
                continue;
            }
            this->playerDataArray[playerID].goldPopupDelayCounter += 1;
            if (this->playerDataArray[playerID].goldPopupDelayCounter < 2) {
                continue;
            }
            this->playerDataArray[playerID].currentGoldDelayed
                = this->playerDataArray[playerID].currentResources[Resources::RT_GOLD];
            this->playerDataArray[playerID].goldPopupDelayCounter = 0;
            if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id != 0) {
                DAT_BuildingsState.displayPopularityAndGoldPopups(
                    this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id, 0, 0, 0);
            }
        }
    }

}
}

#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045B040
    // FUNCTION: STRONGHOLDCRUSADER 0x0045AE10
    void GameStateStructures::addBuildingInRegistry(int buildingID)
    {
        int const owner = DAT_BuildingsState.buildings[buildingID].owner;
        if (DAT_GameSynchronyState.currentGameMode == GM_SOLITARY) {
            return;
        }
        if (this->first500BuildingsCurrentIndexCounter[owner] >= 500) {
            return;
        }
        if (DAT_BuildingsState.buildings[buildingID].fireDuration != 0) {
            return;
        }
        this->first500BuildingsPerPlayer[owner][this->first500BuildingsCurrentIndexCounter[owner]] = buildingID;
        ++this->first500BuildingsCurrentIndexCounter[owner];
    }

}
}

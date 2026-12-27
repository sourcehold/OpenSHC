#include "../UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {

namespace Map {

    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00533380
        // FUNCTION: STRONGHOLDCRUSADER 0x00532f60
        int UnitsState::getArmySize(int playerID) { return DAT_GameState.playerDataArray[playerID].armySize; }

    }

}

}

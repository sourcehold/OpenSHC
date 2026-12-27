#include "../GameStateStructures.func.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401090
    // FUNCTION: STRONGHOLDCRUSADER 0x00401090
    HEADER_INLINE BOOLEnum GameStateStructures::isSameTeam(int playerID1, int playerID2)
    {
        return this->mapAndTime.playerTeams[playerID1] == this->mapAndTime.playerTeams[playerID2];
    }

}
}

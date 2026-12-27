#include "../GreatestLord.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044BA30
    // FUNCTION: STRONGHOLDCRUSADER 0x0044B800
    int GreatestLord::GetLowestRankedAlivePlayer()
    {
        int _aliveLordCount = 0;
        for (int _playerID = 1; _playerID < countof(DAT_GameState.playerDataArray); ++_playerID) {
            int const _aliveLord = DAT_UnitsState.getAliveLordForPlayer(_playerID);
            if (_aliveLord) {
                ++_aliveLordCount;
            }
        }
        return OpenSHC::UI::GreatestLord::GetPlayerAtRank(_aliveLordCount - 1);
    }

}
}

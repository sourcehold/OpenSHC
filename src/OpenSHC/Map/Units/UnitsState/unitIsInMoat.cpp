#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00534880
        // FUNCTION: STRONGHOLDCRUSADER 0x00534460
        BOOLEnum UnitsState::unitIsInMoat(int unitID)
        {
            return (DAT_TileMapState.LogicLayer[this->units[unitID].tile] & LogicHelpers::L_MOAT) != 0;
        }

    }
}
}

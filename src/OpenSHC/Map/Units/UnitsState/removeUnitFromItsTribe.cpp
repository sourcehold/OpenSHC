#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052F430
        // FUNCTION: STRONGHOLDCRUSADER 0x0052F010
        void UnitsState::removeUnitFromItsTribe(uint unitID, int unitUID)
        {
            if ((int)unitID <= 0) {
                return;
            }
            if (this->units[unitID].uid != unitUID) {
                return;
            }
            int _tribeID = this->units[unitID].tribeID;
            this->units[unitID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            if (_tribeID <= 0) {
                return;
            }
            if (!DAT_TribesState.tribeCorrespondsWithUID(_tribeID, this->units[unitID].tribeUID)) {
                return;
            }
            DAT_TribesState.removeUnitFromTribe(unitID, _tribeID);
        }

    }
}
}

#include "../UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00534450
        // FUNCTION: STRONGHOLDCRUSADER 0x00534030
        void UnitsState::updateMicroPosition(int unitID)
        {
            uint _microPartX = this->units[unitID].microXPosition & 7;
            uint _microPartY = this->units[unitID].microYPosition & 7;
            switch (DAT_TileMapState.mapOrientation) {
            case 4:
                _microPartX = (7 - _microPartX) * 2;
                _microPartY = (7 - _microPartY) * 16;
                break;
            case 2:
                _microPartX = (7 - _microPartX) * 16;
                _microPartY *= 2;
                break;
            case 6:
                _microPartY = (7 - _microPartY) * 2;
                _microPartX *= 16;
                break;
            case 0:
                _microPartX *= 2;
                _microPartY *= 16;
                break;
            }
            this->units[unitID].orientationRelatedPositionX
                = DAT_UnitPropertiesDefinedData.microPositionOffsets[0][_microPartX + _microPartY];
            this->units[unitID].orientationRelatedPositionY
                = DAT_UnitPropertiesDefinedData.microPositionOffsets[0][_microPartX + _microPartY + 1];
        }

    }
}
}

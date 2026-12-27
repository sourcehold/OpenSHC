#include "../BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040A000
        // FUNCTION: STRONGHOLDCRUSADER 0x00409FF0
        int BuildingsState::getSpriteID2(MappersEnum commandBuildingType)
        {
            int const spriteID
                = DAT_BuildingDefinedData
                      .Building_Sprite_ID_Array_2[this->convertCommandBuildingTypeToBuildingType(commandBuildingType)];
            if (spriteID != 0) {
                return spriteID;
            }
            return this->getSpriteID(commandBuildingType);
        }

    }
}
}

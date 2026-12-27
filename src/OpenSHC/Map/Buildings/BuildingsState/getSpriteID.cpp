#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::Map::MappersEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00409F60
        // FUNCTION: STRONGHOLDCRUSADER 0x00409F50
        int BuildingsState::getSpriteID(MappersEnum commandBuildingType)
        {
            if (commandBuildingType >= OpenSHC::Map::M_MAPPER_GARDEN1
                && commandBuildingType <= OpenSHC::Map::M_MAPPER_GARDEN12) {
                return DAT_BuildingDefinedData.GardenVariations[commandBuildingType - OpenSHC::Map::M_MAPPER_GARDEN1]
                    + DAT_BuildingDefinedData.Building_Sprite_ID_Array_1[BT_GARDEN];
            }
            if (commandBuildingType >= OpenSHC::Map::M_MAPPER_CESS_PIT1
                && commandBuildingType <= OpenSHC::Map::M_MAPPER_CESS_PIT4) {
                return DAT_BuildingDefinedData.CesspitVariations[commandBuildingType - OpenSHC::Map::M_MAPPER_CESS_PIT1]
                    + DAT_BuildingDefinedData.Building_Sprite_ID_Array_1[BT_CESSPIT];
            }
            if (commandBuildingType >= OpenSHC::Map::M_MAPPER_STATUE1
                && commandBuildingType <= OpenSHC::Map::M_MAPPER_STATUE5) {
                return DAT_BuildingDefinedData.StatueVariations[commandBuildingType - OpenSHC::Map::M_MAPPER_STATUE1]
                    + DAT_BuildingDefinedData.Building_Sprite_ID_Array_1[BT_STATUE];
            }
            if (commandBuildingType >= OpenSHC::Map::M_MAPPER_SHRINE1
                && commandBuildingType <= OpenSHC::Map::M_MAPPER_SHRINE5) {
                return DAT_BuildingDefinedData.ShrineVariations[commandBuildingType - OpenSHC::Map::M_MAPPER_SHRINE1]
                    + DAT_BuildingDefinedData.Building_Sprite_ID_Array_1[BT_SHRINE];
            }
            if (commandBuildingType >= OpenSHC::Map::M_MAPPER_POND1
                && commandBuildingType <= OpenSHC::Map::M_MAPPER_POND4_LARGE2) {
                return DAT_BuildingDefinedData.PondVariations[commandBuildingType - OpenSHC::Map::M_MAPPER_POND1]
                    + DAT_BuildingDefinedData.Building_Sprite_ID_Array_1[BT_POND];
            }
            return DAT_BuildingDefinedData
                .Building_Sprite_ID_Array_1[this->convertCommandBuildingTypeToBuildingType(commandBuildingType)];
        }

    }
}
}

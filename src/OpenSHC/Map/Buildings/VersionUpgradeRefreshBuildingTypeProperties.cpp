#include "../Buildings.func.hpp"

#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A150
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A140
    void Buildings::VersionUpgradeRefreshBuildingTypeProperties(int version)
    {
        for (int buildingID = 1; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState != (BuildingLogicalState)0) {
                int buildingType = DAT_BuildingsState.buildings[buildingID].buildingType;
                DAT_BuildingsState.buildings[buildingID].spriteSheetID
                    = DAT_BuildingDefinedData.Building_SpriteSheet_ID_Array_1[buildingType].shortValue;
                switch (buildingType) {
                case Buildings::BT_HOVEL:
                    if (version >= 140) {
                        break;
                    }
                default:
                    DAT_BuildingsState.buildings[buildingID].spriteID
                        = DAT_BuildingDefinedData.Building_Sprite_ID_Array_1[buildingType];
                    break;
                case Buildings::BT_RUINS:
                case Buildings::BT_GARDEN:
                case Buildings::BT_CESSPIT:
                case Buildings::BT_STATUE:
                case Buildings::BT_SHRINE:
                case Buildings::BT_POND:
                    break;
                }
                DAT_BuildingsState.buildings[buildingID].visuallyActiveSpriteID
                    = DAT_BuildingDefinedData.VisuallyActiveSpriteIDOffsets[buildingType];
                DAT_BuildingsState.buildings[buildingID].gfxOffset = DAT_BuildingDefinedData.GFXOffsets[buildingType];
                DAT_BuildingsState.buildings[buildingID].gfxOffset2
                    = DAT_BuildingDefinedData.Building_Sprite_ID_Array_2[buildingType];
                DAT_BuildingsState.buildings[buildingID].gfxOffset3 = DAT_BuildingDefinedData.GFXOffsets3[buildingType];
                DAT_BuildingsState.buildings[buildingID].isFortification
                    = DAT_BuildingDefinedData.BuildingIsFortificationDefaults[buildingType].byteValue;
                DAT_BuildingsState.buildings[buildingID].spriteOffetX
                    = DAT_BuildingDefinedData.SpriteOffsets1[buildingType][0][0];
                DAT_BuildingsState.buildings[buildingID].spriteOffetY
                    = DAT_BuildingDefinedData.SpriteOffsets1[buildingType][1][0];
                DAT_BuildingsState.buildings[buildingID].animAdvanceThrottle
                    = DAT_BuildingDefinedData.AnimAdvanceThrottles[buildingType];
                DAT_BuildingsState.buildings[buildingID].spriteID2
                    = DAT_BuildingDefinedData.SpriteIDs2[buildingType].shortValue;
                if (DAT_BuildingsState.buildings[buildingID].currentHealth
                    == DAT_BuildingsState.buildings[buildingID].maxHealth) {
                    DAT_BuildingsState.buildings[buildingID].currentHealth
                        = DAT_BuildingsState.buildings[buildingID].maxHealth
                        = DAT_BuildingDefinedData.BuildingHP[buildingType].shortValue;
                }
                DAT_BuildingsState.buildings[buildingID].oldVisualActiveState = -1;
            }
        }
    }

}
}

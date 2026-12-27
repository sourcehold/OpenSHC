#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using namespace OpenSHC::Map::Units;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00466640
        // FUNCTION: STRONGHOLDCRUSADER 0x00466430
        void BuildingAndStatusMenu::ActionReleaseDogs(int displayColor, int buildingID, int buildingUID)
        {
            int const x = DAT_BuildingsState.buildings[buildingID].x;
            int const y = DAT_BuildingsState.buildings[buildingID].y;
            if (DAT_BuildingsState.buildings[buildingID].uid != buildingUID) {
                return;
            }
            DAT_BuildingsState.buildings[buildingID].flagonsOfAleOrCheeseOrReleaseDogs = 1;
            for (int i = 0; i < countof(DAT_BuildingsState.buildings[buildingID].insideUnitID); ++i) {
                DAT_BuildingsState.buildings[buildingID].insideUnitID[i] = 0;
                DAT_BuildingsState.buildings[buildingID].insideUnitUID[i] = 0;
            }
            int const dog0ID = DAT_UnitsState.spawnUnit(
                0, displayColor, x * 8, y * 8, DAT_BuildingsState.buildings[buildingID].terrainHeight, UT_CAGEDOG);
            if (dog0ID != 0) {
                DAT_UnitsState.units[dog0ID].workplaceBuildingID_1 = (short)buildingID;
                DAT_UnitsState.units[dog0ID].workplaceBuildingUID = DAT_BuildingsState.buildings[buildingID].uid;
                DAT_BuildingsState.buildings[buildingID].insideUnitID[0] = (short)dog0ID;
                DAT_BuildingsState.buildings[buildingID].insideUnitUID[0] = DAT_UnitsState.units[dog0ID].uid;
            }
            int const dog1ID = DAT_UnitsState.spawnUnit(
                0, displayColor, x * 8 + 8, y * 8, DAT_BuildingsState.buildings[buildingID].terrainHeight, UT_CAGEDOG);
            if (dog1ID != 0) {
                DAT_UnitsState.units[dog1ID].workplaceBuildingID_1 = (short)buildingID;
                DAT_UnitsState.units[dog1ID].workplaceBuildingUID = DAT_BuildingsState.buildings[buildingID].uid;
                DAT_BuildingsState.buildings[buildingID].insideUnitID[1] = (short)dog1ID;
                DAT_BuildingsState.buildings[buildingID].insideUnitUID[1] = DAT_UnitsState.units[dog1ID].uid;
            }
            int const dog2ID = DAT_UnitsState.spawnUnit(
                0, displayColor, x * 8, y * 8 + 8, DAT_BuildingsState.buildings[buildingID].terrainHeight, UT_CAGEDOG);
            if (dog2ID != 0) {
                DAT_UnitsState.units[dog2ID].workplaceBuildingID_1 = (short)buildingID;
                DAT_UnitsState.units[dog2ID].workplaceBuildingUID = DAT_BuildingsState.buildings[buildingID].uid;
                DAT_BuildingsState.buildings[buildingID].insideUnitID[2] = (short)dog2ID;
                DAT_BuildingsState.buildings[buildingID].insideUnitUID[2] = DAT_UnitsState.units[dog2ID].uid;
            }
            int const dog3ID = DAT_UnitsState.spawnUnit(0, displayColor, x * 8 + 8, y * 8 + 8,
                DAT_BuildingsState.buildings[buildingID].terrainHeight, UT_CAGEDOG);
            if (dog3ID != 0) {
                DAT_UnitsState.units[dog3ID].workplaceBuildingID_1 = (short)buildingID;
                DAT_UnitsState.units[dog3ID].workplaceBuildingUID = DAT_BuildingsState.buildings[buildingID].uid;
                DAT_BuildingsState.buildings[buildingID].insideUnitID[3] = (short)dog3ID;
                DAT_BuildingsState.buildings[buildingID].insideUnitUID[3] = DAT_UnitsState.units[dog3ID].uid;
            }
            DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[buildingID].x,
                DAT_BuildingsState.buildings[buildingID].y, DE::SHCDE::FX_DOG_CAGE);
        }

    }
}
}

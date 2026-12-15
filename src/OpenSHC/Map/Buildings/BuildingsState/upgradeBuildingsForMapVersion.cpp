#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADER 0x00420BF0
        void BuildingsState::upgradeBuildingsForMapVersion(
            int receivedMapVersion, PackagedFileMagicNum packagerMapVersion)
        {
            MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeSetUndamagedBuildingHealthToValue)();
            MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeBuildingProperties1)(receivedMapVersion);
            MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeFirst9Buildings)();
            MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeKillingPitField)();
            MACRO_CALL_MEMBER(
                OpenSHC::Map::Buildings::BuildingsState_Func::rebuildTileLogicLayerForGatesAndWalls, this)();
            MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::rebuildTileLogicLayerForKeeps, this)();
            this->pathLinkageKeepWasUpdatedUnk = 1;
            MACRO_CALL_MEMBER(
                OpenSHC::Map::Buildings::BuildingsState_Func::updatePathLinkageForGatesKeepsSiegeTowers, this)();
            if (receivedMapVersion == packagerMapVersion) {
                return;
            }

            // Upgrades of maps saved with older versions
            if (receivedMapVersion < 103) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeBuildingFlag1)();
            }
            if (receivedMapVersion < 116) {
                MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::updatePathLinkageLayerForAllBuildings,
                    DAT_BuildingsState::ptr)();
            }
            if (receivedMapVersion < 119) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeBuildingFlag1)();
            }
            if (receivedMapVersion < 121) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeBuildingField1)();
            }
            if (receivedMapVersion < 130) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeSetDairyCheeseToZero)();
            }
            if (receivedMapVersion < 133) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeTowerLogicLayer)();
            }
            if (receivedMapVersion < 140) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeSetHovelBuildOrder)();
            }
            if (receivedMapVersion < 143) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeSetBuildingsEmployeeCountToValue)();
            }
            if (receivedMapVersion < 146) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeUpgradeBuildingField2)();
            }
            if (receivedMapVersion < 149) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeSolitaryMapBuildingField3)();
            }
            if (receivedMapVersion < 150) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeLogicAndDisplayLayerForDairyFarms)();
            }
            if (receivedMapVersion < 151) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeDestroyDrawbridgesInFirst10Buildings)();
            }
            if (receivedMapVersion < 152) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradePitchDitchBuildingIntoPitchDitchObject)();
            }
            if (receivedMapVersion < 156) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeBuildingField4)();
            }
            if (receivedMapVersion < 161) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeClearBuildings1000AndHigher)();
            }
            if (receivedMapVersion < 167) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeKnightsAndStables)();
            }
            if (receivedMapVersion < 172) {
                MACRO_CALL(OpenSHC::Map::Buildings_Func::VersionUpgradeOutpostField)();
            }
        }

    }
}
}

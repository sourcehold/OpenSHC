#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00420C00
        // FUNCTION: STRONGHOLDCRUSADER 0x00420BF0
        void BuildingsState::upgradeBuildingsForMapVersion(
            int receivedMapVersion, PackagedFileMagicNum packagerMapVersion)
        {
            OpenSHC::Map::Buildings::VersionUpgradeSetUndamagedBuildingHealthToValue();
            OpenSHC::Map::Buildings::VersionUpgradeRefreshBuildingTypeProperties(receivedMapVersion);
            OpenSHC::Map::Buildings::VersionUpgradeFirst9Buildings();
            OpenSHC::Map::Buildings::VersionUpgradeKillingPitField();
            this->rebuildTileLogicLayerForGatesAndWalls();
            this->rebuildTileLogicLayerForKeeps();
            this->gatePathLinkageUpdatePending = 1;
            this->updatePathLinkageForGatesKeepsSiegeTowers();
            if (receivedMapVersion == packagerMapVersion) {
                return;
            }

            // Upgrades of maps saved with older versions
            if (receivedMapVersion < 103) {
                OpenSHC::Map::Buildings::VersionUpgradeResetBuildingFlagDefaults();
            }
            if (receivedMapVersion < 116) {
                DAT_BuildingsState.updatePathLinkageLayerForAllBuildings();
            }
            if (receivedMapVersion < 119) {
                OpenSHC::Map::Buildings::VersionUpgradeResetBuildingFlagDefaults();
            }
            if (receivedMapVersion < 121) {
                OpenSHC::Map::Buildings::VersionUpgradeSetBuildingUidWhenPlaced();
            }
            if (receivedMapVersion < 130) {
                OpenSHC::Map::Buildings::VersionUpgradeSetDairyCheeseToZero();
            }
            if (receivedMapVersion < 133) {
                OpenSHC::Map::Buildings::VersionUpgradeTowerLogicLayer();
            }
            if (receivedMapVersion < 140) {
                OpenSHC::Map::Buildings::VersionUpgradeSetHovelBuildOrder();
            }
            if (receivedMapVersion < 143) {
                OpenSHC::Map::Buildings::VersionUpgradeSetBuildingsEmployeeCountToValue();
            }
            if (receivedMapVersion < 146) {
                OpenSHC::Map::Buildings::VersionUpgradeClearBuildingRefundAndBurnCountdown();
            }
            if (receivedMapVersion < 149) {
                OpenSHC::Map::Buildings::VersionUpgradeSolitaryResetBuildingRenderColor();
            }
            if (receivedMapVersion < 150) {
                OpenSHC::Map::Buildings::VersionUpgradeLogicAndDisplayLayerForDairyFarms();
            }
            if (receivedMapVersion < 151) {
                OpenSHC::Map::Buildings::VersionUpgradeDestroyDrawbridgesInFirst10Buildings();
            }
            if (receivedMapVersion < 152) {
                OpenSHC::Map::Buildings::VersionUpgradePitchDitchBuildingIntoPitchDitchObject();
            }
            if (receivedMapVersion < 156) {
                OpenSHC::Map::Buildings::VersionUpgradeClearBuildingCapturingPlayer();
            }
            if (receivedMapVersion < 161) {
                OpenSHC::Map::Buildings::VersionUpgradeClearBuildings1000AndHigher();
            }
            if (receivedMapVersion < 167) {
                OpenSHC::Map::Buildings::VersionUpgradeKnightsAndStables();
            }
            if (receivedMapVersion < 172) {
                OpenSHC::Map::Buildings::VersionUpgradeOutpostField();
            }
        }

    }
}
}

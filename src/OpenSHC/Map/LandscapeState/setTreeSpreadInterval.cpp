#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/LandscapeStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F3050
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2CC0
    void LandscapeState::setTreeSpreadInterval()
    {
        int const count = this->DAT_TotalOrganisms;
        if (count <= TSPI_TIER_1_TREE_LIMIT) {
            DAT_GameState.mapAndTime.treeSpreadInterval = TSPI_TIER_1_SEEDINGS;
            return;
        }
        if (count <= TSPI_TIER_2_TREE_LIMIT) {
            DAT_GameState.mapAndTime.treeSpreadInterval = TSPI_TIER_2_SEEDINGS;
            return;
        }
        if (count <= TSPI_TIER_3_TREE_LIMIT) {
            DAT_GameState.mapAndTime.treeSpreadInterval = TSPI_TIER_3_SEEDINGS;
            return;
        }
        if (count <= TSPI_TIER_4_TREE_LIMIT) {
            DAT_GameState.mapAndTime.treeSpreadInterval = TSPI_TIER_4_SEEDINGS;
            return;
        }
        if (count <= TSPI_TIER_5_TREE_LIMIT) {
            DAT_GameState.mapAndTime.treeSpreadInterval = TSPI_TIER_5_SEEDINGS;
            return;
        }
        if (count <= TSPI_TIER_6_TREE_LIMIT) {
            DAT_GameState.mapAndTime.treeSpreadInterval = TSPI_TIER_6_SEEDINGS;
            return;
        }
        if (count <= TSPI_TIER_7_TREE_LIMIT) {
            DAT_GameState.mapAndTime.treeSpreadInterval = TSPI_TIER_7_SEEDINGS;
            return;
        }
        if (count <= TSPI_TIER_8_TREE_LIMIT) {
            DAT_GameState.mapAndTime.treeSpreadInterval = TSPI_TIER_8_SEEDINGS;
            return;
        }
        if (count <= TSPI_TIER_9_TREE_LIMIT) {
            DAT_GameState.mapAndTime.treeSpreadInterval = TSPI_TIER_9_SEEDINGS;
            return;
        }
        if (count <= TSPI_TIER_10_TREE_LIMIT) {
            DAT_GameState.mapAndTime.treeSpreadInterval = TSPI_TIER_10_SEEDINGS;
            return;
        }
        if (count <= TSPI_TIER_11_TREE_LIMIT) {
            DAT_GameState.mapAndTime.treeSpreadInterval = TSPI_TIER_11_SEEDINGS;
            return;
        }
        if (count <= TSPI_TIER_12_TREE_LIMIT) {
            DAT_GameState.mapAndTime.treeSpreadInterval = TSPI_TIER_12_SEEDINGS;
            return;
        }
        DAT_GameState.mapAndTime.treeSpreadInterval = 0;
    }

}
}

#include "../GameStateStructures.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045B3F0
    // FUNCTION: STRONGHOLDCRUSADER 0x0045B1C0
    void GameStateStructures::resetGameStateForNewMap()
    {
        DAT_BuildingsState.freeBuildingSlots = 2000;
        this->gameTicksLoadBalancer = 0;
        this->computeSignPostEntryData();
        DAT_AICState.clearAIDataOfNonAIPlayers();
        this->resetVariousCountsAndStatisticsAndStartGoodsAndResources();
        this->setVariousGameStateToInitialValues();
        this->validateBuildingCategoryReferencesForAllPlayers();
        DAT_MapPropertiesState.commitBuildingAvailability();
        DAT_GameCore.isTimeHalted = FALSE;
        DAT_GameCore.section1076 = 0;
        // the four ten-entry arrays are reset together, exactly as the original binary does
        for (int index = 0; index < 10; ++index) {
            this->mapAndTime.field_0x8[index] = 0;
            this->mapAndTime.field_0x30[index] = 0;
            this->mapAndTime.playerKeepTile[index] = -1;
            this->mapAndTime.field_0x80[index] = -1;
        }
        for (int index = 0; index < 9; ++index) {
            this->mapAndTime.hitsDealtToPlayerArray[index] = 0;
            this->mapAndTime.emenyHitArray[index] = 0;
        }
        for (int playerID = 0; playerID < 9; ++playerID) {
            this->mapAndTime.playerBuildingInfoIndex[playerID] = 0;
            for (int buildingSlot = 0; buildingSlot < 2000; ++buildingSlot) {
                this->mapAndTime.playerEnemyBuildingIDs[playerID][buildingSlot] = 0;
                this->mapAndTime.playerEnemyBuildingUID[playerID][buildingSlot] = 0;
            }
            for (int unitSlot = 0; unitSlot < OPENSHC_NOTICED_ENEMY_UID_SLOTS; ++unitSlot) {
                this->mapAndTime.playerEnemenyUnitUIDShortList[playerID][unitSlot] = 0;
            }
        }
        DAT_GameState.fillWith0xFF();
    }

}
}

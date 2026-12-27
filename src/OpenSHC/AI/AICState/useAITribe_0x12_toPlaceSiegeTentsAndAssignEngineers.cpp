#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/AITypeInt.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::Map::MappersEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CF220
    // FUNCTION: STRONGHOLDCRUSADER 0x004CEFD0
    void AICState::useAITribe_0x12_toPlaceSiegeTentsAndAssignEngineers(int playerID)
    {
        int const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL)
            return;
        int const aicIndex = aiType - 1;
        int const aiTribeID
            = DAT_GameState.playerDataArray[playerID].aiTribeIDs[OpenSHC::AI::Tribes::AITI_BREACH_BASIC_07_01];
        if (aiTribeID == 0)
            return;
        if (DAT_TribesState.tribes[aiTribeID].uid
            != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[OpenSHC::AI::Tribes::AITI_BREACH_BASIC_07_01])
            return;

        int availableEngineers = DAT_TribesState.tribes[aiTribeID].size;
        int requiredEngineers;
        int totalRequiredEngineers = 0;

        for (int i = 0; i < 8; i++) {
            if ((&this->aics[aicIndex].SiegeEngine1)[i] <= 0)
                break;
            for (int j = 0; j < countof(DAT_SkirmishDefinedData.SiegeEngineUnitType); j++) {
                if ((&this->aics[aicIndex].SiegeEngine1)[i] == DAT_SkirmishDefinedData.SiegeEngineUnitType[j]) {
                    requiredEngineers = DAT_SkirmishDefinedData.SiegeEngineTypeRequiredEngineers[j];
                    break;
                }
            }
            if (totalRequiredEngineers + requiredEngineers > availableEngineers)
                break;
            totalRequiredEngineers += requiredEngineers;
        }

        if (totalRequiredEngineers <= 0)
            return;

        for (; DAT_TribesState.tribes[aiTribeID].size != 0; totalRequiredEngineers--) {
            if (totalRequiredEngineers <= 0)
                break;
            DAT_TribesState.popUnitFromTribe(aiTribeID);
        }

        MappersEnum siegeEngineType;
        for (int i = 0; i < 8; i++) {
            if ((&this->aics[aicIndex].SiegeEngine1)[i] <= 0)
                return;
            for (int j = 0; j < countof(DAT_SkirmishDefinedData.SiegeEngineUnitType); j++) {
                if ((&this->aics[aicIndex].SiegeEngine1)[i] == DAT_SkirmishDefinedData.SiegeEngineUnitType[j]) {
                    requiredEngineers = DAT_SkirmishDefinedData.SiegeEngineTypeRequiredEngineers[j];
                    siegeEngineType = (MappersEnum)DAT_SkirmishDefinedData.SiegeEngineCommandBuildingTypes[j];
                    break;
                }
            }
            if (requiredEngineers > availableEngineers)
                return;
            availableEngineers -= requiredEngineers;

            int const tribeID = this->addEngineersToSelection(playerID, requiredEngineers);
            if (tribeID == 0)
                return;

            DAT_TribesState.tribes[tribeID].tribeType = OpenSHC::AI::Tribes::AITT_ENGINEERS;
            DAT_TribesState.tribes[tribeID].tribeBehaviorType
                = OpenSHC::Map::Units::STBT_0x410_SIEGE_EQUIPMENT_CONSTRUCTION;
            DAT_TribesState.tribes[tribeID].attackWave = DAT_GameState.playerDataArray[playerID].currentAttackWave;

            DAT_TroopValueState.placeSiegeTentOrTunnelAtSuitableLocationAndAssignEngineers(
                tribeID, siegeEngineType, ASSD_SIEGE_TENT, OpenSHC::Map::Units::UIT_ASSIGN_ENGINEERS_TO_BUILDING);
        }
    }

}
}
